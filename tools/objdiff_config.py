#!/usr/bin/env python3
"""Write objdiff.json: one unit per game function (asm/game_functions.tsv).

  target_path  build/objdiff/asm/<module>/<fn>.o   the asm object (the original bytes)
  base_path    build/objdiff/src/<module>/<fn>.o   the C-path object, only when
                                                   src/<module>/<fn>.c|.s exists
Both are big-endian copies of the linked objects (tools/elf_swap.py: objdiff 3.8 decodes SH
big-endian only); objdiff builds them with `make <path>`.
Progress categories are the modules. A unit is `complete` when the function is linked from
C (listed in config/c_functions.txt with a .c source), since `make` checks the whole image.
"""
import argparse, json, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objects import read_tsv, read_cfuncs, src_of  # noqa: E402

SCHEMA = 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--tsv', default='asm/game_functions.tsv')
    ap.add_argument('--cfuncs', default='config/c_functions.txt')
    ap.add_argument('--output', default='objdiff.json')
    a = ap.parse_args()
    funcs = read_tsv(a.tsv)
    cset = read_cfuncs(a.cfuncs, funcs)
    units, mods = [], []
    for n, m, s, e, o in funcs:
        if m not in mods:
            mods.append(m)
        u = {'name': '%s/%s' % (m, n),
             'target_path': 'build/objdiff/asm/%s/%s.o' % (m, n),
             'metadata': {'progress_categories': [m], 'auto_generated': True}}
        src = src_of(n, m)
        if src:
            u['base_path'] = 'build/objdiff/src/%s/%s.o' % (m, n)
            u['metadata']['source_path'] = src
            u['metadata']['complete'] = n in cset and src.endswith('.c')
        units.append(u)
    cfg = {'$schema': SCHEMA, 'min_version': '3.0.0',
           'custom_make': 'make', 'build_target': True, 'build_base': True,
           'watch_patterns': ['src/**/*.c', 'src/**/*.h', 'src/**/*.s', 'include/**/*.h', 'include/**/*.inc',
                              'asm/**/*.s', 'config/*.txt'],
           'progress_categories': [{'id': m, 'name': m} for m in mods],
           'units': units}
    with open(a.output, 'w') as fh:
        json.dump(cfg, fh, indent=1)
        fh.write('\n')
    print('%s: %d units, %d with a C-path source' % (a.output, len(units), sum('base_path' in u for u in units)))


if __name__ == '__main__':
    main()
