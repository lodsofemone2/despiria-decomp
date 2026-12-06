# Test compile of a small C snippet (HDR declares G0..G4, S, F[], call) through
# tools/tu.py compile_text(listing=True); prints the instruction listing. Reproduces
# battle_alua_flee register patterns in under a second. Usage: python3 micro.py m1.c
# mr.py: same for blocks separated by "\n====\n" in one file, one line each.
# mrun2.py: case-0 variants A (braced) / B (unbraced) x case-1 "test\n--\nstores" blocks
# (example: cases_example.txt); prints the case-1 store sequence.
import sys, tempfile, re, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import tu
HDR = 'extern int G0, G1, G2, G3, G4; extern char S; extern char F[]; extern void call(int);\n'
src = HDR + open(sys.argv[1]).read()
with tempfile.TemporaryDirectory() as wd:
    elf, lis, diag = tu.compile_text(src, wd, 'micro', listing=True)
out = []
for l in lis.splitlines():
    m = re.match(r'\s{6,}([A-Z][A-Z./]*)\s+(\S.*?)\s*(;.*)?$', l)
    if m and not m.group(1).startswith('.'):
        out.append(m.group(1) + ' ' + m.group(2))
    elif 'Line' in l and 'File' in l:
        out.append('   # ' + l.split(';', 1)[1].strip() if ';' in l else l)
print('\n'.join(out))
