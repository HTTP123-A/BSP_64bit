"""Flame and smoke of the missiles that fly as shots (branch mslvis, 25.12: "missiles cannot be seen in flight").

  python -B tools/scale_release_stage/mslfx_layer.py stage GAME OVERLAY OUT        write the layer into OUT (a separate folder)
  python -B tools/scale_release_stage/mslfx_layer.py check GAME OVERLAY [LAYER]    the faults of the data as it is (LAYER is read on top of OVERLAY)
  python -B tools/scale_release_stage/mslfx_layer.py plants GAME OVERLAY           the check must catch each planted fault
  python -B tools/scale_release_stage/mslfx_layer.py table                         the effects, their users, their particle budget
  python -B tools/scale_release_stage/mslfx_layer.py picture OUT.png               every effect drawn from its numbers (offline, PIL + numpy)

GAME = the base data, OVERLAY = the release overlay read first; both are only read. OUT gets new files only:
  scripts/datatables/autoload/zz_mslfx_fx.lua    Effects[860..870]
  scripts/datatables/autoload/zz_mslfx_map.lua   Bullets[id].TravelEfx (boost, or the whole flight) and TravelEfx2 (cruise)
  particles/msl_jet_*.pes, msl_smoke_*.pes       own particle files
  before/NOTHING_REPLACED.txt

Why: a missile was a kamikaze plane and its flame came from the plane's EngineEfxes. As shot kind Missile (missile_kind.h) its only flame and
trail is ShotClass::airTrail = Lua TravelEfx, and 13 of the 15 rounds had none. The C++ (missiles/missile_look.h) changes from TravelEfx to
TravelEfx2 at the end of the booster. An effect that hangs on a class field is loaded with the class, so no line in kept_effects.h.

What the numbers rest on:
- Backwards is local -Z: showAirTrail (own/weapons/shots/bomb_picture.h) makes +Z the way of flight. The effect stands in the middle of the missile.
  No emitter throws particles along -Z, so the flame is an AxialParticle (a streak with a fixed axis) in local space, elevation 0, heading 180:
  AxialKind::findAxis = turnFromAngles(90 - elevation, heading, 0).up = (sin heading, 0, cos heading). Bottom = from the place along the axis,
  2 x Length long (extentOf, particle_draw.cpp): its bright middle is Length metres behind the middle of the missile.
- A streak seen from its end is nothing, so round glows are left behind the tail too (short-lived, in the world), and a faint one lies about the missile.
- PerSec emission: living particles = rate x life, whatever the speed. PerMeter (missile_booster.pes) would grow with the speed.
- NoFilterDist: a part that is farther than this from the camera AND not in the picture when the effect starts is never made (definitions.h
  isWorthShowing), for the whole flight. Without the field a ribbon has 3000 m. That is one reason for "sometimes there is no trail".
- The ribbon keeps MaxSegmentNum points, one per MinSegmentLength: too few for speed x SegmentLifeTime and its end is cut off.
- Additive layers add up: G and B stay small or the sum goes white (install_vls_fx.py, owner 19.12).
"""
import os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
WEAPONS = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'weapons')
AUTO = 'scripts/datatables/autoload/'
FX, MAP = AUTO + 'zz_mslfx_fx.lua', AUTO + 'zz_mslfx_map.lua'
SEEN = 12000.0                                                             # metres: flame and smoke live at least this far
FILTER = 100000                                                            # NoFilterDist: no missile starts farther away than this
BUDGET = {'boost': 150, 'cruise': 60}                                      # living particles per missile
RIBBON_FADE = 6                                                            # the newest points of a ribbon are faint (wgeo): the puffs must reach past them
FIREBALL, GLOW, SMOKE = 'p_fireball_a0000.tga', 'p_glow_add.tga', 'p_animsmoke_0000.tga'   # in the game's atlas particles/textures/atl_all.ats
ROCKET_SOUND = 'planes.fev:planes/vehicles/engines/enginerocket/engine_rocket'             # the sound of Effects[341], the plain rockets

# ---- the looks. Sizes are half sizes (as the engine reads them), alpha 0..1, rates per second, lives in seconds.
#   jet:   mid = metres from the tail to the bright middle of the flame, wide = half width, bright, colour, halo = size / alpha of the round glow
#   puffs: fire = rate, life, size, alpha of the glowing bits behind the tail; smoke = rate, life, first size, last size, alpha
#   ribbon: MaxSegmentNum, MinSegmentLength, SegmentLifeTime, Width, WidthSpeed, WidthSpeedEnd, alpha 0..255
ORANGE, RED, HOT = (1.0, 0.30, 0.06), (1.0, 0.22, 0.04), (1.0, 0.55, 0.22)
LOOKS = {
    'boost':  dict(stage='boost', speed=545, jet=dict(mid=2.6, wide=1.10, bright=0.70, colour=ORANGE, halo=(3.2, 0.12)),
                   fire=(110, 0.045, 1.0, 0.45), smoke=(26, 2.8, 1.2, 6.0, 0.34)),
    'sam':    dict(stage='boost', speed=735, jet=dict(mid=2.4, wide=0.90, bright=0.70, colour=ORANGE, halo=(2.8, 0.12)),
                   fire=(130, 0.040, 0.9, 0.45), smoke=(32, 2.2, 1.0, 4.5, 0.32)),
    'aam':    dict(stage='cruise', speed=560, jet=dict(mid=1.2, wide=0.45, bright=0.65, colour=ORANGE, halo=(1.6, 0.12)),
                   fire=(110, 0.035, 0.5, 0.40), smoke=(22, 1.3, 0.5, 2.2, 0.24)),
    'turbo':  dict(stage='cruise', speed=380, jet=dict(mid=0.6, wide=0.30, bright=0.30, colour=RED, halo=(1.4, 0.06)),
                   fire=(60, 0.030, 0.3, 0.20), smoke=(12, 1.8, 0.4, 1.8, 0.10)),
    'ramjet': dict(stage='cruise', speed=545, jet=dict(mid=2.2, wide=0.75, bright=0.65, colour=ORANGE, halo=(2.8, 0.10)),
                   fire=(110, 0.040, 0.7, 0.40), smoke=(18, 1.8, 0.8, 3.2, 0.20)),
}
R_BOOST, R_FAST = (225, 15, 12, 5.0, 1.4, 1.2, 110), (250, 20, 9, 5.0, 1.4, 1.2, 110)
R_SAM, R_AAM, R_TURBO, R_RAMJET = (272, 22, 8, 4.0, 1.2, 1.0, 105), (205, 14, 5, 2.2, 0.7, 0.6, 75), (140, 14, 5, 1.6, 0.5, 0.5, 26), (186, 18, 6, 3.0, 0.9, 0.8, 60)
WHITE = (228, 228, 226)

