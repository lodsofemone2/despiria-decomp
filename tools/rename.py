#!/usr/bin/env python3
"""Rename game functions across the repo from rename tables (config/renames/*.csv).

  python3 tools/rename.py [--dry-run] [--no-make] [--allow NAME ...] config/renames/*.csv

Table columns: address,old_name,new_name[,confidence,evidence] (`#` lines are comments; an
empty new_name keeps the placeholder). address = function start as in config/functions.csv.

1. Validation, before anything is written (all problems are printed, then exit 1, nothing changed):
   address + old_name must be a game function of config/functions.csv (and names_all.json), or,
   for a game function the split found itself (func_<address>, <module>_<hex>: in symbols.txt but
   not in functions.csv; module crt only when the function is defined in C in src/), its primary
   name in symbols.txt (run `make split` first);
   new_name must be a C identifier of at most 40 characters, not a C keyword, not starting with
   `_` (SHC prefixes C symbols with `_`), not placeholder-shaped (split.py GENERIC_NAME, which an
   SDK guess would replace), not a name of another address in symbols.txt (names and aliases),
   functions.csv, names_all.json, lib_symbols.csv, data_symbols.csv, name_aliases.csv or
   renamed.csv, not an identifier already used in src/ or include/ (--allow NAME accepts that
   after a check by hand; the files it overrides are printed) nor in the SDK headers (KATANA_SDK;
   --allow does not apply; the output says when the headers could not be searched), and used once
   across all input tables. The old name must not also be a struct field or variable in C code
   (the replacement is textual and would rewrite it too).
   A new_name that is already an alias of the SAME address (name_aliases.csv, renamed.csv) is
   promoted: that alias row is dropped.
2. Apply: old_name -> new_name as a whole identifier in the tracked text files of config/, src/,
   include/, tools/experiments/, docs/ and README.md, except the generated config/tu.csv and
   config/tu_joins.csv (rewritten by `make tumap`) and config/renamed.csv. symbols.txt and asm/ are
   rewritten by `make split`. The old name is recorded in config/renamed.csv; tools/split.py
   writes it as an alias of the new primary name in symbols.txt (C may still reference it). For a
   function the split names itself, config/renamed.csv is also where split.py takes the new name.
3. Code and prose: in code (C outside comments, CSV name columns, JSON) every occurrence is
   renamed. Prose is docs (*.md, *.txt), comments and the CSV columns evidence/note; there the
   tool leaves alone what is a file or a TU, not the function:
   * path-like uses of any old name: `name.ext`, `<dir>/name` (dir = a directory of the repo);
   * TU mentions: `TU <id>`, `TUs <id>`, `translation unit(s) <id>`, `<id> TU`, with backticks,
     spaces or line breaks between;
   * once a rename is applied, its old name in prose where it is also a TU id (config/tu.csv
     `tu`): the first pass renamed the mentions meant as the function, the rest mean the TU or the
     file (the dry run counts them per file).
   TU-id columns (tu, blocked_by), C string literals (data bytes) and doc regions between
   `<!-- rename.py: keep -->` and `<!-- rename.py: end -->` (verbatim records such as program
   output) are never touched. TU ids and file names stay (tools/tu_map.py keeps the name of a TU
   whose start is unchanged).
4. Then `make split` and `make tumap` regenerate symbols.txt, asm/, tu.csv and tu_joins.csv
   (skipped with --no-make or when nothing changed). Build and check with `make`.

A row already applied (renamed.csv has the row and the function now has that name, or a later
name reached through further renamed.csv rows) is skipped, but leftover old names in the files
above are still rewritten to the current name, so a second run is a no-op and a run after merging
a branch that still uses old names fixes them. --dry-run prints the problems and the number of
replacements per file, plus old names found in tracked files outside the rewritten set.
"""
import argparse, csv, io, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from split import GENERIC_NAME            # noqa: E402  split.py replaces such names by SDK guesses
IDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')
MAXLEN = 40
KEYWORDS = set('''auto break case char const continue default do double else enum extern float for
goto if int long register return short signed sizeof static struct switch typedef union unsigned void
volatile while inline restrict _Bool _Complex _Imaginary _Alignas _Alignof _Atomic _Generic
_Noreturn _Static_assert _Thread_local asm fortran entry'''.split())
SCOPE_DIRS = ('config/', 'src/', 'include/', 'tools/experiments/', 'docs/')
SCOPE_FILES = ('README.md',)
GENERATED = {'config/tu.csv': 'make tumap', 'config/tu_joins.csv': 'make tumap',
             'symbols.txt': 'make split'}
