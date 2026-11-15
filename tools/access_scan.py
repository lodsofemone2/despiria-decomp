#!/usr/bin/env python3
"""Scan the split game asm (asm/<module>/*.s) and record every memory access whose base
can be traced to a global symbol, a function argument (r4-r7) or a pointer loaded from one
of those.  Linear per-function scan (register state reset at every label; stack slots kept),
which matches the unoptimised SHC output this game was built with.

Output (JSON, default build/access.json):
  access : list of [key, off, width, kind, op, flags, func]
            key   'abs'            off = absolute address
                  'arg:F:i'        off from argument i of function F
                  '*(K+0xNN)'      off from the pointer stored at K+0xNN
            width 1/2/4/8, kind 'i' integer or 'f' FPU, op 'ld'/'st'
            flags 'x' extu after load (unsigned), 'p' value used as a pointer, 'n' indexed
  stores_sym : [key, off, symbol, func]     symbol constants stored to a field
  calls : [func, callee, [r4, r5, r6, r7]] argument states at each jsr to a named symbol
  refs  : {symbol: [pool_loads, [funcs]]}   data/BSS symbols loaded from literal pools
"""
import json, os, re, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIB_PREFIX = 'library_'

def load_symbols():
    addr = {}
    kind = {}
    for line in open(os.path.join(ROOT, 'symbols.txt')):
        if line.startswith('#') or not line.strip():
            continue
        p = line.split()
        addr[p[1]] = int(p[0], 16)
        kind[p[1]] = p[2]
    return addr, kind

SYMADDR, SYMKIND = load_symbols()

REG = re.compile(r'^r(\d+)$')
DISP = re.compile(r'^@\((-?\d+|0x[0-9a-fA-F]+),(r\d+)\)$')
R0IDX = re.compile(r'^@\(r0,(r\d+)\)$')
IND = re.compile(r'^@(r\d+)$')
PREDEC = re.compile(r'^@-(r\d+)$')
POSTINC = re.compile(r'^@(r\d+)\+$')

