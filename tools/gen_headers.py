#!/usr/bin/env python3
"""Generate include/*.h struct layouts, include/functions.h, config/data_symbols.csv and
docs/structs.md from build/access.json (tools/access_scan.py), the Ghidra pseudo-C of the old
decompilation (function signatures only) and the semantic tables below.

Field widths/signedness come from the asm accesses:
  mov.b/mov.w/mov.l -> 1/2/4 bytes; a load followed by extu.b/extu.w -> unsigned, a load
  without -> signed (SH-4 mov.b/mov.w sign-extend); store-only 1/2-byte fields -> sign unknown
  (emitted signed, marked 'sign?'); fmov.s -> f32; a loaded value later used as a base address
  -> pointer; fmov with dr registers (fschg, 8-byte) -> two f32 words.
Semantic names come only from NOTES.md / the Rust rebuild (confidence a) or from the named
Ghidra function they were read off (confidence c).  Everything else is width-only (b) and named
f_XXX; bytes that no instruction touches are unk_XXX padding.

  python3 tools/gen_headers.py            (needs build/access.json and baserom/1ST_READ.BIN)
"""
import csv, json, os, re, struct, sys
from collections import defaultdict, Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA = os.environ.get('DESPIRIA_GHIDRA', '/mnt/tforce/despiria/despiria/decomp/despiria-decomp/game')
BASE = 0x8C010000

acc = json.load(open(os.path.join(ROOT, 'build', 'access.json')))
ACCESS = acc['access']
ROM = open(os.path.join(ROOT, 'baserom', '1ST_READ.BIN'), 'rb').read()

SYMS = {}
SYMKIND = {}
ADDR2SYM = {}
for line in open(os.path.join(ROOT, 'symbols.txt')):
    if line.startswith('#') or not line.strip():
        continue
    p = line.split()
    SYMS[p[1]] = int(p[0], 16); SYMKIND[p[1]] = p[2]; ADDR2SYM[int(p[0], 16)] = p[1]

def rom_u32(a):
    return struct.unpack_from('<I', ROM, a - BASE)[0]

# ---------------------------------------------------------------- task functions
def task_functions():
    tf = set()
    for f, callee, args in acc['calls']:
        if callee == 'task_create':
            for a in args[2:4]:
                if isinstance(a, str) and a in SYMS:
                    tf.add(a)
    edges = defaultdict(set)
    for key, off, val, func in acc['stores_sym']:
        if off in (0x10, 0x14) and val in SYMS and SYMKIND.get(val) == 'func':
            tf.add(val)
            if key == 'arg:%s:0' % func:
                edges[func].add(val)
    for s in SYMS:
        if SYMKIND[s] == 'func' and re.search(r'_st_|_update$|_destroy$', s) and SYMS[s] < 0x8C078466:
            tf.add(s)
    return tf, edges

TASKFN, EDGES = task_functions()

def closure(start):
    seen, todo = set(), [start]
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        todo.extend(EDGES.get(f, ()))
    return seen

def cmd_table(addr, n):
    out = []
    for i in range(n):
        v = rom_u32(addr + 4 * i)
        if v in ADDR2SYM and SYMKIND[ADDR2SYM[v]] == 'func':
            out.append(ADDR2SYM[v])
    return out