RENAMED = 'config/renamed.csv'
RENAMED_HEADER = ('# Functions renamed by tools/rename.py: tools/split.py keeps old_name as an alias of the\n'
                  '# primary name at address in symbols.txt (C may still reference it).\n'
                  'address,old_name,new_name\n')
GAME_TEXT = (0x8C010000, 0x8C078468)
PROSE_COLS = {'evidence', 'head_evidence', 'note', 'notes', 'comment'}   # CSV columns of prose
TU_COLS = {'tu', 'blocked_by'}                                           # CSV columns of TU ids
KEEP_ON, KEEP_OFF = b'<!-- rename.py: keep -->', b'<!-- rename.py: end -->'
TU_BEFORE = re.compile(rb'(?:\bTUs?|\btranslation units?)(?: ids?)?[\s`*_(]*$')
TU_AFTER = re.compile(rb'[`*_)]*[ \t]*\r?\n?[\s*]*TUs?\b')
EXT_AFTER = re.compile(rb'\.[A-Za-z][A-Za-z0-9]{0,7}(?![A-Za-z0-9_])')
DIR_BEFORE = re.compile(rb'([A-Za-z0-9_.-]+)/$')


def P(rel):
    return os.path.join(ROOT, rel)


def rows(rel):
    p = P(rel)
    if not os.path.exists(p):
        return []
    return list(csv.DictReader(l for l in open(p, encoding='utf-8', errors='replace')
                               if not l.startswith('#')))


def addr(s):
    return int(s.strip(), 16)


class Names:
    """Every symbol name of the repo -> the set of addresses it names."""

    def __init__(self):
        self.owner = {}
        self.funcs = {}                       # address -> functions.csv row
        for r in rows('config/functions.csv'):
            a = addr(r['address']); self.funcs[a] = r; self.add(r['name'], a)
        self.names_all = {addr(k): v for k, v in json.load(open(P('config/names_all.json'))).items()}
        for a, n in self.names_all.items():
            self.add(n, a)
        self.c_defined = c_definitions()      # function names defined in src/*.c
        self.sym = {}                         # name/alias -> address (symbols.txt)
        self.split_funcs = {}                 # address -> primary name: game functions symbols.txt
                                              # lists that functions.csv lacks (named by split.py)
        for line in open(P('symbols.txt')):
            if line.startswith('#') or not line.strip():
                continue
            f = line.split()
            a = int(f[0], 16)
            # module crt is library code unless the function is defined in C in src/ (the split
            # tags game C that sits among the library members as crt too)
            if f[2] == 'func' and GAME_TEXT[0] <= a < GAME_TEXT[1] and a not in self.funcs and \
                    (f[3] != 'crt' or f[1] in self.c_defined):
                self.split_funcs[a] = f[1]
            for n in [f[1]] + (f[4].split(',') if len(f) > 4 else []):
                self.sym[n] = a; self.add(n, a)
        for r in rows('config/lib_symbols.csv'):
            self.add(r['name'], addr(r['address']))
        for r in rows('config/data_symbols.csv'):
            self.add(r['name'], addr(r['address']))
            if r.get('split_symbol'):
                self.add(r['split_symbol'], addr(r['address']))
        self.alias_rows = []                  # (alias, address or None)
        for r in rows('config/name_aliases.csv'):
            s = r['symbol'].strip()
            a = addr(s) if s.startswith('0x') else self.sym.get(s)
            self.alias_rows.append((r['alias'].strip(), a))
            self.add(r['alias'].strip(), a); self.add(s, a)
        self.renamed = [(addr(r['address']), r['old_name'].strip(), r['new_name'].strip())
                        for r in rows(RENAMED)]
        for a, o, n in self.renamed:
            self.add(o, a); self.add(n, a)

    def add(self, n, a):
        if n:
            self.owner.setdefault(n, set()).add(a)


