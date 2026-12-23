# gun_sound.py - GUNSND_1217: the sound of the light AA guns (20-40 mm, CIWS), one sound slot (Effects row) per gun family, nothing borrowed.
#   python -B tools/gun_sound/gun_sound.py check              read only: every AA gun row -> its effect row -> FMOD event -> wave bank; borrowing; voice math
#   python -B tools/gun_sound/gun_sound.py stage <empty dir>  writes the changed tables there from out\game (no game write)
#   python -B tools/gun_sound/gun_sound.py install            only when playing.py says 1 (game closed): backup, append in place, both install logs
#   python -B tools/gun_sound/gun_sound.py uninstall          only when closed: the touched tables back from the backup
#   ... stage2 <dir> | install2 | uninstall2                  GUNSND2_1217 on top: rows 226 (twin Bofors) and 45 (25(13)mm) get their own rows
#   ... stage3 <dir> | install3 | uninstall3                  GUNSND3_1217 on top: loops for the fast 20-30 mm guns of AARATE_1217 (install before aa_rates.py install)
#   ... stage4 <dir> | install4 | uninstall4                  GUNSND4_1217: one-shot sounds for the slow guns (after AARATE; undo order: 4, aa_rates, 3, 2, 1)
# Game data in place, like MSLVLSFX_1217 (tools/msl_groups/fx/install_vls_fx.py): tables are written with r+b + truncate (out\game <-> assets hard links
# stay one file). Only the arcade device table is loaded (gamemode.lua GameMode = 0), so only it is changed. install twice = "already installed".
# Every new Effects row hangs on a device class field (FireEfx / ContFireEfx), so it is loaded with the class at mission start (an effect made in the
# middle of a battle ends the game, exit 1). Sounds are the game's own FMOD events in sound\events\planes.fev; no wave is changed here.
import datetime, hashlib, os, re, shutil, struct, subprocess, sys

GAME = r'C:\BSP\BSP_Source\out\game'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_GUNSND_20261217'
LOGS = [r'C:\BSP\Battlestation Pacifics\MOD\install_log.txt', os.path.join(GAME, r'_ultra_tools\docs\install_log.txt')]
PLAYING = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\helpers\playing.py'
TAG = 'GUNSND_1217'
EFFECTS_REL = os.path.join('scripts', 'datatables', 'autoload', 'effects.lua')
ARCADE_REL = os.path.join('scripts', 'datatables', 'classtables', 'arcade', 'deviceclasses.lua')
FEV_REL = os.path.join('sound', 'events', 'planes.fev')
MARKER = '-- GUNSND_1217'

EV = 'planes.fev:planes/muzzle/'
OERLIKON, BOFORS, AA20 = EV + 'muzzleoerlikon/muzzle_oerlikon', EV + 'muzzlebofors/muzzle_bofors', EV + 'muzzle50calAA/muzzle_50calAA'
US20, JP30 = EV + 'muzzleus20mm/muzzle_us_20mm', EV + 'muzzlejp30mm/muzzle_jp_30mm'
LOOP, SINGLE = 'machinegun_shot_medium.pes', 'machinegun_shot_single.pes'   # the flash particles the rows had before (kept, only the sound slot is new)

