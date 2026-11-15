#!/usr/bin/env python3
"""Write objdiff.json: one unit per translation unit (config/tu.csv).

  target_path  build/objdiff/tu/<tu>.target.o   the TU's asm objects merged (ld -r): original bytes
  base_path    build/objdiff/tu/<tu>.base.o     the whole TU file src/<module>/<tu>.c compiled
                                                with SHC, stubs included (only when the file exists)
Both are big-endian copies (tools/elf_swap.py: objdiff 3.8 decodes SH big-endian only; the base
also loses SHC's leading '_' so its functions pair with the asm symbols). `make objdiff` builds
them and this file; objdiff rebuilds a unit with `make <path>`.
Functions after a stub compile in the wrong context (see tools/match.py): judge them with
tools/match.py, which also knows EQUIV. A function counts when it is MATCH and linked: with
/* link: islands */ every MATCH function of the file is linked from C, no matching prefix needed.
Progress categories are the modules; a unit is `complete` when every function of its TU is linked
from C (link: all, or an islands TU whose last `make` linked all of them: build/game_link.json).
"""
import argparse, json, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T  # noqa: E402

SCHEMA = 'https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--output', default='objdiff.json')
    a = ap.parse_args()
    tus = T.TUs()
    try:
        linked = {tu['tu']: part for tu, p, part, _ in T.linked_tus(tus)}
    except ValueError as e:
        sys.exit(str(e))
    lj = os.path.join(T.ROOT, 'build', 'game_link.json')
    if os.path.exists(lj):
        for f, t in json.load(open(lj))['c_functions']:
            if f not in linked.get(t, []):
                linked.setdefault(t, []).append(f)
    units, mods = [], []
    for tu in tus.rows:
        m = tu['module']
        if m not in mods:
            mods.append(m)
        u = {'name': '%s/%s' % (m, tu['tu']),
             'target_path': 'build/objdiff/tu/%s.target.o' % tu['tu'],
             'metadata': {'progress_categories': [m], 'auto_generated': True}}
        src = os.path.join('src', m, tu['tu'] + '.c')
        if os.path.exists(os.path.join(T.ROOT, src)):
            u['base_path'] = 'build/objdiff/tu/%s.base.o' % tu['tu']
            u['metadata']['source_path'] = src
            u['metadata']['complete'] = len(linked.get(tu['tu'], [])) == len(tu['functions'])
        units.append(u)
    cfg = {'$schema': SCHEMA, 'min_version': '3.0.0',
           'custom_make': 'make', 'build_target': True, 'build_base': True,
           'watch_patterns': ['src/**/*.c', 'include/**/*.h', 'asm/**/*.s', 'config/*.csv'],
           'progress_categories': [{'id': m, 'name': m} for m in mods],
           'units': units}
    with open(os.path.join(T.ROOT, a.output), 'w') as fh:
        json.dump(cfg, fh, indent=1)
        fh.write('\n')
    print('%s: %d units, %d with a TU file' % (a.output, len(units), sum('base_path' in u for u in units)))


if __name__ == '__main__':
    main()
