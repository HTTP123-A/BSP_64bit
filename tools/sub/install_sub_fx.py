# install_sub_fx.py - the data of the C++ submarine rules ([realism] sub_oil, sub_sensors, sub_flinch, sub_ai, sub_shells; own/ships/sub_realism.h) as a
# data overlay: the files of tools/sub/fx, all new to the game (no before\ copy: delete = undo).
#   python -B tools/sub/install_sub_fx.py stage <empty dir>     scripts/datatables/autoload/zz_realism_x_sub_fx.lua (Effects[950] SubOilSlick, [951]
#                                                              SubLeakBubbles), autoload/zz_realism_x_sub_numbers.lua (ShipGlobals.RealismSub, every
#                                                              number the C++ reads, with its source), particles/suboilslick.pes, subleakbubbles.pes
#   python -B tools/sub/install_sub_fx.py check <dir> [--game DIR] [--plant]
#        on the game seen through <dir> (its autoload .lua files and particles over the game's: also an effects.lua staged by
#        tools/sea/install_spray_fx.py, row 952): tools/checks/kept_effects.py (every effect kept, defined, with its files; its own plants) and
#        N1-N3 on the RealismSub numbers: every key of sub_realism.h kNumbers is set, inside the bounds the C++ takes (else the C++ default
#        would be used silently), no key the C++ does not know; V1-V3 on zz_realism_x_sub_speed.lua (ShipGlobals.RealismSubmergedKnots, [realism]
#        sub_speed): every submarine class of the game has its knots under water, no other class has, 5 .. 40 kn; W1-W3 the same for the night sizes
#        (zz_realism_x_sub_night.lua, [realism] night_size); S1-S2 autoload/shipglobals.lua: the mission's Lua state gets ShipGlobals, before every file that
#        writes into it (without it all these tables were silently missing in the game until 24.12). --plant: thirteen planted faults must each fail.
# The files are the source (in git), not realism_stage\overlay: realism.py deletes that folder when it runs. Used by scale_release_stage layer 15
# (sub_layer.py). Nothing in the game or the assets is written.
import os, re, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'checks'))
import kept_effects

FX = os.path.join(HERE, 'fx')
AUTO = 'scripts/datatables/autoload'
FILES = {AUTO + '/zz_realism_x_sub_fx.lua': 'zz_realism_x_sub_fx.lua', AUTO + '/zz_realism_x_sub_numbers.lua': 'zz_realism_x_sub_numbers.lua',
         AUTO + '/zz_realism_x_sub_speed.lua': 'zz_realism_x_sub_speed.lua',
         AUTO + '/zz_realism_x_sub_night.lua': 'zz_realism_x_sub_night.lua', AUTO + '/shipglobals.lua': 'shipglobals.lua', AUTO + '/zz_realism_z_night_fire.lua': 'zz_realism_z_night_fire.lua',
         'particles/suboilslick.pes': 'suboilslick.pes', 'particles/subleakbubbles.pes': 'subleakbubbles.pes'}
NUMBERS = AUTO + '/zz_realism_x_sub_numbers.lua'; SPEEDS = AUTO + '/zz_realism_x_sub_speed.lua'; NIGHTS = AUTO + '/zz_realism_x_sub_night.lua'
NO_SPEED = {996}                                                            # a decoy: no history, SubmarineDepthSpeedMul
MODERN = {974, 986, 987}                                                    # no night size: not hunted by lookouts of 1943
HEADER = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships', 'sub_realism.h')
ROWS = {950: 'SubOilSlick', 951: 'SubLeakBubbles'}


def game_of(argv):
    given = argv[argv.index('--game') + 1] if '--game' in argv else None
    game = kept_effects.game_dir(given)
    if not game: sys.exit('install_sub_fx: no game data (scripts/datatables/autoload/effects.lua) in %s' % (given or 'out/game or BSP_Source/out/game'))
    return game


