"""Small C tokenizer, statement/expression matcher and source mutations (tools/permute.py).

No full C parser: the bodies here are plain C89 in one style. Statements are matched by keyword and
bracket structure, expressions by precedence climbing over the token range. A mutation returns a new
token list (or None when it found no site); anything uncompilable is rejected by SHC later.
"""
import os, re

TYPEWORDS = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned', 'const',
             'volatile', 'register', 'static', 'extern', 'struct', 'union', 'enum', 'auto'}
KEYWORDS = TYPEWORDS | {'if', 'else', 'while', 'do', 'for', 'switch', 'case', 'default', 'break',
                        'continue', 'return', 'goto', 'sizeof'}
TYPEDEFS = set()

TOKRE = re.compile(r'''
 (?P<ws>(?:\s+|/\*.*?\*/|//[^\n]*)+)
|(?P<id>[A-Za-z_]\w*)
|(?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[uUlLfF]*)
|(?P<str>"(?:\\.|[^"\\])*")
|(?P<chr>'(?:\\.|[^'\\])*')
|(?P<op>\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|[-+*/%&|^~!<>=?:;,.()\[\]{}])
''', re.S | re.X)


class Tok:
    def __init__(self, k, t, ws=' ', f=False):
        self.k, self.t, self.ws, self.f = k, t, ws, f

    def __repr__(self):
        return self.t


class ParseError(Exception):
    pass


def tokenize(text, focus=False):
    out, ws, i = [], '', 0
    while i < len(text):
        m = TOKRE.match(text, i)
        if not m:
            raise ParseError('bad char %r at %d' % (text[i], i))
        k = m.lastgroup
        if k == 'ws':
            ws += m.group()
        else:
            out.append(Tok(k, m.group(), ws, focus))
            ws = ''
        i = m.end()
    return out


def T(text):
    """Tokens for generated text (first token gets a space when the text starts with none)."""
    tk = tokenize(text)
    if tk and tk[0].ws == '':
        tk[0].ws = ' '
    return tk


def render(tk):
    return ''.join(t.ws + t.t for t in tk)


def key(tk):
    return ' '.join(t.t for t in tk)


def load_typedefs(paths):
    for p in paths:
        try:
            s = open(p, encoding='latin-1').read()
        except OSError:
            continue
        s = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', s, flags=re.S)
        prev = None
        while prev != s:
            prev = s
            s = re.sub(r'\{[^{}]*\}', ' ', s)
        for m in re.finditer(r'\btypedef\b([^;]*);', s):
            body = m.group(1)
            fp = re.search(r'\(\s*\*\s*(\w+)\s*\)', body)
            if fp:
                TYPEDEFS.add(fp.group(1))
                continue
            for part in body.split(','):
                n = re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*$', part.strip())
                if n:
                    TYPEDEFS.add(n.group(1))


def header_paths(text, dirs):
    seen, todo, out = set(), [text], []
    while todo:
        t = todo.pop()
        for m in re.finditer(r'#\s*include\s*[<"]([^>"]+)[>"]', t):
            n = m.group(1)
            for d in dirs:
                p = os.path.join(d, n)
                if os.path.exists(p) and p not in seen:
                    seen.add(p)
                    out.append(p)
                    try:
                        todo.append(open(p, encoding='latin-1').read())
                    except OSError:
                        pass
                    break
    return out


def is_typename(t):
    return t.t in TYPEWORDS or t.t in TYPEDEFS


# ------------------------------------------------------------------ structure

class Node:
    def __init__(self, kind, s, e=None):
        self.kind, self.s, self.e = kind, s, e
        self.items = None
        self.parent = None
        self.cond = None
        self.then = self.els = self.body = None

    def __repr__(self):
        return '%s[%s:%s]' % (self.kind, self.s, self.e)


class Body:
    """Parsed function body (tokens include the outer braces)."""

    def __init__(self, tk):
        self.tk = tk
        self.mt = {}
        st = []
        for i, t in enumerate(tk):
            if t.t in '([{' and t.k == 'op':
                st.append(i)
            elif t.t in ')]}' and t.k == 'op':
                if not st:
                    raise ParseError('unbalanced')
                j = st.pop()
                self.mt[j] = i
                self.mt[i] = j
        if st:
            raise ParseError('unbalanced')
        self.nodes = []
        self.root = self.stmt(0, None)
        if self.root.e != len(tk):
            raise ParseError('trailing tokens')
        self._ex = None

    def t(self, i):
        return self.tk[i].t if i < len(self.tk) else None

    def scan_semi(self, i):
        while i < len(self.tk):
            t = self.tk[i].t
            if t in '([{' and self.tk[i].k == 'op':
                i = self.mt[i] + 1
                continue
            if t == ';':
                return i
            if t == '}':
                raise ParseError('missing ;')
            i += 1
        raise ParseError('missing ;')

    def stmt(self, i, parent):
        tk = self.tk
        t = self.t(i)
        if t is None:
            raise ParseError('eof')
        if t == '{':
            j = self.mt[i]
            n = Node('block', i, j + 1)
            n.items = []
            k = i + 1
            while k < j:
                c = self.stmt(k, n)
                n.items.append(c)
                k = c.e
        elif t in ('if', 'while', 'switch', 'for'):
            if self.t(i + 1) != '(':
                raise ParseError(t)
            c1 = self.mt[i + 1]
            n = Node(t, i)
            n.cond = (i + 2, c1)
            b = self.stmt(c1 + 1, n)
            if t == 'if':
                n.then = b
                if self.t(b.e) == 'else':
                    n.els = self.stmt(b.e + 1, n)
                    n.e = n.els.e
                else:
                    n.e = b.e
            else:
                n.body = b
                n.e = b.e
            if t == 'for':
                a = self.scan_semi(i + 2)
                c = self.scan_semi(a + 1)
                n.parts = ((i + 2, a), (a + 1, c), (c + 1, c1))
        elif t == 'do':
            n = Node('do', i)
            n.body = self.stmt(i + 1, n)
            w = n.body.e
            if self.t(w) != 'while' or self.t(w + 1) != '(':
                raise ParseError('do')
            c1 = self.mt[w + 1]
            n.cond = (w + 2, c1)
            if self.t(c1 + 1) != ';':
                raise ParseError('do;')
            n.e = c1 + 2
        elif t in ('case', 'default'):
            j, q = i + 1, 0
            while j < len(tk):
                if tk[j].t == '?':
                    q += 1
                elif tk[j].t == ':':
                    if q == 0:
                        break
                    q -= 1
                elif tk[j].t == '(':
                    j = self.mt[j]
                j += 1
            n = Node('label', i, j + 1)
            n.case = t
        elif tk[i].k == 'id' and t not in KEYWORDS and self.t(i + 1) == ':':
            n = Node('label', i, i + 2)
            n.case = 'goto'
        elif t in ('return', 'break', 'continue', 'goto'):
            n = Node(t, i, self.scan_semi(i) + 1)
        elif t == ';':
            n = Node('empty', i, i + 1)
        else:
            j = self.scan_semi(i)
            kind = 'expr'
            if is_typename(tk[i]) and (tk[i].t in TYPEWORDS or self.t(i + 1) not in
                                       ('=', '(', '.', '->', '[', '++', '--', ',', ';', ')') and
                                       not (self.t(i + 1) or '').endswith('=')):
                kind = 'decl'
            n = Node(kind, i, j + 1)
        n.parent = parent
        self.nodes.append(n)
        return n

    # expressions -----------------------------------------------------
    def exprs(self):
        """[(stmt node, ctx, ENode root)] for every parsable expression of the body."""
        if self._ex is not None:
            return self._ex
        out = []
        for n in self.nodes:
            rng = []
            if n.kind == 'expr':
                rng.append(('stmt', n.s, n.e - 1))
            elif n.kind == 'if':
                rng.append(('ifc', ) + n.cond)
            elif n.kind in ('while', 'do'):
                rng.append(('loopc', ) + n.cond)
            elif n.kind == 'switch':
                rng.append(('sw', ) + n.cond)
            elif n.kind == 'for':
                (a, b), (c, d), (e, f) = n.parts
                rng += [('forinit', a, b), ('loopc', c, d), ('forinc', e, f)]
            elif n.kind == 'return' and n.e - n.s > 2:
                rng.append(('ret', n.s + 1, n.e - 1))
            for ctx, s, e in rng:
                if s >= e:
                    continue
                try:
                    root = EP(self, s, e).parse()
                except ParseError:
                    continue
                out.append((n, ctx, root))
        self._ex = out
        return out

    def enodes(self):
        out = []
        for n, ctx, root in self.exprs():
            st = [(root, None)]
            while st:
                x, p = st.pop()
                x.parent = p
                x.stmt, x.ctx, x.root = n, ctx, root
                out.append(x)
                for c in x.kids:
                    st.append((c, x))
        return out