def c_definitions():
    pat = re.compile(r'^[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{', re.M)
    out = set()
    for f in tracked():
        if f.startswith('src/') and f.endswith('.c'):
            out |= set(pat.findall(open(P(f), encoding='latin-1').read()))
    return out


def tracked():
    out = subprocess.run(['git', 'ls-files', '-z'], cwd=ROOT, capture_output=True, check=True).stdout
    return [f for f in out.decode().split('\0') if f]


def in_scope(f):
    # the rename tables themselves stay as written: they are the record of old name + evidence
    return (f.startswith(SCOPE_DIRS) or f in SCOPE_FILES) and f not in GENERATED and f != RENAMED \
        and not f.startswith('config/renames/')


def read_tables(paths, problems):
    out = []
    for p in paths:
        try:
            text = open(p, encoding='utf-8').read()
        except OSError as e:
            problems.append('%s: %s' % (p, e)); continue
        rd = csv.DictReader(io.StringIO(''.join(l for l in text.splitlines(True) if not l.startswith('#'))))
        if not rd.fieldnames or not {'address', 'old_name', 'new_name'} <= set(rd.fieldnames):
            problems.append('%s: header must contain address,old_name,new_name' % p); continue
        for i, r in enumerate(rd, 2):
            out.append(('%s:%d' % (p, i), {k: (v or '').strip() for k, v in r.items() if k}))
    return out


