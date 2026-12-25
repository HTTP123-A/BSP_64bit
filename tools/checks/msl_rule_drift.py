# msl_rule_drift.py - check: the missile rules of the C++ (src/shared/msl_*.h) and of the shipped smartweapons.lua stay the same.
# Bug class (18/12): LostClimb (a missile that lost its target climbs and bursts above the masts, owner 17/12) lived only in the C++; the shipped
# Lua (the SAM fallback, SmartSamStep.native ~= true, and the reference of tools/msl_groups/msl_step_gate.sh) did not have it -> "SAM ticks differ"
# in both gates, and the two paths flew differently. smartweapons.lua is game data (assets/, untracked), so the C++ constants and the text of
# the rule are compared here, cheaply, on every build (tools/build/player.py names()); the behaviour is compared by msl_step_gate.sh.
# 18/12 (mslretarget): also the lost-target policy table (src/shared/msl_policy.h vs SmartLostPolicy), its constants, the retarget log text and call sites.
# 23.12 (samfx): a missile that hits an aircraft gives it the game's own death (Lua luaMslDownPlane: SetFailure "explosion", C++ msl_aam.h
# h.DownPlane -> LuaHost calls luaMslDownPlane, dry host records it as "kill" as the Lua recorder does). Kill(plane) took the plane out of the world
# at once: no debris, no wreck ("a yellow flash, then the SAM, the plane and the fireball are gone", owner 23.12). The C++ side is checked always;
# the Lua side only once the data has luaMslDownPlane (samfx layer, tools/msl_groups/samfx_patch.py); before that one NOTE line.
#   python -B tools/checks/msl_rule_drift.py [game dir]      exit 0 = same, 1 = drift (listed), 2 = INFRA (nothing to compare: no Lua / no rule found)
#   python -B tools/checks/msl_rule_drift.py --plant          the samfx rule catches its 5 plants (C++ and Lua texts with the bug put back)
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
def read(p): return open(p, encoding='latin-1').read()

def samfx_rule(aam, host, dry, L):
    """(drift lines, note): the missile-on-a-plane rule (23.12) on the C++ texts and the Lua"""
    bad = []
    hit = re.search(r'if \(distance <= fuse\) \{(.*?)return true;', aam, re.S)
    if not hit: return ['C++ msl_aam.h: the AAM hit block (distance <= fuse) is not found'], ''
    if 'h.DownPlane(plane);' not in hit.group(1) or re.search(r'h\.Kill\(plane\)', hit.group(1)): bad.append('C++ msl_aam.h: the AAM hit Kills the plane (want h.DownPlane(plane): its own death)')
    dp = re.search(r'void DownPlane\(Ent u\) \{(.*?)\n    \}', host, re.S)
    if not dp or '"luaMslDownPlane"' not in dp.group(1): bad.append('C++ msl_luahost.h: DownPlane does not call luaMslDownPlane')
    if not re.search(r'void DownPlane\(Ent u\) \{ Record\(kCmdKill, u\); \}', dry): bad.append('C++ msl_dryhost.h: DownPlane is not recorded as kCmdKill (the Lua recorder records "kill")')
    if 'function luaMslDownPlane(plane)' not in L:
        return bad, 'NOTE Lua without luaMslDownPlane (data before the samfx layer): planes hit by missiles still vanish; C++ falls back to Kill'
    if re.search(r'"\s*HIT"\)\r?\n[ \t]*Kill\(shot\.plane\)', L) or 'luaMslDownPlane(shot.plane)' not in L: bad.append('Lua luaAamStep: the AAM hit Kills the plane (C++ gives it DownPlane)')
    if 'pcall(Kill, plane)' in L or 'pcall(luaMslDownPlane, plane)' not in L: bad.append('Lua luaStandardImpact: the SAM hit Kills the plane')
    if 'luaMslDownPlane = function(u) luaMslRec("kill", u)' not in L: bad.append('Lua luaMslRecord: luaMslDownPlane is not recorded as one "kill" (the C++ dry host records DownPlane so)')
    return bad, ''


