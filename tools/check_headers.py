#!/usr/bin/env python3
"""Compile every header in include/ with the host compiler as strict C89 (32-bit ABI, so pointer
and long sizes match the SH-4) and assert struct sizes and field offsets at compile time.

Checks, all as negative-array-size typedefs (C89 has no static_assert):
  * sizeof each struct == the documented size (DOCUMENTED below, independent of the generator);
  * offsetof every field == the offset in config/struct_offsets.json (written by gen_headers.py,
    the same numbers as the /* 0x.. */ comments).

With --shc the same checks run through Hitachi SHC 5.1 (tools/tu.py: the game's flags, include
path = include/ + the Katana SDK's Include/), plus the SDK headers game code uses (<shinobi.h>,
<ninja.h>, <kamui2.h>) alone and together with all game headers:

  python3 tools/check_headers.py [--cc gcc] [--shc]       (make check-headers runs both)
"""
import json, os, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# sizes documented outside the generator (NOTES.md, decomp-notes-synth.md, task_create calls)
DOCUMENTED = {
    'Task': 0x60, 'PadState': 0x5C, 'FileRequest': 0x70, 'TexSlot': 0x28, 'ModelSlot': 0x108,
    'ScriptCtx': 0x4CC, 'PosHotspot': 0x30, 'FieldWork': 0x6C, 'BattleUnit': 0x194,
    'BattleWork': 0x320, 'MindRecord': 0x3E, 'MenuWork': 0xBF0, 'Menu2Work': 0x9E8,
    'ShopWork': 0x93C, 'SynthWork': 0xA78,
}

def main():
    cc = sys.argv[sys.argv.index('--cc') + 1] if '--cc' in sys.argv else 'gcc'
    inc = os.path.join(ROOT, 'include')
    tab = json.load(open(os.path.join(ROOT, 'config', 'struct_offsets.json')))
    hdrs = sorted(f for f in os.listdir(inc) if f.endswith('.h'))
    src = ['#include <stddef.h>']
    src += ['#include "%s"' % h for h in hdrs]
    n = 0
    missing = sorted(set(DOCUMENTED) - set(tab))
    if missing:
        print('structs missing from the offset table:', missing)
        return 1
    for name, d in sorted(tab.items()):
        want = DOCUMENTED.get(name, d['size'])
        src.append('typedef char chk_size_%s[(sizeof(%s) == 0x%X) ? 1 : -1];' % (name, name, want))
        n += 1
        for fname, off in d['fields']:
            src.append('typedef char chk_%s_%s[(offsetof(%s, %s) == 0x%X) ? 1 : -1];' % (name, fname, name, fname, off))
            n += 1
    src.append('int check_headers_dummy;')
    with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False) as fh:
        fh.write('\n'.join(src) + '\n')
        path = fh.name
    # each header alone too (include order independence)
    rc = 0
    for h in hdrs:
        with tempfile.NamedTemporaryFile('w', suffix='.c', delete=False) as fh2:
            fh2.write('#include "%s"\nint dummy_%s;\n' % (h, h.replace('.', '_')))
            p2 = fh2.name
        r = subprocess.run([cc, '-m32', '-std=c89', '-pedantic', '-Wall', '-Werror', '-fsyntax-only', '-I', inc, p2],
                           capture_output=True, text=True)
        os.unlink(p2)
        if r.returncode:
            print('FAIL standalone %s\n%s' % (h, r.stderr)); rc = 1
    r = subprocess.run([cc, '-m32', '-std=c89', '-pedantic', '-Wall', '-Werror', '-Wno-unused-local-typedefs',
                        '-fsyntax-only', '-I', inc, path], capture_output=True, text=True)
    os.unlink(path)
    if r.returncode:
        print(r.stderr[:4000]); rc = 1
    if rc == 0:
        print('check_headers: OK -- %d headers, %d structs, %d size/offset assertions' % (len(hdrs), len(tab), n))
    return rc

SDK_HEADERS = ['shinobi.h', 'ninja.h', 'kamui2.h', 'sg_xpt.h']


def main_shc():
    """Compile every header with SHC: alone, all together with the size/offset assertions, and
    next to the SDK headers. Returns 0 when SHC accepts all of them."""
    import tempfile
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import tu as T
    inc = os.path.join(ROOT, 'include')
    tab = json.load(open(os.path.join(ROOT, 'config', 'struct_offsets.json')))
    hdrs = sorted(f for f in os.listdir(inc) if f.endswith('.h'))
    jobs = [('%s alone' % h, '#include "%s"\nint shc_chk_%s;\n' % (h, h.replace('.', '_'))) for h in hdrs]
    jobs += [('<%s> alone' % h, '#include <%s>\nint shc_chk_sdk;\n' % h) for h in SDK_HEADERS]
    # SHC's offsetof is not an integer constant expression for array bounds (error 2126), so the
    # values are compiled into a table in .data and compared after the compile
    allg = ['#include <stddef.h>'] + ['#include "%s"' % h for h in hdrs]
    want, vals = [], []
    for name, d in sorted(tab.items()):
        want.append(('sizeof(%s)' % name, DOCUMENTED.get(name, d['size'])))
        vals.append('sizeof(%s)' % name)
        for fname, off in d['fields']:
            want.append(('offsetof(%s, %s)' % (name, fname), off))
            vals.append('offsetof(%s, %s)' % (name, fname))
    n = len(want)
    allg.append('unsigned long shc_chk_layout[] = {\n    ' + ',\n    '.join(vals) + '\n};')
    layout_job = ('all game headers + %d size/offset values' % n, '\n'.join(allg) + '\n')
    jobs.append(('all game headers + SDK headers', '\n'.join('#include <%s>' % h for h in SDK_HEADERS[:3]) + '\n' +
                 '\n'.join('#include "%s"' % h for h in hdrs) + '\nint shc_chk_mix;\n'))
    rc = 0
    for name, text in jobs + [layout_job]:
        with tempfile.TemporaryDirectory() as wd:
            try:
                elf, _, _ = T.compile_text(text, wd, 'hdrchk')
            except T.CompileError as e:
                print('SHC FAIL %s\n%s' % (name, str(e)[:3000])); rc = 1
                continue
            if (name, text) == layout_job:
                import struct
                i, sec = elf.section('.data')
                got = struct.unpack('<%dI' % n, elf.data(sec)[:4 * n]) if sec else ()
                bad = [(w, v, g) for (w, v), g in zip(want, got) if v != g]
                if len(got) != n or bad:
                    print('SHC FAIL layout: %s' % ', '.join('%s = 0x%X, expected 0x%X' % (w, g, v) for w, v, g in bad[:20]))
                    rc = 1
    if rc == 0:
        print('check_headers --shc: OK -- %d game headers, %d SDK headers, %d size/offset assertions under SHC 5.1'
              % (len(hdrs), len(SDK_HEADERS), n))
    return rc


if __name__ == '__main__':
    if '--shc' in sys.argv:
        sys.exit(main_shc())
    sys.exit(main())