SC_HANDLERS = set(cmd_table(0x8C08BBA4, 0x270 // 4)) | set(cmd_table(0x8C08C0C4, 0x180 // 4))

# ---------------------------------------------------------------- struct specs
def argk(fns, i=0):
    return set('arg:%s:%d' % (f, i) for f in fns)

def workk(fns):
    return set('*(arg:%s:0+0x40)' % f for f in fns)

T = 'a'   # semantics from NOTES.md / Rust rebuild
C = 'c'   # semantics read off the named Ghidra function given in the note

STRUCTS = [
 dict(name='Task', size=0x60, header='task.h', keys=argk(TASKFN) | {'*(abs+0x8c08c408)', '*(*(abs+0x8c08c408)+0x0)'},
      evidence='NOTES.md task table; sys.c task_create (header 0x60, work at +0x60); asm accesses through arg0 of %d task functions' % len(TASKFN),
      names={0x00: ('next', 'struct Task *', T), 0x04: ('priority', 's32', T), 0x08: ('kill', 's32', T),
             0x0C: ('layer', 's32', T), 0x10: ('update', 'TaskFunc', T), 0x14: ('destroy', 'TaskFunc', T),
             0x18: ('pos', 'Vec3f', T), 0x24: ('rot', 'Vec3f', T), 0x30: ('scale', 'Vec3f', T),  # named fields: letterbox_update's += codegen
             0x40: ('work', 'void *', T), 0x44: ('user_ptr', 'void *', T), 0x48: ('user_int', 's32', T),
             0x4C: ('obj', 'void *', T), 0x50: ('f_50', 's32', C, 'cleared by task_create'),
             0x54: ('tail', 'struct Task *', C, 'list head only: last task (task_create writes head+0x54)')}),
 dict(name='PadState', size=0x5C, header='pad.h', arrays=[(0x8C2EF550, 0x5C, 2)], keys={'*(abs+0x8c2ef608)'},
      evidence='pad.c pad_init/pad_read_port (2 ports, stride 0x5C at 8C2EF550); NOTES.md Pad',
      names={0x00: ('flags', 'u32', C, 'bit 2 = input suspended (pad_064f0c), bit 1 = analog stick as d-pad (pad_read_port)'),
             0x04: ('held', 'u32', T), 0x0C: ('pressed', 'u32', T), 0x14: ('repeat', 'u32', T),
             0x38: ('mask', 'u32', C, 'ANDed into the button words; -1 at init'),
             0x32: ('f_032', 'u16', C, 'compared with f_030 unsigned without extu (pad_read_port)'),
             0x48: ('saved', 'PadSaved', C, 'copy of +0x04..+0x14 while suspended (pad_064f0c); named fields, not an array: the ROM stores through `mov #72,r0; mov.l rN,@(r0,rB)` (pad_064f0c, pad_read_port)')}),
 dict(name='FileRequest', size=0x70, header='file.h', arrays=[(0x8C2EF628, 0x70, 32)],
      evidence='NOTES.md (ring of 32 at 8C2EF628); file.c file_load_name/file_load_afs/file_open',
      names={0x00: ('handle', 'void *', C, 'GD file handle (file_open)'), 0x08: ('state', 's32', C, '1 queued, 3 done (file_load_done)'),
             0x0C: ('afs', 's32', C, 'AFS index (file_load_afs arg 0)'), 0x10: ('name', 'char[32]', C, 'file name (file_load_name strcpy)'),
             0x30: ('entry', 's32', C, 'AFS entry (file_load_afs arg 1)'), 0x34: ('buffer', 'void *', C), 0x38: ('dest', 'void *', C, 'arg 2'),
             0x3C: ('data', 'void *', C, 'file_load_get_ptr'), 0x40: ('size', 's32', C), 0x44: ('size_aligned', 's32', C), 0x48: ('sectors', 's32', C),
             0x4C: ('param', 's32', C, 'arg 4'), 0x60: ('is_afs', 's32', C), 0x64: ('packed', 's32', C, '1 for AFS 3/7 or a matching extension')}),
 dict(name='TexSlot', size=0x28, header='slots.h', arrays=[(0x8C17A600, 0x28, 59)],
      evidence='NOTES.md (59 texture slots at 8C17A600); stride 0x28 from gfx.c', names={}),
 dict(name='ModelSlot', size=0x108, header='slots.h', arrays=[(0x8C6F3628, 0x108, 15)],
      evidence='NOTES.md (15 model slots); stride 0x108 base 8C6F3628 from Ghidra index expressions', names={}),
 dict(name='ScriptCtx', size=0x4CC, header='script.h',
      keys=argk(SC_HANDLERS | {'script_run', 'script_battle_hook'}) | {'*(abs+0x8c38650c)'} | workk({'battle_ai_update', 'battle_ai_destroy'}),
      evidence='NOTES.md (0x4CC, 5 contexts; pointers at 8C38650C); arg0 of the %d command handlers in the tables at 8C08BBA4/8C08C0C4, script_run' % len(SC_HANDLERS),
      names={0x20: ('var', 's32[10]', T, 'v0..v9, v9 = command result'), 0x164: ('flags', 'u32', T, 'bit0 wait, bit1 yield'),
             0x374: ('cmd_step', 's32', T, 'per-command step counter (sc_synthesis_menu)'), 0x3FC: ('slot_pos', 's16[2]', T, 'set_slot_pos pair, 1/256 of the map')}),
 dict(name='PosHotspot', size=0x30, header='field.h', keys={'arg:field_hotspot_test:0'}, keyoff=-2,
      evidence='NOTES.md (0x30 records of *.POS); Rust story.rs Spot parse (u16 count, then label[40], x,y,w,h s16)',
      names={0x00: ('label', 'u8[40]', T), 0x28: ('x', 's16', T), 0x2A: ('y', 's16', T), 0x2C: ('w', 's16', T), 0x2E: ('h', 's16', T)}),
 dict(name='FieldWork', size=0x6C, header='field.h', keys={'*(*(abs+0x8c2edf6c)+0x40)'} | workk(closure('field_st_load_panorama') | {'field_find_hotspot', 'field_st_idle', 'field_st_main'}),
      evidence='field_create: task_create(0, 0x6C, field_st_load_panorama, field_destroy); task pointer at 8C2EDF6C',
      names={0x08: ('pos_data', 'void *', C, 'POS table (field_find_hotspot -> field_hotspot_test arg 0)')}),
 dict(name='BattleUnit', size=0x194, header='battle.h',
      arrays=[(0x8C2EBCEC, 0x194, 6), (0x8C2EC850, 0x194, 6), (0x8C2ED1C8, 0x194, 6)],
      keys={'*(arg:battle_enemy_model_update:0+0x44)'},
      evidence='NOTES.md (6 x 0x194 at 8C2EBCEC); Rust battle.rs / docs/battle_scene.md (reserve arrays 8C2EC850, 8C2ED1C8)',
      names={0x04: ('hp', 's16', T), 0x06: ('mp', 's16', T), 0x08: ('hp_max', 's16', T), 0x0A: ('mp_max', 's16', T),
             0x1E: ('atk', 's16', T, 'effective'), 0x20: ('def', 's16', T, 'effective'), 0x22: ('spd', 's16', T, 'effective'),
             0x24: ('anim_speed', 'f32', T), 0x28: ('bleed_turns', 's16', T), 0x2A: ('confuse_turns', 's16', T),
             0x2C: ('stun_turns', 's16', T), 0x2E: ('swap_seal_turns', 's16', T), 0x38: ('phase', 's32', T), 0x3C: ('state', 's32', T),
             0x40: ('pending_hit', 's16', T), 0x42: ('pending_kind', 's16', T), 0x44: ('heal_amount', 's16', T), 0x48: ('hit_damage', 's16', T),
             0x4A: ('delta_atk', 's16', C, 'battle_034fd8 (battle core C)'), 0x4C: ('delta_def', 's16', C), 0x4E: ('delta_spd', 's16', C),
             0x50: ('crit_rate', 's16', T), 0x52: ('delta_052', 's16', C), 0x54: ('delta_054', 's16', C), 0x56: ('action_id', 's16', T),
             0x74: ('name', 'char[17]', C, 'unit name (memcpy 18 bytes from MindDef, battle_030020)'),
             0xA0: ('mind_model', 's16[2]', C, 'field Minds\' model ids (battle_load_party)'),
             0xA4: ('roster_model', 's16[6]', C, 'Memory roster model ids (battle_load_party)'),
             0x58: ('hit_timer', 'f32', T), 0x5C: ('hit_step', 'f32', T), 0x60: ('action_timer', 'f32', T), 0x64: ('action_step', 'f32', T),
             0x90: ('guarding', 's16', T), 0x92: ('rank', 's16', T), 0x98: ('status', 'u32', T), 0xB0: ('abilities', 's16[5]', T),
             0xBC: ('element', 's16', T), 0xC2: ('index', 's16', T), 0xC4: ('pos_slot', 's16', T), 0xC6: ('poison_dose', 's16', T),
             0xCE: ('swap_slot', 's16', C, 'battle_036058 / battle_03936a (battle core C)'), 0xD0: ('f_0D0', 's16', C),
             0xD2: ('swap_mind', 's16', C), 0xD4: ('f_0D4', 's16', C), 0xD8: ('exp', 's32', T), 0xDC: ('money', 's32', T),
             0xE4: ('f_0E4', 's16', C, 'st 2 (battle_030020)'), 0xE6: ('mood', 's16', T),
             0x106: ('stat_resist', 's16', T), 0x108: ('sealed_ability', 's16', T), 0x10C: ('hud_alpha', 's16', T), 0x110: ('hud_t', 'f32', T),
             0x114: ('icon_x', 's16', T), 0x116: ('icon_y', 's16', T), 0x11A: ('hit_delay', 's16', T), 0x120: ('cheer', 's16', T),
             0x124: ('tint', 'f32[3]', T), 0x130: ('tint_class', 's32', T),
             0x134: ('icon_a', 'f32[9]', C, 'status icon alphas (battle_icons_*, linked C)'),
             0x158: ('icon_on', 'char[9]', C, 'status icons shown, -1 = off (battle_icons_*, linked C; NOTES.md: status_anim)'),
             0x164: ('no_guard', 's16', T),
             0x166: ('rage', 's16', T), 0x168: ('power_down', 's16', T), 0x16A: ('morale_mark', 's16', T), 0x16C: ('redirect', 's16', T),
             0x178: ('mp_drain', 'f32', T), 0x17C: ('mp_drain_step', 'f32', T), 0x180: ('hit_se', 's16', T), 0x182: ('death_se', 's16[2]', T),
             0x188: ('lunge', 'f32', T),
             0x190: ('f_190', 's32', C, 'enemy AI task (battle_ai_create; a Task * cast at each use in the battle files)')},
      notes=['One layout for every battle file (map pass 4): battle_lights_setup.c (linked) uses this struct.',
             'Divergent local copy still in src/battle/battle_03c480.c (owned by a worker, not changed): 0x04A',
             '`s16 stat_delta[3]` and 0x0CE `s16 action_param[4]` as arrays (here three/four named fields: the',
             'battle file needs named members, `&u->swap_mind` is one constant and `mov #74,r0; mov.w` stores',
             'delta_atk; 03c480 indexes only with constants, so the named form is expected to compile the same --',
             'untested), 0x0A0/0x0A4 named `active`/`roster` (same arrays as `mind_model`/`roster_model`),',
             '0x052..0x055 `unk_052[4]`, 0x074 `unk_074[17]`, 0x0E4 `unk_0E4[2]`, 0x134/0x158 the old',
             '`unk_134[36]` / `s16 status_anim`, 0x190 `s32 f_190` like the header (all battle files cast it to `Task *`). If a file',
             'ever needs the array shape, add a second typedef of identical layout next to this one (C89/SHC',
             'have no anonymous unions) and assert both in tools/check_headers.py.']),
 dict(name='BattleWork', size=0x320, header='battle.h', keys={'*(abs+0x8c2ebce8)'},
      evidence='battle_work_alloc: task_create(4, 0x320, 0, 0); work pointer stored at 8C2EBCE8',
      names={0x000: ('entries', 's32[200]', C, '100 x 8-byte {s32 id, key} list: idx*8 + base (battle.c), party_get_member / util_073b74 sort buffer')}),
 dict(name='MindRecord', size=0x3E, header='gamedata.h', arrays=[(0x8C2EE086, 0x3E, 66)],
      evidence='decomp-notes-synth.md 0.1 (66 x 0x3E at 8C2EE086)',
      names={0x00: ('id', 's16', T), 0x02: ('atk', 's16', T), 0x04: ('def', 's16', T), 0x06: ('spd', 's16', T), 0x08: ('hp_max', 's16', T),
             0x0A: ('hp', 's16', T), 0x0C: ('mp_max', 's16', T), 0x0E: ('mp', 's16', T), 0x10: ('resist', 's16[2]', T),
             0x14: ('abilities', 's16[5]', T), 0x1E: ('genes', 's16[12]', T), 0x36: ('m46', 's16', T, 'minddata +0x46'),
             0x38: ('element', 's16', T), 0x3A: ('dead', 's16', T), 0x3C: ('rank', 's8', T, 'signed: mov.b with no extu.b in menu_058dd4 (13 - rank)')}),
 dict(name='MenuWork', size=0xBF0, header='menu.h', keys={'*(abs+0x8c2ef524)'} | workk(closure('menu_05d284')),
      evidence='menu_create: task_create(0, 0xBF0, menu_05d284, menu_059268); pointer 8C2EF524',
      names={0xBE4: ('cur_fn', 'TaskFunc', T, 'HANDOFF: current update fn'), 0xBE8: ('next_fn', 'TaskFunc', T)}),
 dict(name='Menu2Work', size=0x9E8, header='menu.h', keys={'*(abs+0x8c2ef53c)'} | workk(closure('menu2_0615b8')),
      evidence='menu2_060750: task_create(0, 0x9E8, menu2_0615b8, menu2_0607e0); pointer 8C2EF53C', names={}),
 dict(name='ShopWork', size=0x93C, header='menu.h', keys={'*(abs+0x8c2ef514)'} | workk(closure('shop_04e9e4')),
      evidence='shop_create: task_create(0, 0x93C, shop_04e9e4, 0); pointer 8C2EF514', names={}),
 dict(name='SynthWork', size=0xA78, header='menu.h', keys={'*(abs+0x8c2ef51c)'} | workk(closure('synth_update')),
      evidence='decomp-notes-synth.md 0.4; synth_create: task_create(0, 0xA78, synth_update, 0); pointer 8C2EF51C',
      names={0x000: ('bank', 's32[134]', T, '67 x {s32 slot, f32 sort key}, ended by {-1, -1.0}'), 0x8C0: ('cursor', 's32[8]', T), 0x8E0: ('cursor_target', 's32[8]', T), 0x904: ('bank_count', 's32', T),
             0x920: ('load_handle', 's32[3]', T), 0x934: ('mind_model_task', 'void *', T), 0x938: ('return_state', 's32', T),
             0x940: ('genes_edit', 's32[12]', T), 0x970: ('genes_orig', 's32[12]', T), 0x9A0: ('cells', 's16[12]', T),
             0x9BC: ('changed_mask', 's32', T), 0x9C0: ('slot', 's32', T), 0x9C4: ('old_slot', 's32', T), 0x9C8: ('new_slot', 's32', T),
             0x9CC: ('new_ability_count', 's32', T), 0x9E4: ('cost', 's32', T), 0x9E8: ('side_view', 's32', T),
             0x9EC: ('stat_delta', 's16[5]', T), 0x9FA: ('new_stats', 's16[7]', T), 0xA08: ('result_id', 's32', T),
             0xA0C: ('enhance_t', 'f32', T), 0xA10: ('anim_step', 's32', T), 0xA14: ('special', 's32', T),
             0xA18: ('ring_anim', 'f32', T), 0xA1C: ('menu_anim', 'f32', T), 0xA20: ('side_anim', 'f32', T),
             0xA24: ('obj_tasks', 'void *[14]', T), 0xA5C: ('trans_fn', 'TaskFunc[2]', T), 0xA70: ('sort_mode', 's32', T),
             0xA74: ('sort_label_frames', 's32', T)}),
]

# ---------------------------------------------------------------- collect accesses per struct
TYPESZ = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4, 'Vec3f': 12, 'PadSaved': 20}

def ctype_size(t):
    m = re.match(r'^(.*?)\[(\d+)\]$', t)
    base, n = (m.group(1), int(m.group(2))) if m else (t, 1)
    if base.endswith('*') or base in ('TaskFunc',):
        return 4 * n
    return TYPESZ[base] * n

def collect(spec):
    offs = defaultdict(lambda: {'w': Counter(), 'f': 0, 'x': 0, 'ld': 0, 'st': 0, 'p': 0, 'funcs': set()})
    keys = spec.get('keys', set())
    ko = spec.get('keyoff', 0)
    outside = 0
    for key, off, w, kind, op, flags, func, n in ACCESS:
        o = None
        if key == 'abs':
            for base, stride, cnt in spec.get('arrays', []):
                if base <= off < base + stride * cnt:
                    o = (off - base) % stride
                    break
        elif key in keys:
            o = off + ko
        if o is None:
            continue
        if o < 0 or o + w > spec['size']:
            outside += 1
            continue
        e = offs[o]
        e['w'][w] += n
        e[op] += n
        if kind == 'f':
            e['f'] += n
        if 'x' in flags:
            e['x'] += 1
        if 'p' in flags:
            e['p'] += 1
        e['funcs'].add(func)
    return offs, outside

def auto_type(o, w, e):
    if w == 8:
        return 'f32[2]' if e['f'] else 'u32[2]', '8-byte access'
    if w == 4:
        if e['f'] and e['f'] >= sum(e['w'].values()) / 2.0:
            return 'f32', ''
        if e['p']:
            return 'void *', ''
        return 's32', ''
    sign_known = e['ld'] > 0
    if e['x']:
        return ('u8' if w == 1 else 'u16'), ''
    return ('s8' if w == 1 else 's16'), ('' if sign_known else 'sign?')

def build(spec):
    offs, outside = collect(spec)
    size = spec['size']
    names = spec.get('names', {})
    covered = {}
    for o, v in names.items():
        covered[o] = v
    fields = []  # (off, size, ctype, name, conf, note)
    sem_spans = sorted((o, ctype_size(v[1])) for o, v in names.items())
    def in_sem(o):
        for so, sz in sem_spans:
            if so <= o < so + sz:
                return so
        return None
    accessed = sorted(offs)
    # automatic fields
    auto = {}
    for i, o in enumerate(accessed):
        if in_sem(o) is not None:
            continue
        nxt = size
        for o2 in accessed[i + 1:]:
            if o2 > o:
                nxt = o2; break
        for so, sz in sem_spans:
            if so > o:
                nxt = min(nxt, so); break
        e = offs[o]
        ws = sorted(e['w'], key=lambda w: (-e['w'][w], -w))
        best = None
        for w in sorted(e['w'], reverse=True):
            if o % min(w, 4) == 0 and o + w <= nxt:
                best = w; break
        if best is None:
            best = 1 if o + 1 <= nxt else None
            if best is None:
                continue
        t, note = auto_type(o, best, e)
        other = sorted(w for w in e['w'] if w != best)
        if other:
            note = (note + ' ' if note else '') + 'also %s-byte' % '/'.join(map(str, other))
        if t.endswith('[2]') and best == 8:
            pass
        auto[o] = (o, best, t, 'f_%03X' % o, 'b', note, e)
    # semantic fields, with width cross-check
    items = []
    for o, v in names.items():
        name, t, conf = v[0], v[1], v[2]
        note = v[3] if len(v) > 3 else ''
        sz = ctype_size(t)
        seen = sorted(set(w for oo in offs if o <= oo < o + sz for w in offs[oo]['w']))
        ev = 'asm %s' % '/'.join(map(str, seen)) if seen else 'no asm access seen'
        if any(offs[oo]['x'] for oo in offs if o <= oo < o + sz):
            ev += ' (extu seen)'
        items.append((o, sz, t, name, conf, (note + '; ' if note else '') + ev, None))
    for o, v in auto.items():
        items.append(v)
    items.sort()
    out = []
    pos = 0
    for it in items:
        o, sz = it[0], it[1]
        if o < pos:
            continue  # overlapped by previous (wider) field
        if o > pos:
            out.append((pos, o - pos, 'u8[%d]' % (o - pos), 'unk_%03X' % pos, '-', '', None))
        out.append(it)
        pos = o + sz
    if pos < size:
        out.append((pos, size - pos, 'u8[%d]' % (size - pos), 'unk_%03X' % pos, '-', '', None))
    assert pos <= size, (spec['name'], hex(pos))
    return out, offs, outside

def c_decl(t, name):
    m = re.match(r'^(.*?)\[(\d+)\]$', t)
    if m:
        base, n = m.group(1), m.group(2)
        return '%s %s%s[%s]' % (base.rstrip(), '' if not base.endswith('*') else '', name, n) if not base.endswith('*') else '%s%s[%s]' % (base, name, n)
    if t.endswith('*'):
        return '%s%s' % (t, name)
    return '%s %s' % (t, name)

# ---------------------------------------------------------------- headers
HDR_INTRO = {
 'task.h': ('Task system (sys module): priority-sorted list of tasks, head at *8C08C408.',
            ['typedef struct Task Task;', 'typedef void (*TaskFunc)(struct Task *task);']),
 'pad.h': ('Controller state (pad module). Button bits from NOTES.md.',
           ['#define PAD_B     0x0002', '#define PAD_A     0x0004', '#define PAD_START 0x0008', '#define PAD_UP    0x0010',
            '#define PAD_DOWN  0x0020', '#define PAD_LEFT  0x0040', '#define PAD_RIGHT 0x0080', '#define PAD_Y     0x0200',
            '#define PAD_X     0x0400', '#define PAD_LTRIG 0x10000', '#define PAD_RTRIG 0x20000', '',
            '/* PadState.saved: +0x04..+0x14 kept while input is suspended (pad_064f0c) */',
            'typedef struct PadSaved {', '    u32 held, f_008, pressed, f_010, repeat;', '} PadSaved;']),
 'file.h': ('Asynchronous file loader (file module): 32-entry request ring.', []),
 'slots.h': ('Texture slots (59) and model slots (15).', ['#define TEX_SLOT_COUNT 59', '#define MODEL_SLOT_COUNT 15']),
 'script.h': ('SC01 script VM context (script / battle_ai modules).', ['#define SCRIPT_CTX_COUNT 5', '#define SCRIPT_CTX_BATTLE_AI 999']),
 'field.h': ('Field / exploration: POS hotspot records and the field task work area.', []),
 'battle.h': ('Battle: unit records and the battle work area.', ['#define BATTLE_UNIT_COUNT 6']),
 'gamedata.h': ('Game data (save state): owned Mind records.', ['#define MIND_SLOT_COUNT 66']),
 'menu.h': ('Menu / Mind synthesis / shop task work areas.', []),
}
HDR_DEPS = {'task.h': [], 'battle.h': [], 'menu.h': ['task.h'], 'field.h': [], 'script.h': []}

# lines appended to a header after its generated structs (structs built from them)
HDR_TRAILER = {
 'pad.h': ['/* The pad file\'s globals as ONE struct (8C2EF550..8C2EF610). Access the current pad as',
           ' * g_pad_work.cur: SHC reloads a struct member\'s pool address at every access, as the',
           ' * original does (menu3_0628dc, menu2_061cf8, game_frame, pad_0645f8 MATCH only this way); the',
           ' * plain `PadState *g_pad` of globals.h keeps the address in a register (docs/compiler.md). */',
           'typedef struct PadWork {',
           '    /* 0x000 */ PadState state[2];           /* 8C2EF550 g_pad_state */',
           '    /* 0x0B8 */ PadState *cur;               /* 8C2EF608 g_pad: the port read by the game */',
           '    /* 0x0BC */ s32 port_init;               /* 8C2EF60C g_pad_port_init: -1 = probe ports */',
           '} PadWork;',
           '',
           'extern PadWork g_pad_work;                   /* 8C2EF550 (alias of g_pad_state) */'],
}


def emit_headers(results):
    inc = os.path.join(ROOT, 'include')
    os.makedirs(inc, exist_ok=True)
    byhdr = defaultdict(list)
    for spec, (fields, offs, outside) in results:
        byhdr[spec['header']].append((spec, fields))
    for hdr, lst in byhdr.items():
        guard = 'DESPIRIA_' + hdr.upper().replace('.', '_')
        intro, extra = HDR_INTRO.get(hdr, ('', []))
        L = ['/* %s -- generated by tools/gen_headers.py; edit the generator, not this file. */' % hdr,
             '/* %s */' % intro,
             '/* Field confidence: (a) semantics from NOTES.md / the Rust rebuild, (c) read off the named',
             ' * Ghidra function, (b) width/sign only from the asm accesses, (-) never accessed. */',
             '#ifndef %s' % guard, '#define %s' % guard, '', '#include "types.h"']
        deps = set(HDR_DEPS.get(hdr, []))
        if any('TaskFunc' in f[2] for _, fl in lst for f in fl) and hdr != 'task.h':
            deps.add('task.h')
        for d in sorted(deps):
            L.append('#include "%s"' % d)
        L.append('')
        L.extend(extra)
        if extra:
            L.append('')
        for spec, fields in lst:
            L.append('/* %s: 0x%X bytes. %s */' % (spec['name'], spec['size'], spec['evidence']))
            fwd = 'typedef struct %s %s;' % (spec['name'], spec['name']) in extra
            L.append(('struct %s {' if fwd else 'typedef struct %s {') % spec['name'])
            for o, sz, t, name, conf, note, e in fields:
                if t == 'TaskFunc':
                    decl = 'TaskFunc %s' % name
                elif t.startswith('TaskFunc['):
                    decl = 'TaskFunc %s[%s]' % (name, t[9:-1])
                else:
                    decl = c_decl(t, name)
                cm = '(%s)' % conf if conf != '-' else '(-)'
                if e is not None and conf == 'b':
                    rw = []
                    if e['ld']: rw.append('ld %d' % e['ld'])
                    if e['st']: rw.append('st %d' % e['st'])
                    note = ', '.join(rw) + ('; ' + note if note else '')
                txt = '    /* 0x%03X */ %s;' % (o, decl)
                L.append('%-48s /* %s%s */' % (txt, cm, (' ' + note) if note else ''))
            L.append('};' if fwd else '} %s;' % spec['name'])
            L.append('')
        if hdr in HDR_TRAILER:
            L.extend(HDR_TRAILER[hdr])
            L.append('')
        L.append('#endif /* %s */' % guard)
        L.append('')
        open(os.path.join(inc, hdr), 'w').write('\n'.join(L))

# ---------------------------------------------------------------- data symbols
SEM_GLOBALS = {
 0x8C08C408: ('g_task_list', 'Task *', 'NOTES.md task system'),
 0x8C2EF608: ('g_pad', 'PadState *', 'NOTES.md Pad; C: use g_pad_work.cur (pad.h)'),
 0x8C2EF550: ('g_pad_state', 'PadState[2]', 'pad.c pad_read_port'),
 0x8C2EF60C: ('g_pad_port_init', 's32', 'pad.c pad_read (-1 = probe ports)'),
 0x8C2EF628: ('g_file_ring', 'FileRequest[32]', 'NOTES.md Files'),
 0x8C2EF620: ('g_file_ring_head', 's32', 'file.c file_load_afs (wraps at 0x20)'),
 0x8C17A600: ('g_tex_slots', 'TexSlot[59]', 'NOTES.md Textures'),
 0x8C6F3628: ('g_model_slots', 'ModelSlot[15]', 'NOTES.md Models; stride 0x108'),
 0x8C2EBCEC: ('g_battle_units', 'BattleUnit[6]', 'NOTES.md battle'),
 0x8C2EC850: ('g_battle_reserve_party', 'BattleUnit[6]', 'Rust battle.rs'),
 0x8C2ED1C8: ('g_battle_reserve_enemy', 'BattleUnit[6]', 'Rust battle.rs'),
 0x8C2EDB40: ('g_battle_targets', 's32[]', 'docs/battle_scene.md target list, -1 terminated'),
 0x8C2EC668: ('g_battle_pos_rows', 'f32[]', 'docs/battle_scene.md position rows (row per slot)'),
 0x8C2EBCE8: ('g_battle_work', 'BattleWork *', 'battle_work_alloc'),
 0x8C2EF524: ('g_menu_work', 'MenuWork *', 'menu_create'),
 0x8C2EF53C: ('g_menu2_work', 'Menu2Work *', 'menu2_060750'),
 0x8C2EF514: ('g_shop_work', 'ShopWork *', 'shop_create'),
 0x8C2EF51C: ('g_synth_work', 'SynthWork *', 'synth_create; decomp-notes-synth.md'),
 0x8C2EDF6C: ('g_field_task', 'Task *', 'field module (work at +0x40 is FieldWork)'),
 0x8C2EE086: ('g_minds', 'MindRecord[66]', 'decomp-notes-synth.md 0.1'),
 0x8C2EDFE0: ('g_memory_roster', 's16[6]', 'decomp-notes-synth.md'),
 0x8C2EDFDE: ('g_memory_size', 'u16', 'decomp-notes-synth.md'),
 0x8C2EDFEC: ('g_field_minds', 's16[2]', 'decomp-notes-synth.md'),
 0x8C2EDFD4: ('g_mind_discovered', 'u8[9]', 'decomp-notes-synth.md 0.2'),
 0x8C2EDFC8: ('g_money', 's32', 'NOTES.md game data'),
 0x8C2EDFB4: ('g_alua_level', 's16', 'decomp-notes-synth.md 0.3'),
 0x8C2EF1A4: ('g_items', 's32[]', 'NOTES.md item table'),
 0x8C2EF084: ('g_story_flags', 'u8[256]', 'NOTES.md story flags'),
 0x8C2EF184: ('g_gvars', 's32[8]', 'NOTES.md game variables'),
 0x8C2EF3F0: ('g_bitflags16', 'u16[64]', 'NOTES.md'),
 0x8C2EF3E4: ('g_mode_bits', 'u32', 'NOTES.md'),
 0x8C2EF3E8: ('g_play_time', 'u32', 'NOTES.md; compared with cmp/hs (master batch 2)'),
 0x8C2EDF68: ('g_master_state', 's32', 'NOTES.md game flow'),
 0x8C555CE0: ('g_soft_reset', 's32', 'NOTES.md main loop'),
 0x8C446DBC: ('g_synth_done', 's32', 'decomp-notes-synth.md 1.1'),
 0x8C2EF528: ('g_dennou_slide', 'f32', 'decomp-notes-synth.md 1.3'),
 0x8C2EF52C: ('g_dennou_slide_speed', 'f32', 'decomp-notes-synth.md 1.3'),
 0x8C2EDF74: ('g_movie_flags', 'u32', 'decomp-notes-synth.md (bit0 = movie playing)'),
 0x8C555CEC: ('g_flash_color', 'u32', 'decomp-notes-synth.md'),
 0x8C555CF0: ('g_flash_alpha', 'f32', 'decomp-notes-synth.md'),
 0x8C2EDF9C: ('g_options', 'u32', 'HANDOFF.md (bit0 hide arrows)'),
 0x8C6F4878: ('g_itemdata', 'void *', 'docs/menu_layout.md item records 0x50'),
 0x8C6F487C: ('g_abidata', 'void *', 'docs/menu_layout.md effect records 0x58'),
 0x8C38650C: ('g_script_ctx', 'ScriptCtx *[5]', 'script_task_update'),
}

def emit_data_symbols():
    refs = acc['refs']
    # access summary at exact symbol addresses
    at = defaultdict(lambda: {'w': Counter(), 'f': 0, 'x': 0, 'p': 0, 'ld': 0, 'st': 0, 'n': 0, 'offs': set()})
    datasyms = sorted((a, s) for s, a in SYMS.items() if SYMKIND[s] in ('data', 'bss'))
    addrs = [a for a, _ in datasyms]
    import bisect
    def owner(a):
        i = bisect.bisect_right(addrs, a) - 1
        return datasyms[i] if i >= 0 else None
    for key, off, w, kind, op, flags, func, n in ACCESS:
        if key != 'abs':
            continue
        o = owner(off)
        if not o:
            continue
        e = at[o[1]]
        e['offs'].add(off - o[0])
        if off == o[0]:
            e['w'][w] += n
            e['f'] += n if kind == 'f' else 0
            e['x'] += 'x' in flags
            e['p'] += 'p' in flags
            e[op] += n
        if 'n' in flags:
            e['n'] += 1
    arrays = [(s['name'], b, st, c) for s in STRUCTS for (b, st, c) in s.get('arrays', [])]
    glob_of = {}
    for a, (nm, t, ev) in SEM_GLOBALS.items():
        glob_of[a] = nm
    rows = []
    for s, (cnt, funcs) in refs.items():
        a = SYMS.get(s)
        if a is None:
            continue
        i = bisect.bisect_right(addrs, a)
        nxt = addrs[i] if i < len(addrs) else a + 4
        size = nxt - a
        mods = Counter(f.split('_')[0] for f in funcs)
        rows.append([a, s, size, cnt, len(funcs), mods.most_common(1)[0][0] if mods else ''])
    rows.sort(key=lambda r: (-r[3], r[0]))
    out = []
    for rank, (a, s, size, cnt, nf, mod) in enumerate(rows):
        e = at.get(s)
        name = typ = src = ''
        member = None
        for sname, b, st, c in arrays:
            if b <= a < b + st * c:
                member = (sname, b, st, (a - b) // st, (a - b) % st)
                break
        if a in SEM_GLOBALS:
            name, typ, src = SEM_GLOBALS[a]
            src = 'semantic: ' + src
            m = re.match(r'^(\w+)(?: \*)?\[(\d+)\]$', typ)
            if typ.endswith('*') or typ.endswith('*[5]'):
                size = 4 * (5 if typ.endswith('[5]') else 1)
            elif m and m.group(1) in STRUCT_SIZE:
                size = STRUCT_SIZE[m.group(1)] * int(m.group(2))
            elif m and m.group(1) in TYPESZ:
                size = TYPESZ[m.group(1)] * int(m.group(2))
            elif typ in TYPESZ:
                size = TYPESZ[typ]
        elif member:
            sname, b, st, idx, fo = member
            gname = SEM_GLOBALS.get(b, ('?',))[0]
            name = '%s[%d]+0x%X' % (gname, idx, fo)
            fl = MEMBER_FIELDS[sname]
            fld = [f for f in fl if f[0] <= fo < f[0] + f[1]]
            if fld:
                f = fld[0]
                size = f[1] - (fo - f[0])
                typ = 'member of %s: %s %s%s' % (sname, f[2], f[3], '' if f[0] == fo else ' +0x%X' % (fo - f[0]))
                name = '%s[%d].%s' % (gname, idx, f[3]) + ('' if f[0] == fo else '+0x%X' % (fo - f[0]))
            else:
                typ = 'member of %s' % sname
            src = 'inside struct array %08X stride 0x%X' % (b, st)
        elif rank < 300:
            # width-only typing from the accesses at the symbol's own address
            t0 = ''
            if e and e['w']:
                w = e['w'].most_common(1)[0][0]
                if w == 4:
                    t0 = 'f32' if e['f'] else ('void *' if e['p'] else 's32')
                elif w == 2:
                    t0 = 'u16' if e['x'] else 's16'
                elif w == 1:
                    t0 = 'u8' if e['x'] else 's8'
                else:
                    t0 = 'u32[2]'
            multi = e and (len(e['offs']) > 1 or e['n'])
            if multi and len(e['offs']) == 1 and t0 and e['w'] and size % e['w'].most_common(1)[0][0] == 0:
                typ = '%s[%d] (indexed; count = span to next symbol)' % (t0, size // e['w'].most_common(1)[0][0])
            elif multi:
                typ = 'u8[%d] (struct/array; %d offsets%s)' % (size, len(e['offs']), ', +0 as ' + t0 if t0 else '')
            elif t0:
                typ = t0
            else:
                typ = 'u8[%d] (address taken only)' % size
            pre = {'bss': 'b', 'data': 'd'}.get(SYMKIND[s], 'x')
            name = '%s_%s_%08X' % (mod or 'game', pre, a)
            src = 'width: asm accesses (%d ld, %d st); module of most users' % ((e['ld'], e['st']) if e else (0, 0))
        out.append(['0x%08X' % a, name, '0x%X' % size, typ, src, cnt, nf, s])
    p = os.path.join(ROOT, 'config', 'data_symbols.csv')
    with open(p, 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['address', 'name', 'size', 'type', 'source', 'pool_refs', 'functions', 'split_symbol'])
        # size: from the type when known, else bytes up to the next referenced symbol (an upper bound)
        w.writerows(out)
    typed = sum(1 for r in out if r[3])
    named = sum(1 for r in out if r[1])
    return len(out), named, typed

# ---------------------------------------------------------------- prototypes
GT = {'int4': 's32', 'uint4': 'u32', 'int2': 's16', 'uint2': 'u16', 'int1': 's8', 'uint1': 'u8', 'char': 's8',
      'float4': 'f32', 'void': 'void', 'bool': 's32', 'code': 'void', 'float8': 'f32'}

def gtype(t):
    t = t.strip()
    guess = False
    ptr = t.count('*')
    base = t.replace('*', '').strip()
    if base.startswith('xunknown') or base.startswith('undefined'):
        n = re.sub(r'\D', '', base) or '4'
        base = {'1': 's8', '2': 's16', '4': 's32', '8': 'u32'}.get(n, 's32')
        guess = True
    elif base == 'code':
        return ('TaskFunc' if ptr == 1 else 'void *'), False
    elif base in GT:
        base = GT[base]
        if t.strip().startswith('float8'):
            guess = True
    else:
        base = 's32'; guess = True
    if ptr:
        return base + ' ' + '*' * ptr, guess
    return base, guess

def asm_arg_use():
    """Registers r4-r7 / fr4-fr11 read before being written in each function's prologue (up to
    the first label, call or branch): the unoptimised code spills every argument there."""
    use = {}
    asm = os.path.join(ROOT, 'asm')
    for mod in os.listdir(asm):
        d = os.path.join(asm, mod)
        if not os.path.isdir(d) or mod.startswith('library_'):
            continue
        for fn in os.listdir(d):
            cur = None; written = set(); ints = set(); flts = set(); done = True
            for ln in open(os.path.join(d, fn)):
                t = ln.strip()
                if t.endswith(':') and not t.startswith('.'):
                    cur = t[:-1]; written = set(); ints = set(); flts = set(); done = False
                    use[cur] = (ints, flts)
                    continue
                if done or not t or t.startswith('.'):
                    continue
                if t.split()[0] in ('jsr', 'bsr', 'bra', 'bt', 'bf', 'bt.s', 'bf.s', 'rts', 'jmp'):
                    done = True; continue
                parts = t.split(None, 1)
                ops = [o.strip() for o in re.split(r',(?![^(]*\))', parts[1])] if len(parts) > 1 else []
                srcs, dst = ops[:-1], ops[-1:] 
                if parts[0].startswith(('cmp', 'tst', 'fcmp')):
                    srcs, dst = ops, []
                for o in srcs + [x for x in dst if x.startswith('@')]:
                    for r in re.findall(r'\b(f?r)(\d+)\b', o):
                        reg = r[0] + r[1]
                        if reg in written:
                            continue
                        if r[0] == 'r' and 4 <= int(r[1]) <= 7:
                            ints.add(int(r[1]))
                        if r[0] == 'fr' and 4 <= int(r[1]) <= 11:
                            flts.add(int(r[1]))
                for o in dst:
                    if re.match(r'^f?r\d+$', o):
                        written.add(o)
    return use

def emit_prototypes():
    # config/prototypes.csv (tools/verified_protos.py): signatures proven by linked C win
    global VERIFIED, MODULE_OF
    VERIFIED, MODULE_OF = {}, {}
    vp = os.path.join(ROOT, 'config', 'prototypes.csv')
    if os.path.exists(vp):
        for r in csv.DictReader(l for l in open(vp) if not l.startswith('#')):
            VERIFIED[r['name']] = '%s /* verified: %s */' % (r['prototype'], r['evidence'])
    for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'functions.csv'))):
        MODULE_OF[ADDR2SYM.get(int(r['address'], 16), r['name'])] = r['module']
    ARGUSE = asm_arg_use()
    named = {}
    for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'functions.csv'))):
        if r['kind'] == 'game' and not re.match(r'^(\w+?)_[0-9a-f]{6}$|^func_8c', r['name']):
            named[int(r['address'], 16)] = r
    sigs = {}
    for fn in sorted(os.listdir(GHIDRA)):
        if not fn.endswith('.c'):
            continue
        txt = open(os.path.join(GHIDRA, fn), encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'/\* 0x([0-9a-f]{8})  (\S+)(?:.|\n)*?\*/\s*\n\s*\n?([^{;]*?)\n\s*\n?\{', txt):
            a = int(m.group(1), 16)
            sig = ' '.join(m.group(3).split())
            sigs[a] = sig
    bymod = defaultdict(list)
    nguess = nok = nmiss = 0
    for a in sorted(named):
        r = named[a]
        if r['module'] == 'crt':
            continue  # Hitachi SHC runtime: use the compiler's own <string.h>/<stdlib.h>/<stdio.h>
        name = ADDR2SYM.get(a, r['name'])
        sig = sigs.get(a)
        if not sig:
            bymod[r['module']].append('/* %s: no Ghidra signature found */' % name); nmiss += 1
            continue
        m = re.match(r'^(.*?)\b' + re.escape(r['name']) + r'\s*\((.*)\)\s*$', sig)
        if not m:
            m = re.match(r'^(.*?)\b\w+\s*\((.*)\)\s*$', sig)
        if not m:
            bymod[r['module']].append('/* %s: unparsed: %s */' % (name, sig)); nmiss += 1
            continue
        rt, g0 = gtype(m.group(1)) if m.group(1).strip() else ('void', True)
        params = [p.strip() for p in m.group(2).split(',') if p.strip()]
        ps, guess = [], g0 and rt != 'void'
        if params == ['void'] or not params:
            ps = ['void']
        else:
            for p in params:
                if p == '...':
                    ps.append('...'); guess = True; continue
                pm = re.match(r'^(.*?)(\w+)$', p)
                t, g = gtype(pm.group(1))
                guess |= g
                ps.append(t.rstrip())
        notes = []
        if guess:
            notes.append('Ghidra had untyped (xunknown) values')
        au = ARGUSE.get(name)
        if au is not None:
            ni = sum(1 for p in ps if p not in ('f32', 'void', '...'))
            nf = sum(1 for p in ps if p == 'f32')
            ai = max(au[0]) - 3 if au[0] else 0
            af = len(au[1])
            if (ni <= 4 and ai != ni) or (ni > 4 and ai != 4) or af != nf:
                notes.append('asm prologue reads %d int / %d float arg regs' % (ai, af))
        if name in TASKFN and (au is None or (au[0] <= {4} and not au[1])):
            rt, ps, notes = 'void', ['Task *'], ['task callback (update/destroy/state); arg from asm r4']
            guess = False
        if name in SC_HANDLERS and (au is None or (au[0] <= {4} and not au[1])):
            ps, notes = ['ScriptCtx *'], ['script command handler (tables 8C08BBA4 / 8C08C0C4); return type from Ghidra']
        line = '%s%s%s(%s);' % (rt, '' if rt.endswith('*') else ' ', name, ', '.join(ps))
        if notes and not (len(notes) == 1 and notes[0].startswith('script command')) and not (len(notes) == 1 and notes[0].startswith('task callback')):
            line += ' /* guessed: %s */' % '; '.join(notes)
            nguess += 1
        else:
            if notes:
                line += ' /* %s */' % notes[0]
            nok += 1
        if name in VERIFIED:
            line = VERIFIED.pop(name)
        bymod[r['module']].append(line)
    for name, line in sorted(VERIFIED.items()):      # verified functions Ghidra had no name for
        bymod[MODULE_OF.get(name, 'misc')].append(line)
    L = ['/* functions.h -- generated by tools/gen_headers.py from the Ghidra signatures of the old decomp.',
         ' * Argument counts come from Ghidra\'s r4-r7 / fr4-fr7 use; types from its access widths. Lines marked',
         ' * "guessed" have at least one untyped value (Ghidra xunknownN), emitted as the signed type of that',
         ' * width. f32 parameters are passed in fr4-fr11, not r4-r7.',
         ' * The crt module (abs, rand, srand, memset, memmove, strcpy, strcat, strcmp, strlen, strncpy,',
         ' * sprintf, __divls/__modls/__movmem_*) is the SHC runtime: include the compiler\'s <string.h>,',
         ' * <stdlib.h>, <stdio.h> instead of prototyping it here. */',
         '#ifndef DESPIRIA_FUNCTIONS_H', '#define DESPIRIA_FUNCTIONS_H', '', '#include "types.h"', '#include "task.h"', '#include "script.h"', '']
    for mod in sorted(bymod):
        L.append('/* ---- %s ---- */' % mod)
        L.extend(bymod[mod])
        L.append('')
    L.append('#endif /* DESPIRIA_FUNCTIONS_H */')
    L.append('')
    open(os.path.join(ROOT, 'include', 'functions.h'), 'w').write('\n'.join(L))
    return nok, nguess, nmiss