# id: (name, comment, particle, persistent, event, [(device, field, effect row it had)])
FAMILIES = {
    743: ('MuzzleAA25mmType96Loop', '25 mm Type 96 (JP ships, single/triple/quad mounts); was on 29 MuzzleOerlikonLoop', LOOP, True, OERLIKON,
          [(d, 'ContFireEfx', 29) for d in (46, 47, 48, 132, 254, 282, 289, 320, 323, 324, 502, 518)]),
    744: ('MuzzleAA20mmFlak30Loop', '2 cm Flak 30 / Flakvierling (German); was on 29 MuzzleOerlikonLoop and 40 MuzzleJP30mmGun', LOOP, True, OERLIKON,
          [(d, 'ContFireEfx', 29) for d in (242, 243, 605, 606, 628)] + [(578, 'ContFireEfx', 40)]),
    745: ('MuzzleAA40mmPomPom', '40 mm Vickers octuple pom-pom; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS, [(228, 'FireEfx', 31)]),
    746: ('MuzzleAA37mmSKC30', '3.7 cm SK C30 (German); was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS, [(245, 'FireEfx', 31), (630, 'FireEfx', 31)]),
    747: ('MuzzleAA25mmType96Land', '25 mm Type 96 land mounts, single shots; was on 26 Muzzle50calAA', SINGLE, False, AA20,
          [(36, 'FireEfx', 26), (277, 'FireEfx', 26), (278, 'FireEfx', 26)]),
    748: ('MuzzleTyphoon25mm', "Typhoon 25 mm (M242 Bushmaster, Sa'ar 5): the game's 20 mm Bradley-like chain gun loop; was on 29 MuzzleOerlikonLoop",
          LOOP, True, US20, [(783, 'ContFireEfx', 29)]),
    749: ('MuzzleMk38_25mm', 'Mk 38 25 mm (M242 Bushmaster, Burke), single shots 0.8 s: a 20 mm single shot instead of the 3 s 37 mm boom; was on 31 MuzzleBoforsSingle',
          SINGLE, False, AA20, [(785, 'FireEfx', 31)]),
    750: ('MuzzlePhalanx20mm', 'Phalanx CIWS 20 mm gatling (US): the US 20 mm loop; was on 29 MuzzleOerlikonLoop', LOOP, True, US20, [(675, 'ContFireEfx', 29)]),
    751: ('MuzzleCiws30mm', '30 mm CIWS gatling (AK-630 / Type 730): the 30 mm loop; was on 29 MuzzleOerlikonLoop', LOOP, True, JP30,
          [(d, 'ContFireEfx', 29) for d in (684, 787, 788)]),
}
# the 20 mm Oerlikon of the Elco PT boat played the heavy machine gun loop (28): back to the Oerlikon family's own row
MOVES = [(39, 'ContFireEfx', 28, 29)]

def effects_text():
    out = []
    for i, (name, comment, particle, persistent, event, _) in sorted(FAMILIES.items()):
        sound = ['\t[%d] = ' % 2, '\t{', '\t\t["Autostart"] = true,', '\t\t["Category"] = "3DEffect",', '\t\t["Persistent"] = %s,' % ('true' if persistent else 'false'),
                 '\t\t["Sample"] = "%s",' % event, '\t\t["SoundType"] = "AirSpecial",', '\t\t["Type"] = "Sound",', '\t},']
        out += ['Effects[%d] = %s: %s' % (i, MARKER, comment), '{', '\t[1] = ', '\t{', '\t\t["Autostart"] = true,', '\t\t["Particle"] = "%s",' % particle,
                '\t\t["Type"] = "Particle",', '\t},'] + sound + ['\t["Comment"] = "%s",' % comment.replace('"', "'"), '\t["Name"] = "%s",' % name,
                '\t["Type"] = "Effect",', '}', '']
    return '\n'.join(out)

def device_lines():
    out = []
    for i, (name, _, _, _, _, devices) in sorted(FAMILIES.items()):
        for d, field, _ in devices:
            out.append('ArcadeTable[%d]["Bullet"][1]["%s"] = %d   %s %s' % (d, field, i, MARKER, name))
    for d, field, _, new in MOVES:
        out.append('ArcadeTable[%d]["Bullet"][1]["%s"] = %d   %s Elco Oerlikon -> MuzzleOerlikonLoop' % (d, field, new, MARKER))
    return '\n'.join(out)

# ---------------------------------------------------------------- reading the tables
def lua_code(text):
    """the text with every Lua comment blanked (block comments --[[ ]] / --[==[ ]==] and line comments; strings kept), same length and lines.
    B20.9 (23.12): the readers below were comment-blind: ArcadeTable[352]'s Bullet[1] is commented out (--[[[1] = {...},]]), the parser still saw
    it, so sfx_layer.py appended ArcadeTable[352]["Bullet"][1]["FireEfx"] = 790 -> index of nil while the class table loads -> the game stopped."""
    out, i, n = [], 0, len(text)
    def blank(s): return re.sub(r'[^\n]', ' ', s)
    def long_end(i, sep):      # as the game's llex.c (LUA_COMPAT_LSTR 2): in a level-0 bracket [[ nests, ]] closes the nested level first
        cont, close, open_ = 0, ']%s]' % ('=' * sep), '[%s[' % ('=' * sep)
        while i < n:
            if text.startswith(open_, i): cont += 1; i += len(open_); continue
            if text.startswith(close, i):
                i += len(close)
                if sep == 0:
                    cont -= 1
                    if cont >= 0: continue
                return i
            i += 1
        return n
    while i < n:
        c = text[i]
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n': j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1]); i = j + 1; continue
        if c == '[':
            m = re.match(r'\[(=*)\[', text[i:i + 64])
            if m:
                j = long_end(i + len(m.group(0)), len(m.group(1)))
                out.append(text[i:j]); i = j; continue
        if text.startswith('--', i):
            m = re.match(r'--\[(=*)\[', text[i:i + 64])
            if m:
                j = long_end(i + len(m.group(0)), len(m.group(1)))
            else:
                j = text.find('\n', i); j = n if j < 0 else j
            out.append(blank(text[i:j])); i = j; continue
        out.append(c); i += 1
    return ''.join(out)

def blocks(text, table):
    out = {}
    text = lua_code(text)
    for part in re.split(r'\n(?=%s\[\d+\]\s*=)' % table, text):
        m = re.match(r'%s\[(\d+)\]\s*=' % table, part)
        if m: out[int(m.group(1))] = part
    return out

def overrides(text, table):
    """the one-line field changes appended at the end: (device, field) -> value (last wins, like Lua)"""
    def value(v):
        if v == 'nil': return None
        nums = re.findall(r'-?[\d.]+', v)
        if v.startswith('{'): return tuple(float(x) for x in nums)
        return int(v) if re.fullmatch(r'\d+', v) else float(v)
    return {(int(d), f): value(v) for d, f, v in re.findall(r'^%s\[(\d+)\]\["Bullet"\]\[1\]\["(\w+)"\]\s*=\s*(\{[^}\n]*\}|[-\d.]+|nil)' % table, lua_code(text), re.M)}

def seconds_of(v, default):
    """a ReloadTime / BarrelDelayTime as written: a number, {min, max} (the mean), or something else (a Lua call: default)"""
    nums = re.findall(r'-?\d+(?:\.\d+)?', str(v)) if v is not None else []
    if re.fullmatch(r'\s*-?[\d.]+\s*', str(v or '')): return float(v)
    if str(v).lstrip().startswith(('{', '(')) and len(nums) == 2: return (float(nums[0]) + float(nums[1])) / 2
    return default

def bullets(block):
    """[(index, {field: value})] of the device's Bullet table"""
    return [(int(k), dict(re.findall(r'\["(\w+)"\]\s*=\s*([-\w.]+)', body)))
            for k, body in re.findall(r'\[(\d+)\]\s*=\s*\{([^{}]*\["Bullet"\]\s*=\s*\d+[^{}]*)\}', block)]

def field(block, name):
    m = re.search(r'\["%s"\]\s*=\s*"([^"]*)"' % name, block)
    return m.group(1) if m else ''

def effect_sounds(block):
    """[(sample, persistent)] of the Sound parts of an Effects row"""
    out = []
    for body in re.findall(r'\{([^{}]*\["Type"\]\s*=\s*"Sound"[^{}]*)\}', block):
        s = re.search(r'\["Sample"\]\s*=\s*"([^"]*)"', body)
        p = re.search(r'\["Persistent"\]\s*=\s*(\w+)', body)
        if s: out.append((s.group(1), p is not None and p.group(1) == 'true'))
    return out

# ---------------------------------------------------------------- planes.fev (layout as src/platform/windows/fmod_events.h load_project)
def read_fev(path):
    d = open(path, 'rb').read()
    at = [0]
    def u():
        v = struct.unpack_from('<I', d, at[0])[0]; at[0] += 4; return v
    def f():
        v = struct.unpack_from('<f', d, at[0])[0]; at[0] += 4; return v
    def h():
        v = struct.unpack_from('<h', d, at[0])[0]; at[0] += 2; return v
    def s():
        n = u(); r = d[at[0]:at[0] + n]; at[0] += n; return r.rstrip(b'\0').decode('latin1')
    def user():
        for _ in range(u()):
            s()
            if u() == 2: s()
            else: u()
    def category():
        s(); [u() for _ in range(4)]
        for _ in range(u()): category()
    events = {}
    def event(path):
        u(); name = s(); raw = [u() for _ in range(32)]; prop = [struct.unpack('<f', struct.pack('<I', x))[0] for x in raw]; layers = []
        for _ in range(u()):
            h(); h(); h(); ns = h(); ne = h(); sounds = []
            for _ in range(ns):
                sd = h() & 0xFFFF; f(); f(); u(); loop = u(); u(); u(); [f() for _ in range(6)]; u(); u(); sounds.append((sd, loop & 1))
            for _ in range(ne):
                u(); s(); u(); u(); [(f(), f(), u()) for _ in range(u())]; u(); u()
            layers.append(sounds)
        params = []
        for _ in range(u()):
            params.append(s()); [f() for _ in range(3)]; u(); f(); u(); [f() for _ in range(u())]
        user()
        for _ in range(u()): s()
        events[(path + '/' + name).lower()] = dict(maxPlay=raw[5], minDist=prop[7], maxDist=prop[8], layers=layers, params=params)
    def group(path):
        name = s(); user(); ng = u(); ne = u()
        for _ in range(ng): group(path + '/' + name)
        for _ in range(ne): event(path + '/' + name)
    assert u() == 0x31564546 and u() == 0x370000
    u(); u(); project = s()
    for _ in range(u()): u(); u(); s()
    category()
    for _ in range(u()): group(project)
    props = [[f() for _ in range(15)] for _ in range(u())]
    sets = []
    for _ in range(u()):
        s(); u(); waves = []
        for _ in range(u()):
            u(); u(); s(); waves.append((s(), u())); u()
        sets.append(waves)
    for e in events.values():
        e['waves'] = [[sets[sd] for sd, _ in layer] for layer in e['layers']]
        e['once'] = [[once for _, once in layer] for layer in e['layers']]
    return events

def fsb_waves(path):
    """[(name, seconds)] of an FSB4 bank"""
    b = open(path, 'rb').read()
    if b[:4] != b'FSB4': return None
    n, shs = struct.unpack_from('<2I', b, 4)
    off, out = 48, []
    for _ in range(n):
        size, = struct.unpack_from('<H', b, off)
        name = b[off + 2:off + 32].split(b'\0')[0].decode('latin-1')
        samples, _, _, _, _, rate = struct.unpack_from('<6I', b, off + 32)
        out.append((name, samples / max(1, rate)))
        off += size
    return out

# ---------------------------------------------------------------- check
AA = re.compile(r'AAMACHINEGUN')
def check(effects_text_now=None, arcade_text_now=None, quiet=False):
    eff = effects_text_now if effects_text_now is not None else open(os.path.join(GAME, EFFECTS_REL), encoding='latin-1').read()
    arc = arcade_text_now if arcade_text_now is not None else open(os.path.join(GAME, ARCADE_REL), encoding='latin-1').read()
    E, D, O = blocks(eff, 'Effects'), blocks(arc, 'ArcadeTable'), overrides(arc, 'ArcadeTable')
    fev = read_fev(os.path.join(GAME, FEV_REL))
    bank_cache, problems, use = {}, [], {}
    def bank(name):
        if name not in bank_cache:
            p = os.path.join(GAME, 'sound', 'muzzle', name + '.fsb')
            bank_cache[name] = fsb_waves(p) if os.path.exists(p) else None
        return bank_cache[name]
    rows = []
    for dev, block in sorted(D.items()):
        if not AA.search(field(block, 'Function')): continue
        label = field(block, 'Name') + ' | ' + field(block, 'Comment')
        if re.search(r'PlaneTurret|turret B-|Tail|Avenger|Ball|Rear Gun|Browning|BMG|\.30|\.50|7\.7|13\.2|Decoys|Emily|Betty|Liz|B-2|B-1|PBY', label, re.I) and \
           not re.search(r'mm', field(block, 'Name')): continue
        for k, b in bullets(block):
            if k == 1:                                                     # the one-line changes at the end of the table (nil = field removed)
                for (od, of), ov in O.items():
                    if od == dev:
                        if ov is None: b.pop(of, None)
                        else: b[of] = str(ov)
            for fld in ('FireEfx', 'ContFireEfx'):
                if fld not in b: continue
                e = int(b[fld])
                eb = E.get(e)
                if eb is None:
                    problems.append('device %d %s: %s %d has no Effects row' % (dev, label, fld, e)); continue
                rl = seconds_of(b.get('ReloadTime', '0'), 0.5)
                bd = seconds_of(b.get('BarrelDelayTime', '0'), 0.16)
                rate = min(20.0, 1.0 / bd if bd > 0 else (1.0 / rl if rl > 0 else 20.0))   # at most one shot per 0.05 s step
                for sample, persistent in effect_sounds(eb):
                    ev = sample.split(':', 1)[1].lower() if sample.startswith('planes.fev:') else None
                    info = fev.get(ev) if ev else None
                    if ev and info is None: problems.append('device %d: Effects[%d] event %s not in planes.fev' % (dev, e, sample)); continue
                    if ev is None:
                        if not os.path.exists(os.path.join(GAME, sample.replace('/', os.sep))): problems.append('device %d: Effects[%d] sample %s missing' % (dev, e, sample))
                        continue
                    seconds = 0.0
                    for waves in info['waves']:
                        for wl in waves:
                            for bk, idx in wl:
                                w = bank(bk)
                                if w is None: problems.append('device %d: Effects[%d] %s: bank sound\\muzzle\\%s.fsb missing' % (dev, e, sample, bk))
                                elif idx >= len(w): problems.append('device %d: Effects[%d] %s: wave %d not in %s.fsb' % (dev, e, sample, idx, bk))
                                else: seconds = max(seconds, w[idx][1])
                    has_loop = any(not once for layer in info['once'] for once in layer)
                    if fld == 'ContFireEfx' and not (persistent and has_loop): problems.append('device %d: ContFireEfx %d is not a persistent loop' % (dev, e))
                    if fld == 'FireEfx' and persistent: problems.append('device %d: FireEfx %d is persistent (would pile up loops)' % (dev, e))
                    voices = 1.0 if fld == 'ContFireEfx' else rate * seconds
                    use.setdefault(ev, []).append((dev, voices))
                    rows.append((dev, k, fld, e, field(eb, 'Name'), ev.split('/')[-1], rl, bd, rate, seconds, voices, label))
    # borrowing: one effect row used by devices of different families (family = calibre/kind word in the name)
    fam = {}
    try:
        from aa_rates import ROWS as GUN_OF                                 # the gun of each mount by its model (aa_rates.py), where names mislead
    except ImportError:
        GUN_OF = {}
    alias = {'type96': '25mm', 'oerlikon': '20mm', 'flak38': 'flak30', 'skc30': '37mm', 'us11': '28mm', 'fr57': '57mm', 'zif75': '57mm'}
    def family(label, dev=None):
        if dev in GUN_OF: return alias.get(GUN_OF[dev][0], GUN_OF[dev][0])
        l = label.lower()
        for key, rx in (('ciws30', r'30mm ciws'), ('phalanx', r'phalanx'), ('mk38', r'mk 38'), ('typhoon', r'typhoon'), ('flak30', r'2 cm flak'),
                        ('37mm', r'3\.7 cm|37mm'), ('pompom', r'pom-pom|vickers'), ('bofors', r'bofors|grafzeppelinaaturretb'), ('mg', r'25\(13\)'), ('25mm', r'25mm'),
                        ('28mm', r'28mm|rn quad|grafzeppelinaaturreta'), ('20mm', r'oerlikon|20mm')):
            if re.search(rx, l): return key
        return 'other'
    for dev, k, fld, e, en, ev, rl, bd, rate, sec, v, label in rows:
        fam.setdefault(e, set()).add(family(label, dev))
    borrowed = {e: f for e, f in fam.items() if len(f) > 1}
    if not quiet:
        print('%-5s %-3s %-11s %-5s %-24s %-22s %5s %5s %6s %5s %6s  %s' % ('dev', 'b', 'field', 'efx', 'effect row', 'event', 'rl', 'bd', 'shot/s', 'len', 'voices', 'gun'))
        for dev, k, fld, e, en, ev, rl, bd, rate, sec, v, label in rows:
            print('%-5d %-3d %-11s %-5d %-24s %-22s %5.3g %5.3g %6.1f %5.2f %6.1f  %s' % (dev, k, fld, e, en[:24], ev[:22], rl, bd, rate, sec, v, label[:60]))
        print('\nvoice math per FMOD event (max playbacks = shared by every gun on the event; one-shot voices = shots/s x longest wave):')
        for ev, lst in sorted(use.items()):
            info = fev[ev]; worst = max(v for _, v in lst)
            print('  %-24s maxPlay %2d, distance %4.0f..%4.0f m; %2d gun rows; one mount needs up to %5.1f -> %s' % (
                ev.split('/')[-1], info['maxPlay'], info['minDist'], info['maxDist'], len(lst), worst,
                'saturated by ONE mount (older/farther voices are dropped)' if worst >= info['maxPlay'] else 'full at %.0f mounts firing' % (info['maxPlay'] / worst)))
        print('\neffect rows shared by more than one gun family (borrowed): %s' % (', '.join('%d %s' % (e, sorted(f)) for e, f in sorted(borrowed.items())) or 'none'))
        print('problems: %d' % len(problems))
        for p in problems: print('  ' + p)
    return problems, borrowed, rows

# ---------------------------------------------------------------- install
def md5(data): return hashlib.md5(data).hexdigest().upper()

def appended(old, text):
    s = old.decode('latin1')
    if MARKER in s: return None
    nl = '\r\n' if '\r\n' in s else '\n'
    return (s.rstrip('\r\n') + nl + text.strip('\n').replace('\r\n', '\n').replace('\n', nl) + nl).encode('latin1')

def planned():
    """the new table texts, after checking every row still has the effect it had when this was written (else nothing is written)"""
    eff_old = open(os.path.join(GAME, EFFECTS_REL), 'rb').read()
    arc_old = open(os.path.join(GAME, ARCADE_REL), 'rb').read()
    E, D, O = blocks(eff_old.decode('latin1'), 'Effects'), blocks(arc_old.decode('latin1'), 'ArcadeTable'), overrides(arc_old.decode('latin1'), 'ArcadeTable')
    if MARKER in eff_old.decode('latin1'): return eff_old, None, arc_old, None
    bad = ['Effects[%d] is taken' % i for i in FAMILIES if i in E]
    for i, (_, _, _, _, _, devices) in FAMILIES.items():
        for d, fld, had in devices:
            got = dict(bullets(D.get(d, ''))).get(1, {}).get(fld)
            got = O.get((d, fld), int(got) if got else None)
            if got != had: bad.append('ArcadeTable[%d] %s is %s, expected %d' % (d, fld, got, had))
    for d, fld, had, _ in MOVES:
        got = dict(bullets(D.get(d, ''))).get(1, {}).get(fld)
        if O.get((d, fld), int(got) if got else None) != had: bad.append('ArcadeTable[%d] %s changed' % (d, fld))
    if bad: sys.exit('%s: the tables are not as expected, nothing written:\n  %s' % (TAG, '\n  '.join(bad)))
    return eff_old, appended(eff_old, effects_text()), arc_old, appended(arc_old, device_lines())

# ---------------------------------------------------------------- GUNSND2_1217: the last two shared rows (coordinator 17/12)
TAG2, MARKER2 = 'GUNSND2_1217', '-- GUNSND2_1217'
BACKUP2 = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_GUNSND2_20261217'
FAMILIES2 = {
    752: ('MuzzleAA40mmTwinRN', '40 mm twin Bofors, RN mount (BSmodHQ_Illustrious_Double_Barrel_AA): Bofors single shots; was on 29 MuzzleOerlikonLoop', SINGLE, False, BOFORS),
    753: ('MuzzleAA25mmSingleFast', '25 mm single fast mount (25(13)mm, 7.5 shots/s): the Oerlikon cannon loop (about 10 shots/s in the wave) instead of the heavy machine gun loop (about 27/s); was on 28',
          LOOP, True, OERLIKON),
}
# (device, field, value it must have now, new value or None = removed)
LINES2 = [(226, 'ContFireEfx', 29, None), (226, 'FireEfx', None, 752), (226, 'Bullet', 40, 42), (45, 'ContFireEfx', 28, 753)]

def effects_text2():
    out = []
    for i, (name, comment, particle, persistent, event) in sorted(FAMILIES2.items()):
        out += ['Effects[%d] = %s: %s' % (i, MARKER2, comment), '{', '\t[1] = ', '\t{', '\t\t["Autostart"] = true,', '\t\t["Particle"] = "%s",' % particle,
                '\t\t["Type"] = "Particle",', '\t},', '\t[2] = ', '\t{', '\t\t["Autostart"] = true,', '\t\t["Category"] = "3DEffect",',
                '\t\t["Persistent"] = %s,' % ('true' if persistent else 'false'), '\t\t["Sample"] = "%s",' % event, '\t\t["SoundType"] = "AirSpecial",',
                '\t\t["Type"] = "Sound",', '\t},', '\t["Comment"] = "%s",' % comment.replace('"', "'"), '\t["Name"] = "%s",' % name, '\t["Type"] = "Effect",', '}', '']
    return '\n'.join(out)

def device_lines2():
    why = {'Bullet': '40mm Bofors used bullet 40 (20mm Oerlikon): data error, now 42 (40mm Bofors AA)'}
    return '\n'.join('ArcadeTable[%d]["Bullet"][1]["%s"] = %s   %s %s' % (d, f, 'nil' if new is None else new, MARKER2, why.get(f, f))
                     for d, f, _, new in LINES2)

def planned2():
    eff_old = open(os.path.join(GAME, EFFECTS_REL), 'rb').read()
    arc_old = open(os.path.join(GAME, ARCADE_REL), 'rb').read()
    if MARKER2 in eff_old.decode('latin1'): return eff_old, None, arc_old, None
    if MARKER not in eff_old.decode('latin1'): sys.exit('%s: install GUNSND_1217 first' % TAG2)
    E, D, O = blocks(eff_old.decode('latin1'), 'Effects'), blocks(arc_old.decode('latin1'), 'ArcadeTable'), overrides(arc_old.decode('latin1'), 'ArcadeTable')
    bad = ['Effects[%d] is taken' % i for i in FAMILIES2 if i in E]
    for d, f, had, _ in LINES2:
        got = dict(bullets(D.get(d, ''))).get(1, {}).get(f)
        got = O.get((d, f), int(got) if got else None)
        if got != had: bad.append('ArcadeTable[%d] %s is %s, expected %s' % (d, f, got, had))
    if bad: sys.exit('%s: the tables are not as expected, nothing written:\n  %s' % (TAG2, '\n  '.join(bad)))
    def add(old, text, marker):
        s_ = old.decode('latin1'); nl = '\r\n' if '\r\n' in s_ else '\n'
        return (s_.rstrip('\r\n') + nl + text.strip('\n').replace('\n', nl) + nl).encode('latin1')
    return eff_old, add(eff_old, effects_text2(), MARKER2), arc_old, add(arc_old, device_lines2(), MARKER2)

def install2():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    eff_old, eff_new, arc_old, arc_new = planned2()
    if eff_new is None: return log(['%s %s: already installed, not written' % (stamp, TAG2)])
    problems, borrowed, _ = check(eff_new.decode('latin1'), arc_new.decode('latin1'), quiet=True)
    if problems: sys.exit('%s: the new tables would have %d problems, nothing written: %s' % (TAG2, len(problems), problems[:5]))
    lines = []
    for rel, old, new, what in ((EFFECTS_REL, eff_old, eff_new, '+ Effects[752] MuzzleAA40mmTwinRN, Effects[753] MuzzleAA25mmSingleFast'),
                                (ARCADE_REL, arc_old, arc_new, 'device 226 40mm Bofors (RN twin): ContFireEfx 29 -> nil, FireEfx 752, Bullet 40 -> 42; device 45 25(13)mm: ContFireEfx 28 -> 753')):
        dst, b = os.path.join(GAME, rel), os.path.join(BACKUP2, rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b): shutil.copy2(dst, b)
        write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: %s. %s -> %s. Backup %s. Undo: tools/gun_sound/gun_sound.py uninstall2.' % (stamp, TAG2, rel, what, md5(old), md5(new), b))
    lines.append('%s %s: rows still shared between gun families: %s. Source tools/gun_sound/gun_sound.py.' % (stamp, TAG2, sorted(borrowed.items()) or 'none'))
    log(lines)

def uninstall2():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel in (EFFECTS_REL, ARCADE_REL):
        b, dst = os.path.join(BACKUP2, rel), os.path.join(GAME, rel)
        if not os.path.exists(b): lines.append('%s %s uninstall: no backup of %s, left as it is' % (stamp, TAG2, rel)); continue
        write_in_place(dst, open(b, 'rb').read())
        lines.append('%s %s uninstall: %s back from %s' % (stamp, TAG2, rel, b))
    log(lines)

# ---------------------------------------------------------------- GUNSND3_1217: sounds that fit the real rates of AARATE_1217 (tools/gun_sound/aa_rates.py)
# Fast 20-30 mm guns that played the 3.6 s Bofors boom once per shot now play a loop while firing (one copy per mount instead of 13-60);
# the SK C/30 twins still on the Bofors row join the 37 mm SK C/30 row 746; the 2 cm Flak 38 single "20mm KMS" joins the Flak row 744.
STAGE3 = dict(tag='GUNSND3_1217', marker='-- GUNSND3_1217', needs='-- GUNSND2_1217',
              backup=r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_GUNSND3_20261217',
              families={
    754: ('MuzzleAA30mmMK103Loop', '3 cm Flak M44 / MK 103 (Kriegsmarine twin/quad, 250 rpm a barrel): the 30 mm loop; was the Bofors one-shot 31', LOOP, True, JP30),
    755: ('MuzzleAA20mmType98Loop', 'Type 98 20 mm (JP single/quad, 120 rpm a barrel): the 20 mm cannon loop; was the Bofors one-shot 31', LOOP, True, OERLIKON),
    756: ('MuzzleAA20mmBredaLoop', 'Breda 20/65 (Italian single/twin, 120 rpm a barrel): the 20 mm cannon loop; was the Bofors one-shot 31', LOOP, True, OERLIKON),
    757: ('MuzzleAA25mm2M3Loop', 'Soviet 25 mm 110-PM (2M-3 / 4M-120, 285 rpm a barrel): the 20-25 mm cannon loop; was on 29 MuzzleOerlikonLoop', LOOP, True, OERLIKON),
    758: ('MuzzleAA37mm70K', 'Soviet 37 mm 70-K: one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS),
    759: ('MuzzleAA37mmBreda', 'Breda 37/54 (Italian): one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS),
    760: ('MuzzleAA37mmFlakM43', '3.7 cm Flak M43 (Kriegsmarine): one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS),
    761: ('MuzzleAA57mm', '57 mm (French Mle 1951, Soviet ZIF): one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS),
    762: ('MuzzleAA55mmGerat58', '5.5 cm Geraet 58 (German): one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS),
    763: ('MuzzleAA45mmSM20', 'Soviet 45 mm SM-20-ZIF: one shot each; was on 31 MuzzleBoforsSingle', SINGLE, False, BOFORS)},
              lines=[(d, 'FireEfx', 31, None) for d in (534, 535, 655, 656)] + [(d, 'ContFireEfx', None, 754) for d in (534, 535, 655, 656)] +
                    [(d, 'FireEfx', 31, None) for d in (386, 391)] + [(d, 'ContFireEfx', None, 755) for d in (386, 391)] +
                    [(d, 'FireEfx', 31, None) for d in (315, 635)] + [(d, 'ContFireEfx', None, 756) for d in (315, 635)] +
                    [(d, 'ContFireEfx', 29, 757) for d in (366, 611)] +
                    [(327, 'FireEfx', 31, None), (327, 'ContFireEfx', None, 744)] + [(d, 'FireEfx', 31, 746) for d in (328, 373, 400)] +
                    [(d, 'ContFireEfx', 29, 744) for d in (372, 629)] + [(411, 'FireEfx', 31, 745)] +
                    [(d, 'FireEfx', 31, 758) for d in (379, 402)] + [(d, 'FireEfx', 31, 759) for d in (307, 414, 507, 633)] + [(638, 'FireEfx', 31, 760)] +
                    [(d, 'FireEfx', 31, 761) for d in (357, 360, 642)] + [(d, 'FireEfx', 31, 762) for d in (377, 567)] + [(610, 'FireEfx', 31, 763)],
              what='+ Effects[754..763] (loops: 30 mm MK 103, Type 98 20 mm, Breda 20 mm, Soviet 25 mm; one-shot rows: 70-K, Breda 37, Flak M43, 57 mm, Geraet 58, SM-20)')

# GUNSND4_1217: a loop sounds like ~10 shots/s whatever the gun does. Guns of 2 shots/s a barrel or less (AARATE_1217) play one shot per shot
# instead, so a Type 96 sounds slower than an Oerlikon: Type 96 rows -> the Type 96 one-shot row 747; Type 98, Breda 20, Flak 30 (C/30) get own one-shot rows.
# (Oerlikon 4.75/s, Flak 38 3.7/s, Soviet 25 mm 4.75/s, MK 103 4.2/s, Typhoon 3.3/s a barrel keep their loops.)
STAGE4 = dict(tag='GUNSND4_1217', marker='-- GUNSND4_1217', needs='-- GUNSND3_1217',
              backup=r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_GUNSND4_20261217',
              families={
    764: ('MuzzleAA20mmType98Single', 'Type 98 20 mm (120 rpm a barrel): one 20 mm shot each; was the loop 755', SINGLE, False, AA20),
    765: ('MuzzleAA20mmBredaSingle', 'Breda 20/65 (120 rpm a barrel): one 20 mm shot each; was the loop 756', SINGLE, False, AA20),
    766: ('MuzzleAA20mmFlak30Single', '2 cm Flak 30 / C/30 (120 rpm): one 20 mm shot each; was the Flak loop 744', SINGLE, False, AA20)},
              lines=[(d, 'ContFireEfx', 743, None) for d in (46, 47, 48, 132, 254, 282, 289, 320, 323, 324, 502, 518)] +
                    [(d, 'FireEfx', None, 747) for d in (46, 47, 48, 132, 254, 282, 289, 320, 323, 324, 502, 518)] +
                    [(45, 'ContFireEfx', 753, None), (45, 'FireEfx', None, 747)] +
                    [(d, 'ContFireEfx', 755, None) for d in (386, 391)] + [(d, 'FireEfx', None, 764) for d in (386, 391)] +
                    [(d, 'ContFireEfx', 756, None) for d in (315, 635)] + [(d, 'FireEfx', None, 765) for d in (315, 635)] +
                    [(242, 'ContFireEfx', 744, None), (242, 'FireEfx', None, 766)],
              what='+ Effects[764..766] (one-shot 20 mm rows: Type 98, Breda 20, Flak 30); Type 96 rows -> one-shot row 747')

def effects_text_of(st):
    out = []
    for i, (name, comment, particle, persistent, event) in sorted(st['families'].items()):
        out += ['Effects[%d] = %s: %s' % (i, st['marker'], comment), '{', '\t[1] = ', '\t{', '\t\t["Autostart"] = true,', '\t\t["Particle"] = "%s",' % particle,
                '\t\t["Type"] = "Particle",', '\t},', '\t[2] = ', '\t{', '\t\t["Autostart"] = true,', '\t\t["Category"] = "3DEffect",',
                '\t\t["Persistent"] = %s,' % ('true' if persistent else 'false'), '\t\t["Sample"] = "%s",' % event, '\t\t["SoundType"] = "AirSpecial",',
                '\t\t["Type"] = "Sound",', '\t},', '\t["Comment"] = "%s",' % comment.replace('"', "'"), '\t["Name"] = "%s",' % name, '\t["Type"] = "Effect",', '}', '']
    return '\n'.join(out)

def planned_of(st):
    eff_old = open(os.path.join(GAME, EFFECTS_REL), 'rb').read()
    arc_old = open(os.path.join(GAME, ARCADE_REL), 'rb').read()
    if st['marker'] in eff_old.decode('latin1'): return eff_old, None, arc_old, None
    if st['needs'] not in eff_old.decode('latin1'): sys.exit('%s: install the earlier stage first' % st['tag'])
    E, D, O = blocks(eff_old.decode('latin1'), 'Effects'), blocks(arc_old.decode('latin1'), 'ArcadeTable'), overrides(arc_old.decode('latin1'), 'ArcadeTable')
    bad = ['Effects[%d] is taken' % i for i in st['families'] if i in E]
    for d, f, had, _ in st['lines']:
        got = dict(bullets(D.get(d, ''))).get(1, {}).get(f)
        got = O.get((d, f), int(got) if got else None)
        if got != had: bad.append('ArcadeTable[%d] %s is %s, expected %s' % (d, f, got, had))
    if bad: sys.exit('%s: the tables are not as expected, nothing written:\n  %s' % (st['tag'], '\n  '.join(bad)))
    dev = '\n'.join('ArcadeTable[%d]["Bullet"][1]["%s"] = %s   %s' % (d, f, 'nil' if new is None else new, st['marker']) for d, f, _, new in st['lines'])
    def add(old, text):
        s_ = old.decode('latin1'); nl = '\r\n' if '\r\n' in s_ else '\n'
        return (s_.rstrip('\r\n') + nl + text.strip('\n').replace('\n', nl) + nl).encode('latin1')
    return eff_old, add(eff_old, effects_text_of(st)), arc_old, add(arc_old, dev)

def install_of(st):
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    eff_old, eff_new, arc_old, arc_new = planned_of(st)
    if eff_new is None: return log(['%s %s: already installed, not written' % (stamp, st['tag'])])
    problems, borrowed, _ = check(eff_new.decode('latin1'), arc_new.decode('latin1'), quiet=True)
    if problems: sys.exit('%s: the new tables would have %d problems, nothing written: %s' % (st['tag'], len(problems), problems[:5]))
    lines = []
    for rel, old, new, what in ((EFFECTS_REL, eff_old, eff_new, st['what']), (ARCADE_REL, arc_old, arc_new, '%d field lines' % len(st['lines']))):
        dst, b = os.path.join(GAME, rel), os.path.join(st['backup'], rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b): shutil.copy2(dst, b)
        write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: %s. %s -> %s. Backup %s. Undo: tools/gun_sound/gun_sound.py uninstall%s.' % (stamp, st['tag'], rel, what, md5(old), md5(new), b, st['tag'][6]))
    lines.append('%s %s: rows still shared between gun families: %s. Source tools/gun_sound/gun_sound.py.' % (stamp, st['tag'], sorted(borrowed.items()) or 'none'))
    log(lines)

def uninstall_of(st):
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel in (EFFECTS_REL, ARCADE_REL):
        b, dst = os.path.join(st['backup'], rel), os.path.join(GAME, rel)
        if not os.path.exists(b): lines.append('%s %s uninstall: no backup of %s, left as it is' % (stamp, st['tag'], rel)); continue
        write_in_place(dst, open(b, 'rb').read())
        lines.append('%s %s uninstall: %s back from %s' % (stamp, st['tag'], rel, b))
    log(lines)

def write_in_place(path, data):
    with open(path, 'r+b') as f:
        f.write(data); f.truncate()

def closed():
    return subprocess.run([sys.executable, '-B', PLAYING]).returncode == 1

def log(lines):
    for path in LOGS:
        with open(path, 'a', encoding='utf-8') as f: f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))

def stage(out):
    eff_old, eff_new, arc_old, arc_new = planned()
    for rel, new, old in ((EFFECTS_REL, eff_new, eff_old), (ARCADE_REL, arc_new, arc_old)):
        os.makedirs(os.path.dirname(os.path.join(out, rel)), exist_ok=True)
        open(os.path.join(out, rel), 'wb').write(new if new is not None else old)
        print('staged', rel, '(already installed)' if new is None else '')
    problems, borrowed, _ = check((eff_new or eff_old).decode('latin1'), (arc_new or arc_old).decode('latin1'), quiet=True)
    print('after: problems %d, borrowed rows %s' % (len(problems), sorted(borrowed.items())))

def install():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    eff_old, eff_new, arc_old, arc_new = planned()
    if eff_new is None:
        return log(['%s %s: already installed, not written' % (stamp, TAG)])
    problems, borrowed, _ = check(eff_new.decode('latin1'), arc_new.decode('latin1'), quiet=True)
    if problems: sys.exit('%s: the new tables would have %d problems, nothing written: %s' % (TAG, len(problems), problems[:5]))
    lines = []
    for rel, old, new, what in ((EFFECTS_REL, eff_old, eff_new, '+ Effects[743..751] (one sound row per AA gun family)'),
                                (ARCADE_REL, arc_old, arc_new, '+ FireEfx/ContFireEfx of 30 AA devices -> their family row')):
        dst, b = os.path.join(GAME, rel), os.path.join(BACKUP, rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b): shutil.copy2(dst, b)
        write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: %s. %s -> %s. Backup %s. Undo: tools/gun_sound/gun_sound.py uninstall.' % (stamp, TAG, rel, what, md5(old), md5(new), b))
    lines.append('%s %s: families 743 Type96 loop, 744 Flak30 loop, 745 pom-pom, 746 37mm, 747 Type96 land, 748 Typhoon 25 (us_20mm), 749 Mk38 25 (50calAA single), '
                 '750 Phalanx (us_20mm), 751 CIWS 30 (jp_30mm); Elco Oerlikon 39 -> 29. Rows still sharing a family: %s. Source tools/gun_sound/gun_sound.py.' % (stamp, TAG, sorted(borrowed.items()) or 'none'))
    log(lines)

def uninstall():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel in (EFFECTS_REL, ARCADE_REL):
        b, dst = os.path.join(BACKUP, rel), os.path.join(GAME, rel)
        if not os.path.exists(b):
            lines.append('%s %s uninstall: no backup of %s, left as it is' % (stamp, TAG, rel)); continue
        write_in_place(dst, open(b, 'rb').read())
        lines.append('%s %s uninstall: %s back from %s' % (stamp, TAG, rel, b))
    log(lines)

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'check':
        problems, _, _ = check(); sys.exit(1 if problems else 0)
    if what == 'stage' and len(sys.argv) == 3: return stage(sys.argv[2])
    if what == 'stage2' and len(sys.argv) == 3:
        eff_old, eff_new, arc_old, arc_new = planned2()
        for rel, new, old in ((EFFECTS_REL, eff_new, eff_old), (ARCADE_REL, arc_new, arc_old)):
            os.makedirs(os.path.dirname(os.path.join(sys.argv[2], rel)), exist_ok=True); open(os.path.join(sys.argv[2], rel), 'wb').write(new or old)
        problems, borrowed, _ = check((eff_new or eff_old).decode('latin1'), (arc_new or arc_old).decode('latin1'), quiet=True)
        return print('stage2: problems %d, borrowed rows %s' % (len(problems), sorted(borrowed.items())))
    if what == 'stage3' and len(sys.argv) == 3:
        eff_old, eff_new, arc_old, arc_new = planned_of(STAGE3)
        for rel, new, old in ((EFFECTS_REL, eff_new, eff_old), (ARCADE_REL, arc_new, arc_old)):
            os.makedirs(os.path.dirname(os.path.join(sys.argv[2], rel)), exist_ok=True); open(os.path.join(sys.argv[2], rel), 'wb').write(new or old)
        problems, borrowed, _ = check((eff_new or eff_old).decode('latin1'), (arc_new or arc_old).decode('latin1'), quiet=True)
        return print('stage3: problems %d, borrowed rows %s' % (len(problems), sorted(borrowed.items())))
    if what == 'stage4' and len(sys.argv) == 3:
        eff_old, eff_new, arc_old, arc_new = planned_of(STAGE4)
        for rel, new, old in ((EFFECTS_REL, eff_new, eff_old), (ARCADE_REL, arc_new, arc_old)):
            os.makedirs(os.path.dirname(os.path.join(sys.argv[2], rel)), exist_ok=True); open(os.path.join(sys.argv[2], rel), 'wb').write(new or old)
        problems, borrowed, _ = check((eff_new or eff_old).decode('latin1'), (arc_new or arc_old).decode('latin1'), quiet=True)
        return print('stage4: problems %d, borrowed rows %s' % (len(problems), sorted(borrowed.items())))
    if what in ('install4', 'uninstall4'):
        if not closed(): sys.exit('%s: the game runs (playing.py is not 1): nothing written' % STAGE4['tag'])
        return install_of(STAGE4) if what == 'install4' else uninstall_of(STAGE4)
    if what in ('install3', 'uninstall3'):
        if not closed(): sys.exit('%s: the game runs (playing.py is not 1): nothing written' % STAGE3['tag'])
        return install_of(STAGE3) if what == 'install3' else uninstall_of(STAGE3)
    if what in ('install2', 'uninstall2'):
        if not closed(): sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG2)
        return install2() if what == 'install2' else uninstall2()
    if what in ('install', 'uninstall'):
        if not closed(): sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else uninstall()
    sys.exit('usage: gun_sound.py check | stage <dir> | install | uninstall | stage2 <dir> | install2 | uninstall2 | stage3 <dir> | install3 | uninstall3 | stage4 <dir> | install4 | uninstall4')

if __name__ == '__main__':
    main()