# ---- the effects: number -> name, file tag, look, metres from the middle to the tail (measured: check L7), ribbon, sound, what it is
# 821..899 is free when every autoload file has run (zz_weapon_sound.lua makes 790..820); 950..1179 belongs to the features (kept_effects.h) and may not hang on a class field.
EFFECTS = {
    860: ('MslBoostHarpoon', 'boost_300', 'boost', 3.00, R_BOOST, True, 'booster of the Harpoon'),
    861: ('MslBoostTomahawk', 'boost_350', 'boost', 3.50, R_BOOST, True, 'booster of the Tomahawk and the YJ-18'),
    862: ('MslBoostSupersonic', 'boost_350', 'boost', 3.50, R_FAST, True, 'booster of the P-1000 and the P-700'),
    863: ('MslCruiseTurbojetS', 'turbo_300', 'turbo', 3.00, R_TURBO, False, 'turbojet of the Harpoon and the Kh-55'),
    864: ('MslCruiseTurbojetL', 'turbo_350', 'turbo', 3.50, R_TURBO, False, 'turbojet of the Tomahawk, the AGM-109 and the YJ-18'),
    865: ('MslCruiseRamjet', 'ramjet_350', 'ramjet', 3.50, R_RAMJET, True, 'ramjet of the P-1000 and the P-700'),
    866: ('MslSamStandard', 'sam_275', 'sam', 2.75, R_SAM, True, 'Standard, the whole flight'),
    867: ('MslSam5V55R', 'sam_345', 'sam', 3.45, R_SAM, True, '5V55R, the whole flight'),
    868: ('MslAamAim9', 'aam_141', 'aam', 1.41, R_AAM, True, 'AIM-9, the whole flight'),
    869: ('MslAamR33', 'aam_208', 'aam', 2.08, R_AAM, True, 'R-33, the whole flight'),
    870: ('MslAamAim120', 'aam_183', 'aam', 1.83, R_AAM, True, 'AIM-120, the whole flight'),
}
# ---- bullet -> vehicle, TravelEfx, TravelEfx2 (None = one look to the end), what it is
BULLETS = {
    176: (970, 860, 863, 'Harpoon'), 178: (972, 861, 864, 'Tomahawk'), 184: (980, 862, 865, 'P-1000'), 186: (981, 861, 864, 'YJ-18'), 188: (983, 862, 865, 'P-700'),
    182: (973, 866, None, 'Standard'), 198: (997, 867, None, '5V55R'),
    200: (1000, 864, None, 'AGM-109'), 202: (1001, 863, None, 'Kh-55'), 206: (1013, 864, None, 'AGM-109 low85'), 207: (1014, 864, None, 'AGM-109 low58'), 208: (1015, 863, None, 'Kh-55 low61'),
    194: (1010, 868, None, 'AIM-9'), 203: (1011, 869, None, 'R-33'), 1009: (1029, 870, None, 'AIM-120C'),
}
BRIEF_BOOST = {970: 3.0, 972: 6.0, 980: 5.0, 981: 5.0, 983: 5.0}              # only used when missile_look.h is not in the tree (the check says so)


# ---- the particle files (.pes text as install_vls_fx.py writes it)
def row(tabs, name, value, rnd=0.0): return '%sParam %s %.4f Const %.4f' % ('\t' * tabs, name, rnd, value)
def curve(name, points, rnd=0.0): return '\t\t\tParam %s %.4f Linear %d %s ' % (name, rnd, len(points), ' '.join('%.4f %.4f' % p for p in points))


def particle(name, texture, additive, life, alpha, colour, size=None, streak=None, anim=None, ends=False, rnd_life=10.0, spread=0.0, rise=0.0, wind=0.0):
    a = anim or (0, 0, 0)
    if streak: rows = ['\t\tParticle %s AxialParticle' % name, '\t\t{', '\t\t\tParam FollowDirection 0', '\t\t\tParam AxialScaleType Bottom', row(3, 'AngleElevation', 0), row(3, 'AngleHeading', 180),
                       row(3, 'Length', streak[0], 6.0), curve('Width', streak[1], 12.0)]
    else: rows = ['\t\tParticle %s SpriteParticle' % name, '\t\t{', curve('Size', size, 20.0), row(3, 'InitialRotation', 180, 100), row(3, 'RotationSpeed', 25, 60),
                  '\t\t\tParam RandomRotationDirection 1', '\t\t\tParam EmitLight 0', '\t\t\tParam Distort 0']
    rows += ['\t\t\tParam Layer L_alfa', '\t\t\tParam Shader %s' % ('Additive' if additive else 'Alpha'), '\t\t\tParam Texture %s' % texture, '\t\t\tParam AnimOnOff %d' % bool(anim),
             row(3, 'AnimStartFrame', a[0]), row(3, 'AnimEndFrame', a[1]), row(3, 'AnimPlaySpeed', a[2], 20), '\t\t\tParam AnimRndStartFrame 1', '\t\t\tParam AnimRandomPlay 0',
             '\t\t\tParam AnimLoop 1', '\t\t\tParam AnimFade %d' % bool(anim), '\t\t\tParam Stops %d' % ends, row(3, 'BornRatio', 1), row(3, 'Lifetime', life, rnd_life), row(3, 'TerminateAfter', 100),
             row(3, 'WindSensitivity', wind), row(3, 'Speed', spread, 30), row(3, 'VerticalSpeed', rise, 25), row(3, 'InheritedSpeed', 0), curve('Alpha', alpha)]
    return rows + [row(3, 'Color_' + k, v) for k, v in zip('RGB', colour)] + ['\t\t}']


def emitter(name, radius, rate, rows):
    """one kind of particle per emitter: rate x life of it is what lives"""
    head = ['\tEmitter %s SphereEmitter' % name, '\t{', row(2, 'EmittedSpeed', 1), row(2, 'InnerRadius', 0), row(2, 'OuterRadius', radius), '\t\tParam Looping 1', '\t\tParam FollowDirection 0', '\t\tParam Stops 1',
            row(2, 'BornRatio', 1), row(2, 'Lifetime', 0.1), '\t\tParam PartEmissionType PerSec', row(2, 'ParticleEmission', rate), '\t\tParam EmitEmissionType PerSec']
    return head + [row(2, p, 0) for p in ('EmitterEmission', 'Speed', 'VerticalSpeed', 'InheritedSpeed', 'WindSensitivity')] + rows + ['\t}']