# ---------------------------------------------------------------- docs + offset table
def emit_docs(results, dsym):
    L = ['# Struct layouts', '',
         'Generated by `tools/gen_headers.py` (from `build/access.json`, written by `tools/access_scan.py`).',
         'Confidence: (a) semantics from NOTES.md / the Rust rebuild, (c) read off a named Ghidra function,',
         '(b) width/sign only from asm accesses, (-) bytes no traced instruction touches.', '',
         'Library types: game code includes the SDK\'s own headers from',
         '`katana-sdk-r10.1/.../R10.1_000518/Include`: `shinobi.h` (sg_pad.h `PDS_PERIPHERAL`, sg_gd.h GDFS file',
         'handles used by `FileRequest.handle`, sg_maloc.h), `ninja.h` (`NJS_MATRIX`, `NJS_POINT3`, `NJS_TEXLIST`,',
         '`NJS_TEXMEMLIST`, `NJS_OBJECT`, `NJS_MOTION` for the model slots), `kamui2.h` (texture surfaces),',
         '`cri_adxt.h`/`cri_adxf.h` (BGM), `sg_mw.h`/`sfd_mw.h` (Sofdec movies), `ac.h`/`am.h` (sound driver).',
         'Note: the game\'s pad struct is its own 0x5C record, not `PDS_PERIPHERAL`.', '']
    for spec, (fields, offs, outside) in results:
        size = spec['size']
        named = sum(f[1] for f in fields if f[4] in ('a', 'c'))
        typed = sum(f[1] for f in fields if f[4] == 'b')
        unk = sum(f[1] for f in fields if f[4] == '-')
        L += ['## %s (0x%X bytes, `include/%s`)' % (spec['name'], size, spec['header']), '',
              '| size | named (a/c) | width-only (b) | unknown | fields | accessed offsets | evidence |',
              '|---|---|---|---|---|---|---|',
              '| 0x%X | %d B (%.0f%%) | %d B (%.0f%%) | %d B (%.0f%%) | %d | %d | %s |' % (
                  size, named, 100.0 * named / size, typed, 100.0 * typed / size, unk, 100.0 * unk / size,
                  sum(1 for f in fields if f[4] != '-'), len(offs), spec['evidence']), '']
        if spec.get('notes'):
            L += spec['notes'] + ['']
        if outside:
            L += ['%d traced accesses fell outside 0..0x%X and were dropped (source keys too wide or a larger object).' % (outside, size), '']
    open(os.path.join(ROOT, 'docs', 'structs.md'), 'w').write('\n'.join(L))
    # offset table for check_headers.py
    tab = {}
    for spec, (fields, offs, outside) in results:
        tab[spec['name']] = {'header': spec['header'], 'size': spec['size'],
                             'fields': [[f[3], f[0]] for f in fields]}
    json.dump(tab, open(os.path.join(ROOT, 'config', 'struct_offsets.json'), 'w'), indent=1)

