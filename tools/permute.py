#!/usr/bin/env python3
"""Automated permuter: random source mutations of one function, scored against the ROM bytes.

    tools/permute.py <function> [--minutes M] [--jobs N] [--also-mutate F] [--score F,...]
                     [--src FILE] [--tag NAME] [--focus REGEX] [--weights a=1,b=0] [--narrow]
    tools/permute.py <function> --minimize build/permute/<tag>/score-000-....c [--also-mutate F]

The target's body (and --also-mutate bodies) are tokenized (tools/cmut.py) and mutated; every
candidate is compiled as the WHOLE TU file (SHC carries register state and pools across functions)
and judged like tools/match.py: score = differing halfwords of the scored functions (MATCH 0,
EQUIV 1, NEAR n) + |size difference| in halfwords. A candidate under which any function that
MATCHes in the baseline stops matching is rejected. Hill climbing with plateau walks and restarts;
N worker processes (nice 10), every compile under a hard timeout. Improvements are written as
whole TU files to build/permute/<tag>/score-<n>-<id>.c (+ .txt: the mutations applied). See
docs/permuter.md.
"""
import argparse, concurrent.futures as cf, difflib, os, random, re, signal, struct, subprocess, sys, \
    tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu as T      # noqa: E402
import match as M   # noqa: E402
import cmut as C    # noqa: E402

TIMEOUT = 90


def _wine(cmd, tries=4):
    """T._wine with a hard timeout: the whole process group of a hung call is killed."""
    r = None
    for k in range(tries):
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                             encoding='latin-1', start_new_session=True)
        try:
            out, err = p.communicate(timeout=TIMEOUT)
        except subprocess.TimeoutExpired:
            try:
                os.killpg(p.pid, signal.SIGKILL)
            except OSError:
                pass
            p.communicate()
            return subprocess.CompletedProcess(cmd, 124, '', 'permute: timeout')
        r = subprocess.CompletedProcess(cmd, p.returncode, out, err)
        if 'wine client error' not in out + err:
            return r
        time.sleep(0.2 * (k + 1))
    return r


T._wine = _wine


def body_span(text, fn):
    """(start, end) of the {...} body of function fn in a C file."""
    b = T._blank(text)
    for name, s, e, stub in T.definitions(text):
        if name != fn:
            continue
        m = re.search(r'\b%s\s*\(' % re.escape(fn), b[s:e])
        i = s + m.end() - 1
        d = 0
        while True:
            if b[i] == '(':
                d += 1
            elif b[i] == ')':
                d -= 1
                if d == 0:
                    break
            i += 1
        k = b.index('{', i)
        d = 0
        j = k
        while True:
            if b[j] == '{':
                d += 1
            elif b[j] == '}':
                d -= 1
                if d == 0:
                    return k, j + 1
            j += 1
    raise KeyError('%s not defined in the file' % fn)


class Setup:
    def __init__(self, cfg):
        self.cfg = cfg
        self.syms, self.tus = T.Symbols(), T.TUs()
        self.rom = T.rom()
        self.tu = self.tus.of_fn[cfg['function']]
        self.src = cfg.get('src') or self.tus.source(self.tu)
        self.text = open(self.src, encoding='latin-1').read()
        self.mutable = cfg['mutable']
        self.scored = cfg['scored']
        self.keep = cfg.get('keep', [])
        self.spans = {f: body_span(self.text, f) for f in self.mutable}

    def assemble(self, bodies, text=None):
        text = text or self.text
        for f in sorted(bodies, key=lambda f: -self.spans[f][0]):
            s, e = self.spans[f]
            text = text[:s] + bodies[f] + text[e:]
        return text


S = None


def winit(cfg):
    global S
    signal.signal(signal.SIGINT, signal.SIG_IGN)
    S = Setup(cfg)


def quick_match(unit, f):
    syms = unit.syms
    if f not in unit.off:
        return False
    start, end = syms.extent(f)
    if end > unit.tu['end'] or f == unit.tu['functions'][-1]:
        end = unit.tu['end']
    want = S.rom[start - T.BASE:end - T.BASE]
    o, oe = unit.extent(f)
    got = bytes(unit.code[o:oe])
    if f == unit.tu['functions'][-1] and len(want) == len(got) + 2 and want[-2:] == b'\0\0' \
            and unit.tu['end'] % 4 == 0:
        want = want[:-2]
    return got == want