def sdk_words(names):
    """(the subset of `names` that appears as an identifier in the SDK headers, None) or
    (empty set, why the SDK headers were not searched)."""
    sdk = os.environ.get('KATANA_SDK')
    if not sdk and os.path.exists(P('config.local.mk')):
        for line in open(P('config.local.mk')):
            m = re.match(r'\s*KATANA_SDK\s*[:?]?=\s*(.*?)\s*$', line)   # the path may hold spaces
            if m:
                sdk = m.group(1)
    if not sdk:
        return set(), 'KATANA_SDK is not set (environment or config.local.mk)'
    if not os.path.isdir(sdk):
        return set(), 'KATANA_SDK is not a directory'
    if not names:
        return set(), None
    pat = re.compile(r'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % '|'.join(map(re.escape, names)))
    found = set()
    for d, _, fs in os.walk(sdk):
        for f in fs:
            if f.lower().endswith('.h'):
                found |= set(pat.findall(open(os.path.join(d, f), encoding='latin-1').read()))
    return found, None


def blank_c(s):
    """C text with comments and string/char literals replaced by spaces (same length, newlines kept)."""
    out = bytearray(s)
    for a, b in c_comment_spans(s, strings=True):
        for k in range(a, b):
            if out[k] != 0x0A:
                out[k] = 0x20
    return bytes(out)


NON_TYPE_WORDS = {b'return', b'case', b'goto', b'sizeof', b'else', b'do', b'if', b'while', b'for',
                  b'switch', b'default'}


def field_or_local_uses(files, names):
    """old names used in src/ or include/ code as a struct field (.x, ->x) or as a declared
    variable/field/parameter (`type x;`, `type *x =`, `type x[`, `type x,` / `x)`): a text rename
    would rewrite those too. Returns {name: [file, ...]}."""
    if not names:
        return {}
    alt = b'|'.join(re.escape(n.encode()) for n in names)
    field = re.compile(rb'(?:\.|->)\s*(%s)(?![A-Za-z0-9_])' % alt)
    decl = re.compile(rb'(?<![A-Za-z0-9_])([A-Za-z_]\w*)[\s*]+(%s)\s*(?=[;=,\[)])' % alt)
    hit = {}
    for f in files:
        if f.startswith(('src/', 'include/')) and f.endswith(('.c', '.h')):
            t = blank_c(open(P(f), 'rb').read())
            found = {m.group(1) for m in field.finditer(t)}
            found |= {m.group(2) for m in decl.finditer(t) if m.group(1) not in NON_TYPE_WORDS}
            for n in found:
                hit.setdefault(n.decode(), []).append(f)
    return hit


def validate(table_rows, N, files, allow=()):
    """-> problems, todo [(address, old, new, where)], done [(address, old, current name)], notes"""
    problems, todo, done, notes = [], [], [], []
    seen_addr, seen_new = {}, {}
    applied = {(a, o): n for a, o, n in N.renamed}

    def final(a, n):                       # follow later renames of the same address (A->B, B->C)
        seen = set()
        while (a, n) in applied and n not in seen:
            seen.add(n); n = applied[(a, n)]
        return n
    for where, r in table_rows:
        old, new = r.get('old_name', ''), r.get('new_name', '')
        try:
            a = addr(r.get('address', ''))
        except ValueError:
            problems.append('%s: bad address %r' % (where, r.get('address'))); continue
        if not new or new == old:
            continue
        if new in seen_new:
            problems.append('%s: new_name %s also given at %s' % (where, new, seen_new[new])); continue
        seen_new[new] = where
        f = N.funcs.get(a)
        if f is None and a in N.split_funcs:      # found by split.py: no functions.csv row
            f = {'name': N.split_funcs[a], 'kind': 'game'}
        if f is None:
            problems.append('%s: 0x%08x is not a game function of config/functions.csv or symbols.txt' % (where, a)); continue
        if f['kind'] != 'game':
            problems.append('%s: %s is a %s function, only game functions are renamed' % (where, f['name'], f['kind'])); continue
        if applied.get((a, old)) == new and final(a, new) == f['name']:
            done.append((a, old, f['name'])); continue      # applied (maybe renamed again since)
        if a in seen_addr:
            problems.append('%s: address 0x%08x already renamed at %s' % (where, a, seen_addr[a])); continue
        seen_addr[a] = where
        if f['name'] != old:
            problems.append('%s: old_name %s does not match %s (%s at 0x%08x)' % (
                where, old, 'config/functions.csv' if a in N.funcs else 'symbols.txt', f['name'], a)); continue
        if N.names_all.get(a, old) != old:
            problems.append('%s: config/names_all.json names 0x%08x %s, not %s' % (where, a, N.names_all[a], old)); continue
        if not IDENT.match(new):
            problems.append('%s: %r is not a C identifier' % (where, new)); continue
        if len(new) > MAXLEN:
            problems.append('%s: %s is longer than %d characters' % (where, new, MAXLEN)); continue
        if new in KEYWORDS:
            problems.append('%s: %s is a C keyword' % (where, new)); continue
        if new.startswith('_'):
            problems.append('%s: %s starts with _ (SHC prefixes C symbols with _)' % (where, new)); continue
        if GENERIC_NAME.match(new):
            problems.append('%s: %s looks like a placeholder (tools/split.py GENERIC_NAME: an SDK guess '
                            'at that address would replace it)' % (where, new)); continue
        others = N.owner.get(new, set()) - {a}
        if others:
            problems.append('%s: %s is already a symbol of %s' % (where, new, ', '.join(
                '0x%08x' % x if x is not None else '?' for x in sorted(others, key=lambda x: x or 0))))
            continue
        todo.append((a, old, new, where))
    # the text replacement is not scoped: an old name that is also a struct field or a variable
    # in C would be rewritten with it
    olds = {old: where for a, old, new, where in todo}
    for n, fs in sorted(field_or_local_uses(files, list(olds)).items()):
        problems.append('%s: old name %s is also a struct field or variable in %s (the rename would '
                        'rewrite it too)' % (olds[n], n, ', '.join(fs)))
    # identifiers already used in C (types, macros, locals, fields, comments) unless the name is an
    # alias of the same address (promotion: C may already reference it); --allow overrides this for
    # src/ and include/ only, never for the SDK headers
    cand = {new: (a, where) for a, old, new, where in todo if a not in N.owner.get(new, set())}
    hit, sdk = {}, set()
    if cand:
        pat = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(re.escape(n.encode()) for n in cand))
        for f in files:
            if f.startswith(('src/', 'include/')):
                for n in {m.group(1).decode() for m in pat.finditer(open(P(f), 'rb').read())}:
                    hit.setdefault(n, []).append(f)
    sdk, why = sdk_words(list(cand))
    if why:
        notes.append('SDK header check skipped: %s' % why)
    for n in allow:
        if n in hit:
            notes.append('--allow %s: accepted although already mentioned in %s' % (n, ', '.join(hit.pop(n))))
        elif n not in sdk:
            notes.append('--allow %s: no pending rename to this name is mentioned in src/ or include/' % n)
    for n, fs in sorted(hit.items()):
        problems.append('%s: %s is already an identifier in %s' % (cand[n][1], n, ', '.join(fs)))
    for n in sorted(sdk):
        problems.append('%s: %s is already an identifier in the SDK headers (--allow does not apply)' % (cand[n][1], n))
    bad = set(hit) | sdk | set(field_or_local_uses(files, list(olds)))
    todo = [t for t in todo if t[2] not in bad and t[1] not in bad]
    return problems, todo, done, notes