GLOBAL_HDR = {'Task': 'task.h', 'PadState': 'pad.h', 'FileRequest': 'file.h', 'TexSlot': 'slots.h', 'ModelSlot': 'slots.h',
              'BattleUnit': 'battle.h', 'BattleWork': 'battle.h', 'MenuWork': 'menu.h', 'Menu2Work': 'menu.h', 'ShopWork': 'menu.h',
              'SynthWork': 'menu.h', 'MindRecord': 'gamedata.h', 'ScriptCtx': 'script.h'}

def emit_globals():
    L = ['/* globals.h -- generated by tools/gen_headers.py: game globals with evidence-backed names.',
         ' * The split asm still calls them B_/D_<address>; config/data_symbols.csv has the full list. */',
         '#ifndef DESPIRIA_GLOBALS_H', '#define DESPIRIA_GLOBALS_H', '', '#include "types.h"']
    hdrs = sorted(set(GLOBAL_HDR.values()))
    L += ['#include "%s"' % h for h in hdrs] + ['']
    for a in sorted(SEM_GLOBALS):
        nm, t, ev = SEM_GLOBALS[a]
        m = re.match(r'^(.*?)\[(\d*)\]$', t)
        if m:
            base, n = m.group(1), m.group(2)
            decl = '%s%s%s[%s]' % (base, '' if base.endswith('*') else ' ', nm, n)
        else:
            decl = '%s%s%s' % (t, '' if t.endswith('*') else ' ', nm)
        L.append('%-52s /* %08X  %s */' % ('extern %s;' % decl, a, ev))
    L += ['', '#endif /* DESPIRIA_GLOBALS_H */', '']
    open(os.path.join(ROOT, 'include', 'globals.h'), 'w').write('\n'.join(L))