def evaluate(bodies, full=False):
    """Compile the TU with these bodies; {'ok', 'score', 'det', 'why'}. full: judge every function."""
    text = S.assemble(bodies)
    with tempfile.TemporaryDirectory(prefix='perm') as wd:
        try:
            elf, _, diag = T.compile_text(text, wd, S.tu['tu'])
        except T.CompileError as e:
            return {'ok': False, 'why': 'compile', 'msg': str(e)[:300]}
    try:
        unit = M.Unit(S.tu, S.src, S.syms, text=text, elf=elf)
    except Exception as e:  # noqa: BLE001
        return {'ok': False, 'why': 'unit %s' % e}
    if full:
        res = {}
        for f in S.tu['functions']:
            v, n, _ = M.judge(unit, f, S.rom, False)
            res[f] = (v, n)
        return {'ok': True, 'all': res}
    broke = [f for f in S.keep if not quick_match(unit, f)]
    if broke:
        return {'ok': False, 'why': 'broke', 'broke': broke}
    score, det = 0, {}
    for f in S.scored:
        v, n, _ = M.judge(unit, f, S.rom, False)
        if v in ('STUB', 'MISSING'):
            return {'ok': False, 'why': 'missing %s' % f}
        start, end = S.syms.extent(f)
        if end > S.tu['end'] or f == S.tu['functions'][-1]:
            end = S.tu['end']
        o, oe = unit.extent(f)
        dsz = abs((oe - o) - (end - start)) // 2
        if f == S.tu['functions'][-1] and (oe - o) + 2 == end - start:
            dsz = 0
        s = (0 if v == 'MATCH' else 1 if v == 'EQUIV' else n) + dsz
        score += s
        det[f] = '%s%s%s' % (v, ' %d' % n if v == 'NEAR' else '', ' size%+d' % ((oe - o) - (end - start)) if dsz else '')
    return {'ok': True, 'score': score, 'det': det}


# ------------------------------------------------------------------ search

class Cand:
    __slots__ = ('toks', 'score', 'muts', 'id', 'det', 't')

    def __init__(self, toks, score, muts, cid, det=None):
        self.toks, self.score, self.muts, self.id, self.det = toks, score, muts, cid, det
        self.t = time.time()


def ckey(toks):
    return '\n'.join(C.key(toks[f]) for f in sorted(toks))


def mark_focus(body, rx, around):
    tk = C.tokenize(body)
    if not rx:
        return tk
    lines = body.split('\n')
    hit = set()
    for i, l in enumerate(lines):
        if re.search(rx, l):
            hit.update(range(i - around, i + around + 1))
    off = 0
    for t in tk:
        off += len(t.ws)
        ln = body.count('\n', 0, off)
        t.f = ln in hit
        off += len(t.t)
    return tk


def parse_weights(s):
    w = dict(C.DEFAULT_WEIGHTS)
    if s:
        for kv in s.split(','):
            k, v = kv.split('=')
            if k not in w:
                raise SystemExit('unknown mutation %s (have: %s)' % (k, ' '.join(sorted(w))))
            w[k] = float(v)
    return w


def log(fh, msg):
    line = '[%s] %s' % (time.strftime('%H:%M:%S'), msg)
    print(line, flush=True)
    fh.write(line + '\n')
    fh.flush()


def write_cand(outdir, setup, c, t0, seed, tag='score'):
    bodies = {f: C.render(c.toks[f]) for f in c.toks}
    path = os.path.join(outdir, '%s-%03d-%06d.c' % (tag, c.score, c.id))
    with open(path, 'w', encoding='latin-1') as fh:
        fh.write(setup.assemble(bodies))
    with open(path[:-2] + '.txt', 'w') as fh:
        fh.write('score %d  %s\nid %d  found after %.1f s  seed %d\nmutations (in order, from the original):\n'
                 % (c.score, c.det, c.id, c.t - t0, seed))
        for m in c.muts:
            fh.write('  %s\n' % m)
    return path


