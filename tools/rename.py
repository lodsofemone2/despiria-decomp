#!/usr/bin/env python3
"""Rename game functions across the repo from rename tables (config/renames/*.csv).

  python3 tools/rename.py [--dry-run] [--no-make] config/renames/*.csv

Table columns: address,old_name,new_name[,confidence,evidence] (`#` lines are comments; an
empty new_name keeps the placeholder). address = function start as in config/functions.csv.

1. Validation, before anything is written (all problems are printed, then exit 1, nothing changed):
   address + old_name must be a game function of config/functions.csv (and names_all.json), or,
   for a game function the split found itself (func_<address>, <module>_<hex>: in symbols.txt but
   not in functions.csv), its primary name in symbols.txt (run `make split` first);
   new_name must be a C identifier of at most 40 characters, not a C keyword, not starting with
   `_` (SHC prefixes C symbols with `_`), not a name of another address in symbols.txt (names and
   aliases), functions.csv, names_all.json, lib_symbols.csv, data_symbols.csv, name_aliases.csv or
   renamed.csv, not an identifier already used in src/ or include/ (or the SDK headers when
   KATANA_SDK is known), and used once across all input tables.
   A new_name that is already an alias of the SAME address (name_aliases.csv, renamed.csv) is
   promoted: that alias row is dropped.
2. Apply: old_name -> new_name as a whole identifier in the tracked text files of config/, src/,
   include/, tools/experiments/, docs/ and README.md, except the generated config/tu.csv and
   config/tu_joins.csv (rewritten by `make tumap`) and config/renamed.csv. symbols.txt and asm/ are
   rewritten by `make split`. The old name is recorded in config/renamed.csv; tools/split.py
   writes it as an alias of the new primary name in symbols.txt (C may still reference it). For a
   function the split names itself, config/renamed.csv is also where split.py takes the new name.
3. TU ids stay: a TU (config/tu.csv `tu`, file src/<module>/<tu>.c) keeps its id when its head
   function is renamed (tools/tu_map.py keeps the name of a TU whose start is unchanged). Where an
   old name is also a TU id, path-like uses (`/<tu>`, `<tu>.c|.o|.s|.json|...`), `TU <tu>`,
   `<tu> TU`, `translation unit <tu>` and the blocked_by column of config/tu_pending.csv are left
   alone; other prose mentions are renamed (they usually mean the function).
4. Then `make split` and `make tumap` regenerate symbols.txt, asm/, tu.csv and tu_joins.csv
   (skipped with --no-make or when nothing changed). Build and check with `make`.

A row already applied (functions.csv has new_name, renamed.csv has the row) is skipped, but any
leftover old_name in the files above is still rewritten, so a second run is a no-op and a run after
merging a branch that still uses old names fixes them. --dry-run prints the problems and the number
of replacements per file, plus old names found in tracked files outside the rewritten set.
"""
import argparse, csv, io, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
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
TU_EXT = (b'c', b'o', b's', b'd', b'h', b'json', b'islands', b'target', b'base')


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
        self.sym = {}                         # name/alias -> address (symbols.txt)
        self.split_funcs = {}                 # address -> primary name: game functions symbols.txt
                                              # lists that functions.csv lacks (named by split.py)
        for line in open(P('symbols.txt')):
            if line.startswith('#') or not line.strip():
                continue
            f = line.split()
            a = int(f[0], 16)
            if f[2] == 'func' and GAME_TEXT[0] <= a < GAME_TEXT[1] and a not in self.funcs and f[3] != 'crt':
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
    """The subset of `names` that appears as an identifier in the SDK headers (if KATANA_SDK is known)."""
    sdk = os.environ.get('KATANA_SDK')
    if not sdk and os.path.exists(P('config.local.mk')):
        for line in open(P('config.local.mk')):
            m = re.match(r'\s*KATANA_SDK\s*[:?]?=\s*(\S+)', line)
            if m:
                sdk = m.group(1)
    if not sdk or not os.path.isdir(sdk) or not names:
        return set(), False
    pat = re.compile(r'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % '|'.join(map(re.escape, names)))
    found = set()
    for d, _, fs in os.walk(sdk):
        for f in fs:
            if f.lower().endswith('.h'):
                found |= set(pat.findall(open(os.path.join(d, f), encoding='latin-1').read()))
    return found, True


def validate(table_rows, N, files, allow=()):
    problems, todo, done = [], [], []
    seen_addr, seen_new = {}, {}
    applied = {(a, o): n for a, o, n in N.renamed}
    for where, r in table_rows:
        old, new = r.get('old_name', ''), r.get('new_name', '')
        try:
            a = addr(r.get('address', ''))
        except ValueError:
            problems.append('%s: bad address %r' % (where, r.get('address'))); continue
        if not new or new == old:
            continue
        if a in seen_addr:
            problems.append('%s: address 0x%08x already renamed at %s' % (where, a, seen_addr[a])); continue
        seen_addr[a] = where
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
        if f['name'] == new and applied.get((a, old)) == new:
            done.append((a, old, new)); continue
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
        others = N.owner.get(new, set()) - {a}
        if others:
            problems.append('%s: %s is already a symbol of %s' % (where, new, ', '.join(
                '0x%08x' % x if x is not None else '?' for x in sorted(others, key=lambda x: x or 0))))
            continue
        todo.append((a, old, new, where))
    # identifiers already used in C (types, macros, locals, fields) unless the name is an alias of
    # the same address (promotion: C may already reference it)
    cand = {new: (a, where) for a, old, new, where in todo if a not in N.owner.get(new, set())}
    if cand:
        pat = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(re.escape(n.encode()) for n in cand))
        hit = {}
        for f in files:
            if f.startswith(('src/', 'include/')):
                for m in pat.finditer(open(P(f), 'rb').read()):
                    hit.setdefault(m.group(1).decode(), f)
        sdk, _ = sdk_words(list(cand))
        for n in sdk:
            hit.setdefault(n, 'the SDK headers')
        for n in allow:                    # --allow: the existing mention already means this function
            hit.pop(n, None)
        for n, f in sorted(hit.items()):
            problems.append('%s: %s is already an identifier in %s' % (cand[n][1], n, f))
        bad = set(hit)
        todo = [t for t in todo if t[2] not in bad]
    return problems, todo, done