def stage(out, game):
    if os.path.exists(out) and os.listdir(out): sys.exit('install_sub_fx: %s is not empty: nothing staged' % out)
    for rel, src in FILES.items():                                           # installed by a release already: the same bytes are staged again
        g = os.path.join(game, rel)
        if os.path.exists(g) and open(g, 'rb').read() != open(os.path.join(FX, src), 'rb').read():
            sys.exit('install_sub_fx: the game has another %s: merge by hand, nothing staged' % rel)
    for rel, src in FILES.items():
        q = os.path.join(out, rel); os.makedirs(os.path.dirname(q), exist_ok=True); shutil.copyfile(os.path.join(FX, src), q)
    print('install_sub_fx: staged %d new files (%s) into %s' % (len(FILES), ', '.join(sorted(os.path.basename(r) for r in FILES)), out))
    return 0


# ---- the numbers
def bounds():
    """{key: (least, most)} of sub_realism.h kNumbers"""
    t = open(HEADER, encoding='utf-8').read()
    return {k: (float(a), float(b)) for k, a, b in re.findall(r'\{"(\w+)", &Numbers::\w+, (-?[\d.]+)f, (-?[\d.]+)f\}', t)}


def value_of(expr):
    """a Lua number literal or a / b of two (1 / 3); None for anything else"""
    m = re.fullmatch(r'\s*(-?\d+(?:\.\d*)?)\s*(?:/\s*(\d+(?:\.\d*)?)\s*)?', expr)
    if not m: return None
    return float(m[1]) / float(m[2]) if m[2] else float(m[1])


def numbers_of(text):
    """{key: value or None} of the t["Key"] = value lines (comments off)"""
    code = kept_effects.lua_code(text)
    return {k: value_of(v) for k, v in re.findall(r'(?m)^\s*t\["(\w+)"\]\s*=\s*([^\r\n]*?)\s*$', code)}


def number_faults(text, known):
    bad, got = [], numbers_of(text)
    if 'ShipGlobals["RealismSub"] = t' not in text: bad.append('N0 %s does not keep its table as ShipGlobals.RealismSub' % NUMBERS)
    for k, (lo, hi) in sorted(known.items()):
        if k not in got: bad.append('N1 RealismSub.%s is not set (the C++ default would be used)' % k)
        elif got[k] is None: bad.append('N2 RealismSub.%s is not a number' % k)
        elif not lo <= got[k] <= hi: bad.append('N2 RealismSub.%s = %g outside %g .. %g: the C++ ignores it' % (k, got[k], lo, hi))
    for k in sorted(set(got) - set(known)): bad.append('N3 RealismSub.%s: no such number in sub_realism.h kNumbers' % k)
    return bad


def submarines(over, game):
    """the Class.ID of every submarine of the class table"""
    p = next(q for q in (os.path.join(r, AUTO, 'vehicleclasses.lua') for r in (over, game)) if os.path.isfile(q))
    parts = re.split(r'(?m)^\s*VehicleClass\[(\d+)\]\s*=', open(p, encoding='latin-1').read())
    return {int(i) for i, b in zip(parts[1::2], parts[2::2]) if re.search(r'\["Type"\]\s*=\s*"Submarine"', b)}


def speed_faults(text, subs):
    code = kept_effects.lua_code(text)
    got = {int(i): float(v) for i, v in re.findall(r'(?m)^\s*\[(\d+)\]\s*=\s*([\d.]+)\s*,', code)}
    bad = [] if 'ShipGlobals["RealismSubmergedKnots"] = {' in code else ['V0 %s does not set ShipGlobals.RealismSubmergedKnots' % SPEEDS]
    bad += ['V1 submarine class %d has no speed under water (it would keep SubmarineDepthSpeedMul)' % i for i in sorted(subs - set(got) - NO_SPEED)]
    bad += ['V2 class %d is no submarine' % i for i in sorted(set(got) - subs)]
    return bad + ['V3 class %d: %g kn under water, not in knots?' % (i, v) for i, v in sorted(got.items()) if not 5 <= v <= 40]


