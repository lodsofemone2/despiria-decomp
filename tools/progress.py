#!/usr/bin/env python3
"""Decompilation progress of the game code: functions and bytes linked from C.

A function counts as matched when it is listed in config/c_functions.txt and its source is
src/<module>/<fn>.c (`make` checks the whole image's sha1, so a listed function that builds is
byte-identical). Entries with a .s source (hand asm / round-trip test) are shown, not counted.
"""
import argparse, collections, json, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objects import read_tsv, read_cfuncs, src_of  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--tsv', default='asm/game_functions.tsv')
    ap.add_argument('--cfuncs', default='config/c_functions.txt')
    ap.add_argument('--json', action='store_true', help='machine-readable output')
    a = ap.parse_args()
    funcs = read_tsv(a.tsv)
    cset = read_cfuncs(a.cfuncs, funcs)
    tot = collections.defaultdict(lambda: [0, 0, 0, 0, 0])   # funcs, done, bytes, done bytes, asm-slot
    for n, m, s, e, o in funcs:
        src = src_of(n, m) if n in cset else None
        for k in (m, 'ALL'):
            t = tot[k]
            t[0] += 1; t[2] += e - s
            if src and src.endswith('.c'):
                t[1] += 1; t[3] += e - s
            elif src:
                t[4] += 1
    if a.json:
        json.dump({k: {'functions': v[0], 'matched_functions': v[1], 'bytes': v[2], 'matched_bytes': v[3]}
                   for k, v in tot.items()}, sys.stdout, indent=1)
        print()
        return
    print('%-14s %15s %8s %21s %8s' % ('module', 'functions', '', 'bytes', ''))
    keys = sorted(k for k in tot if k != 'ALL') + ['ALL']
    for k in keys:
        f, fd, b, bd, sl = tot[k]
        if k == 'ALL':
            print('-' * 70)
        print('%-14s %6d / %6d %7.2f%% %9d / %9d %7.2f%%%s' % (
            k, fd, f, 100.0 * fd / f, bd, b, 100.0 * bd / b, '  (+%d via .s slot)' % sl if sl else ''))


if __name__ == '__main__':
    main()