def tu_ids():
    return {r['tu'] for r in rows('config/tu.csv')}


def c_comment_spans(s, strings=False):
    """(start, end) of the comments of C text s (bytes); with strings=True also of string and
    character literals."""
    spans, i, n = [], 0, len(s)
    while i < n:
        c = s[i]
        if c == 0x2F and s[i + 1:i + 2] == b'*':
            j = s.find(b'*/', i + 2); j = n if j < 0 else j + 2
            spans.append((i, j)); i = j
        elif c == 0x2F and s[i + 1:i + 2] == b'/':
            j = s.find(b'\n', i); j = n if j < 0 else j
            spans.append((i, j)); i = j
        elif c in (0x22, 0x27):
            j = i + 1
            while j < n and s[j] != c and s[j] != 0x0A:
                j += 2 if s[j] == 0x5C else 1
            if strings:
                spans.append((i, j + 1))
            i = j + 1
        else:
            i += 1
    return spans


def py_comment_spans(s):
    spans, pos = [], 0
    for line in s.splitlines(True):
        q = None
        for k, c in enumerate(line):
            if q:
                q = None if c == q else q
            elif c in b'\'"':
                q = c
            elif c == 0x23:
                spans.append((pos + k, pos + len(line))); break
        pos += len(line)
    return spans


def csv_spans(s):
    """(prose spans, TU-id spans) of CSV text s: `#` comment lines and PROSE_COLS fields are prose,
    TU_COLS fields hold TU ids."""
    prose, tucol, header, i, n = [], [], None, 0, len(s)
    while i < n:
        if s[i] == 0x23:
            j = s.find(b'\n', i); j = n if j < 0 else j + 1
            prose.append((i, j)); i = j; continue
        fields, start, q, j = [], i, False, i
        while j < n:
            c = s[j]
            if q:
                if c == 0x22:
                    if s[j + 1:j + 2] == b'"':
                        j += 2; continue
                    q = False
            elif c == 0x22:
                q = True
            elif c == 0x2C:
                fields.append((start, j)); start = j + 1
            elif c == 0x0A:
                break
            j += 1
        fields.append((start, j))
        i = j + 1
        if header is None:
            header = [s[a:b].decode('utf-8', 'replace').strip() for a, b in fields]; continue
        for k, (a, b) in enumerate(fields):
            if k < len(header):
                if header[k] in PROSE_COLS:
                    prose.append((a, b))
                elif header[k] in TU_COLS:
                    tucol.append((a, b))
    return prose, tucol


