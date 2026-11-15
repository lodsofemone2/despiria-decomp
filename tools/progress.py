#!/usr/bin/env python3
"""Decompilation progress of the game code (0x8C010000-0x8C078468), per module.

  matched  tools/match.py says MATCH for the function in its TU file (TU context, see
           tools/match.py); results are cached in build/progress_cache.json per TU file
           (key: the file, the headers and the tools that judge it)
  linked   the function is covered by a /* link: ... */ directive, i.e. `make` builds it from
           C and the sha1 check proves it byte-identical

  python3 tools/progress.py [--json] [--no-match]
"""
import argparse, collections, concurrent.futures, glob, hashlib, json, os, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

ROOT = T.ROOT


def match_results(tus):
    cache_p = os.path.join(ROOT, 'build', 'progress_cache.json')
    try:
        cache = json.load(open(cache_p))
    except (OSError, ValueError):
        cache = {}
    common = hashlib.sha1()
    for p in sorted(glob.glob(os.path.join(ROOT, 'include', '*.h'))) + \
            [os.path.join(ROOT, 'tools', n) for n in ('match.py', 'tu.py')] + \
            [os.path.join(ROOT, n) for n in ('symbols.txt', 'config/tu.csv')]:
        common.update(open(p, 'rb').read())
    out, todo = {}, []
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c'))):
        k = os.path.splitext(os.path.basename(p))[0]
        if k not in tus.by_name:
            continue
        h = common.copy(); h.update(open(p, 'rb').read())
        key = h.hexdigest()
        if cache.get(k, {}).get('key') == key:
            out[k] = cache[k]['res']
        else:
            todo.append((k, key))
    def one(k):
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'match.py'), k, '-q', '--json'],
                           capture_output=True, text=True)
        last = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else '{}'
        try:
            return json.loads(last).get(k, {})
        except ValueError:
            return {}
    with concurrent.futures.ThreadPoolExecutor(5) as ex:
        for (k, key), res in zip(todo, ex.map(one, [k for k, key in todo])):
            out[k] = res
            cache[k] = {'key': key, 'res': res}
    os.makedirs(os.path.dirname(cache_p), exist_ok=True)
    json.dump(cache, open(cache_p, 'w'))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--json', action='store_true', help='machine-readable output')
    ap.add_argument('--no-match', action='store_true', help='skip SHC (matched column = cached/0)')
    a = ap.parse_args()
    tus = T.TUs()
    funcs = T.game_functions()
    matched = set()
    results = {}
    if not a.no_match:
        results = match_results(tus)
        for k, res in results.items():
            matched |= {f for f, v in res.items() if v[0] == 'MATCH'}
    try:
        linked = {f for tu, p, part, _ in T.linked_tus(tus) for f in part}
    except ValueError as e:
        sys.exit(str(e))
    tot = collections.defaultdict(lambda: [0] * 6)   # funcs, bytes, matched f/b, linked f/b
    for n, m, s, e, o in funcs:
        for k in (m, 'ALL'):
            t = tot[k]
            t[0] += 1; t[1] += e - s
            if n in matched:
                t[2] += 1; t[3] += e - s
            if n in linked:
                t[4] += 1; t[5] += e - s
    if a.json:
        json.dump({k: dict(zip(('functions', 'bytes', 'matched_functions', 'matched_bytes',
                                'linked_functions', 'linked_bytes'), v)) for k, v in tot.items()}, sys.stdout, indent=1)
        print()
        return
    print('%-10s %24s %24s %24s' % ('module', 'functions / bytes', 'matched (fn, bytes)', 'linked (fn, bytes)'))
    keys = sorted(k for k in tot if k != 'ALL') + ['ALL']
    for k in keys:
        f, b, mf, mb, lf, lb = tot[k]
        if k == 'ALL':
            print('-' * 86)
        print('%-10s %8d / %9d %7d %8d %6.2f%% %7d %8d %6.2f%%' % (k, f, b, mf, mb, 100.0 * mb / b, lf, lb, 100.0 * lb / b))
    # per TU file: what stops the link from going further (one line per TU not linked whole)
    print()
    print('%-22s %9s %9s  %s' % ('TU file', 'linked', 'matched', 'first blocker (verdict); note'))
    whole = []
    for k in sorted(results):
        tu = tus.by_name[k]
        fns = tu['functions']
        res = results[k]
        nl = sum(1 for f in fns if f in linked)
        nm = sum(1 for f in fns if res.get(f, ['?'])[0] == 'MATCH')
        if nl == len(fns):
            whole.append(k)
            continue
        first = next((f for f in fns if res.get(f, ['?'])[0] != 'MATCH'), None)
        if first is None:
            why = '-; everything MATCHes: add /* link: all */'
        else:
            v = res.get(first, ['?', 0])
            why = '%s %s%s' % (first, v[0], (' %d' % v[1]) if v[0] == 'NEAR' else '')
            i = fns.index(first)
            cut = [f for f in fns[:i] if tus.cut.get(f)]
            linkable = cut[-1] if cut else None
            if linkable and fns.index(linkable) + 1 > nl:
                why += '; /* link: %s */ possible' % linkable
            elif i and not cut and i > nl:
                why += '; no cut point before it'
        print('%-22s %4d/%-4d %4d/%-4d  %s' % (k, nl, len(fns), nm, len(fns), why))
    print('linked whole (%d): %s' % (len(whole), ' '.join(whole)))


if __name__ == '__main__':
    main()