def split_ops(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out

def parse_int(s):
    s = s.lstrip('#')
    return int(s, 0)

class Scanner:
    def __init__(self):
        self.access = defaultdict(lambda: [0, 0, set(), set()])  # (key,off,width,kind,op,func)->...
        self.acc_list = []
        self.stores_sym = []
        self.calls = []
        self.refs = defaultdict(lambda: [0, set()])
        self.label_sp = {}

    def scan_file(self, path, module):
        lines = open(path).read().split('\n')
        # literal pools
        pool = {}
        cur_label = None
        for ln in lines:
            t = ln.strip()
            if t.endswith(':') and not t.startswith('.'):
                cur_label = None
            if t.startswith('.L') and t.endswith(':'):
                cur_label = t[:-1]; continue
            if cur_label and (t.startswith('.long') or t.startswith('.word')):
                v = t.split(None, 1)[1]
                try:
                    pool[cur_label] = ('imm', int(v, 0))
                except ValueError:
                    m = re.match(r'^([A-Za-z_][\w.]*)([+-](?:0x[0-9a-fA-F]+|\d+))?$', v)
                    if m:
                        pool[cur_label] = ('sym', m.group(1), int(m.group(2), 0) if m.group(2) else 0)
                cur_label = None
            elif t:
                cur_label = None
        func = None
        regs = {}
        stack = {}
        sp = 0
        for ln in lines:
            t = ln.split('/*')[0].strip() if '/*' in ln else ln.strip()
            if not t:
                continue
            if t.endswith(':'):
                lab = t[:-1]
                if not lab.startswith('.'):
                    func = lab
                    regs = {('r%d' % i): ('ptr', 'arg:%s:%d' % (func, i - 4), 0, False) for i in range(4, 8)}
                    stack = {}
                    self._sp = 0
                    self._spf = func
                    self.label_sp = {}
                else:
                    regs = {}
                    if lab in self.label_sp:
                        self._sp = self.label_sp[lab]
                continue
            if t.startswith('.'):
                continue
            parts = t.split(None, 1)
            op = parts[0]
            ops = split_ops(parts[1]) if len(parts) > 1 else []
            self.step(func, module, op, ops, regs, stack, pool)
        return

    # ------------------------------------------------------------------
    def addr_of(self, st):
        """Normalise a pointer state to (key, off, idx) or None."""
        if st is None:
            return None
        if st[0] == 'sym':
            name, off = st[1], st[2]
            a = SYMADDR.get(name)
            if a is None:
                m = re.match(r'^[BD]_([0-9A-F]{8})$', name)
                if not m:
                    return None
                a = int(m.group(1), 16)
            return ('abs', a + off, st[3] if len(st) > 3 else False)
        if st[0] == 'ptr':
            return (st[1], st[2], st[3])
        if st[0] == 'val':
            # a loaded value used as a base pointer
            self.mark_ptr(st)
            return ('*(%s+%#x)' % (st[1], st[2]), 0, False)
        return None

    def mark_ptr(self, st):
        k = (st[1], st[2], st[3], 'i', 'ld', st[4])
        self.access[k][2].add('p')

    def rec(self, func, base, d, width, kind, opn, regs, dst=None):
        a = self.addr_of(base)
        if a is None:
            return None
        key, off, idx = a
        if isinstance(d, str):  # unknown register offset
            idx = True; d = 0
        off = off + d
        k = (key, off, width, kind, opn, func)
        e = self.access[k]
        e[0] += 1
        if idx:
            e[2].add('n')
        return ('val', key, off, width, func, kind)

    def step(self, func, module, op, ops, regs, stack, pool):
        sp = getattr(self, '_sp', 0) if func == getattr(self, '_spf', None) else 0
        self._spf = func
        def get(r):
            return regs.get(r)
        def setr(r, v):
            if v is None:
                regs.pop(r, None)
            else:
                regs[r] = v
        def kill_dst():
            if ops:
                d = ops[-1]
                if REG.match(d):
                    regs.pop(d, None)
        width = {'b': 1, 'w': 2, 'l': 4}
        try:
            if op in ('mov.l', 'mov.w', 'mov.b') :
                w = width[op[-1]]
                src, dst = ops
                if src.startswith('.L') and REG.match(dst):
                    p = pool.get(src)
                    if p and p[0] == 'sym':
                        nm = p[1]
                        kind = SYMKIND.get(nm, 'data' if re.match(r'^[BD]_', nm) else None)
                        if kind in ('data', 'bss'):
                            self.refs[nm][0] += 1
                            self.refs[nm][1].add(func)
                        setr(dst, ('sym', nm, p[2], False))
                    elif p:
                        setr(dst, ('imm', p[1]))
                    else:
                        regs.pop(dst, None)
                    return
                # stack
                m = DISP.match(src)
                if m and m.group(2) == 'r15' and REG.match(dst):
                    setr(dst, stack.get(sp + parse_int(m.group(1))));
                    return
                if src == '@r15' and REG.match(dst):
                    setr(dst, stack.get(sp)); return
                m = DISP.match(dst)
                if m and m.group(2) == 'r15':
                    stack[sp + parse_int(m.group(1))] = get(src) if w == 4 else None; return
                if dst == '@r15':
                    stack[sp] = get(src) if w == 4 else None; return
                if dst == '@-r15':
                    sp -= 4; stack[sp] = get(src); return
                m = POSTINC.match(src)
                if m and m.group(1) == 'r15':
                    setr(dst, stack.get(sp)); sp += 4; return
                # loads
                for pat, kindm in ((IND, 'ind'), (DISP, 'disp'), (R0IDX, 'r0'), (POSTINC, 'inc')):
                    m = pat.match(src)
                    if m and REG.match(dst):
                        if kindm == 'ind' or kindm == 'inc':
                            base, d = get(m.group(1)), 0
                        elif kindm == 'disp':
                            base, d = get(m.group(2)), parse_int(m.group(1))
                        else:
                            base, d = self.r0pair(get('r0'), get(m.group(1)))
                        v = self.rec(func, base, d, w, 'i', 'ld', regs)
                        setr(dst, v)
                        return
                for pat, kindm in ((IND, 'ind'), (DISP, 'disp'), (R0IDX, 'r0'), (PREDEC, 'dec')):
                    m = pat.match(dst)
                    if m:
                        if kindm in ('ind', 'dec'):
                            base, d = get(m.group(1)), (-w if kindm == 'dec' else 0)
                        elif kindm == 'disp':
                            base, d = get(m.group(2)), parse_int(m.group(1))
                        else:
                            base, d = self.r0pair(get('r0'), get(m.group(1)))
                        self.rec(func, base, d, w, 'i', 'st', regs)
                        sv = get(src)
                        a = self.addr_of(base) if base and base[0] != 'val' else (self.addr_of(base) if base else None)
                        if sv and sv[0] == 'sym' and a and not isinstance(d, str):
                            self.stores_sym.append([a[0], a[1] + d, sv[1], func])
                        if kindm == 'dec' and base and base[0] == 'ptr':
                            pass
                        return
                if src.startswith('#') and REG.match(dst):
                    setr(dst, ('imm', parse_int(src))); return
                kill_dst(); return
            if op == 'mov' and len(ops) == 2:
                src, dst = ops
                if src.startswith('#'):
                    setr(dst, ('imm', parse_int(src)))
                elif REG.match(src):
                    setr(dst, get(src))
                else:
                    kill_dst()
                return
            if op in ('fmov', 'fmov.s'):
                src, dst = ops
                w = 8 if (src.startswith('dr') or dst.startswith('dr') or src.startswith('xd') or dst.startswith('xd')) else 4
                if dst.startswith('@'):
                    if dst == '@-r15':
                        sp -= w; return
                    m = DISP.match(dst) or IND.match(dst) or R0IDX.match(dst)
                    if dst.startswith('@(r0,'):
                        r = R0IDX.match(dst).group(1)
                        if r == 'r15':
                            return
                        base, d = self.r0pair(get('r0'), get(r))
                    elif IND.match(dst):
                        if dst == '@r15':
                            return
                        base, d = get(dst[1:]), 0
                    else:
                        return
                    self.rec(func, base, d, w, 'f', 'st', regs)
                    return
                if src.startswith('@'):
                    if src == '@r15+':
                        sp += w; return
                    if src.startswith('@(r0,'):
                        r = R0IDX.match(src).group(1)
                        if r == 'r15':
                            return
                        base, d = self.r0pair(get('r0'), get(r))
                    elif IND.match(src) or POSTINC.match(src):
                        r = src[1:].rstrip('+')
                        if r == 'r15':
                            return
                        base, d = get(r), 0
                    else:
                        return
                    self.rec(func, base, d, w, 'f', 'ld', regs)
                    return
                return
            if op in ('sts.l', 'stc.l') and ops[-1] == '@-r15':
                sp -= 4; return
            if op in ('lds.l', 'ldc.l') and ops[0] == '@r15+':
                sp += 4; return
            if op == 'add':
                src, dst = ops
                if dst == 'r15' and src.startswith('#'):
                    sp += parse_int(src); return
                a = get(dst)
                if src.startswith('#'):
                    v = parse_int(src)
                    if a and a[0] in ('sym', 'ptr'):
                        setr(dst, a[:2] + (a[2] + v,) + a[3:]) if a[0] == 'ptr' else setr(dst, ('sym', a[1], a[2] + v, a[3]))
                    elif a and a[0] == 'imm':
                        setr(dst, ('imm', a[1] + v))
                    elif a and a[0] == 'val':
                        setr(dst, ('ptr', '*(%s+%#x)' % (a[1], a[2]), v, False)); self.mark_ptr(a)
                    else:
                        regs.pop(dst, None)
                    return
                b = get(src)
                if a and b and a[0] == 'imm' and b[0] == 'imm':
                    setr(dst, ('imm', a[1] + b[1])); return
                for p, q in ((a, b), (b, a)):
                    if p and p[0] in ('sym', 'ptr'):
                        if q and q[0] == 'imm':
                            if p[0] == 'sym':
                                setr(dst, ('sym', p[1], p[2] + q[1], p[3]))
                            else:
                                setr(dst, ('ptr', p[1], p[2] + q[1], p[3]))
                        else:
                            if p[0] == 'sym':
                                setr(dst, ('sym', p[1], p[2], True))
                            else:
                                setr(dst, ('ptr', p[1], p[2], True))
                        return
                regs.pop(dst, None)
                return
            if op in ('extu.b', 'extu.w'):
                src, dst = ops
                a = get(src)
                if a and a[0] == 'val':
                    k = (a[1], a[2], a[3], 'i', 'ld', a[4])
                    if k in self.access:
                        self.access[k][2].add('x')
                regs.pop(dst, None)
                return
            if op in ('jsr', 'bsr', 'jmp', 'braf', 'bsrf'):
                if op in ('jsr', 'bsr'):
                    tgt = None
                    if op == 'jsr':
                        a = get(ops[0][1:])
                        if a and a[0] == 'sym':
                            tgt = a[1]
                    else:
                        tgt = ops[0]
                    if tgt:
                        self.calls.append([func, tgt, [self.jstate(get('r%d' % i)) for i in range(4, 8)]])
                    for i in range(0, 8):
                        regs.pop('r%d' % i, None)
                return
            if op in ('bt', 'bf', 'bt.s', 'bf.s', 'bra') and ops and ops[0].startswith('.L'):
                self.label_sp.setdefault(ops[0], sp)
                return
            if op.startswith('cmp') or op.startswith('fcmp') or op in ('tst', 'pref', 'nop', 'rts', 'bt', 'bf', 'bt.s', 'bf.s', 'clrt', 'sett', 'fschg', 'frchg', 'ftst'):
                return
            # anything else: destination register is clobbered
            kill_dst()
        finally:
            self._sp = sp

    @staticmethod
    def jstate(s):
        if s is None:
            return None
        if s[0] == 'imm':
            return s[1]
        if s[0] == 'sym':
            return s[1] if s[2] == 0 else '%s+%#x' % (s[1], s[2])
        return None

    @staticmethod
    def r0pair(a, b):
        for p, q in ((a, b), (b, a)):
            if p and p[0] in ('sym', 'ptr', 'val'):
                if q and q[0] == 'imm':
                    return p, q[1]
                return p, 'idx'
        return None, 0


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build', 'access.json')
    sc = Scanner()
    asm = os.path.join(ROOT, 'asm')
    for mod in sorted(os.listdir(asm)):
        d = os.path.join(asm, mod)
        if not os.path.isdir(d) or mod.startswith(LIB_PREFIX):
            continue
        for f in sorted(os.listdir(d)):
            sc._sp = 0
            sc.scan_file(os.path.join(d, f), mod)
    acc = []
    for (key, off, w, kind, opn, func), (n, _, flags, _) in sc.access.items():
        acc.append([key, off, w, kind, opn, ''.join(sorted(flags)), func, n])
    os.makedirs(os.path.dirname(out), exist_ok=True)
    json.dump({'access': acc, 'stores_sym': sc.stores_sym, 'calls': sc.calls,
               'refs': {k: [v[0], sorted(v[1])] for k, v in sc.refs.items()}},
              open(out, 'w'))
    print('accesses %d, sym stores %d, calls %d, data refs %d' % (len(acc), len(sc.stores_sym), len(sc.calls), len(sc.refs)))

if __name__ == '__main__':
    main()
