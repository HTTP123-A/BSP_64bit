# msl_rule_drift.py - check: the missile rules of the C++ (src/shared/msl_*.h) and of the shipped smartweapons.lua stay the same.
# Bug class (18/12): LostClimb (a missile that lost its target climbs and bursts above the masts, owner 17/12) lived only in the C++; the shipped
# Lua (the SAM fallback, SmartSamStep.native ~= true, and the reference of tools/msl_groups/msl_step_gate.sh) did not have it -> "SAM ticks differ"
# in both gates, and the two paths flew differently. smartweapons.lua is game data (assets/, untracked), so the C++ constants and the text of
# the rule are compared here, cheaply, on every build (tools/build/player.py names()); the behaviour is compared by msl_step_gate.sh.
# 18/12 (mslretarget): also the lost-target policy table (src/shared/msl_policy.h vs SmartLostPolicy), its constants, the retarget log text and call sites.
#   python -B tools/checks/msl_rule_drift.py [game dir]      exit 0 = same, 1 = drift (listed), 2 = INFRA (nothing to compare: no Lua / no rule found)
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
def read(p): return open(p, encoding='latin-1').read()

def main():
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
    print('msl_rule_drift: %d comparisons, %d drift (%s)' % (n, len(bad), lua))
    for b in bad: print('  DRIFT', b)
    return 1 if bad else 0
sys.exit(main())