BIN = {'||': 4, '&&': 5, '|': 6, '^': 7, '&': 8, '==': 9, '!=': 9, '<': 10, '>': 10, '<=': 10, '>=': 10,
       '<<': 11, '>>': 11, '+': 12, '-': 12, '*': 13, '/': 13, '%': 13}
ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}


class E:
    def __init__(self, kind, s, e, kids=(), op=None):
        self.kind, self.s, self.e, self.kids, self.op = kind, s, e, list(kids), op
        self.parent = None

    def prec(self):
        if self.kind == 'comma':
            return 1
        if self.kind == 'assign':
            return 2
        if self.kind == 'cond':
            return 3
        if self.kind == 'bin':
            return BIN[self.optext]
        if self.kind in ('unary', 'cast'):
            return 14
        return 15

    def __repr__(self):
        return '%s[%d:%d]' % (self.kind, self.s, self.e)


class EP:
    def __init__(self, body, s, e):
        self.b, self.tk, self.i, self.end = body, body.tk, s, e

    def peek(self, k=0):
        j = self.i + k
        return self.tk[j].t if j < self.end else None

    def parse(self):
        x = self.expr()
        if self.i != self.end:
            raise ParseError('expr tail')
        return x

    def mk(self, kind, s, e, kids=(), op=None):
        x = E(kind, s, e, kids, op)
        if op is not None:
            x.optext = self.tk[op].t
        return x

    def expr(self):
        l = self.assign()
        while self.peek() == ',':
            op = self.i
            self.i += 1
            r = self.assign()
            l = self.mk('comma', l.s, r.e, [l, r], op)
        return l

    def assign(self):
        l = self.cond()
        if self.peek() in ASSIGN:
            op = self.i
            self.i += 1
            r = self.assign()
            return self.mk('assign', l.s, r.e, [l, r], op)
        return l

    def cond(self):
        c = self.binary(4)
        if self.peek() == '?':
            q = self.i
            self.i += 1
            a = self.expr()
            if self.peek() != ':':
                raise ParseError('?:')
            self.i += 1
            b = self.cond()
            return self.mk('cond', c.s, b.e, [c, a, b], q)
        return c

    def binary(self, minp):
        l = self.unary()
        while True:
            t = self.peek()
            pr = BIN.get(t)
            if pr is None or pr < minp or self.tk[self.i].k != 'op':
                return l
            op = self.i
            self.i += 1
            r = self.binary(pr + 1)
            l = self.mk('bin', l.s, r.e, [l, r], op)

    def is_type_paren(self, i):
        """tk[i] == '(' starts a type name: (type-words/typedef [*...])"""
        j = i + 1
        if j >= self.end or not is_typename(self.tk[j]):
            return False
        k = self.b.mt.get(i)
        if k is None or k >= self.end:
            return False
        for t in self.tk[j:k]:
            if not (is_typename(t) or t.t == '*' or (t.k == 'id')):
                return False
        return True

    def unary(self):
        t = self.peek()
        s = self.i
        if t in ('++', '--', '-', '+', '!', '~', '*', '&'):
            self.i += 1
            x = self.unary()
            return self.mk('unary', s, x.e, [x], s)
        if t == 'sizeof':
            self.i += 1
            if self.peek() == '(' and self.is_type_paren(self.i):
                self.i = self.b.mt[self.i] + 1
                return self.mk('prim', s, self.i)
            x = self.unary()
            return self.mk('unary', s, x.e, [x], s)
        if t == '(' and self.is_type_paren(self.i):
            j = self.b.mt[self.i]
            self.i = j + 1
            x = self.unary()
            x2 = self.mk('cast', s, x.e, [x])
            x2.tclose = j
            return x2
        return self.postfix()

    def postfix(self):
        x = self.primary()
        while True:
            t = self.peek()
            if t == '(':
                j = self.b.mt[self.i]
                args = []
                if j > self.i + 1:
                    sub = EP(self.b, self.i + 1, j)
                    a = sub.assign()
                    args.append(a)
                    while sub.peek() == ',':
                        sub.i += 1
                        args.append(sub.assign())
                    if sub.i != j:
                        raise ParseError('args')
                self.i = j + 1
                x = self.mk('call', x.s, self.i, [x] + args)
            elif t == '[':
                j = self.b.mt[self.i]
                sub = EP(self.b, self.i + 1, j)
                ix = sub.parse()
                self.i = j + 1
                x = self.mk('index', x.s, self.i, [x, ix])
            elif t in ('.', '->'):
                op = self.i
                if self.i + 1 >= self.end or self.tk[self.i + 1].k != 'id':
                    raise ParseError('member')
                self.i += 2
                x = self.mk('member', x.s, self.i, [x], op)
            elif t in ('++', '--'):
                op = self.i
                self.i += 1
                x = self.mk('post', x.s, self.i, [x], op)
            else:
                return x

    def primary(self):
        t = self.peek()
        if t is None:
            raise ParseError('eof')
        tok = self.tk[self.i]
        if tok.k in ('id', 'num', 'str', 'chr') and t not in KEYWORDS:
            s = self.i
            self.i += 1
            while tok.k == 'str' and self.i < self.end and self.tk[self.i].k == 'str':
                self.i += 1
            return self.mk('prim', s, self.i)
        if t == '(':
            j = self.b.mt[self.i]
            s = self.i
            inner = EP(self.b, s + 1, j).parse()
            self.i = j + 1
            return self.mk('paren', s, j + 1, [inner])
        raise ParseError('primary %r' % t)