def system(emitters, local, biggest, reach, room):
    """reach: how far from the effect its particles can be (the bounds the engine tests against the picture); room: MaxParticles"""
    rows = ['ParticleSystem System0', '{', row(1, 'MaxEmitters', len(emitters)), row(1, 'FrameRate', 60), '\tParam LocalSpace %d' % local, '\tParam UnderWater 0', '\tParam PerPixelNormal %d' % (not local),
            '\tParam SoftParticle 1', '\tParam HasReflection 1', row(1, 'LODInnerDistance', 16000), row(1, 'LODOuterDistance', 18000), row(1, 'ExtraRadius', 0 if local else 100), row(1, 'ColorBurn', 60)]
    for c in ('Ambient', 'Diffuse', 'Background'): rows += [row(1, '%s:%s' % (c, k), 128) for k in 'RGB']
    rows += [row(1, 'DiffuseAngle', 45), row(1, 'FogDensity', 0), '\tParam MaxParticleSize %.4f' % biggest, '\tLayer L_alfa', '\t{', row(2, 'MaxParticles', room), '\t\tParam Sort %d' % (not local),
             row(2, 'RenderPriority', 10), row(2, 'LODFadeIn', 0), row(2, 'LODFadeInWidth', 0), row(2, 'LODFadeOut', 16000), row(2, 'LODFadeOutWidth', 2000), '\t}']
    for e in emitters: rows += e
    return '\r\n'.join(rows + ['}', 'BoundSphere ', '{', '\tParam Coords 0.0000 0.0000 0.0000 %.4f %.4f' % (reach, 0 if local else 1000), '}', ''])


def jet_file(look, tail):
    """moves with the missile: two streaks behind the tail (a wide flickering flame, a narrow hot core) and a faint round glow about the whole missile"""
    j = LOOKS[look]['jet']; w, b, (halo, halo_alpha) = j['wide'], j['bright'], j['halo']; mid = tail + j['mid']
    flat = lambda a: [(0, 0.0), (20, a), (70, a), (100, 0.0)]
    parts = [emitter('flame', 0.0, 25, particle('flame', FIREBALL, 1, 0.16, flat(b), j['colour'], streak=(mid, [(0, w * 0.8), (50, w), (100, w * 0.7)]), anim=(0, 12, 6), ends=True)),
             emitter('core', 0.0, 15, particle('core', GLOW, 1, 0.20, flat(b), HOT, streak=(tail + j['mid'] * 0.7, [(0, w * 0.5), (50, w * 0.6), (100, w * 0.45)]), ends=True)),
             emitter('halo', 0.0, 12, particle('halo', GLOW, 1, 0.25, flat(halo_alpha), j['colour'], size=[(0, halo * 0.9), (50, halo), (100, halo * 0.9)], ends=True))]
    return system(parts, 1, 2 * mid, 2 * mid + halo, 40)


def smoke_file(look):
    """stays in the air: glowing bits just behind the tail and puffs that bridge the faint first metres of the ribbon. Alpha starts at 0, so the missile has passed before a puff shows"""
    k = LOOKS[look]; (fr, fl, fs, fa), (sr, sl, s0, s1, sa) = k['fire'], k['smoke']
    parts = [emitter('fire', 0.1, fr, particle('fire', GLOW, 1, fl, [(0, 0.0), (30, fa), (100, 0.0)], k['jet']['colour'], size=[(0, fs), (100, fs * 0.4)])),
             emitter('smoke', s0 * 0.25, sr, particle('smoke', SMOKE, 0, sl, [(0, 0.0), (2.5, sa), (55, sa * 0.6), (100, 0.0)], (0.93, 0.93, 0.93), size=[(0, s0), (35, (s0 + s1) * 0.5), (100, s1)],
                                                    anim=(0, 23, 8), rnd_life=20.0, spread=s1 * 0.12, rise=0.3, wind=0.8))]
    return system(parts, 0, s1 * 1.3, k['speed'] * sl * 1.2 + s1, 200)


# ---- the Lua
def fx_lua(effects=EFFECTS):
    out = ['-- zz_mslfx_fx.lua (tools/scale_release_stage/mslfx_layer.py, do not edit): flame, smoke and motor sound of the missiles that fly as shots.',
           '-- They hang on Bullets[..].TravelEfx / TravelEfx2 (zz_mslfx_map.lua), so they are loaded with the class. NoFilterDist: made however far away the launch is.']
    for n, (name, tag, look, _, r, sound, what) in sorted(effects.items()):
        parts = ['{ ["Autostart"] = true, ["NoFilterDist"] = %d, ["Particle"] = "%s", ["Type"] = "Particle", }' % (FILTER, f) for f in ('msl_jet_%s.pes' % tag, 'msl_smoke_%s.pes' % look)]
        parts.append('{ ["Autostart"] = true, ["HeadRadius"] = 1, ["MaxSegmentNum"] = %d, ["MinSegmentLength"] = %d, ["NoFilterDist"] = %d, ["OuterColor"] = { [1] = %d, [2] = %d, [3] = %d, [4] = %d, }, '
                     '["SegmentLifeTime"] = %d, ["TextureName"] = "cloud_snake_0000.dds", ["Type"] = "Tracer", ["UVTileLength"] = 25, ["Width"] = %g, ["WidthSpeed"] = %g, ["WidthSpeedEnd"] = %g, }'
                     % (r[0], r[1], FILTER, *WHITE, r[6], r[2], *r[3:6]))
        if sound: parts.append('{ ["Autostart"] = true, ["Category"] = "3DEffect", ["Persistent"] = true, ["PitchRnd"] = 0.01, ["Sample"] = "%s", ["SoundType"] = "Air", ["Type"] = "Sound", }' % ROCKET_SOUND)
        out += ['Effects[%d] = -- %s' % (n, what), '{'] + ['\t[%d] = %s,' % (i + 1, p) for i, p in enumerate(parts)] + ['\t["Comment"] = "%s",' % what, '\t["Name"] = "%s",' % name, '\t["Type"] = "Effect",', '}']
    return '\n'.join(out) + '\n'