def night_faults(text, subs):
    code = kept_effects.lua_code(text)
    got = {int(i): float(v) for i, v in re.findall(r'(?m)^\s*\[(\d+)\]\s*=\s*([\d.]+)\s*,', code)}
    bad = [] if 'ShipGlobals["RealismNightSize"] = {' in code else ['W0 %s does not set ShipGlobals.RealismNightSize' % NIGHTS]
    bad += ['W1 submarine class %d has no night size (an eye would see it at 5.6-7.1 km)' % i for i in sorted(subs - set(got) - NO_SPEED - MODERN)]
    bad += ['W2 class %d is no submarine' % i for i in sorted(set(got) - subs)]
    return bad + ['W3 class %d: night size %g, want a share 0.2 .. 0.9' % (i, v) for i, v in sorted(got.items()) if not 0.2 <= v <= 0.9]


def autoload_of(over, game):
    """{lower-case name: text without comments} of the autoload folder as the mission's Lua state runs it, <over> on top of the game"""
    out = {}
    for root in (game, over):
        d = os.path.join(root, AUTO)
        for f in (os.listdir(d) if os.path.isdir(d) else []):
            if f.lower().endswith('.lua'): out[f.lower()] = kept_effects.lua_code(open(os.path.join(d, f), encoding='latin-1').read())
    return out


def state_faults(files):
    """the mission's Lua state never ran ShipGlobals.lua: one autoload file must, before the first file that uses the table"""
    makes = sorted(f for f, t in files.items() if re.search(r'(?i)^\s*DoFile\(\s*"scripts/datatables/shipglobals\.lua"\s*\)', t, re.M))
    users = sorted(f for f, t in files.items() if re.search(r'\bShipGlobals\b', re.sub(r'"[^"\n]*"', '""', t)))
    if not makes: return ['S1 no autoload file runs ShipGlobals.lua: %d files write into a table the mission does not have' % len(users)]
    return ['S2 %s uses ShipGlobals but runs before %s' % (u, makes[0]) for u in users if u < makes[0]] + ([] if len(users) >= 4 else ['S2 only %d files use ShipGlobals' % len(users)])


# ---- the effects through kept_effects.py
def view_of(game, over, tmp):
    """a folder holding gamemode.lua and the autoload .lua files of the game with those of <over> on top (what definitions() reads)"""
    shutil.copyfile(os.path.join(game, 'gamemode.lua'), os.path.join(tmp, 'gamemode.lua'))
    a = os.path.join(tmp, AUTO); os.makedirs(a)
    for root in (game, over):
        d = os.path.join(root, AUTO)
        for f in (os.listdir(d) if os.path.isdir(d) else []):
            if f.lower().endswith('.lua'): shutil.copyfile(os.path.join(d, f), os.path.join(a, f))
    return tmp


def effect_faults(game, over, d):
    """kept_effects judge on the game seen through <over>; d: kept_effects.load(game) (its defs and particle list are replaced here)"""
    tmp = tempfile.mkdtemp(prefix='sub_fx_')
    try: d['defs'] = kept_effects.definitions(view_of(game, over, tmp).replace('\\', '/'))
    finally: shutil.rmtree(tmp, ignore_errors=True)
    d['have'] = set(d['have']) | {p[len(over) + 1:].replace('\\', '/').lower() for p in kept_effects.files(os.path.join(over, 'particles').replace('\\', '/'), ('',))}
    bad, _ = kept_effects.judge(d)
    for n, name in ROWS.items():
        if d['defs'].get(n, (None,))[0] != name: bad.append('E1 Effects[%d] is %s, want %s' % (n, d['defs'].get(n, (None,))[0], name))
    return bad