# ------------------------------------------------------------------ helpers

def splice(tk, edits):
    """edits: [(s, e, new tokens)] non-overlapping."""
    out = list(tk)
    for s, e, new in sorted(edits, key=lambda x: -x[0]):
        out[s:e] = new
    return out


def seg(tk, s, e):
    return list(tk[s:e])


def wrapp(tk, x):
    """Tokens of ENode x, parenthesized unless primary/postfix."""
    if x.kind in ('prim', 'paren', 'call', 'index', 'member', 'post'):
        return seg(tk, x.s, x.e)
    return T('(') + seg(tk, x.s, x.e) + T(')')


def needs(tk, x, prec):
    """Tokens of x, parenthesized when its precedence is below prec."""
    if x.prec() < prec:
        return T('(') + seg(tk, x.s, x.e) + T(')')
    return seg(tk, x.s, x.e)


def in_focus(tk, s, e):
    return any(t.f for t in tk[s:e])


def is_jump(n):
    if n is None:
        return False
    if n.kind in ('return', 'break', 'continue', 'goto'):
        return True
    if n.kind == 'block' and n.items:
        return is_jump(n.items[-1])
    return False


def in_switch(n):
    p = n.parent
    while p is not None:
        if p.kind == 'switch':
            return True
        if p.kind in ('while', 'for', 'do'):
            return False
        p = p.parent
    return False


def block_index(n):
    p = n.parent
    if p is None or p.kind != 'block':
        return None, None
    return p, p.items.index(n)


def decl_parts(b, n):
    """(spec token range end, [declarator (s, e)]) of a decl node."""
    tk = b.tk
    i = n.s
    while i < n.e - 1:
        t = tk[i]
        if t.t in ('struct', 'union', 'enum'):
            i += 2
            continue
        if t.t in TYPEWORDS or (t.t in TYPEDEFS and not (i > n.s and any(
                tk[k].t not in ('const', 'volatile', 'register', 'static', 'extern') for k in range(n.s, i)))):
            i += 1
            continue
        break
    spec_end = i
    decls, s, j = [], i, i
    while j < n.e - 1:
        t = tk[j].t
        if t in '([{' and tk[j].k == 'op':
            j = b.mt[j] + 1
            continue
        if t == ',':
            decls.append((s, j))
            s = j + 1
        j += 1
    decls.append((s, n.e - 1))
    return spec_end, decls


def decl_name(tk, s, e):
    for k in range(s, e):
        if tk[k].k == 'id' and tk[k].t not in TYPEWORDS:
            return tk[k].t
    return None


def fn_block(b):
    return b.root


INT_GROUP = ['int', 's32', 'long', 'unsigned int', 'u32', 'unsigned long', 'unsigned']
NARROW_GROUP = ['short', 's16', 'u16', 'unsigned short', 'char', 's8', 'u8', 'unsigned char', 'int']
TEMP_TYPES = ['int', 's32', 'u32', 'unsigned int', 'short', 'float', 'char *', 'void *']


