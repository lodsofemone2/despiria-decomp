import sys, tempfile, re, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
ARG = os.path.abspath(sys.argv[1])
os.chdir(ROOT)
import tu
HDR = 'extern int G0, G1, G2, G3, G4, G5, G6; extern char S; extern char F[]; extern void call(int); extern int ret(void);\n'
for blk in open(ARG).read().split('\n====\n'):
    if not blk.strip(): continue
    with tempfile.TemporaryDirectory() as wd:
        elf, lis, diag = tu.compile_text(HDR + blk, wd, 'micro', listing=True)
    ins = []
    for l in lis.splitlines():
        m = re.match(r'\s{6,}([A-Z][A-Z./]*)\s+(\S.*?)\s*(;.*)?$', l)
        if m and not m.group(1).startswith('.'):
            ins.append(m.group(1) + ' ' + m.group(2).replace('       ', ' '))
        elif re.search(r'Line\s+\d+', l):
            ins.append('#')
    print(re.sub(r'\s+', ' ', blk)[:150]); print('    ', ' | '.join(ins).replace('# | ', '').replace(' | #', ' ;'))