def tu_ids():
    return {r['tu'] for r in rows('config/tu.csv')}


def replacer(mapping, tus, fname):
    pat = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(
        re.escape(k) for k in sorted(mapping, key=len, reverse=True)))
    pending = fname == 'config/tu_pending.csv'

    def protected(m, s):
        if m.group(1) not in tus:
            return False
        i, j = m.start(), m.end()
        if i and s[i - 1:i] == b'/':
            return True
        ext = re.match(rb'\.([A-Za-z]+)(?![A-Za-z0-9_])', s[j:j + 10])
        if ext and ext.group(1) in TU_EXT:
            return True
        if s[max(0, i - 17):i] == b'translation unit ' or s[max(0, i - 3):i] == b'TU ' or \
                s[max(0, i - 4):i] == b'TUs ' or s[j:j + 3] == b' TU':
            return True
        if pending and s[i - 1:i] == b',' and s[j:j + 1] in (b'\n', b'\r', b''):
            return True                    # tu_pending.csv blocked_by (last column) is a TU id
        return False

    def run(s):
        n = 0
        out, last = [], 0
        for m in pat.finditer(s):
            if protected(m, s):
                continue
            out.append(s[last:m.start()]); out.append(mapping[m.group(1)]); last = m.end(); n += 1
        out.append(s[last:])
        return b''.join(out), n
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
    p2, todo, done = validate(table_rows, N, files, a.allow)
    problems += p2
    for p in problems:
        print('PROBLEM ' + p)
    if problems and not a.dry_run:
        print('%d problem(s); nothing changed' % len(problems))
        return 1

    mapping = {old.encode(): new.encode() for _, old, new, *_ in todo + done}
    tus = {t.encode() for t in tu_ids()}
    edits, outside = {}, {}
    if mapping:
        find = re.compile(rb'(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])' % b'|'.join(re.escape(k) for k in mapping))
        for f in files:
            if not os.path.isfile(P(f)):
                continue
            s = open(P(f), 'rb').read()
            if b'\0' in s or not find.search(s):
                continue
            if in_scope(f):
                t, n = replacer(mapping, tus, f)(s)
                if n:
                    edits[f] = (t, n)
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
        keep = []
        for line in open(p, encoding='utf-8').read().splitlines(True):
            if not line.startswith('#'):
                r = next(csv.reader([line]), [])
                if len(r) > 1 and r[1].strip() in drop_alias and r[0] != 'symbol':
                    continue
            keep.append(line)
        open(p, 'w', encoding='utf-8').write(''.join(keep))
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
