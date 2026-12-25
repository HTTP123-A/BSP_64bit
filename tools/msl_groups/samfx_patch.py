# samfx_patch.py - SAMFX (owner 23.12, B20.11): a missile that hits an aircraft gives it the game's own death of a plane, not Kill.
# Bug: a ship SAM (luaStandardImpact) and an AAM (luaAamStep / C++ msl_aam.h) ended the plane they hit with Kill(plane). For a plane that is
# MissionEntity_Kill (926D90, way 1) -> destroyAndTell -> removeUnit: the plane leaves the world at the end of the frame, with no wreck, no
# debris, no smoke. All that was seen was the missile's own fireball (ExplosionBigPlane / ExplosionSmallPlane): "a yellow flash, then the
# SAM, the plane and the fireball are gone". A plane the gun fire (or a ram) kills dies through its life instead: chooseDeath (7CA8A0) ->
# Plane_StartNamedEffect (7BBFA0) "explosion" / "explosion_delayed" / "powerlost" / spinning -> for "explosion" message 99 -> explode()
# (Plane_HandleStateMessageKinds 7D0B80): PlaneDebris_Spawn (the airframe in burning pieces that fall), the class's explosion effect (+214h),
# then MissionEntity_Kill. The fix: luaMslDownPlane(plane) = SetFailure(plane, "explosion") (the same entry the game's own scripts use,
# Plane_StartNamedEffect), Kill only for what is no aircraft in flight (a missile shot / missile plane as target, a plane below 15 m: on a deck
# or a runway "explosion" only stops its engines while it has life, 7D0B80). The C++ AAM (msl_aam.h) calls it through LuaHost::DownPlane.
#   python -B tools/msl_groups/samfx_patch.py stage SRC [OUT]       SRC = smartweapons.lua or a stage overlay; OUT/before|after/scripts/global/smartweapons.lua
#   python -B tools/msl_groups/samfx_patch.py check [SRC] [--selftest]   the patch applies, is idempotent, problems() empty; --selftest: 5 plants caught
import os, re, sys
DEFAULT = r'D:\BSP_work\b2011\data_B2011\overlay'
FILE = os.path.join('scripts', 'global', 'smartweapons.lua')
MARK = '-- SAMFX 23.12 (samfx_patch.py)'

IMPACT = re.compile(r'(?P<i>[ \t]*)local ok, err = pcall\(Kill, plane\)(?P<n>\r?\n)')
AAM = re.compile(r'(?P<a>MissionNarrative\(spec\.name \.\. " HIT"\)\r?\n)(?P<i>[ \t]*)Kill\(shot\.plane\)(?P<n>\r?\n)')
DEF_AT = re.compile(r'(?P<n>\r?\n)function luaStandardImpact\(unit, p, targetPlane\)')
REC_ON = re.compile(r'(?P<i>[ \t]*)TorpedoSetSwimDepth = function\(t, d\) luaMslRec\("tdepth", t, d\) return luaMslInner\(s\[18\], t, d\) end(?P<n>\r?\n)')
REC_OFF = re.compile(r'(?P<i>[ \t]*)TorpedoSetSwimDepth = s\[18\](?P<n>\r?\n)')


def definition(n):
    L = [MARK + ': a missile that hits an aircraft gives it the game\'s own death of a plane (owner 23.12: "a yellow flash,',
         '-- then the SAM, the plane and the fireball are gone"). Kill(plane) took the plane out of the world at once (MissionEntity_Kill): no',
         '-- debris, no wreck, no smoke. SetFailure(plane, "explosion") is the game\'s own death of a plane hit hard (Plane_StartNamedEffect ->',
         '-- explode(): the class\'s explosion, the airframe in burning pieces that fall, then the plane leaves the world). Kill as before for what',
         '-- is no aircraft in flight: a missile (shot entry, missile plane), a plane below minHeight (on a deck "explosion" only stops its engines).',
         '-- Used by luaStandardImpact (SAM), luaAamStep and the C++ AAM (msl_luahost.h DownPlane).',
         'SmartDownPlane = SmartDownPlane or { ["failure"] = "explosion", ["minHeight"] = 15, ["missiles"] = { [1010] = true, [1011] = true, [1026] = true, [1029] = true } }',
         'function luaMslDownPlane(plane)',
         '\tif type(plane) == "table" and not plane.Shot and not plane.Dead and plane.Type ~= "PLANESQUADRON" and plane.Class and SmartDownPlane.failure and',
         '\t\t\tnot SmartMissile[plane.Class.ID] and not SamProfiles[plane.Class.ID] and not SmartDownPlane.missiles[plane.Class.ID] then',
         '\t\tlocal okP, q = pcall(GetPosition, plane)',
         '\t\tif okP and q and q.y >= SmartDownPlane.minHeight and pcall(SetFailure, plane, SmartDownPlane.failure) then',
         '\t\t\treturn',
         '\t\tend',
         '\tend',
         '\tKill(plane)',
         'end']
    return n.join(L) + n