def map_lua(bullets=BULLETS):
    out = ['-- zz_mslfx_map.lua (tools/scale_release_stage/mslfx_layer.py, do not edit). Runs after autoload/bulletclasses.lua, which fills Bullets.',
           '-- TravelEfx = the look from the motor start; TravelEfx2 = the look after the booster (missiles/missile_look.h), none = one look to the end.',
           'local function B(id, first, second)', '\tlocal T = Bullets or ArcadeTable', '\tif T and T[id] then T[id]["TravelEfx"] = first; T[id]["TravelEfx2"] = second end', 'end']
    return '\n'.join(out + ['B(%d, %d, %s)   -- %s (vehicle %d)' % (i, a, b or 'nil', what, v) for i, (v, a, b, what) in sorted(bullets.items())]) + '\n'


def build():
    """{path: text} of the layer"""
    files = {FX: fx_lua(), MAP: map_lua()}
    for name, tag, look, tail, *_ in EFFECTS.values():
        files['particles/msl_jet_%s.pes' % tag] = jet_file(look, tail)
        files['particles/msl_smoke_%s.pes' % look] = smoke_file(look)
    return files


# ---- reading the game: the layer's texts, then the folders in order
def read(path):
    with open(path, encoding='latin1', newline='') as f: return f.read()


class Data:
    """roots: folders, the first one wins; files: {path: text} on top of them (a value of None = the file is gone)"""
    def __init__(self, roots, files=None): self.roots, self.files, self.lists = roots, dict(files or {}), {}

    def names(self, folder):
        """{lower name: real path} of one folder, seen through all the roots"""
        if folder not in self.lists:
            got = {}
            for r in reversed(self.roots):
                d = os.path.join(r, folder)
                if os.path.isdir(d): got.update({n.lower(): os.path.join(d, n) for n in os.listdir(d)})
            self.lists[folder] = got
        return self.lists[folder]

    def path(self, rel): d, _, n = rel.rpartition('/'); return self.names(d).get(n.lower())
    def text(self, rel):
        if rel in self.files: return self.files[rel]
        p = self.path(rel); return read(p) if p else None


def vm():
    for p in (os.environ.get('BSP_LUA') or '', 'D:/BSP_work/missionkit/lua/lua_vm64.exe'):   # as class_layer.py
        if p and os.path.isfile(p): return p
    return shutil.which('lua5.1') or shutil.which('luajit')


RUN = r'''
PC = true
function DoFile(n) n = string.lower(string.gsub(n, "\\", "/")); assert(loadfile(assert(files[n], "no file " .. n)))() end
for _, n in ipairs(order) do DoFile(n) end
local function show(...) local t = {...}; for i = 1, select("#", ...) do t[i] = tostring(t[i]) end print(table.concat(t, "|")) end
for i, b in pairs(Bullets) do if type(b) == "table" then show("B", i, b.Type, b.KamikazePlaneClass, b.TravelEfx, b.TravelEfx2, b.Mesh or b.Model) end end
for i, e in pairs(Effects) do if type(e) == "table" then
	show("E", i, e.Name)
	for k, p in pairs(e) do if type(p) == "table" then local c = p.OuterColor or {}
		show("P", i, k, p.Type, p.Particle, p.TextureName, p.NoFilterDist, p.MaxSegmentNum, p.MinSegmentLength, p.SegmentLifeTime, p.Sample, c[4]) end end
end end
print("done")
'''
FOLDERS = ('', 'scripts', 'scripts/global', 'scripts/datatables', 'scripts/datatables/autoload', 'scripts/datatables/classtables', 'scripts/datatables/classtables/arcade', 'scripts/datatables/classtables/realistic')
FIRST = ['scripts/fundamentals.lua', 'scripts/global/luamw_init.lua', *('scripts/datatables/%sglobals.lua' % n for n in ('', 'ship', 'plane'))]   # as class_layer.py


def autoload(data):
    """the order of the engine: MissionLua_RunScriptFolder (886370) runs the list of VFS_EnumerateResources, which is the folder's list (NTFS: by name without case; file_posix.h sorts the same way)"""
    return sorted(f for f in {AUTO + n for n in data.names(AUTO[:-1]) if n.endswith('.lua')} | {f for f in data.files if f.startswith(AUTO)} if data.files.get(f, '') is not None)


def number(t): return None if t in ('nil', '') else float(t)