def search(a, setup, cfg, base_toks, weights, outdir, fh):
    seed = a.seed if a.seed is not None else random.randrange(1 << 30)
    rng = random.Random(seed)
    log(fh, 'seed %d, %d jobs, %.1f min, mutable %s, scored %s, keep %d MATCH functions'
        % (seed, a.jobs, a.minutes, ','.join(setup.mutable), ','.join(setup.scored), len(setup.keep)))
    mut = C.Mutator(rng, {'focus': bool(a.focus), 'narrow': a.narrow,
                         'cast_types': a.cast_types.split(',') if a.cast_types else None})
    t0 = time.time()
    deadline = t0 + a.minutes * 60
    ex = cf.ProcessPoolExecutor(a.jobs, initializer=winit, initargs=(cfg,))
    stop = {'flag': False}

    def onsig(signum, frame):
        stop['flag'] = True
    signal.signal(signal.SIGTERM, onsig)
    signal.signal(signal.SIGINT, onsig)

    # baseline through the pool (also warms the workers)
    orig_bodies = {f: C.render(base_toks[f]) for f in base_toks}
    r = ex.submit(evaluate, orig_bodies).result()
    if not r['ok']:
        log(fh, 'baseline fails: %s' % r)
        ex.shutdown(cancel_futures=True)
        return None
    orig = Cand(base_toks, r['score'], [], 0, r['det'])
    log(fh, 'baseline score %d %s' % (orig.score, r['det']))
    seen = {ckey(base_toks): orig.score}
    pool = [orig]            # candidates kept as parents
    best = orig
    plateau = [orig]
    nid = 1
    stats = {'eval': 0, 'compile': 0, 'broke': 0, 'other': 0, 'dup': 0, 'nomut': 0}
    zeros = []
    zero_deadline = None
    last_status = time.time()
    last_improve = time.time()
    inflight = {}
    mfns = list(setup.mutable)
    mw = [a.target_weight] + [1.0] * (len(mfns) - 1)

    def choose_parent():
        r = rng.random()
        if r < 0.5:
            return rng.choice(plateau[-60:])
        if r < 0.8:
            top = sorted(pool, key=lambda c: (c.score, -c.t))[:40]
            return rng.choice(top)
        if r < 0.9:
            return best
        return orig

    def make_child():
        nonlocal nid
        for _ in range(30):
            p = choose_parent()
            toks = dict(p.toks)
            muts = list(p.muts)
            k = rng.choices([1, 2, 3, 4], [55, 25, 12, 8])[0]
            ok = False
            for _ in range(k):
                f = rng.choices(mfns, mw)[0] if len(mfns) > 1 else mfns[0]
                r = C.mutate(mut, toks[f], weights)
                if r is None:
                    continue
                toks[f] = r[0]
                muts.append('%s: %s' % (f, r[1]) if len(mfns) > 1 else r[1])
                ok = True
            if not ok:
                stats['nomut'] += 1
                continue
            kk = ckey(toks)
            if kk in seen:
                stats['dup'] += 1
                continue
            seen[kk] = None
            c = Cand(toks, None, muts, nid)
            nid += 1
            return c, kk
        return None, None

    try:
        while not stop['flag']:
            now = time.time()
            if now > deadline or (zero_deadline and now > zero_deadline):
                break
            if a.stall and now - last_improve > a.stall * 60:
                log(fh, 'stalled %.0f min, stopping' % a.stall)
                break
            while len(inflight) < a.jobs * 2:
                c, kk = make_child()
                if c is None:
                    break
                fut = ex.submit(evaluate, {f: C.render(c.toks[f]) for f in c.toks})
                inflight[fut] = (c, kk)
            if not inflight:
                log(fh, 'no new candidates can be generated')
                break
            done, _ = cf.wait(list(inflight), timeout=5, return_when=cf.FIRST_COMPLETED)
            for fut in done:
                c, kk = inflight.pop(fut)
                stats['eval'] += 1
                try:
                    r = fut.result()
                except Exception as e:  # noqa: BLE001
                    stats['other'] += 1
                    log(fh, 'worker error %s' % e)
                    continue
                if not r['ok']:
                    w = r['why']
                    stats['compile' if w == 'compile' else 'broke' if w == 'broke' else 'other'] += 1
                    continue
                c.score, c.det = r['score'], r['det']
                c.t = time.time()
                seen[kk] = c.score
                if c.score < best.score:
                    best = c
                    plateau = [c]
                    last_improve = time.time()
                    p = write_cand(outdir, setup, c, t0, seed)
                    log(fh, 'NEW BEST %d %s after %.0f s (%d evals): %s  -> %s' % (
                        c.score, c.det, c.t - t0, stats['eval'], '; '.join(c.muts), os.path.relpath(p, T.ROOT)))
                elif c.score == best.score:
                    plateau.append(c)
                    if len(plateau) > 400:
                        plateau = plateau[-200:]
                if c.score <= best.score + a.slack:
                    pool.append(c)
                    if len(pool) > 600:
                        pool.sort(key=lambda x: (x.score, -x.t))
                        pool = pool[:300]
                if c.score == 0:
                    if zero_deadline is None:
                        zero_deadline = time.time() + a.after_zero * 60
                    if len(zeros) < 30:
                        zeros.append(c)
                        if c is not best:
                            write_cand(outdir, setup, c, t0, seed, tag='zero')
            if time.time() - last_status > 60:
                last_status = time.time()
                el = time.time() - t0
                log(fh, 'status %.1f min: best %d, plateau %d, pool %d, %s, %.1f eval/s' % (
                    el / 60, best.score, len(plateau), len(pool),
                    ' '.join('%s %d' % kv for kv in stats.items()), stats['eval'] / max(el, 1)))
    finally:
        for fut in inflight:
            fut.cancel()
        ex.shutdown(wait=True, cancel_futures=True)
    el = time.time() - t0
    log(fh, 'done after %.1f min: best %d %s (baseline %d), %d evals, %d zero-score candidates' % (
        el / 60, best.score, best.det, orig.score, stats['eval'], len(zeros)))
    return best