def doc_keep_spans(s):
    spans, i = [], 0
    while True:
        a = s.find(KEEP_ON, i)
        if a < 0:
            return spans
        b = s.find(KEEP_OFF, a); b = len(s) if b < 0 else b
        spans.append((a, b)); i = b + 1


def text_kinds(fname, s):
    """-> (prose spans, TU-id spans, keep spans). Prose: docs, README, comments, CSV prose columns.
    Keep: C string literals and <!-- rename.py: keep --> .. <!-- rename.py: end --> regions of docs
    (verbatim records). Everything else (C code, CSV name columns, JSON) is code, where an old
    name is always renamed."""
    if fname.endswith(('.md', '.txt')):
        return [(0, len(s))], [], doc_keep_spans(s)
    if fname.endswith(('.c', '.h', '.inc')):           # string literals are data bytes: never touched
        com = c_comment_spans(s)
        return com, [], [x for x in c_comment_spans(s, strings=True) if x not in com]
    if fname.endswith('.py'):
        return py_comment_spans(s), [], []
    if fname.endswith('.csv'):
        p, t = csv_spans(s)
        return p, t, []
    return [], [], []


def dir_names():
    out = {b'build', b'asm', b'baserom', b'linkers', b'.', b'..'}
    for f in tracked():
        out |= {x.encode() for x in f.split('/')[:-1]}
    return out


