#!/usr/bin/env python3
"""Judge every TU file with other Hitachi SHC releases and compare with the default compiler
(the Katana SDK's SHC 5.1 Release 11). docs/compiler-versions.md has the results.

  python3 tools/compiler_versions.py [release ...] [--md]

Releases are the shc-v<release> directories under SHC_VERSIONS_DIR (default: all). Each release
runs tools/progress.py's match computation with SHC_DIR set (every file, directives included,
compiled with that release); results are cached per release in
build/versions/shc-v<release>/progress_cache.json, the default in build/progress_cache.json.
Prints: release -> functions MATCH, gained / lost vs default; per-file gains; the verdict of the
functions that do not MATCH with the default compiler, per release.
"""
import glob, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402
import progress  # noqa: E402


def verdicts(release):
    if release:
        os.environ['SHC_DIR'] = T.release_dir(release)
    else:
        os.environ.pop('SHC_DIR', None)
    res = progress.match_results(T.TUs())
    os.environ.pop('SHC_DIR', None)
    return {f: (k, v) for k, r in res.items() for f, v in r.items()}


def fmt(v):
    return v[0] if v[0] in ('MATCH', 'EQUIV', 'STUB') else '%s %s' % tuple(v) if len(v) > 1 else v[0]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('-')]
    md = '--md' in sys.argv
    if not args and not T.SHC_VERSIONS_DIR:
        sys.exit('SHC_VERSIONS_DIR is not set (set it to the directory holding shc-v<release> folders)')
    rels = args or sorted(os.path.basename(d)[len('shc-v'):] for d in
                          glob.glob(os.path.join(T.SHC_VERSIONS_DIR, 'shc-v*')) if os.path.isdir(d))
    base = verdicts(None)
    bm = {f for f, (k, v) in base.items() if v[0] == 'MATCH'}
    rest = [f for f, (k, v) in sorted(base.items(), key=lambda x: (x[1][0], x[0]))
            if v[0] not in ('MATCH', 'STUB')]
    allv = {}
    print(('| release | MATCH | gained | lost |\n|---|---|---|---|' if md else
           '%-8s %6s %6s %6s' % ('release', 'MATCH', 'gained', 'lost')))
    print(('| default (SDK 5.1r11) | %d | | |' % len(bm)) if md else '%-8s %6d' % ('default', len(bm)))
    for r in rels:
        try:
            v = verdicts(r)
        except T.CompileError as e:
            print('%s: %s' % (r, e)); continue
        allv[r] = v
        m = {f for f, (k, x) in v.items() if x[0] == 'MATCH'}
        g, l = sorted(m - bm), sorted(bm - m)
        print(('| %s | %d | %d | %d |' if md else '%-8s %6d %6d %6d') % (r, len(m), len(g), len(l)))
    print()
    for r, v in allv.items():
        g = sorted(f for f, (k, x) in v.items() if x[0] == 'MATCH' and f not in bm)
        if g:
            per = {}
            for f in g:
                per.setdefault(v[f][0], []).append(f)
            for k, fs in sorted(per.items()):
                lost = sorted(f for f in bm if base[f][0] == k and v.get(f, (k, ['?']))[1][0] != 'MATCH')
                print('gain %s %s: +%d (%s), lost in file %d%s' % (r, k, len(fs), ' '.join(fs), len(lost),
                                                                   (' (%s)' % ' '.join(lost[:8])) if lost else ''))
    print()
    if md:
        print('| function | default | ' + ' | '.join(allv) + ' |')
        print('|---|---|' + '---|' * len(allv))
    for f in rest:
        cells = [fmt(base[f][1])] + [fmt(allv[r].get(f, ('', ['?']))[1]) for r in allv]
        print(('| %s | ' % f + ' | '.join(cells) + ' |') if md else '%-22s ' % f + '  '.join('%-8s' % c for c in cells))


if __name__ == '__main__':
    main()