# ------------------------------------------------------------------ minimisation

def minimize(a, setup, cfg, base_toks, outdir, fh):
    text = open(a.minimize, encoding='latin-1').read()
    cur = {}
    for f in setup.mutable:
        s, e = body_span(text, f)
        cur[f] = C.tokenize(text[s:e])
    ex = cf.ProcessPoolExecutor(a.jobs, initializer=winit, initargs=(cfg,))
    try:
        r0 = ex.submit(evaluate, {f: C.render(cur[f]) for f in cur}).result()
        if not r0['ok']:
            log(fh, 'candidate fails: %s' % r0)
            return
        goal = r0['score']
        log(fh, 'minimising %s: score %d %s' % (a.minimize, goal, r0['det']))

        def hunks():
            out = []
            for f in setup.mutable:
                A = [t.t for t in base_toks[f]]
                B = [t.t for t in cur[f]]
                for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
                    if op != 'equal':
                        out.append((f, i1, i2, j1, j2))
            return out

        def reverted(hs):
            t = dict(cur)
            for h in sorted(hs, key=lambda h: -h[3]):     # right to left within a function
                f, i1, i2, j1, j2 = h
                t[f] = t[f][:j1] + list(base_toks[f][i1:i2]) + t[f][j2:]
            return t

        def size(hs):
            return sum((h[2] - h[1]) + (h[4] - h[3]) for h in hs)
        while True:
            hs = hunks()
            if not hs:
                break
            ok = []
            # single hunks first, then pairs (a wrapper's open and close are two hunks)
            for group in ([[h] for h in hs], [[h, g] for i, h in enumerate(hs) for g in hs[i + 1:]],
                          [hs[i:i + 3] for i in range(len(hs) - 2)], [hs[i:i + 4] for i in range(len(hs) - 3)]):
                futs = [(g, ex.submit(evaluate, {f: C.render(t[f]) for f in t}))
                        for g in group for t in [reverted(g)]]
                for g, fu in futs:
                    r = fu.result()
                    if r['ok'] and r['score'] <= goal:
                        ok.append(g)
                if ok:
                    break
            if not ok:
                break
            g = max(ok, key=size)
            cur = reverted(g)
            log(fh, 'reverted %s (%d hunks left)' % (g, len(hunks())))
        rf = ex.submit(evaluate, {f: C.render(cur[f]) for f in cur}, True).result()
    finally:
        ex.shutdown(wait=True, cancel_futures=True)
    path = os.path.join(outdir, 'minimal-%s' % os.path.basename(a.minimize))
    with open(path, 'w', encoding='latin-1') as fh2:
        fh2.write(setup.assemble({f: C.render(cur[f]) for f in cur}))
    log(fh, 'minimal candidate -> %s' % os.path.relpath(path, T.ROOT))
    for f in setup.mutable:
        A = [t.t for t in base_toks[f]]
        B = [t.t for t in cur[f]]
        for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
            if op != 'equal':
                log(fh, '%s: ... %s [-%s-] [+%s+] %s ...' % (
                    f, ' '.join(A[max(0, i1 - 8):i1]), ' '.join(A[i1:i2]), ' '.join(B[j1:j2]),
                    ' '.join(A[i2:i2 + 8])))
    if rf.get('ok'):
        base = cfg['baseline_all']
        for f, (v, n) in rf['all'].items():
            b = base.get(f)
            if tuple(b) != (v, n):
                log(fh, 'whole file: %-28s %s %s -> %s %s' % (f, b[0], b[1], v, n))
        log(fh, 'whole file: %d MATCH (baseline %d)' % (
            sum(1 for v, n in rf['all'].values() if v == 'MATCH'),
            sum(1 for v, n in base.values() if v == 'MATCH')))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('function')
    ap.add_argument('--src', help='TU file to start from instead of src/<module>/<tu>.c')
    ap.add_argument('--also-mutate', default='', help='comma list of other functions of the file to mutate')
    ap.add_argument('--score', default='', help='comma list of functions to score (default: the target)')
    ap.add_argument('--minutes', type=float, default=20)
    ap.add_argument('--stall', type=float, default=0, help='stop after this many minutes without improvement')
    ap.add_argument('--after-zero', type=float, default=1.5, help='minutes to keep collecting 0-score variants')
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--seed', type=int)
    ap.add_argument('--tag', help='output dir name under build/permute (default: the function)')
    ap.add_argument('--focus', help='regex: mutate mostly near lines of the body matching it')
    ap.add_argument('--focus-lines', type=int, default=2)
    ap.add_argument('--weights', help='mutation weights, e.g. cast=1,register=1 (names: tools/cmut.py)')
    ap.add_argument('--narrow', action='store_true', help='also retype locals among short/char types')
    ap.add_argument('--temp-types', help='comma list of types for introduced temporaries')
    ap.add_argument('--cast-types', help='comma list of cast types')
    ap.add_argument('--target-weight', type=float, default=1.0, help='mutation share of the target vs --also-mutate')
    ap.add_argument('--slack', type=int, default=3, help='keep parents up to best+slack')
    ap.add_argument('--minimize', help='minimise this candidate TU file instead of searching')
    ap.add_argument('--nice', type=int, default=10)
    a = ap.parse_args()
    os.nice(a.nice)
    also = [f for f in a.also_mutate.split(',') if f]
    cfg = {'function': a.function, 'src': os.path.abspath(a.src) if a.src else None,
           'mutable': [a.function] + also,
           'scored': [f for f in a.score.split(',') if f] or [a.function]}
    global S
    S = Setup(cfg)
    setup = S
    C.load_typedefs(C.header_paths(setup.text, T.include_dirs()) + [setup.src])
    outdir = os.path.join(T.ROOT, 'build', 'permute', a.tag or a.function)
    os.makedirs(outdir, exist_ok=True)
    fh = open(os.path.join(outdir, 'log.txt'), 'a')
    log(fh, 'permute %s' % ' '.join(sys.argv[1:]))
    # baseline: every function judged once, MATCH set = the hard constraint
    full = evaluate({}, True)
    if not full['ok']:
        log(fh, 'original file does not compile: %s' % full)
        sys.exit(2)
    cfg['baseline_all'] = full['all']
    cfg['keep'] = [f for f, (v, n) in full['all'].items() if v == 'MATCH']
    setup.keep = cfg['keep']
    log(fh, 'baseline: %d of %d functions MATCH; targets %s' % (
        len(cfg['keep']), len(full['all']), ', '.join('%s %s %s' % (f, *full['all'][f]) for f in cfg['scored'])))
    if a.temp_types:
        C.TEMP_TYPES[:] = a.temp_types.split(',')
    base_toks = {}
    for f in setup.mutable:
        s, e = setup.spans[f]
        base_toks[f] = mark_focus(setup.text[s:e], a.focus, a.focus_lines)
        C.Body(base_toks[f])     # parse check
    if a.minimize:
        minimize(a, setup, cfg, base_toks, outdir, fh)
        return
    weights = parse_weights(a.weights)
    best = search(a, setup, cfg, base_toks, weights, outdir, fh)
    sys.exit(0 if best is not None and best.score == 0 else 1)


if __name__ == '__main__':
    main()