class Mutator:
    def __init__(self, rng, opts):
        self.rng = rng
        self.opts = opts
        self.tmpn = 0

    def pick(self, sites, tk, rng_of=lambda x: (x.s, x.e)):
        if not sites:
            return None
        if self.opts.get('focus'):
            f = [x for x in sites if in_focus(tk, *rng_of(x))]
            if f and self.rng.random() < 0.85:
                return self.rng.choice(f)
        return self.rng.choice(sites)

    # each m_* returns (new tokens, description) or None ------------------
    def m_and_split(self, b):
        tk = b.tk
        sites = []
        for n, ctx, root in b.exprs():
            if n.kind == 'if' and ctx == 'ifc' and n.els is None and root.kind == 'bin' and root.optext == '&&':
                sites.append((n, root))
        x = self.pick(sites, tk, lambda z: (z[0].s, z[0].cond[1]))
        if not x:
            return None
        n, root = x
        ops = []

        def flat(e):
            if e.kind == 'bin' and e.optext == '&&':
                flat(e.kids[0])
                flat(e.kids[1])
            else:
                ops.append(e)
        flat(root)
        k = self.rng.randint(1, len(ops) - 1)
        left = seg(tk, ops[0].s, ops[k - 1].e)
        right = seg(tk, ops[k].s, ops[-1].e)
        new = T('if (') + left + T(') { if (') + right + T(')') + seg(tk, n.then.s, n.then.e) + T('}')
        return splice(tk, [(n.s, n.e, new)]), 'and_split@%d/%d' % (n.s, k)

    def m_and_merge(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            if n.kind == 'if' and n.els is None:
                inner = n.then
                if inner.kind == 'block' and len(inner.items) == 1:
                    inner = inner.items[0]
                if inner.kind == 'if' and inner.els is None:
                    sites.append((n, inner))
        x = self.pick(sites, tk, lambda z: (z[0].s, z[1].cond[1]))
        if not x:
            return None
        n, inner = x

        def part(c):
            try:
                r = EP(b, c[0], c[1]).parse()
            except ParseError:
                return T('(') + seg(tk, *c) + T(')')
            return needs(tk, r, 5)
        new = T('if (') + part(n.cond) + T('&&') + part(inner.cond) + T(')') + seg(tk, inner.then.s, inner.then.e)
        return splice(tk, [(n.s, n.e, new)]), 'and_merge@%d' % n.s

    def cond_terms(self, b):
        out = []
        for n, ctx, root in b.exprs():
            if ctx not in ('ifc', 'loopc'):
                continue
            st = [root]
            while st:
                x = st.pop()
                out.append(x)
                if x.kind == 'bin' and x.optext in ('&&', '||'):
                    st += x.kids
                elif x.kind == 'paren':
                    st.append(x.kids[0])
                elif x.kind == 'unary' and b.tk[x.op].t == '!':
                    st.append(x.kids[0])
        return out

    def m_cmp_zero(self, b):
        tk = b.tk
        sites = [x for x in self.cond_terms(b) if not (x.kind == 'bin' and x.optext in ('&&', '||'))
                 and x.kind != 'paren']
        x = self.pick(sites, tk)
        if not x:
            return None
        if x.kind == 'bin' and x.optext in ('==', '!=') and any(
                k.kind == 'prim' and tk[k.s].t == '0' for k in x.kids):
            other = x.kids[1] if tk[x.kids[1].s].t == '0' and x.kids[1].kind == 'prim' else x.kids[0]
            if x.optext == '==':
                new = T('!') + wrapp(tk, other)
            else:
                new = needs(tk, other, 6) if x.parent is not None else seg(tk, other.s, other.e)
                if x.parent is not None and x.parent.kind == 'unary':
                    new = wrapp(tk, other)
        elif x.kind == 'unary' and tk[x.op].t == '!':
            new = T('(') + needs(tk, x.kids[0], 10) + T('== 0)')
        else:
            new = T('(') + needs(tk, x, 10) + T('!= 0)')
        return splice(tk, [(x.s, x.e, new)]), 'cmp_zero@%d' % x.s

    def decls(self, b, top_only=False):
        out = []
        for n in b.nodes:
            if n.kind == 'decl' and (not top_only or n.parent is b.root):
                out.append(n)
        return out

    def m_retype(self, b):
        tk = b.tk
        sites = []
        groups = [INT_GROUP] + ([NARROW_GROUP] if self.opts.get('narrow') else [])
        for n in self.decls(b):
            se, ds = decl_parts(b, n)
            words = [t.t for t in tk[n.s:se] if t.t not in ('register', 'const', 'volatile', 'static')]
            spec = ' '.join(words)
            if any(tk[s].t == '*' for s, e in ds if s < e):
                continue
            for g in groups:
                if spec in g:
                    sites.append((n, se, g, spec))
                    break
        x = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not x:
            return None
        n, se, g, spec = x
        new = self.rng.choice([w for w in g if w != spec])
        lead = [t for t in tk[n.s:se] if t.t in ('register', 'const', 'volatile', 'static')]
        nt = [Tok(t.k, t.t, t.ws) for t in lead] + T(new)
        nt[0].ws = tk[n.s].ws
        return splice(tk, [(n.s, se, nt)]), 'retype@%d %s->%s' % (n.s, spec, new)

    def m_split_decl(self, b):
        tk = b.tk
        sites = [n for n in self.decls(b) if len(decl_parts(b, n)[1]) > 1]
        n = self.pick(sites, tk)
        if not n:
            return None
        se, ds = decl_parts(b, n)
        spec = seg(tk, n.s, se)
        new = []
        for s, e in ds:
            new += spec + seg(tk, s, e) + T(';')
        return splice(tk, [(n.s, n.e, new)]), 'split_decl@%d' % n.s

    def m_merge_decl(self, b):
        tk = b.tk
        sites = []
        for n in self.decls(b):
            p, i = block_index(n)
            if p is None or i + 1 >= len(p.items):
                continue
            m = p.items[i + 1]
            if m.kind != 'decl':
                continue
            se, _ = decl_parts(b, n)
            se2, _ = decl_parts(b, m)
            if key(tk[n.s:se]) == key(tk[m.s:se2]) and '=' not in key(tk[n.s:m.e]).split():
                sites.append((n, m, se2))
        x = self.pick(sites, tk, lambda z: (z[0].s, z[1].e))
        if not x:
            return None
        n, m, se2 = x
        new = seg(tk, n.s, n.e - 1) + T(',') + seg(tk, se2, m.e)
        return splice(tk, [(n.s, m.e, new)]), 'merge_decl@%d' % n.s

    def m_else_jump(self, b):
        """if (c) {A; jump} else {B}  ->  if (c) {A; jump} B"""
        tk = b.tk
        sites = [n for n in b.nodes if n.kind == 'if' and n.els is not None and is_jump(n.then)]
        n = self.pick(sites, tk)
        if not n:
            return None
        el = n.els
        if el.kind == 'block' and not any(i.kind == 'decl' for i in el.items):
            body = seg(tk, el.s + 1, el.e - 1)
        else:
            body = seg(tk, el.s, el.e)
        new = seg(tk, n.s, n.then.e) + body
        if n.parent is None or n.parent.kind != 'block':
            new = T('{') + new + T('}')
        return splice(tk, [(n.s, n.e, new)]), 'else_jump@%d' % n.s

    def m_jump_else(self, b):
        """if (c) {A; jump} B...  ->  if (c) {A; jump} else {B...}"""
        tk = b.tk
        sites = []
        for n in b.nodes:
            if n.kind == 'if' and n.els is None and is_jump(n.then):
                p, i = block_index(n)
                if p is None:
                    continue
                k = 0
                while i + 1 + k < len(p.items) and p.items[i + 1 + k].kind not in ('label', 'decl'):
                    k += 1
                if k:
                    sites.append((n, p, i, k))
        x = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not x:
            return None
        n, p, i, k = x
        k = self.rng.randint(1, k) if self.rng.random() < 0.5 else k
        last = p.items[i + k]
        new = seg(tk, n.s, n.e) + T('else {') + seg(tk, n.e, last.e) + T('}')
        return splice(tk, [(n.s, last.e, new)]), 'jump_else@%d/%d' % (n.s, k)

    def m_dead_break(self, b):
        tk = b.tk
        add, rem = [], []
        for n in b.nodes:
            p, i = block_index(n)
            if p is None or not in_switch(n):
                continue
            if n.kind in ('return', 'break', 'continue', 'goto'):
                nx = p.items[i + 1] if i + 1 < len(p.items) else None
                if nx is not None and nx.kind == 'break':
                    rem.append(nx)
                else:
                    add.append(n)
        if add and (not rem or self.rng.random() < 0.6):
            n = self.pick(add, tk)
            return splice(tk, [(n.e, n.e, T('break;'))]), 'dead_break+@%d' % n.s
        if rem:
            n = self.pick(rem, tk)
            return splice(tk, [(n.s, n.e, [])]), 'dead_break-@%d' % n.s
        return None

    def m_for_while(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            if n.kind == 'for' and all(s == e for s, e in n.parts):
                sites.append(n)
            if n.kind == 'while' and key(tk[n.cond[0]:n.cond[1]]) == '1':
                sites.append(n)
        n = self.pick(sites, tk)
        if not n:
            return None
        new = T('while (1)') if n.kind == 'for' else T('for (;;)')
        return splice(tk, [(n.s, n.cond[1] + 1, new)]), 'for_while@%d' % n.s

    def m_for_to_while(self, b):
        """for (a; c; i) S  ->  a; while (c) { S i; }  (no continue in S)"""
        tk = b.tk
        sites = []
        for n in b.nodes:
            if n.kind == 'for' and n.parts[1][0] < n.parts[1][1]:
                if not any(t.t == 'continue' for t in tk[n.body.s:n.body.e]):
                    sites.append(n)
        n = self.pick(sites, tk)
        if not n:
            return None
        (a0, a1), (c0, c1), (i0, i1) = n.parts
        init = seg(tk, a0, a1) + T(';') if a0 < a1 else []
        inc = seg(tk, i0, i1) + T(';') if i0 < i1 else []
        body = seg(tk, n.body.s + 1, n.body.e - 1) if n.body.kind == 'block' else seg(tk, n.body.s, n.body.e)
        new = init + T('while (') + seg(tk, c0, c1) + T(') {') + body + inc + T('}')
        if n.parent is None or n.parent.kind != 'block':
            new = T('{') + new + T('}')
        return splice(tk, [(n.s, n.e, new)]), 'for_to_while@%d' % n.s

    def m_while_do(self, b):
        tk = b.tk
        fw, bw = [], []
        for n in b.nodes:
            if n.kind == 'while' and key(tk[n.cond[0]:n.cond[1]]) != '1':
                fw.append(n)
            if n.kind == 'if' and n.els is None:
                d = n.then
                if d.kind == 'block' and len(d.items) == 1:
                    d = d.items[0]
                if d.kind == 'do' and key(tk[d.cond[0]:d.cond[1]]) == key(tk[n.cond[0]:n.cond[1]]):
                    bw.append((n, d))
        if fw and (not bw or self.rng.random() < 0.6):
            n = self.pick(fw, tk)
            c = seg(tk, *n.cond)
            body = seg(tk, n.body.s, n.body.e)
            if n.body.kind != 'block':
                body = T('{') + body + T('}')
            if self.rng.random() < 0.5:
                new = T('if (') + c + T(') { do') + body + T('while (') + seg(tk, *n.cond) + T('); }')
            else:
                new = T('if (') + c + T(') do') + body + T('while (') + seg(tk, *n.cond) + T(');')
            return splice(tk, [(n.s, n.e, new)]), 'while_do@%d' % n.s
        if bw:
            n, d = self.pick(bw, tk, lambda z: (z[0].s, z[0].e))
            new = T('while (') + seg(tk, *n.cond) + T(')') + seg(tk, d.body.s, d.body.e)
            return splice(tk, [(n.s, n.e, new)]), 'do_while@%d' % n.s
        return None

    def m_swap_comm(self, b):
        tk = b.tk
        sites = [x for x in b.enodes() if x.kind == 'bin' and x.optext in
                 ('+', '*', '&', '|', '^', '==', '!=', '<', '>', '<=', '>=')]
        x = self.pick(sites, tk)
        if not x:
            return None
        l, r = x.kids
        mir = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
        op = mir.get(x.optext, x.optext)
        new = seg(tk, r.s, r.e) + T(op) + needs(tk, l, BIN[x.optext] + 1)
        return splice(tk, [(x.s, x.e, new)]), 'swap@%d' % x.s

    def m_reassoc(self, b):
        tk = b.tk
        sites = []
        for x in b.enodes():
            if x.kind == 'bin' and x.optext in ('+', '-'):
                l, r = x.kids
                if l.kind == 'bin' and l.optext in ('+', '-'):
                    sites.append((x, 'r'))
                if r.kind == 'paren' and r.kids[0].kind == 'bin' and r.kids[0].optext in ('+', '-'):
                    sites.append((x, 'f'))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not z:
            return None
        x, how = z
        o1 = x.optext
        if how == 'r':        # (a o2 b) o1 c -> a o2 (b o1' c)
            l, c = x.kids
            a, bb = l.kids
            o2 = l.optext
            o1n = o1 if o2 == '+' else ('-' if o1 == '+' else '+')
            new = seg(tk, a.s, a.e) + T(o2) + T('(') + seg(tk, bb.s, bb.e) + T(o1n) + needs(tk, c, 13) + T(')')
        else:                 # a o1 (b o2 c) -> a o1 b o2' c
            a, p = x.kids
            inner = p.kids[0]
            bb, c = inner.kids
            o2 = inner.optext
            o2n = o2 if o1 == '+' else ('-' if o2 == '+' else '+')
            new = seg(tk, a.s, a.e) + T(o1) + seg(tk, bb.s, bb.e) + T(o2n) + needs(tk, c, 13)
        return splice(tk, [(x.s, x.e, new)]), 'reassoc@%d' % x.s

    def m_merge_assign(self, b):
        """v = E; if (v ...)  ->  if ((v = E) ...)"""
        tk = b.tk
        ex = {id(n): (ctx, root) for n, ctx, root in b.exprs()}
        sites = []
        for n in b.nodes:
            if n.kind != 'expr' or id(n) not in ex:
                continue
            ctx, root = ex[id(n)]
            if root.kind != 'assign' or root.optext != '=':
                continue
            p, i = block_index(n)
            if p is None or i + 1 >= len(p.items):
                continue
            m = p.items[i + 1]
            if m.kind not in ('if', 'switch', 'expr', 'return') or id(m) not in ex:
                continue
            lhs = key(tk[root.kids[0].s:root.kids[0].e])
            r2 = ex[id(m)][1]
            st = [r2]
            hit = None
            while st:
                y = st.pop()
                if key(tk[y.s:y.e]) == lhs and (y.parent is None or not (y.parent.kind == 'assign' and y.parent.kids[0] is y)):
                    if hit is None or y.s < hit.s:
                        hit = y
                    continue
                st += y.kids
            if hit is not None:
                sites.append((n, root, hit))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[2].e))
        if not z:
            return None
        n, root, hit = z
        new = T('(') + seg(tk, root.s, root.e) + T(')')
        return splice(tk, [(hit.s, hit.e, new), (n.s, n.e, [])]), 'merge_assign@%d' % n.s

    def m_split_assign(self, b):
        """if ((v = E) ...)  ->  v = E; if (v ...)"""
        tk = b.tk
        sites = []
        for x in b.enodes():
            if x.kind == 'assign' and x.parent is not None and x.ctx in ('ifc', 'sw', 'stmt', 'ret'):
                if x.parent.kind == 'comma' and x.parent.parent is None:
                    continue
                p, i = block_index(x.stmt)
                if p is not None:
                    sites.append(x)
        x = self.pick(sites, tk)
        if not x:
            return None
        rep = x.parent if x.parent.kind == 'paren' else x
        new_stmt = seg(tk, x.s, x.e) + T(';')
        return splice(tk, [(rep.s, rep.e, seg(tk, x.kids[0].s, x.kids[0].e)),
                           (x.stmt.s, x.stmt.s, new_stmt)]), 'split_assign@%d' % x.s

    def m_compound(self, b):
        tk = b.tk
        sites = []
        for n, ctx, root in b.exprs():
            if ctx not in ('stmt', 'forinc', 'forinit') or root.kind != 'assign':
                continue
            sites.append(root)
        x = self.pick(sites, tk)
        if not x:
            return None
        l, r = x.kids
        op = x.optext
        lt = seg(tk, l.s, l.e)
        if op != '=':
            o = op[:-1]
            if o in ('+', '*', '&', '|', '^') and self.rng.random() < 0.4:
                new = lt + T('=') + needs(tk, r, BIN[o]) + T(o) + seg(tk, l.s, l.e)
            else:
                new = lt + T('=') + seg(tk, l.s, l.e) + T(o) + needs(tk, r, BIN[o] + 1)
            return splice(tk, [(x.s, x.e, new)]), 'compound-@%d' % x.s
        if r.kind == 'bin' and r.optext in ('+', '-', '*', '&', '|', '^', '<<', '>>', '/', '%'):
            ra, rb = r.kids
            if key(tk[ra.s:ra.e]) == key(lt):
                new = lt + T(r.optext + '=') + seg(tk, rb.s, rb.e)
                return splice(tk, [(x.s, x.e, new)]), 'compound+@%d' % x.s
            if key(tk[rb.s:rb.e]) == key(lt) and r.optext in ('+', '*', '&', '|', '^'):
                new = lt + T(r.optext + '=') + seg(tk, ra.s, ra.e)
                return splice(tk, [(x.s, x.e, new)]), 'compound+@%d' % x.s
        return None

    def m_incdec(self, b):
        tk = b.tk
        sites = []
        for n, ctx, root in b.exprs():
            if ctx not in ('stmt', 'forinc'):
                continue
            x = root
            if x.kind == 'post' or (x.kind == 'unary' and tk[x.op].t in ('++', '--')):
                sites.append((x, x.kids[0], tk[x.op].t[0]))
            elif x.kind == 'assign' and x.optext in ('+=', '-=') and key(tk[x.kids[1].s:x.kids[1].e]) == '1':
                sites.append((x, x.kids[0], x.optext[0]))
            elif x.kind == 'assign' and x.optext == '=' and x.kids[1].kind == 'bin' and \
                    x.kids[1].optext in ('+', '-') and key(tk[x.kids[1].kids[1].s:x.kids[1].kids[1].e]) == '1' \
                    and key(tk[x.kids[1].kids[0].s:x.kids[1].kids[0].e]) == key(tk[x.kids[0].s:x.kids[0].e]):
                sites.append((x, x.kids[0], x.kids[1].optext))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not z:
            return None
        x, v, o = z
        vt = lambda: seg(tk, v.s, v.e)
        forms = [vt() + T(o + o), T(o + o) + vt(), vt() + T(o + '= 1'), vt() + T('=') + vt() + T(o + ' 1')]
        cur = key(tk[x.s:x.e])
        forms = [f for f in forms if key(f) != cur]
        return splice(tk, [(x.s, x.e, self.rng.choice(forms))]), 'incdec@%d' % x.s

    def m_comma(self, b):
        tk = b.tk
        join, split = [], []
        for n, ctx, root in b.exprs():
            if ctx != 'stmt':
                continue
            if root.kind == 'comma':
                split.append((n, root))
            p, i = block_index(n)
            if p is not None and i + 1 < len(p.items) and p.items[i + 1].kind == 'expr':
                join.append((n, p.items[i + 1]))
        if join and (not split or self.rng.random() < 0.6):
            n, m = self.pick(join, tk, lambda z: (z[0].s, z[1].e))
            new = seg(tk, n.s, n.e - 1) + T(',') + seg(tk, m.s, m.e)
            return splice(tk, [(n.s, m.e, new)]), 'comma_join@%d' % n.s
        if split:
            n, root = self.pick(split, tk, lambda z: (z[0].s, z[0].e))
            new = seg(tk, root.kids[0].s, root.kids[0].e) + T(';') + seg(tk, root.kids[1].s, root.kids[1].e) + T(';')
            return splice(tk, [(n.s, n.e, new)]), 'comma_split@%d' % n.s
        return None

    def m_wrap(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            p, i = block_index(n)
            if p is not None and n.kind not in ('label', 'decl'):
                sites.append((n, p, i))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not z:
            return None
        n, p, i = z
        last = n
        if self.rng.random() < 0.3:
            k = i
            while k + 1 < len(p.items) and p.items[k + 1].kind not in ('label', 'decl') and self.rng.random() < 0.5:
                k += 1
            last = p.items[k]
        inner = seg(tk, n.s, last.e)
        how = self.rng.choice(['{}', 'do', 'if1'])
        if how == '{}':
            new = T('{') + inner + T('}')
        elif how == 'do':
            new = T('do {') + inner + T('} while (0);')
        else:
            new = T('if (1) {') + inner + T('}')
        return splice(tk, [(n.s, last.e, new)]), 'wrap_%s@%d' % (how, n.s)

    def m_unwrap(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            p, i = block_index(n)
            if p is None:
                continue
            if n.kind == 'block' and not any(x.kind == 'decl' for x in n.items):
                sites.append((n, n.s + 1, n.e - 1))
            elif n.kind == 'do' and key(tk[n.cond[0]:n.cond[1]]) == '0':
                if n.body.kind == 'block' and not any(x.kind == 'decl' for x in n.body.items):
                    sites.append((n, n.body.s + 1, n.body.e - 1))
            elif n.kind == 'if' and n.els is None and key(tk[n.cond[0]:n.cond[1]]) == '1':
                if n.then.kind == 'block' and not any(x.kind == 'decl' for x in n.then.items):
                    sites.append((n, n.then.s + 1, n.then.e - 1))
                elif n.then.kind != 'block':
                    sites.append((n, n.then.s, n.then.e))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not z:
            return None
        n, s, e = z
        return splice(tk, [(n.s, n.e, seg(tk, s, e))]), 'unwrap@%d' % n.s

    def m_empty_else(self, b):
        tk = b.tk
        add, rem = [], []
        for n in b.nodes:
            if n.kind == 'if':
                if n.els is None:
                    add.append(n)
                elif (n.els.kind == 'block' and not n.els.items) or n.els.kind == 'empty':
                    rem.append(n)
        if add and (not rem or self.rng.random() < 0.6):
            n = self.pick(add, tk)
            return splice(tk, [(n.e, n.e, T('else { }'))]), 'empty_else+@%d' % n.s
        if rem:
            n = self.pick(rem, tk)
            return splice(tk, [(n.then.e, n.e, [])]), 'empty_else-@%d' % n.s
        return None

    def m_if_invert(self, b):
        """if (c) A else B  ->  if (!c) B else A ;  if (c) A -> if (!c) {} else A"""
        tk = b.tk
        sites = [n for n in b.nodes if n.kind == 'if']
        n = self.pick(sites, tk, lambda z: (z.s, z.cond[1]))
        if not n:
            return None
        try:
            c = EP(b, *n.cond).parse()
        except ParseError:
            return None
        inv = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
        if c.kind == 'bin' and c.optext in inv and self.rng.random() < 0.7:
            nc = seg(tk, c.kids[0].s, c.kids[0].e) + T(inv[c.optext]) + seg(tk, c.kids[1].s, c.kids[1].e)
        elif c.kind == 'unary' and tk[c.op].t == '!':
            nc = seg(tk, c.kids[0].s, c.kids[0].e)
        else:
            nc = T('!') + wrapp(tk, c)
        if n.els is None:
            new = T('if (') + nc + T(') { } else') + seg(tk, n.then.s, n.then.e)
        else:
            th = seg(tk, n.then.s, n.then.e)
            if n.then.kind != 'block':
                th = T('{') + th + T('}')
            new = T('if (') + nc + T(')') + seg(tk, n.els.s, n.els.e) + T('else') + th
            if n.els.kind != 'block':
                new = T('if (') + nc + T(') {') + seg(tk, n.els.s, n.els.e) + T('} else') + th
        return splice(tk, [(n.s, n.e, new)]), 'if_invert@%d' % n.s

    def m_default_break(self, b):
        tk = b.tk
        sites = [n for n in b.nodes if n.kind == 'switch' and n.body.kind == 'block']
        n = self.pick(sites, tk)
        if not n:
            return None
        items = n.body.items
        has_def = any(i.kind == 'label' and i.case == 'default' for i in items)
        opts = []
        if not has_def:
            opts += ['add_def_break', 'add_def_empty']
        if len(items) >= 2 and items[-2].kind == 'label' and items[-2].case == 'default' and items[-1].kind == 'break':
            opts.append('rem_def')
        if items and items[-1].kind == 'break':
            opts.append('rem_last_break')
        elif items and items[-1].kind != 'label':
            opts.append('add_last_break')
        if not opts:
            return None
        o = self.rng.choice(opts)
        e = n.body.e - 1
        if o == 'add_def_break':
            ed = [(e, e, T('default: break;'))]
        elif o == 'add_def_empty':
            ed = [(e, e, T('default: ;'))]
        elif o == 'rem_def':
            ed = [(items[-2].s, items[-1].e, [])]
        elif o == 'rem_last_break':
            ed = [(items[-1].s, items[-1].e, [])]
        else:
            ed = [(e, e, T('break;'))]
        return splice(tk, ed), '%s@%d' % (o, n.s)

    def m_case_brace(self, b):
        tk = b.tk
        add, rem = [], []
        for n in b.nodes:
            if n.kind == 'label' and n.case in ('case', 'default'):
                p, i = block_index(n)
                if p is None:
                    continue
                k = i + 1
                while k < len(p.items) and p.items[k].kind != 'label':
                    k += 1
                run = p.items[i + 1:k]
                if not run:
                    continue
                if len(run) == 1 and run[0].kind == 'block' and not any(x.kind == 'decl' for x in run[0].items):
                    rem.append(run[0])
                else:
                    add.append((run[0], run[-1]))
        if add and (not rem or self.rng.random() < 0.6):
            s, e = self.pick(add, tk, lambda z: (z[0].s, z[1].e))
            # optionally keep the trailing break outside the braces
            last = e.e
            return splice(tk, [(s.s, last, T('{') + seg(tk, s.s, last) + T('}'))]), 'case_brace+@%d' % s.s
        if rem:
            n = self.pick(rem, tk)
            return splice(tk, [(n.s, n.e, seg(tk, n.s + 1, n.e - 1))]), 'case_brace-@%d' % n.s
        return None

    def m_decl_order(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            if n.kind == 'block':
                ds = [x for x in n.items if x.kind == 'decl']
                if len(ds) >= 2:
                    sites.append(ds)
                for d in ds:
                    if len(decl_parts(b, d)[1]) >= 2:
                        sites.append([d])
        ds = self.pick(sites, tk, lambda z: (z[0].s, z[-1].e))
        if not ds:
            return None
        if len(ds) == 1:
            d = ds[0]
            se, parts = decl_parts(b, d)
            i, j = self.rng.sample(range(len(parts)), 2)
            pp = list(parts)
            pp[i], pp[j] = pp[j], pp[i]
            new = seg(tk, d.s, se)
            for k, (s, e) in enumerate(pp):
                new += (T(',') if k else []) + seg(tk, s, e)
            new += T(';')
            return splice(tk, [(d.s, d.e, new)]), 'declarator_order@%d' % d.s
        i, j = sorted(self.rng.sample(range(len(ds)), 2))
        a, c = ds[i], ds[j]
        if self.rng.random() < 0.5:     # swap
            return splice(tk, [(a.s, a.e, seg(tk, c.s, c.e)), (c.s, c.e, seg(tk, a.s, a.e))]), 'decl_swap@%d,%d' % (a.s, c.s)
        return splice(tk, [(a.s, a.s, seg(tk, c.s, c.e)), (c.s, c.e, [])]), 'decl_move_up@%d,%d' % (a.s, c.s)

    def m_decl_scope(self, b):
        tk = b.tk
        top = b.root
        down, up = [], []
        for n in self.decls(b):
            se, ds = decl_parts(b, n)
            if len(ds) != 1 or any(t.t == '=' for t in tk[n.s:n.e]):
                continue
            name = decl_name(tk, *ds[0])
            if name is None:
                continue
            if n.parent is top:
                uses = [i for i in range(top.s, top.e) if tk[i].t == name and not (n.s <= i < n.e)]
                if not uses:
                    continue
                best = None
                for blk in b.nodes:
                    if blk.kind == 'block' and blk is not top and blk.s < uses[0] and uses[-1] < blk.e:
                        if best is None or blk.e - blk.s < best.e - best.s:
                            best = blk
                if best is not None:
                    down.append((n, best))
            else:
                up.append(n)
        if down and (not up or self.rng.random() < 0.6):
            n, blk = self.pick(down, tk, lambda z: (z[0].s, z[0].e))
            k = blk.s + 1
            for it in blk.items:
                if it.kind == 'decl':
                    k = it.e
                else:
                    break
            return splice(tk, [(k, k, seg(tk, n.s, n.e)), (n.s, n.e, [])]), 'decl_down@%d' % n.s
        if up:
            n = self.pick(up, tk)
            k = top.s + 1
            for it in top.items:
                if it.kind == 'decl':
                    k = it.e
                else:
                    break
            return splice(tk, [(k, k, seg(tk, n.s, n.e)), (n.s, n.e, [])]), 'decl_up@%d' % n.s
        return None

    def m_temp(self, b):
        """introduce t = E; before the statement, E -> t"""
        tk = b.tk
        sites = []
        for x in b.enodes():
            if x.ctx not in ('ifc', 'sw', 'stmt', 'ret') or x.parent is None and x.ctx == 'stmt':
                continue
            if x.kind not in ('bin', 'unary', 'member', 'index', 'call', 'cast', 'paren'):
                continue
            if x.kind == 'unary' and tk[x.op].t in ('++', '--', '&'):
                continue
            p = x.parent
            ok = True
            y = x
            while p is not None:
                if p.kind == 'assign' and p.kids[0] is y:
                    ok = False
                if p.kind == 'bin' and p.optext in ('&&', '||') and p.kids[1] is y:
                    ok = False
                if p.kind == 'cond' and y is not p.kids[0]:
                    ok = False
                if p.kind == 'unary' and tk[p.op].t in ('&', '++', '--'):
                    ok = False
                if p.kind == 'post':
                    ok = False
                y, p = p, p.parent
            if not ok or any(t.t in ASSIGN or t.t in ('++', '--') for t in tk[x.s:x.e]):
                continue
            pb, i = block_index(x.stmt)
            if pb is None:
                continue
            sites.append(x)
        x = self.pick(sites, tk)
        if not x:
            return None
        self.tmpn += 1
        names = {t.t for t in tk}
        k = 0
        while 'tmp%d' % k in names:
            k += 1
        nm = 'tmp%d' % k
        ty = self.rng.choice(self.opts.get('temp_types') or TEMP_TYPES)
        top = b.root
        dk = top.s + 1
        for it in top.items:
            if it.kind == 'decl':
                dk = it.e
            else:
                break
        decl = T(ty + ' ' + nm + ';')
        stmt = T(nm + ' =') + seg(tk, x.s, x.e) + T(';')
        return splice(tk, [(x.s, x.e, T(nm)), (x.stmt.s, x.stmt.s, stmt), (dk, dk, decl)]), \
            'temp@%d %s' % (x.s, ty)

    def m_untemp(self, b):
        tk = b.tk
        locs = {}
        for n in self.decls(b):
            se, ds = decl_parts(b, n)
            for s, e in ds:
                nm = decl_name(tk, s, e)
                if nm:
                    locs[nm] = (n, len(ds))
        sites = []
        for n, ctx, root in b.exprs():
            if ctx != 'stmt' or root.kind != 'assign' or root.optext != '=':
                continue
            lhs = root.kids[0]
            if lhs.kind != 'prim' or tk[lhs.s].t not in locs:
                continue
            nm = tk[lhs.s].t
            p, i = block_index(n)
            if p is None or i + 1 >= len(p.items):
                continue
            occ = [j for j in range(len(tk)) if tk[j].t == nm and tk[j].k == 'id']
            d, nd = locs[nm]
            occ = [j for j in occ if not (d.s <= j < d.e)]
            m = p.items[i + 1]
            if len(occ) == 2 and m.s <= occ[1] < m.e:
                sites.append((n, root, occ[1], d, nd))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[0].e))
        if not z:
            return None
        n, root, use, d, nd = z
        ed = [(use, use + 1, T('(') + seg(tk, root.kids[1].s, root.kids[1].e) + T(')')), (n.s, n.e, [])]
        if nd == 1:
            ed.append((d.s, d.e, []))
        return splice(tk, ed), 'untemp@%d' % n.s

    def m_addr0(self, b):
        tk = b.tk
        add, rem = [], []
        for x in b.enodes():
            if x.kind == 'unary' and tk[x.op].t == '&' and x.kids[0].kind == 'index' and \
                    key(tk[x.kids[0].kids[1].s:x.kids[0].kids[1].e]) == '0':
                rem.append(x)
            elif x.kind == 'prim' and tk[x.s].k == 'id' and x.parent is not None and \
                    x.parent.kind not in ('call', 'member', 'assign') and \
                    not (x.parent.kind == 'index' and x.parent.kids[0] is x):
                add.append(x)
        if rem and (not add or self.rng.random() < 0.5):
            x = self.pick(rem, tk)
            a = x.kids[0].kids[0]
            return splice(tk, [(x.s, x.e, seg(tk, a.s, a.e))]), 'addr0-@%d' % x.s
        if add:
            x = self.pick(add, tk)
            return splice(tk, [(x.s, x.e, T('&') + seg(tk, x.s, x.e) + T('[0]'))]), 'addr0+@%d' % x.s
        return None

    def m_arrow(self, b):
        tk = b.tk
        sites = []
        for x in b.enodes():
            if x.kind == 'member':
                if tk[x.op].t == '->':
                    sites.append(x)
                elif x.kids[0].kind == 'paren' and x.kids[0].kids[0].kind == 'unary' and \
                        tk[x.kids[0].kids[0].op].t == '*':
                    sites.append(x)
        x = self.pick(sites, tk)
        if not x:
            return None
        base = x.kids[0]
        if tk[x.op].t == '->':
            new = T('(*') + needs(tk, base, 14) + T(').') + seg(tk, x.op + 1, x.e)
        else:
            p = base.kids[0].kids[0]
            new = needs(tk, p, 15) + T('->') + seg(tk, x.op + 1, x.e)
        return splice(tk, [(x.s, x.e, new)]), 'arrow@%d' % x.s

    def m_cast(self, b):
        tk = b.tk
        rem = [x for x in b.enodes() if x.kind == 'cast']
        add = [x for x in b.enodes() if x.kind in ('bin', 'prim', 'member', 'index', 'call', 'paren')
               and x.parent is not None and not (x.parent.kind == 'assign' and x.parent.kids[0] is x)
               and not (x.parent.kind == 'call' and x.parent.kids[0] is x)
               and not (x.parent.kind in ('member', 'index') and x.parent.kids[0] is x)
               and not (x.parent.kind in ('post',) or (x.parent.kind == 'unary' and tk[x.parent.op].t in ('&', '++', '--')))]
        if rem and (not add or self.rng.random() < 0.3):
            x = self.pick(rem, tk)
            return splice(tk, [(x.s, x.e, T('(') + seg(tk, x.kids[0].s, x.kids[0].e) + T(')'))]), 'uncast@%d' % x.s
        x = self.pick(add, tk)
        if not x:
            return None
        ty = self.rng.choice(self.opts.get('cast_types') or ['int', 's32', 'unsigned int'])
        return splice(tk, [(x.s, x.e, T('(' + ty + ')') + wrapp(tk, x))]), 'cast@%d %s' % (x.s, ty)

    def m_register(self, b):
        tk = b.tk
        sites = self.decls(b)
        n = self.pick(sites, tk)
        if not n:
            return None
        if tk[n.s].t == 'register':
            return splice(tk, [(n.s, n.s + 1, [])]), 'register-@%d' % n.s
        return splice(tk, [(n.s, n.s, T('register'))]), 'register+@%d' % n.s

    def m_literal(self, b):
        """integer constant spelling/type: 240 -> 240U / 240L / 0xF0 / (short)240 ..."""
        tk = b.tk
        sites = [x for x in b.enodes() if x.kind == 'prim' and tk[x.s].k == 'num'
                 and re.fullmatch(r'(0[xX][0-9a-fA-F]+|\d+)[uUlL]*', tk[x.s].t)]
        x = self.pick(sites, tk)
        if not x:
            return None
        t = tk[x.s].t
        v = int(re.match(r'(0[xX][0-9a-fA-F]+|\d+)', t).group(1), 0)
        forms = ['%d' % v, '0x%X' % v, '%dU' % v, '%dL' % v, '%dUL' % v, '(short)%d' % v, '(int)%d' % v,
                 '(unsigned short)%d' % v, '(s32)%d' % v]
        forms = [f for f in forms if f != t]
        return splice(tk, [(x.s, x.e, T(self.rng.choice(forms)))]), 'literal@%d' % x.s

    def m_stmt_swap(self, b):
        tk = b.tk
        sites = []
        for n in b.nodes:
            p, i = block_index(n)
            if p is not None and n.kind == 'expr' and i + 1 < len(p.items) and p.items[i + 1].kind == 'expr':
                sites.append((n, p.items[i + 1]))
        z = self.pick(sites, tk, lambda z: (z[0].s, z[1].e))
        if not z:
            return None
        a, c = z
        return splice(tk, [(a.s, c.e, seg(tk, c.s, c.e) + seg(tk, a.s, a.e))]), 'stmt_swap@%d' % a.s


DEFAULT_WEIGHTS = {
    'and_split': 3, 'and_merge': 3, 'cmp_zero': 3, 'retype': 3, 'split_decl': 1, 'merge_decl': 0.5,
    'else_jump': 2, 'jump_else': 2, 'dead_break': 2, 'for_while': 1, 'for_to_while': 0.5, 'while_do': 1.5,
    'swap_comm': 3, 'reassoc': 1, 'merge_assign': 1.5, 'split_assign': 1.5, 'compound': 1.5, 'incdec': 1.5,
    'comma': 1, 'wrap': 2, 'unwrap': 1.5, 'empty_else': 2, 'if_invert': 1.5, 'default_break': 2,
    'case_brace': 2, 'decl_order': 2, 'decl_scope': 1.5, 'temp': 1.5, 'untemp': 1, 'addr0': 0.3,
    'arrow': 0.7, 'cast': 0.3, 'register': 0, 'stmt_swap': 0.5, 'literal': 0,
}


def mutate(mut, tk, weights):
    """One random mutation: (new tokens, description) or None."""
    names = [k for k, w in weights.items() if w > 0]
    ws = [weights[k] for k in names]
    for _ in range(12):
        nm = mut.rng.choices(names, ws)[0]
        try:
            b = Body(tk)
            r = getattr(mut, 'm_' + nm)(b)
        except (ParseError, IndexError, KeyError, ValueError):
            r = None
        if r is None:
            continue
        new, desc = r
        try:
            Body(new)       # must still be structurally sound
        except (ParseError, IndexError, KeyError):
            continue
        if key(new) == key(tk):
            continue
        return new, desc
    return None