def run_lua(data):
    """what the tables hold after every autoload file has run in the engine's order: bullets, effects, faults"""
    if not vm(): return {}, {}, ['L0 no Lua 5.1 VM (set BSP_LUA): nothing was checked']
    with tempfile.TemporaryDirectory(prefix='mslfx_') as d:
        d = d.replace('\\', '/'); at = {}
        for folder in FOLDERS:
            for n, p in data.names(folder).items():
                if n.endswith('.lua'): at[(folder + '/' + n).lstrip('/')] = p.replace('\\', '/')
        for i, (rel, t) in enumerate(data.files.items()):
            if rel.endswith('.lua') and t is not None:
                at[rel] = '%s/%d.lua' % (d, i)
                with open(at[rel], 'w', encoding='latin1', newline='') as f: f.write(t)
        quoted = lambda t: '"%s"' % t
        with open(d + '/run.lua', 'w', encoding='latin1') as f:
            f.write('files={%s}\norder={%s}\n%s' % (',\n'.join('["%s"]="%s"' % x for x in at.items()), ','.join(map(quoted, FIRST + autoload(data))), RUN))
        r = subprocess.run([vm(), d + '/run.lua'], capture_output=True, text=True, encoding='latin1', timeout=120, creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
    lines = r.stdout.splitlines(); bullets, effects = {}, {}
    if r.returncode or 'done' not in lines: return {}, {}, ['L0 the autoload folder does not run: ' + ((r.stderr or r.stdout).strip().splitlines() or ['exit %d' % r.returncode])[0]]
    for l in lines:
        c = l.split('|')
        if c[0] == 'B' and c[1].isdigit(): bullets[int(c[1])] = dict(type=c[2], vehicle=number(c[3]) if c[3].replace('.', '').isdigit() else None, first=number(c[4]), second=number(c[5]), mesh=c[6])
        if c[0] == 'E': effects.setdefault(c[1], dict(name='', parts=[]))['name'] = c[2]
        if c[0] == 'P': effects.setdefault(c[1], dict(name='', parts=[]))['parts'].append(dict(type=c[3], particle=c[4], texture=c[5], filter=number(c[6]), points=number(c[7]), piece=number(c[8]), life=number(c[9]), sample=c[10], alpha=number(c[11])))
    return bullets, {int(k): v for k, v in effects.items() if k.isdigit()}, []


def pes(text):
    """a .pes as the check needs it: the switches of the system, the emitters with their particles"""
    head = text.split('\tEmitter ', 1)[0]
    first = lambda t, name, default=None: (lambda m: float(m[1]) if m else default)(re.search(r'Param %s (?:-?[\d.]+ (?:Const |(?:Linear|Hermite) \d+ -?[\d.]+ ))?(-?[\d.]+)' % name, t))
    word = lambda t, name: (lambda m: m[1] if m else None)(re.search(r'Param %s (\S+)' % name, t))
    spread = lambda t, name: (lambda m: float(m[1]) if m else 0.0)(re.search(r'Param %s (-?[\d.]+) ' % name, t))
    out = dict(local=first(head, 'LocalSpace'), seen=min(first(head, 'LODInnerDistance', 3000), first(head, 'LODFadeOut', 14000)), room=first(head, 'MaxParticles', 0), kinds=[])
    m = re.search(r'BoundSphere\s*\{\s*Param Coords \S+ \S+ \S+ (\S+) (\S+)', text); out['reach'] = float(m[1]) + float(m[2]) if m else 0.0
    for e in text.split('\tEmitter ')[1:]:
        own, *kinds = re.split(r'\n\t\tParticle ', e)
        for k in kinds:
            life = first(k, 'Lifetime', 1.0)
            out['kinds'].append(dict(name=k.split()[0], streak='AxialParticle' in k.split('\n', 1)[0], additive=word(k, 'Shader') == 'Additive', texture=word(k, 'Texture'), life=life,
                                     by=word(own, 'PartEmissionType'), rate=first(own, 'ParticleEmission', 0.0) * first(k, 'BornRatio', 1.0), most=life * (1 + spread(k, 'Lifetime') / 100),
                                     elevation=first(k, 'AngleElevation', 0.0), heading=first(k, 'AngleHeading', 0.0), align=word(k, 'AxialScaleType'), length=first(k, 'Length', 0.0),
                                     colour=[first(k, 'Color_' + c, 1.0) for c in 'RGB']))
    return out


def alive(system, speed): return sum(k['rate'] * k['most'] * (speed if k['by'] == 'PerMeter' else 1.0) for k in system['kinds'])


def tail_of(path):
    """metres from the middle of a missile to its tail. The meshes of the AAMs carry a long flame cone behind it, so the nose is the measure: the missiles stand on their middle"""
    sys.path.insert(0, os.path.join(REPO, 'tools', 'mod', 'validate'))
    import mmodio
    model, lo, hi = mmodio.Model(path), 0.0, 0.0
    for item in model.items:
        for r in item['res']:
            chunk = model.resources[r]
            if chunk.name.lower() != 'mesh': continue
            for vs, cvf in mmodio.mesh_parts(chunk)[0]:
                attrs = mmodio.decode_stream(vs, cvf)[1]
                if 'p' in attrs: z = mmodio.xf(attrs['p'][:, :3], item['w'])[:, 2]; lo, hi = min(lo, float(z.min())), max(hi, float(z.max()))
    return min(-lo, hi)


# ---- what the C++ says
def int_list(text, name):
    m = re.search(r'\b%s\[\]\s*=\s*\{([^}]*)\}' % name, text); return [int(x) for x in re.findall(r'\d+', m[1])] if m else []


def missile_vehicles(): t = read(os.path.join(WEAPONS, 'missile_kind.h')); return int_list(t, 'kSwitchedShipMissiles') + int_list(t, 'kSwitchedAirMissiles')


def boost_table():
    """{vehicle: seconds > 0} of missiles/missile_look.h: rows {970, 3.0f, ...}; kToTheEnd = burns all the way = no second look"""
    p = os.path.join(WEAPONS, 'missiles', 'missile_look.h')
    if not os.path.isfile(p): return dict(BRIEF_BOOST), 'the table in this file (missile_look.h is not in the tree)'
    known = set(missile_vehicles()); rows = {int(v): float(s) for v, s in re.findall(r'\{\s*(\d{3,4})\s*,\s*(\d+(?:\.\d*)?)f?\b', re.sub(r'//[^\n]*', '', read(p))) if int(v) in known}
    return {v: s for v, s in rows.items() if s > 0}, 'missile_look.h'


def feature_numbers():
    """numbers a class field may not name (tools/checks/kept_effects.py)"""
    t = read(os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'effects', 'kept_effects.h')); a, b = (int(re.search(r'\b%s\s*=\s*(\d+)' % n, t)[1]) for n in ('kFeatureEffectFirst', 'kFeatureEffectLast'))
    return set(range(a, b + 1)) | set(int_list(t, 'kOlderFeatureEffects'))


def speeds(data):
    """{vehicle: (cruise, the highest)} m/s of smartweapons.lua"""
    t, out = data.text('scripts/global/smartweapons.lua') or '', {}
    for v, body in re.findall(r'(?m)^(?:SmartMissile = \{)?\s*\[(\d+)\] = \{([^\n]*)', t):
        get = lambda k: (lambda m: float(m[1]) if m else None)(re.search(r'(?:\["%s"\]|\b%s) = ([\d.]+)' % (k, k), body))
        if get('cruise'): out.setdefault(int(v), (get('cruise'), max(get('cruise'), get('sprint') or 0)))
        elif get('flightRange') and get('speed'): out.setdefault(int(v), (700 * get('speed'),) * 2)   # SAM: MaxSpd 700 x profile
    for pairs in re.findall(r'for new, src in pairs\(\{([^}]*)\}\)', t):    # classes that fly as another one
        for new, src in re.findall(r'\[(\d+)\] = (\d+)', pairs):
            if int(src) in out: out.setdefault(int(new), out[int(src)])
    return out