def main():
    os.makedirs(os.path.join(ROOT, 'docs'), exist_ok=True)
    results = [(s, build(s)) for s in STRUCTS]
    emit_headers(results)
    emit_globals()
    global STRUCT_SIZE, MEMBER_FIELDS
    STRUCT_SIZE = dict((sp['name'], sp['size']) for sp, _ in results)
    MEMBER_FIELDS = dict((sp['name'], r[0]) for sp, r in results)
    dsym = emit_data_symbols()
    pro = emit_prototypes()
    emit_docs(results, dsym)
    for spec, (fields, offs, outside) in results:
        size = spec['size']
        named = sum(f[1] for f in fields if f[4] in ('a', 'c'))
        typed = sum(f[1] for f in fields if f[4] == 'b')
        print('%-12s 0x%04X named %5.1f%% width-only %5.1f%% unknown %5.1f%% (dropped %d)' % (
            spec['name'], size, 100.0 * named / size, 100.0 * typed / size, 100.0 * (size - named - typed) / size, outside))
    print('data symbols: %d listed, %d named, %d typed' % dsym)
    print('prototypes: %d typed, %d guessed, %d missing' % pro)
    print('task functions: %d, script handlers: %d' % (len(TASKFN), len(SC_HANDLERS)))

if __name__ == '__main__':
    main()