def plants():
    aam, host, dry = (read(os.path.join(R, 'src', 'shared', f)) for f in ('msl_aam.h', 'msl_luahost.h', 'msl_dryhost.h'))
    L = ('MissionNarrative(spec.name .. " HIT")\n\t\t\tluaMslDownPlane(shot.plane)\nfunction luaMslDownPlane(plane)\n'
         'local ok, err = pcall(luaMslDownPlane, plane)\nluaMslDownPlane = function(u) luaMslRec("kill", u) return luaMslInner(s[19], u) end\n')
    base, _ = samfx_rule(aam, host, dry, L)
    if base: print('PLANT INFRA: the rule is not clean on the tree:', base); return 2
    P = [('C++ AAM hit back to Kill', (aam.replace('h.DownPlane(plane);', 'h.Kill(plane);', 1), host, dry, L)),
         ('LuaHost DownPlane calls Kill only', (aam, host.replace('"luaMslDownPlane"', '"Kill"'), dry, L)),
         ('dry host does not record it', (aam, host, dry.replace('void DownPlane(Ent u) { Record(kCmdKill, u); }', 'void DownPlane(Ent) {}'), L)),
         ('Lua AAM hit back to Kill', (aam, host, dry, L.replace('luaMslDownPlane(shot.plane)', 'Kill(shot.plane)'))),
         ('Lua SAM impact back to Kill', (aam, host, dry, L.replace('pcall(luaMslDownPlane, plane)', 'pcall(Kill, plane)')))]
    missed = [n for n, a in P if not samfx_rule(*a)[0]]
    print('msl_rule_drift --plant: samfx rule %d of %d plants caught%s' % (len(P) - len(missed), len(P), ': MISSED ' + ', '.join(missed) if missed else ''))
    return 1 if missed else 0