def replacer(mapping, tu_keep, dirs, fname):
    """mapping: old -> new (bytes). tu_keep: old names that are TU ids and already applied: left
    alone in prose (there they may mean the TU; the first pass renamed the mentions meant as the
    function). Returns run(s) -> (new text, replacements, prose TU-id mentions left)."""
    pat = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(
        re.escape(k) for k in sorted(mapping, key=len, reverse=True)))

    def inside(spans, i):
        return any(a <= i < b for a, b in spans)

    def protected(m, s, prose, tucol, keep):
        """True: leave this occurrence; 'tu': leave it, a TU id of an applied row in prose."""
        i, j = m.start(), m.end()
        if inside(keep, i) or inside(tucol, i):
            return True
        if not inside(prose, i):
            return False                    # code: always renamed (also after `/` or `*/`)
        if EXT_AFTER.match(s, j):
            return True                     # name.ext: a file name
        d = DIR_BEFORE.search(s[max(0, i - 64):i])
        if d and d.group(1) in dirs:
            return True                     # dir/name: a path
        if TU_BEFORE.search(s[max(0, i - 48):i]) or TU_AFTER.match(s, j):
            return True                     # TU <id>, translation unit <id>, <id> TU
        if m.group(1) in tu_keep:
            return 'tu'
        return False

    def run(s):
        prose, tucol, keep = text_kinds(fname, s)
        n = kept = 0
        out, last = [], 0
        for m in pat.finditer(s):
            p = protected(m, s, prose, tucol, keep)
            if p:
                kept += p == 'tu'
                continue
            out.append(s[last:m.start()]); out.append(mapping[m.group(1)]); last = m.end(); n += 1
        out.append(s[last:])
        return b''.join(out), n, kept
    return run


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('tables', nargs='+')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--allow', action='append', default=[], metavar='NAME',
                    help='accept NAME although src/ or include/ already mention it (checked by hand: '
                         'the mention is a comment about this very function)')
    ap.add_argument('--no-make', action='store_true', help='do not run make split / make tumap afterwards')
    a = ap.parse_args()
    problems = []
    table_rows = read_tables(a.tables, problems)
    N = Names()
    files = tracked()
    p2, todo, done, notes = validate(table_rows, N, files, a.allow)
    problems += p2
    for p in problems:
        print('PROBLEM ' + p)
    for x in notes:
        print('note: ' + x)
    if problems and not a.dry_run:
        print('%d problem(s); nothing changed' % len(problems))
        return 1

    mapping = {old.encode(): new.encode() for _, old, new, *_ in todo + done}
    tus = tu_ids()
    tu_keep = {old.encode() for _, old, _ in done if old in tus}
    dirs = dir_names()
    edits, outside, tu_left = {}, {}, {}
    if mapping:
        find = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(re.escape(k) for k in mapping))
        for f in files:
            if not os.path.isfile(P(f)):
                continue
            s = open(P(f), 'rb').read()
            if b'\0' in s or not find.search(s):
                continue
            if in_scope(f):
                t, n, kept = replacer(mapping, tu_keep, dirs, f)(s)
                if n:
                    edits[f] = (t, n)
                if kept:
                    tu_left[f] = kept
            elif f not in GENERATED and f != RENAMED:
                outside[f] = len(find.findall(s))

    # renamed.csv + promoted alias rows
    new_renamed = list(N.renamed)
    drop_alias = set()
    for ad, old, new, _ in todo:
        new_renamed = [(x, o, n) for x, o, n in new_renamed if not (x == ad and o == new)]
        new_renamed.append((ad, old, new))
        for al, x in N.alias_rows:
            if al == new and x == ad:
                drop_alias.add(new)
    print('%d rename(s) to apply, %d already applied, %d file(s) to rewrite (%d replacements)'
          % (len(todo), len(done), len(edits), sum(n for _, n in edits.values())))
    for f in sorted(edits):
        print('  %5d  %s' % (edits[f][1], f))
    if todo:
        print('  %5d  %s (old names kept as aliases)' % (len(todo), RENAMED))
    if drop_alias:
        print('  promoted aliases (rows dropped from config/name_aliases.csv): ' + ' '.join(sorted(drop_alias)))
    for f in sorted(outside):
        print('  note: %d use(s) in %s (outside the rewritten files, left as is)' % (outside[f], f))
    if tu_left:
        print('  note: prose mentions of TU ids of applied renames, left as is (TU or file meant): '
              + ', '.join('%s %d' % (f, tu_left[f]) for f in sorted(tu_left)))
    if a.dry_run:
        return 1 if problems else 0
    if not todo and not edits:
        print('nothing to do')
        return 0

    for f, (t, _) in edits.items():
        open(P(f), 'wb').write(t)
    if todo:
        with open(P(RENAMED), 'w') as fh:
            fh.write(RENAMED_HEADER)
            for x, o, n in sorted(new_renamed):
                fh.write('0x%08x,%s,%s\n' % (x, o, n))
    if drop_alias:
        p = P('config/name_aliases.csv')
        keep, rec = [], ''
        for line in open(p, encoding='utf-8', newline='').read().splitlines(True):
            if not rec and line.startswith('#'):
                keep.append(line); continue
            rec += line                      # a record may span lines (newline in a quoted field)
            if rec.count('"') % 2:
                continue
            r = next(csv.reader(io.StringIO(rec)), [])
            if not (len(r) > 1 and r[1].strip() in drop_alias and r[0] != 'symbol'):
                keep.append(rec)
            rec = ''
        open(p, 'w', encoding='utf-8', newline='').write(''.join(keep) + rec)
    if a.no_make:
        print('now run: make split && make tumap && make')
        return 0
    for goal in ('split', 'tumap'):
        r = subprocess.run(['timeout', '600', 'make', goal], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            sys.stdout.write(r.stdout[-2000:] + r.stderr[-2000:])
            print('make %s failed' % goal)
            return 1
    print('make split + make tumap done; now run: make')
    return 0


if __name__ == '__main__':
    sys.exit(main())
