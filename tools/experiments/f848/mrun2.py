import sys, tempfile, re, os
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
ARG = os.path.abspath(sys.argv[1])
os.chdir(ROOT)
import tu
HDR = '''extern int G0, G1, G2, G3, G4; extern char S; extern char F[]; extern void call(int); extern int ret(void);
typedef struct { int a; int b; } ST; extern ST SS; extern int GA[]; extern unsigned int GU;
typedef struct { char c[4]; } CS; extern CS CX[]; extern CS CY; extern char F2[][4]; extern char *FP; typedef struct { char f; } C1; extern C1 CZ[];
typedef struct { unsigned int b : 32; } BF; extern BF BB; typedef struct { int b : 32; } BF2; extern BF2 BB2; typedef struct { unsigned int lo : 1; unsigned int rest : 31; } BF3; extern BF3 BB3; extern float GF; extern void *GP; extern int (*GFN)(void); typedef struct { int v; } ONE; extern ONE GO; extern const ONE ZO;
'''
TPL = '''int f(void)
{
    G4 = G3;
    switch (S) {
    case 0:
%(C0)s
    case 1:
        if (%(T)s) {
%(ST)s
        }
        break;
    }
    return 0;
}
'''
C0 = {'B': '        G0++;\n        break;', 'A': '        {\n        G0++;\n        break;\n        }'}
def run(c0, t, st):
    src = HDR + TPL % dict(C0=C0[c0], T=t, ST=st)
    with tempfile.TemporaryDirectory() as wd:
        try:
            elf, lis, diag = tu.compile_text(src, wd, 'micro', listing=True)
        except Exception as e:
            return 'ERR ' + str(e)[:300]
    ins = []
    for l in lis.splitlines():
        m = re.match(r'\s{6,}([A-Z][A-Z./]*)\s+(\S.*?)\s*(;.*)?$', l)
        if m and not m.group(1).startswith('.'):
            ins.append(m.group(1) + ' ' + m.group(2))
    k = [i for i, s in enumerate(ins) if s.startswith('CMP/EQ #1')][0]
    j = [i for i, s in enumerate(ins) if s.startswith('MOV #0,R0')][-1]
    # case1 code: find the first BT/BF after the case 1 label's test
    i = [i for i, s in enumerate(ins) if (s.startswith('TST') or s.startswith('CMP')) and i > k + 2][0]
    return ' | '.join(ins[i-2:i+8])
for line in open(ARG).read().split('\n====\n'):
    if not line.strip(): continue
    t, st = line.split('\n--\n')
    for c0 in 'AB':
        print(c0, repr(t), repr(st)[:80]); print('    ', run(c0, t, st))
