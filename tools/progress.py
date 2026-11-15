#!/usr/bin/env python3
"""Decompilation progress of the game code (0x8C010000-0x8C078468), per module.

  matched  tools/match.py says MATCH for the function in its TU file (TU context, see
           tools/match.py); results are cached in build/progress_cache.json per TU file
           (key: the file, the headers and the tools that judge it); with SHC_DIR set (another
           SHC release for every file, docs/compiler-versions.md) in build/versions/<release>/
  linked   the function's bytes come from C in the final link: build/game_link.json, written by
           `make` (tools/objects.py ld): MATCH functions of /* link: islands */ TUs plus the
           functions of prefix / all directives; the sha1 check and `objects.py verify` prove them
           byte-identical. Without a build: the prefix directives only (a note says so)
  waiting  matched but not linked, with the reason per TU (no directive, prefix directive,
           MATCH only as a cut prefix, build older than the source)
  library  not decompiled: the bytes come from an SDK library object (SHC runtime members of
           sh4nlfzn.lib, config/crt_lib.csv, tools/crtlib.py; build/game_link.json lib_functions)
  asm      neither: still split assembly

The three link categories partition the game code: C (decompiled) + library + asm = all. The
headline "matched / linked from C" counts C only; library code never counts as decompiled.

  python3 tools/progress.py [--json] [--no-match]
"""
import argparse, collections, concurrent.futures, glob, hashlib, json, os, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

ROOT = T.ROOT


def match_results(tus):
    rel = T.compiler_id()
    cache_p = os.path.join(ROOT, 'build', *(['versions', rel] if rel else []), 'progress_cache.json')
    try:
        cache = json.load(open(cache_p))
    except (OSError, ValueError):
        cache = {}
    common = hashlib.sha1(rel.encode())
    for p in sorted(glob.glob(os.path.join(ROOT, 'include', '*.h'))) + \
            [os.path.join(ROOT, 'tools', n) for n in ('match.py', 'tu.py', 'shc/hitachi')] + \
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
        prefix = {tu['tu']: part for tu, p, part, _ in T.linked_tus(tus)}
    except ValueError as e:
        sys.exit(str(e))
    isl = {tu['tu'] for tu, p in T.islands_tus(tus)}
    lj = os.path.join(ROOT, 'build', 'game_link.json')
    note = None
    if os.path.exists(lj):
        man = json.load(open(lj))
        linked = {f for f, t in man['c_functions']}
        libf = {f for f, m in man.get('lib_functions', [])}
        newer = [os.path.basename(p) for p in glob.glob(os.path.join(ROOT, 'src', '*', '*.c'))
                 if os.path.getmtime(p) > os.path.getmtime(lj)]
        if newer:
            note = 'linked = the last make; %d TU files changed since (%s): run make' % (
                len(newer), ', '.join(sorted(newer)[:4]) + (' ...' if len(newer) > 4 else ''))
    else:
        linked = {f for part in prefix.values() for f in part}
        libf = set()
        note = 'no build/game_link.json: linked counts prefix directives only; run make'
    size = {n: e - s for n, m, s, e, o in funcs}
    # funcs, bytes, matched f/b, linked (C) f/b, waiting f/b, library f/b, asm f/b
    tot = collections.defaultdict(lambda: [0] * 12)
    for n, m, s, e, o in funcs:
        for k in (m, 'ALL'):
            t = tot[k]
            t[0] += 1; t[1] += e - s
            if n in matched:
                t[2] += 1; t[3] += e - s
            if n in linked:
                t[4] += 1; t[5] += e - s
            if n in matched and n not in linked:
                t[6] += 1; t[7] += e - s
            if n in libf:
                t[8] += 1; t[9] += e - s
            elif n not in linked:
                t[10] += 1; t[11] += e - s
    # per TU: how it is linked and why matched functions are not
    rows, queue, modes = [], [], collections.Counter()
    whole = []
    for k in sorted(results):
        tu = tus.by_name[k]
        fns = tu['functions']
        res = results[k]
        nl = sum(1 for f in fns if f in linked)
        nm = sum(1 for f in fns if res.get(f, ['?'])[0] == 'MATCH')
        wait = [f for f in fns if res.get(f, ['?'])[0] == 'MATCH' and f not in linked]
        mode = 'whole' if nl == len(fns) else 'islands' if k in isl else 'prefix' if k in prefix else 'none'
        modes[mode] += 1
        if mode == 'whole':
            whole.append(k)
            continue
        if mode == 'islands':
            why = 'islands: %d asm' % (len(fns) - nl)
            if wait:
                why += '; waiting: not MATCH in the whole file (MATCH only as a cut prefix) or build stale'
        elif mode == 'prefix':
            why = 'prefix through %s' % prefix[k][-1]
            if wait:
                why += '; use /* link: islands */'
        else:
            why = 'no link directive' + ('; add /* link: islands */' if nm else '')
        if wait:
            queue.append((sum(size.get(f, 0) for f in wait), len(wait), k, why.split(';')[0]))
        rows.append((k, nl, nm, len(wait), len(fns), why))
    if a.json:
        json.dump({'modules': {k: dict(zip(('functions', 'bytes', 'matched_functions', 'matched_bytes',
                                            'linked_functions', 'linked_bytes', 'waiting_functions', 'waiting_bytes',
                                            'library_functions', 'library_bytes', 'asm_functions', 'asm_bytes'), v))
                               for k, v in tot.items()},
                   'tu_link_modes': dict(modes), 'note': note,
                   'waiting': [dict(zip(('waiting_bytes', 'waiting_functions', 'tu', 'link'), q))
                               for q in sorted(queue, reverse=True)]}, sys.stdout, indent=1)
        print()
        return
    print('%-10s %20s %22s %22s %22s %22s %22s' % ('module', 'functions / bytes', 'matched (strict)',
                                                   'C (decompiled, linked)', 'library (SDK objects)', 'asm',
                                                   'matched, not linked'))
    keys = sorted(k for k in tot if k != 'ALL') + ['ALL']
    for k in keys:
        f, b, mf, mb, lf, lb, wf, wb, yf, yb, af, ab = tot[k]
        if k == 'ALL':
            print('-' * 148)
        print('%-10s %7d / %9d' % (k, f, b) + ''.join(' %5d %8d %6.2f%%' % (x, y, 100.0 * y / b) for x, y in (
            (mf, mb), (lf, lb), (yf, yb), (af, ab), (wf, wb))))
    print('C + library + asm = all game functions; "matched"/"C" never count library code.')
    # per TU file not linked whole: how it is linked
    print()
    print('%-22s %9s %9s %7s  %s' % ('TU file', 'linked', 'matched', 'waiting', 'link mode; note'))
    for k, nl, nm, nw, n, why in rows:
        print('%-22s %4d/%-4d %4d/%-4d %7d  %s' % (k, nl, n, nm, n, nw, why))
    print('TU files: %d linked whole, %d with asm islands, %d on prefix linking, %d without a directive'
          % (modes['whole'], modes['islands'], modes['prefix'], modes['none']))
    print('linked whole (%d): %s' % (len(whole), ' '.join(whole)))
    if queue:
        print()
        print('matched but not linked (most bytes first):')
        for wb, wf, k, why in sorted(queue, reverse=True):
            print('  %8d bytes %4d fn  %-22s %s' % (wb, wf, k, why))
    if note:
        print()
        print('note: ' + note)

if __name__ == '__main__':
    main()
