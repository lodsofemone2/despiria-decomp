#!/usr/bin/env python3
"""Classify the first differing halfword of every non-MATCH function (map pass 5, entry-register
audit). Reads the verdicts `make progress` cached in build/progress_cache.json, runs
`tools/match.py <fn> -d` per function and prints one tab-separated row per function:

  tu  function  address  size  verdict  n  class  where  first difference (ROM || ours)

classes: i    register-only difference in the function's entry block (before its first branch):
              the carried-in allocator state (SHC starts a function's first scratch register at
              the last one the previous function allocated; a file head starts at r3)
         ii   pool / layout: a PC-relative displacement, pool word or branch target differs,
              or an EQUIV whose size differs (pool deferred/dumped elsewhere)
         iii  register-only difference later in the function
         iv   other (EQUIV by bsr displacement only: a knock-on of a size change elsewhere)

  python3 tools/nonmatch_classes.py            (run `make progress` first)
"""
import csv, json, os, re, subprocess, sys
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BR = re.compile(r'^(bra|bt|bf|bsr|jsr|jmp|rts|braf|bsrf|bt/s|bf/s)\b')


def regs(t):
    return re.sub(r'\br([0-9]|1[0-5])\b', 'rN', t)


def addrs(t):
    return re.sub(r'0x[0-9a-f]+', 'ADDR', t)


def nonmatch():
    rows = list(csv.DictReader(l for l in open(os.path.join(ROOT, 'config', 'tu.csv')) if not l.startswith('#')))
    cache = json.load(open(os.path.join(ROOT, 'build', 'progress_cache.json')))
    gf = {}
    for l in open(os.path.join(ROOT, 'asm', 'game_functions.tsv')):
        if l.startswith('#') or not l.strip():
            continue
        n, m, s, e, o = l.rstrip('\n').split('\t')
        gf[n] = (int(s, 16), int(e, 16) - int(s, 16))
    for r in rows:
        if r['tu'] not in cache:
            continue
        res = cache[r['tu']]['res']
        for f in r['functions'].split():
            v = res.get(f, ['?', 0])
            if v[0] != 'MATCH':
                yield r['tu'], f, gf[f][0], gf[f][1], v[0], v[1]


def classify(fn, verdict):
    out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'match.py'), fn, '-d'],
                         cwd=ROOT, capture_output=True, text=True).stdout.split('\n')
    if verdict == 'EQUIV':
        why = out[1].strip() if len(out) > 1 else ''
        return ('iv' if 'bsr displacement' in why else 'ii'), '-', why
    rows = []
    for l in out[2:]:
        if re.match(r'^[a-z_0-9]+ +(MATCH|NEAR|EQUIV|STUB)', l):
            break
        if len(l) < 46 or not (re.match(r'[0-9A-F]{8} ', l) or l.startswith(' ' * 40)):
            continue
        left = l[:45].rstrip()
        rows.append((left[:8], l[45], left[15:].strip(), l[47:].strip()[6:].strip()))
    k = next((i for i, x in enumerate(rows) if x[1] in '|<>'), None)
    if k is None:
        return 'iv', '-', 'no differing line parsed'
    a, mk, lt, rt = rows[k]
    before = [x[2] for x in rows[:k] if x[2]]
    entry = not any(BR.match(t) for t in before)
    first = '%s: %s || %s' % (a or '-', lt, rt)
    if mk == '|' and regs(lt) == regs(rt):
        return ('i', 'entry block', first) if entry else ('iii', 'after %d insns' % k, first)
    return ('ii', 'pool/layout', first) if (mk in '<>' or '.word' in lt + rt or addrs(regs(lt)) == addrs(regs(rt))) \
        else ('iv', 'other', first)


def main():
    c = Counter()
    for tu, f, a, size, v, n in nonmatch():
        cls, where, first = classify(f, v)
        c[cls] += 1
        print('\t'.join([tu, f, '0x%08X' % a, str(size), v, str(n), cls, where, first]))
    print('# ' + ', '.join('%s: %d' % kv for kv in sorted(c.items())), file=sys.stderr)


if __name__ == '__main__':
    main()
