#!/usr/bin/env python3
"""Pick the phase-2 go/no-go sample: game functions (config/functions.csv kind=game) sorted by
size, one from the middle of each of 20 equal slices.  A pick whose asm is mostly `.word`
(data or untraceable bytes) is skipped and replaced by the next function in size order.
Sizes = distance to the next function in symbols.txt (so they include the literal pool)."""
import csv, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME_END = 0x8C078468
funcs = sorted(int(l.split()[0], 16) for l in open(os.path.join(ROOT, 'symbols.txt'))
               if not l.startswith('#') and l.split()[2:3] == ['func'])
game = [r for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'functions.csv'))) if r['kind'] == 'game']
rows = []
for r in game:
    a = int(r['address'], 16)
    nxt = next((f for f in funcs if f > a), GAME_END)
    rows.append((min(nxt, GAME_END) - a, a, r['name'], r['module']))
rows.sort()
N, K = len(rows), 20
def word_ratio(name, module):
    lines = [l.strip() for l in open(os.path.join(ROOT, 'asm', module, name + '.s'))
             if l.strip() and not l.strip().startswith(('/*', '.global', '.type', '.size', '.L')) and not l.strip().endswith(':')]
    words = sum(1 for l in lines if l.startswith('.word') or l.startswith('.long'))
    return words / max(1, len(lines))
print('# %d game functions; pick = sorted index round((k+0.5)*N/K)' % N)
print('# k idx size address name module word_ratio [SKIP]')
for k in range(K):
    i = int((k + 0.5) * N / K)
    while True:
        size, a, name, mod = rows[i]
        wr = word_ratio(name, mod)
        if wr <= 0.5:
            break
        print('#   skip %d %d 0x%08X %s %s word_ratio=%.2f' % (i, size, a, name, mod, wr))
        i += 1
    print('%2d %4d %5d 0x%08X %s %s %.2f' % (k, i, size, a, name, mod, wr))