def check(over, game, plant):
    over = os.path.abspath(over).replace('\\', '/')
    known = bounds()
    if len(known) < 20: sys.exit('install_sub_fx: sub_realism.h kNumbers not read (%d keys)' % len(known))
    np = os.path.join(over, NUMBERS)
    text = open(np, encoding='latin-1').read() if os.path.isfile(np) else ''
    d = kept_effects.load(game)
    v = dict(d)   # the game seen through the overlay: the selftest's plants (J2's 953 AP row among them) must start from a clean judge
    sp = os.path.join(over, SPEEDS); speed = open(sp, encoding='latin-1').read() if os.path.isfile(sp) else ''; subs = submarines(over, game)
    wp = os.path.join(over, NIGHTS); night = open(wp, encoding='latin-1').read() if os.path.isfile(wp) else ''
    if len(subs) < 10: sys.exit('install_sub_fx: %d submarine classes read from vehicleclasses.lua' % len(subs))
    bad = number_faults(text, known) + speed_faults(speed, subs) + night_faults(night, subs) + effect_faults(game, over, v)
    auto = autoload_of(over, game); bad += state_faults(auto)
    for b in bad: print('install_sub_fx (staged):', b)
    if not bad and not kept_effects.selftest(v): bad = ['kept_effects selftest']
    print('install_sub_fx: %d RealismSub numbers set within the C++ bounds, knots under water for %d submarine classes, Effects 950 / 951 kept, defined and with their files: %s'
          % (len(known), len(subs), 'FAIL (%d)' % len(bad) if bad else 'PASS'))
    if bad or not plant: return 1 if bad else 0
    plants = {
        'key_missing': lambda: number_faults(re.sub(r'(?m)^\s*t\["HuntKn"\][^\n]*\n', '', text), known),
        'out_of_bounds': lambda: number_faults(text.replace('t["CreepShare"] = 1 / 3', 't["CreepShare"] = 3', 1), known),
        'unknown_key': lambda: number_faults(text.replace('t["ShellDepth"] =', 't["ShellDepths"] =', 1), known),
        'class_missing': lambda: speed_faults(re.sub(r'(?m)^\s*\[30\] =[^\n]*\n', '', speed), subs),
        'not_a_boat': lambda: speed_faults(speed.replace('[30] =', '[2] =', 1), subs),
        'share_not_knots': lambda: speed_faults(speed.replace('[986] = 35', '[986] = 3.5', 1), subs),
        'night_class_missing': lambda: night_faults(re.sub(r'(?m)^\s*\[93\] =[^\n]*\n', '', night), subs),
        'night_not_a_boat': lambda: night_faults(night.replace('[30] =', '[2] =', 1), subs),
        'night_percent': lambda: night_faults(night.replace('[30] = 0.5', '[30] = 50', 1), subs),
        'no_shipglobals': lambda: state_faults({f: t for f, t in auto.items() if f != 'shipglobals.lua'}),
        'shipglobals_late': lambda: state_faults({('zz_zz.lua' if f == 'shipglobals.lua' else f): t for f, t in auto.items()}),
        'shipglobals_comment': lambda: state_faults(dict(auto, **{'shipglobals.lua': kept_effects.lua_code('-- ' + 'DoFile("Scripts/datatables/ShipGlobals.lua")')})),
        'no_oil_pes': None,
    }
    missed = []
    for name, f in plants.items():
        if f is None:                                                        # the oil slick particle file gone from the overlay
            tmp = tempfile.mkdtemp(prefix='sub_fx_plant_')
            try:
                shutil.copytree(os.path.join(over, 'scripts'), os.path.join(tmp, 'scripts'))
                os.makedirs(os.path.join(tmp, 'particles'))
                for p in os.listdir(os.path.join(over, 'particles')):
                    if p.lower() != 'suboilslick.pes' and os.path.isfile(os.path.join(over, 'particles', p)): shutil.copyfile(os.path.join(over, 'particles', p), os.path.join(tmp, 'particles', p))
                g = dict(kept_effects.load(game)); g['have'] = set(g['have']) - {'particles/suboilslick.pes'}   # a release has installed it already
                caught = bool(effect_faults(game, tmp.replace('\\', '/'), g))
            finally: shutil.rmtree(tmp, ignore_errors=True)
        else: caught = bool(f())
        print('install_sub_fx: plant %-14s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT')); missed += [] if caught else [name]
    if missed: print('install_sub_fx: FAIL plants not caught:', ' '.join(missed)); return 1
    print('install_sub_fx: %d plants caught' % len(plants))
    return 0


def main():
    a = [x for i, x in enumerate(sys.argv[1:]) if not x.startswith('--') and (i == 0 or sys.argv[i] != '--game')]
    if len(a) == 2 and a[0] in ('stage', 'check'):
        game = game_of(sys.argv)
        return stage(a[1], game) if a[0] == 'stage' else check(a[1], game, '--plant' in sys.argv)
    sys.exit('usage: install_sub_fx.py stage <empty dir> | check <dir> [--game DIR] [--plant]')


if __name__ == '__main__':
    sys.exit(main())