# ---- the check
def check(data, notes=None):
    notes = [] if notes is None else notes
    bullets, effects, bad = run_lua(data)
    if bad: return bad
    wanted, (boost, source), fast, files, tails = missile_vehicles(), boost_table(), speeds(data), {}, {}
    notes.append('boost seconds from ' + source); notes.append('Lua: every file of autoload ran in the engine\'s order in the Lua 5.1 VM ' + vm())
    if len(wanted) < 10: bad.append('L1 missile_kind.h: the lists of the missiles were not read')
    atlas = set(re.findall(r'TextureItem \S*/(\S+)\.\w+', data.text('particles/textures/atl_all.ats') or ''))
    ribbons = {p['texture'] for n, e in effects.items() if n not in EFFECTS for p in e['parts'] if p['type'] == 'Tracer'}
    mine = {n: e for n, e in effects.items() if n in EFFECTS and e['name'] == EFFECTS[n][0]}
    def particles(f):
        if f not in files: t = data.text('particles/' + f); files[f] = pes(t) if t is not None else None
        return files[f]
    def looks_at(who, vehicle, field, n, stage, speed, mesh):
        """one effect of one missile: flame, smoke, how far, how many"""
        e = effects.get(int(n))
        if not e: bad.append('L1 %s: %s = %d is no effect' % (who, field, n)); return
        what = '%s %s = %d %s' % (who, field, n, e['name']); systems = {}
        for p in e['parts']:
            if p['type'] == 'Particle': systems[p['particle']] = particles(p['particle'])
            if p['type'] in ('Particle', 'Tracer') and (p['filter'] or 0) < SEEN: bad.append('L2 %s: part %s has NoFilterDist %s: a launch out of the picture and farther away never gets it' % (what, p['particle'] if p['type'] == 'Particle' else 'ribbon', p['filter']))
        for f, s in systems.items():
            if s is None: bad.append('L1 %s: particles/%s is missing' % (what, f)); continue
            if s['seen'] < SEEN: bad.append('L2 %s: %s is gone beyond %.0f m (wanted %.0f)' % (what, f, s['seen'], SEEN))
            for k in s['kinds']:
                if k['texture'] and k['texture'].rsplit('.', 1)[0] not in atlas: bad.append('L6 %s: %s: texture %s is not in the atlas' % (what, f, k['texture']))
            if not s['local'] and s['reach'] < speed * max(k['most'] for k in s['kinds']): bad.append('L6 %s: %s: bounds %.0f m, its smoke hangs %.0f m behind' % (what, f, s['reach'], speed * max(k['most'] for k in s['kinds'])))
            if alive(s, speed) > s['room']: bad.append('L5 %s: %s: room for %d particles, %d live' % (what, f, s['room'], alive(s, speed)))
        systems = [s for s in systems.values() if s]; ribbon = [p for p in e['parts'] if p['type'] == 'Tracer']
        if not any(k['additive'] for s in systems for k in s['kinds']): bad.append('L1 %s: no flame' % what)
        if not any(not k['additive'] for s in systems for k in s['kinds']) or not ribbon: bad.append('L1 %s: no smoke (%s)' % (what, 'no ribbon' if not ribbon else 'no puffs'))
        total = sum(alive(s, speed) for s in systems)
        if total > BUDGET[stage]: bad.append('L5 %s: %d particles live, at most %d in the %s' % (what, total, BUDGET[stage], stage))
        for p in ribbon:
            need = speed * p['life'] / p['piece'] + 3
            if p['points'] < need: bad.append('L6 %s: the ribbon has %d points, %d are needed at %.0f m/s: its end is cut off' % (what, p['points'], need, speed))
            if p['texture'] not in ribbons: bad.append('L6 %s: ribbon texture %s: no effect of the game uses it' % (what, p['texture']))
            bridge = max([speed * k['life'] for s in systems for k in s['kinds'] if not k['additive']] or [0])
            if bridge < RIBBON_FADE * p['piece']: bad.append('L6 %s: the puffs reach %.0f m, the ribbon begins at %.0f m: a gap' % (what, bridge, RIBBON_FADE * p['piece']))
        streaks = [k for s in systems if s['local'] for k in s['kinds'] if k['streak']]
        if n in mine:                                                      # the place of the flame is known for our own files only
            if mesh not in tails: tails[mesh] = tail_of(data.path(mesh)) if data.path(mesh) else None
            if tails[mesh] is None: bad.append('L7 %s: mesh %s is missing' % (what, mesh))
            if not streaks: bad.append('L7 %s: no streak behind the tail' % what)
            for k in streaks:
                if k['align'] != 'Bottom' or k['elevation'] or k['heading'] != 180: bad.append('L7 %s: %s does not point backwards (elevation %g heading %g %s)' % (what, k['name'], k['elevation'], k['heading'], k['align']))
                if tails[mesh] and not tails[mesh] + 0.2 <= k['length'] <= tails[mesh] + 4: bad.append('L7 %s: the middle of %s is %.2f m behind the middle of the missile, the tail of %s is at %.2f' % (what, k['name'], k['length'], mesh, tails[mesh]))
                if k['colour'][1] > 0.6 or k['colour'][2] > 0.25: bad.append('L6 %s: %s: green / blue %.2f / %.2f add up to white' % (what, k['name'], *k['colour'][1:]))
    met = set()
    for i, b in sorted(bullets.items()):
        v = b['vehicle'] and int(b['vehicle'])
        if v not in wanted: continue
        met.add(v); who = 'bullet %d (vehicle %d%s)' % (i, v, ' ' + BULLETS[i][3] if i in BULLETS else ''); cruise, top = fast.get(v, (900, 900))
        mesh = 'models/' + b['mesh'].replace('\\', '/').lower()
        if v not in fast: bad.append('L6 %s: no speed in smartweapons.lua' % who)
        two = v in boost
        if not b['first']: bad.append('L1 %s: no TravelEfx: no flame and no smoke in flight' % who)
        else: looks_at(who, v, 'TravelEfx', b['first'], 'boost' if two or v in (973, 997, 998) else 'cruise', cruise if two else top, mesh)
        if two and not b['second']: bad.append('L3 %s: a booster of %g s but no TravelEfx2' % (who, boost[v]))
        elif two and b['second'] == b['first']: bad.append('L3 %s: TravelEfx2 is the same effect as TravelEfx' % who)
        elif b['second'] and not two: bad.append('L3 %s: no booster, but TravelEfx2 = %d' % (who, b['second']))
        elif b['second']: looks_at(who, v, 'TravelEfx2', b['second'], 'cruise', top, mesh)
    notes += ['vehicle %d: in missile_kind.h, but no bullet has it' % v for v in wanted if v not in met]
    # our numbers: nobody else's, before or after us
    # (found by running the folder without us: zz_weapon_sound.lua makes copies in a loop and leaves a number out when it is taken, so no text shows it)
    if FX in data.files or data.path(FX):
        others = Data(data.roots, {**data.files, FX: None, MAP: None}); others.lists = data.lists
        taken, fault = run_lua(others)[1:]; closed = feature_numbers(); names = [e['name'] for e in effects.values()]; bad += fault
        for n in sorted(EFFECTS):
            if n in taken: bad.append('L4 Effects[%d] is not free: %s has it' % (n, taken[n]['name']))
            if n in closed: bad.append('L4 Effects[%d] belongs to the feature effects (kept_effects.h): a class field may not name it' % n)
            if n not in mine: bad.append('L4 Effects[%d] is not %s when the folder has run' % (n, EFFECTS[n][0]))
            elif names.count(EFFECTS[n][0]) > 1: bad.append('L4 the name %s is taken' % EFFECTS[n][0])
    return bad