def patch(text):
    if MARK in text: return text
    for name, rx in (('luaStandardImpact Kill', IMPACT), ('AAM hit Kill(shot.plane)', AAM), ('function luaStandardImpact', DEF_AT),
                     ('recorder TorpedoSetSwimDepth on', REC_ON), ('recorder TorpedoSetSwimDepth off', REC_OFF)):
        if len(rx.findall(text)) != 1: sys.exit('samfx_patch: smartweapons.lua: %s found %d times (want 1)' % (name, len(rx.findall(text))))
    text = IMPACT.sub(lambda m: m.group('i') + 'local ok, err = pcall(luaMslDownPlane, plane)   ' + MARK + m.group('n'), text, 1)
    text = AAM.sub(lambda m: m.group('a') + m.group('i') + 'luaMslDownPlane(shot.plane)   ' + MARK + m.group('n'), text, 1)
    text = DEF_AT.sub(lambda m: m.group('n') + definition(m.group('n')) + 'function luaStandardImpact(unit, p, targetPlane)', text, 1)
    text = REC_ON.sub(lambda m: m.group(0) + m.group('i') + '-- SAMFX 23.12: luaMslDownPlane is one "kill" (as the C++ msl_dryhost.h DownPlane); its SetFailure / Kill are not recorded' + m.group('n') +
                      m.group('i') + 's[19] = luaMslDownPlane' + m.group('n') +
                      m.group('i') + 'luaMslDownPlane = function(u) luaMslRec("kill", u) return luaMslInner(s[19], u) end' + m.group('n'), text, 1)
    text = REC_OFF.sub(lambda m: m.group(0) + m.group('i') + 'luaMslDownPlane = s[19]' + m.group('n'), text, 1)
    return text


def problems(text):
    out = []
    if text.count('function luaMslDownPlane(plane)') != 1: out.append('luaMslDownPlane is not defined once')
    if text.find('function luaMslDownPlane(plane)') > text.find('function luaStandardImpact('): out.append('luaMslDownPlane is defined after luaStandardImpact')
    body = re.search(r'function luaMslDownPlane\(plane\)(.*?)\n\s*Kill\(plane\)\r?\nend', text, re.S)
    if not body or 'pcall(SetFailure, plane, SmartDownPlane.failure)' not in body.group(1): out.append('luaMslDownPlane does not give the plane SetFailure (it would only Kill)')
    if not re.search(r'SmartDownPlane = SmartDownPlane or \{ \["failure"\] = "explosion"', text): out.append('SmartDownPlane.failure is not "explosion"')
    if IMPACT.search(text) or 'pcall(luaMslDownPlane, plane)' not in text: out.append('luaStandardImpact (SAM) still Kills the plane it hits')
    if re.search(r'"\s*HIT"\)\r?\n[ \t]*Kill\(shot\.plane\)', text) or 'luaMslDownPlane(shot.plane)' not in text: out.append('the AAM hit (luaAamStep) still Kills the plane')
    if 'luaMslDownPlane = function(u) luaMslRec("kill", u) return luaMslInner(s[19], u) end' not in text or 'luaMslDownPlane = s[19]' not in text:
        out.append('the shadow recorder (luaMslRecord) does not record luaMslDownPlane as one "kill" (the C++ dry host does)')
    return out


def read(path): return open(path, 'rb').read().decode('latin1')
def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(text.encode('latin1'))
def source(arg): return arg if arg.lower().endswith('.lua') else os.path.join(arg, FILE)

PLANTS = [('SAM back to Kill', lambda t: t.replace('pcall(luaMslDownPlane, plane)', 'pcall(Kill, plane)', 1)),
          ('AAM back to Kill', lambda t: t.replace('luaMslDownPlane(shot.plane)', 'Kill(shot.plane)', 1)),
          ('no SetFailure', lambda t: t.replace('pcall(SetFailure, plane, SmartDownPlane.failure)', 'false', 1)),
          ('recorder misses it', lambda t: t.replace('luaMslDownPlane = s[19]', '', 1)),
          ('failure renamed', lambda t: t.replace('["failure"] = "explosion"', '["failure"] = "powerlost"', 1))]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if not args or args[0] not in ('stage', 'check'): sys.exit('usage: samfx_patch.py stage|check [SRC] [OUT] [--selftest]')
    src = source(args[1] if len(args) > 1 else DEFAULT)
    before = read(src); after = patch(before)
    bad = problems(after)
    if bad: sys.exit('samfx_patch: FAIL\n  ' + '\n  '.join(bad))
    if patch(after) != after: sys.exit('samfx_patch: FAIL the patch is not idempotent')
    if args[0] == 'stage':
        out = args[2] if len(args) > 2 else os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'out', 'samfx_stage')
        write(os.path.join(out, 'before', FILE), before); write(os.path.join(out, 'after', FILE), after)
        print('samfx_patch: staged %s (%s)' % (out, 'changed' if after != before else 'already patched'))
        return
    msg = 'samfx_check: a missile hit gives the plane its own death (%s)' % ('source patched' if MARK in before else 'source not patched yet')
    if '--selftest' in sys.argv:
        for name, plant in PLANTS:
            planted = plant(after)
            if planted == after: sys.exit('samfx_check: FAIL the plant "%s" changed nothing (update the plant)' % name)
            if not problems(planted): sys.exit('samfx_check: FAIL the plant "%s" was not caught' % name)
        msg += '; %d plants caught' % len(PLANTS)
    print(msg)


if __name__ == '__main__':
    main()