def main():
    if '--plant' in sys.argv: return plants()
    games = [sys.argv[1]] if len(sys.argv) > 1 else [os.path.join(R, 'out', 'game'), os.path.join(R, 'assets'), 'C:/BSP/BSP_Source/out/game']
    lua = next((g + '/scripts/global/smartweapons.lua' for g in games if os.path.isfile(g + '/scripts/global/smartweapons.lua')), None)
    if not lua: print('INFRA: no smartweapons.lua under', games); return 2
    step, sam, host = (read(os.path.join(R, 'src', 'shared', f)) for f in ('msl_step.h', 'msl_sam.h', 'msl_luahost.h'))
    L = read(lua)
    bad, n = [], 0
    consts = dict(re.findall(r'constexpr double (k(?:BurstHeight|LostSeconds|LostClimbDeg))\s*=\s*([0-9.]+)', step))
    if len(consts) != 3: print('INFRA: LostClimb constants not found in msl_step.h (rule renamed? update this check)'); return 2
    m = re.search(r'local\s+kBurstHeight\s*,\s*kLostSeconds\s*,\s*kLostClimbDeg\s*=\s*([0-9.]+)\s*,\s*([0-9.]+)\s*,\s*([0-9.]+)', L)
    if not m: bad.append('Lua has no "local kBurstHeight, kLostSeconds, kLostClimbDeg = ..." (LostClimb rule missing)')
    else:
        for name, v in zip(('kBurstHeight', 'kLostSeconds', 'kLostClimbDeg'), m.groups()):
            n += 1
            if float(v) != float(consts[name]): bad.append('%s: C++ %s, Lua %s' % (name, consts[name], v))
    # literal text of the rule: the C++ strings of LostClimb / its call sites / the burst effect / the state key must be in the Lua too
    body = re.search(r'bool LostClimb\(.*?\n\}\n', step, re.S)
    lits = re.findall(r'"([^"]+)"', body.group(0)) if body else []
    lits = [s for s in lits if s not in ('MslLostAt',) and len(s) > 3]
    calls = re.findall(r'LostClimb\(h, unit, p, "(?:Msl|Sm)Speed", \w+, ([^;]+)\);', step + sam)
    for c in calls: lits += re.findall(r'"([^"]+)"', c)
    lits += re.findall(r'Effect\("(Impact5InchFlak)"', host) + ['MslLostAt']
    if not body or not calls: print('INFRA: LostClimb body / call sites not found'); return 2
    for s in sorted(set(lits)):
        n += 1
        if s not in L: bad.append('C++ text "%s" is not in the Lua' % s)
    sites = len(re.findall(r'\bLostClimb\(h,', step + sam))
    luasites = len(re.findall(r'(?<!function )luaMslLostClimb\(unit,', L))
    n += 1
    if sites != luasites: bad.append('LostClimb call sites: C++ %d, Lua %d' % (sites, luasites))
    # lost-target policy (18/12, msl_policy.h): the table row for row, its constants, the retarget log text and the Retarget call sites
    pol = read(os.path.join(R, 'src', 'shared', 'msl_policy.h'))
    crows = {int(v): (l, o) for v, l, o in re.findall(r'\{(\d+), "[^"]*", "(\w+)", "(\w+)"\}', pol)}
    tab = re.search(r'SmartLostPolicy\s*=\s*\{(.*?)\n\}', L, re.S)
    lrows = {int(v): (l, o) for v, l, o in re.findall(r'\[(\d+)\]\s*=\s*\{\s*\["link"\]\s*=\s*"(\w+)",\s*\["onLost"\]\s*=\s*"(\w+)"', tab.group(1))} if tab else None
    if not crows: print('INFRA: no rows in msl_policy.h (renamed? update this check)'); return 2
    if lrows is None: bad.append('Lua has no SmartLostPolicy table (the lost-target policy is missing)')
    else:
        n += 1
        for v in sorted(set(crows) | set(lrows)):
            if crows.get(v) != lrows.get(v): bad.append('SmartLostPolicy[%d]: C++ %s, Lua %s' % (v, crows.get(v), lrows.get(v)))
    for v, (link, on) in crows.items():
        n += 1
        if (link == 'datalink') != (on == 'retarget'): bad.append('policy row %d: link %s with onLost %s (only a datalink retargets, and a datalink retargets)' % (v, link, on))
    pc = dict(re.findall(r'constexpr double (kRetarget\w+)\s*=\s*([0-9.]+)', pol))
    m = re.search(r'local\s+kRetargetConeCos\s*,\s*kRetargetRetry\s*=\s*([0-9.]+)\s*,\s*([0-9.]+)', L)
    n += 2
    if not m: bad.append('Lua has no "local kRetargetConeCos, kRetargetRetry = ..."')
    else:
        if float(m.group(1)) != float(pc.get('kRetargetConeCos', -1)): bad.append('kRetargetConeCos: C++ %s, Lua %s' % (pc.get('kRetargetConeCos'), m.group(1)))
        if float(m.group(2)) != float(pc.get('kRetargetRetrySeconds', -1)): bad.append('kRetargetRetry: C++ %s, Lua %s' % (pc.get('kRetargetRetrySeconds'), m.group(2)))
    for text in (' retarget -> ', ' (datalink)'):
        n += 1
        if text not in step: bad.append('C++ step has no "%s"' % text)
        if text.strip() not in L: bad.append('Lua has no "%s" (the retarget log)' % text.strip())
    n += 1
    csites, lsites = len(re.findall(r'h\.Retarget\(', step)), len(re.findall(r'(?<!function )luaMissileRetarget\(unit\)', L))
    if csites != lsites: bad.append('Retarget call sites in the step: C++ %d, Lua %d' % (csites, lsites))
    aam, host, dry = (read(os.path.join(R, 'src', 'shared', f)) for f in ('msl_aam.h', 'msl_luahost.h', 'msl_dryhost.h'))
    sbad, note = samfx_rule(aam, host, dry, L)
    n += 1; bad += sbad
    if note: print(note)
    print('msl_rule_drift: %d comparisons, %d drift (%s)' % (n, len(bad), lua))
    for b in bad: print('  DRIFT', b)
    return 1 if bad else 0
sys.exit(main())