def plants(game, overlay):
    good, sub = build(), lambda files, rel, a, b: {**files, rel: files[rel].replace(a, b, 1) if a in files[rel] else sys.exit('plant: %r is not in %s' % (a, rel))}
    jet, puffs = 'particles/msl_jet_boost_300.pes', 'particles/msl_smoke_boost.pes'
    free = min(EFFECTS)
    cases = [
        ('a missile without an effect', sub(good, MAP, 'B(176, 860, 863)', ''), 'bullet 176 (vehicle 970 Harpoon): no TravelEfx'),
        ('a later file takes the effect away', {**good, AUTO + 'zz_zzz.lua': 'Bullets[203]["TravelEfx"] = nil\n'}, 'bullet 203 (vehicle 1011 R-33): no TravelEfx'),
        ('a booster without a cruise look', sub(good, MAP, 'B(178, 861, 864)', 'B(178, 861, nil)'), 'no TravelEfx2'),
        ('the same look twice', sub(good, MAP, 'B(184, 862, 865)', 'B(184, 862, 862)'), 'the same effect'),
        ('a cruise look on a SAM', sub(good, MAP, 'B(182, 866, nil)', 'B(182, 866, 863)'), 'no booster, but TravelEfx2'),
        ('an effect that is not there', sub(good, MAP, 'B(198, 867, nil)', 'B(198, 880, nil)'), 'is no effect'),
        ('a particle file is gone', {**good, puffs: None}, 'msl_smoke_boost.pes is missing'),
        ('no flame', sub(good, FX, '"msl_jet_turbo_300.pes"', '"smoke_giant.pes"'), '863 MslCruiseTurbojetS: no streak behind the tail'),
        ('no ribbon', sub(good, FX, '["Type"] = "Tracer"', '["Type"] = "Rumble"'), 'no smoke (no ribbon)'),
        ('the flame ends at 3 km', sub(good, jet, 'LODInnerDistance 0.0000 Const 16000', 'LODInnerDistance 0.0000 Const 3000'), 'gone beyond 3000 m'),
        ('a ribbon that may not be made', sub(good, FX, '["MinSegmentLength"] = 15, ["NoFilterDist"] = 100000,', '["MinSegmentLength"] = 15,'), 'part ribbon has NoFilterDist'),
        ('a ribbon that ends early', sub(good, FX, '["MaxSegmentNum"] = 272', '["MaxSegmentNum"] = 60'), 'its end is cut off'),
        ('too many particles', sub(good, puffs, 'ParticleEmission 0.0000 Const 26.0', 'ParticleEmission 0.0000 Const 126.0'), 'at most 150'),
        ('puffs per metre', sub(good, 'particles/msl_smoke_aam.pes', 'PartEmissionType PerSec', 'PartEmissionType PerMeter'), 'at most 60'),
        ('a flame that points forward', sub(good, jet, 'AngleHeading 0.0000 Const 180', 'AngleHeading 0.0000 Const 0'), 'does not point backwards'),
        ('a flame inside the hull', sub(good, jet, 'Length 6.0000 Const 5.6', 'Length 6.0000 Const 1.6'), 'the tail of'),
        ('a texture that is not in the atlas', sub(good, puffs, SMOKE, 'p_white_smoke.tga'), 'not in the atlas'),
        ('a number of another effect', {**good, AUTO + 'zz_other_fx.lua': 'Effects[%d] = { ["Name"] = "Other", ["Type"] = "Effect" }\n' % free}, 'Effects[%d] is not free' % free),
        ('a loop that takes free numbers', {**good, AUTO + 'zz_zloop.lua': 'for n = 850, 899 do if not Effects[n] then Effects[n] = { ["Name"] = "Copy" .. n } end end\n'}, 'Effects[%d] is not free: Copy' % free),
        ('a Lua fault', sub(good, FX, 'Effects[865] = ', 'Effects[865] = = '), 'L0 the autoload folder does not run'),
    ]
    missed = 0
    for what, files, expect in cases:
        hit = [b for b in check(Data([overlay, game], files)) if expect in b]; missed += not hit
        print('plant: %-36s %s' % (what, 'caught: ' + hit[0][:170] if hit else 'NOT CAUGHT'))
    clean = check(Data([overlay, game], good))
    print('plants: %d of %d caught; without a plant: %s' % (len(cases) - missed, len(cases), 'PASS' if not clean else 'FAIL ' + clean[0]))
    return int(bool(missed or clean))


def report(data, title):
    notes = []; bad = check(data, notes)
    for b in bad: print('mslfx_layer:', b)
    for n in notes: print('note:', n)
    silent = len({b.split(':')[0] for b in bad if 'no TravelEfx:' in b})
    print('mslfx_layer check %s: %s' % (title, 'PASS (%d missile rounds, %d effects)' % (len(BULLETS), len(EFFECTS)) if not bad else 'FAIL, %d faults, %d rounds without any flame' % (len(bad), silent)))
    return int(bool(bad))


def stage(game, overlay, out):
    if os.path.abspath(out) in (os.path.abspath(game), os.path.abspath(overlay)): raise SystemExit('use a separate overlay folder')
    files = build(); data = Data([overlay, game], files)
    there = [f for f in files if data.path(f)]
    if there: raise SystemExit('mslfx_layer: in GAME or OVERLAY already: ' + ', '.join(there))
    if report(data, 'before writing'): raise SystemExit('mslfx_layer: check failed, nothing written')
    files['before/NOTHING_REPLACED.txt'] = 'mslfx_layer adds %d files (%s, %s, particles/msl_jet_*.pes, particles/msl_smoke_*.pes); it replaces no file of the game or overlay.\n' % (len(files), FX, MAP)
    for rel, t in files.items():
        p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', encoding='latin1', newline='') as f: f.write(t)
    print('mslfx_layer: %d files -> %s' % (len(files), out))


def table():
    files = build()
    for n, (name, tag, look, tail, r, sound, what) in sorted(EFFECTS.items()):
        a, b = (sum(k['rate'] * k['most'] for k in pes(files[f])['kinds']) for f in ('particles/msl_jet_%s.pes' % tag, 'particles/msl_smoke_%s.pes' % look))
        users = ', '.join('%d%s' % (i, '' if x[1] == n else ' (cruise)') for i, x in sorted(BULLETS.items()) if n in x[1:3])
        print('%d %-20s %-7s particles %3.0f + %3.0f of %3d, ribbon %d x %d m, %d s; %s; bullets %s' % (n, name, look, a, b, BUDGET[LOOKS[look]['stage']], r[0], r[1], r[2], 'rocket sound' if sound else 'no sound', users))


def picture(path):
    """Each effect from its numbers with soft round spots instead of the textures: a sketch of place, size and brightness, not the game's renderer.
    Left: from the side, 1 px = 0.25 m, day sky above and night below. Right: the trail from far, 1 px = 10 m, 4 px high at least."""
    import numpy as np
    from PIL import Image, ImageDraw
    rng, files = np.random.default_rng(1), build(); order = sorted(EFFECTS); W, H, X = 1500, 150, 900
    canvas = np.zeros((H * len(order), W, 3), np.float32); labels = []
    def spot(img, x, y, rx, ry, colour, alpha, additive):
        x0, x1, y0, y1 = max(0, int(x - rx)), min(img.shape[1], int(x + rx) + 2), max(0, int(y - ry)), min(img.shape[0], int(y + ry) + 2)
        if x0 >= x1 or y0 >= y1: return
        gx, gy = np.meshgrid((np.arange(x0, x1) - x) / max(rx, 0.7), (np.arange(y0, y1) - y) / max(ry, 0.7)); a = (np.clip(1 - gx * gx - gy * gy, 0, 1) ** 1.5 * alpha)[..., None]
        part = img[y0:y1, x0:x1]; part[:] = part + a * np.array(colour) if additive else part * (1 - a) + a * np.array(colour)
    for line, n in enumerate(order):
        name, tag, look, tail, r, _, what = EFFECTS[n]; k, j = LOOKS[look], LOOKS[look]['jet']; users = [v for v, a, b, _ in BULLETS.values() if n in (a, b)]
        v = {'boost': 250 if r is R_BOOST else 510, 'sam': 680, 'aam': 520, 'turbo': 240, 'ramjet': 520}[look]
        for half, sky, light in ((0, (0.42, 0.55, 0.70), 0.93), (1, (0.02, 0.03, 0.06), 0.25)):
            img = np.ones((H // 2, W, 3), np.float32) * np.array(sky, np.float32); y, near, far = H // 4, img[:, :X - 10], img[:, X:]
            px, mx = 4.0, X - 80                                           # near: pixels per metre, the middle of the missile
            count, life, w0, g0, g1, a0 = r[1], r[2], r[3], r[4], r[5], r[6] / 255.0
            for step in range(0, mx + 4, 3):                               # the ribbon: alpha and width by age, faint in the newest points
                d = step / px; age = d / v; w = (w0 * 0.5 + g0 * age) * px; fade = min(1, d / (RIBBON_FADE * count)); spot(near, mx - step, y, max(3, w), w, (light,) * 3, a0 * fade * 0.55, 0)
            (fr, fl, fs, fa), (sr, sl, s0, s1, sa) = k['fire'], k['smoke']
            for q in range(int(sr * sl)):
                age = (q + rng.random()) / sr; t = age / sl; a = sa * (t / 0.025 if t < 0.025 else 1 - 0.76 * (t - 0.025) if t < 0.55 else 0.6 * (1 - t) / 0.45); size = (s0 + (s1 - s0) * t ** 0.7) * px
                spot(near, mx - v * age * px, y + rng.normal() * s1 * 0.1 * px, size, size, (light,) * 3, max(a, 0), 0)
            near[y - 1:y + 1, int(mx - tail * px):int(mx + tail * px)] = 0.5 * light
            for q in range(int(fr * fl) + 1):
                age = (q + 0.5) / fr; t = min(age / fl, 1); spot(near, mx - v * age * px, y, fs * px, fs * px, j['colour'], fa * (t / 0.3 if t < 0.3 else (1 - t) / 0.7), 1)
            for _ in range(4): mid = (tail + j['mid']) * px; spot(near, mx - mid, y, mid * 0.95, j['wide'] * px, j['colour'], j['bright'] * 0.6, 1)
            for _ in range(3): mid = (tail + j['mid'] * 0.7) * px; spot(near, mx - mid, y, mid * 0.95, j['wide'] * 0.6 * px, HOT, j['bright'] * 0.6, 1)
            for _ in range(3): spot(near, mx, y, j['halo'][0] * px, j['halo'][0] * px, j['colour'], j['halo'][1] * 0.6, 1)
            for step in range(0, 560):                                     # far: the whole ribbon
                d = step * 10.0; age = d / v
                if age < life and d < r[0] * r[1]: spot(far, 575 - step, y, 1.2, max(1.0, (w0 * 0.5 + g0 * age) / 10), (light,) * 3, a0 * (1 - age / life) * min(1, d / (RIBBON_FADE * count)), 0)
            spot(far, 575, y, 2.5, 2.5, j['colour'], j['bright'], 1); canvas[line * H + half * (H // 2):line * H + (half + 1) * (H // 2)] = img
        labels.append((line * H + 3, '%d %s: %s, %d m/s' % (n, name, what, v)))
    im = Image.fromarray((np.clip(canvas, 0, 1) * 255).astype(np.uint8)); d = ImageDraw.Draw(im)
    for y, t in labels: d.text((8, y), t, fill=(255, 255, 255)); d.text((X + 4, y), 'the trail, 1 px = 10 m', fill=(255, 255, 255))
    im.save(path); print('picture:', path)


def main():
    a = sys.argv[1:]
    if len(a) == 4 and a[0] == 'stage': stage(*a[1:])
    elif len(a) in (3, 4) and a[0] == 'check': return report(Data(a[3:] + [a[2], a[1]]), 'with ' + a[3] if a[3:] else 'of ' + a[2])
    elif len(a) == 3 and a[0] == 'plants': return plants(a[1], a[2])
    elif a == ['table']: table()
    elif len(a) == 2 and a[0] == 'picture': picture(a[1])
    else: raise SystemExit(__doc__)
    return 0


if __name__ == '__main__': sys.exit(main())
