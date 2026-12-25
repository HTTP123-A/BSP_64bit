"""waitfor_flights.py - the proof flights of the layer waitfor: USN01 to its end in each way the main attack can begin. fly.py flies them like its other missions:
  python -B fly.py waitfor 1 USN01@other USN01@guns USN01@lost USN01@leader      (WORK/var/waitfor = the files of the layer waitfor)
  python -B waitfor_flights.py --stub OVERLAY .. GAME      the same scripts in the stub world of mission_run.py: do they run, does the judge read them
  python -B waitfor_flights.py FLIGHTS_FOLDER      judges out.txt and done.txt of each;  --selftest: made-up logs, right and wrong ones
other   both bombs of the scouts are for the 4th ship of the convoy, the film shows a ship they hit, not the leader
guns    no bomb falls; the leader loses health to the floor (AddDamage: the same path as shells, engine side stops at SetInvincible)
lost    the scouts are lost before they drop
leader  as before: the bombs are for the leader
NEXT    two more missions, one way each: the unit a step waits for is lost, the next step has to come (USN09@morris: the only destroyer with torpedoes for the wreck of the
        Hornet; IJN15@wave: the one strike wave against three airfields). fly.py waitfor 1 USN09@morris IJN15@wave
Each of USN01: the main attack comes once, objective "Sink all 6 ships" opens with 6 living ships, the floor is lifted, the mission ends."""
import os, re, sys

TICK = '''nosel = (function() SetSelectedUnit = function() end end)(),
hook = (function()                                                              -- at the moment itself: a tick comes every 20 s only
  local hit, open = luaConLeadHit, luaConHitMovieEnd
  luaConLeadHit = function(...)
    local first, load = not Mission.MainAttack, Mission.ScoutBomba.Dead and "dead" or tostring(GetProperty(Mission.ScoutBomba, "ammoType")); hit(...)
    if not first then return end
    local film, n, hurt = Mission.MovieCallbackParameters.tab, "nil", ""
    for i, u in ipairs(Mission.Convoy) do hurt = hurt .. string.format(" %.2f", GetHpPercentage(u) or 0); if film and film[1].target == u then n = i end end
    print("WAY attack after " .. math.floor(GameTime() - (BAL.did or 0)) .. " s, film of ship " .. n .. ", scouts " .. load .. ", health" .. hurt)
  end
  luaConHitMovieEnd = function(...)
    open(...); print("WAY objective ships " .. table.getn(luaRemoveDeadsFromTable(Mission.Convoy)) .. " squadrons " .. table.getn(luaRemoveDeadsFromTable(Mission.MainAttack)) .. " floor " .. tostring(IsInvincible(Mission.ConLeader)))
  end
end)(), tick = function(t)
  local way = string.gsub(BAL.id, ".*@", "")
  if t > 40 and Mission.MissionPhase == 1 then for _, u in pairs(luaRemoveDeadsFromTable(Mission.MavisGang)) do Kill(u, true) end end      -- phase 1 is not the question here
  if IsListenerActive("hit", "ConLeadListener") and not BAL.did then
    BAL.did = GameTime(); print("WAY " .. way .. " begins")
    if way == "other" then PilotSetTarget(Mission.ScoutBomba, Mission.Convoy[4])
    elseif way == "leader" then PilotSetTarget(Mission.ScoutBomba, Mission.ConLeader)
    elseif way == "lost" then Kill(Mission.ScoutBomba, true)
    else PilotMoveTo(Mission.ScoutBomba, Mission.Enterprise); AddDamage(Mission.ConLeader, 1000000) end
  end
  if BAL.did and not Mission.MainAttack then print(string.format("WAY t %.0f scouts %s leader %.2f", t, Mission.ScoutBomba.Dead and "dead" or "load " .. tostring(GetProperty(Mission.ScoutBomba, "ammoType")), GetHpPercentage(Mission.ConLeader))) end
end'''
WAYS = ('other', 'guns', 'lost', 'leader')
NEXT = {
    'USN09@morris': dict(script='scripts/missions/usn/usn_9_santa.lua', play=2400, bal="""us = true, nosel = (function() SetSelectedUnit = function() end end)(), tick = function(t)
  if Mission.MissionPhase == 1 and IsListenerActive("hit", "ZuihoHit") and t > 60 and not Mission.ScoutBomba.Dead then SetInvincible(Mission.ScoutBomba, false); Kill(Mission.ScoutBomba, true) end
  if Mission.MissionPhase == 1 and Mission.CheckPh1Time then for _, u in pairs(luaRemoveDeadsFromTable(Mission.BigEAttackers)) do Kill(u, true) end end
  if Mission.MissionPhase == 2 and IsListenerActive("hit", "HornetSunk") and not BAL.did then BAL.did = GameTime(); print("WAY begins"); Kill(Mission.Morris, true) end
  if BAL.did and Mission.CheckPh2Time and not BAL.next then BAL.next = true; print("WAY next after " .. math.floor(GameTime() - BAL.did) .. " s") end
end"""),
    'IJN15@wave': dict(script='scripts/missions/ijn/ijn_15_midway.lua', play=2400, bal="""nosel = (function() SetSelectedUnit = function() end end)(), tick = function(t)
  if Mission.MissionPhase == 1 and Mission.JapAttackWave and t > 60 and not BAL.did then BAL.did = GameTime(); print("WAY begins"); for _, u in pairs(luaRemoveDeadsFromTable(Mission.JapAttackWave)) do SetInvincible(u, false); Kill(u, true) end return end
  if BAL.did and not BAL.next and table.getn(luaRemoveDeadsFromTable(Mission.JapAttackWave)) > 0 then BAL.next = true; print("WAY next after " .. math.floor(GameTime() - BAL.did) .. " s") end
end"""),
}
M = {**NEXT, **{'USN01@' + w: dict(script='scripts/missions/usn/usn_1_marshall.lua', play=2400, bal='us = true, ' + TICK) for w in WAYS}}


def judge_next(out, done=''):
    """what is wrong in a flight of NEXT"""
    if 'WAY begins' not in out: return ['the step never began']
    a = re.search(r'WAY next after (\d+) s', out); bad = [] if a else ['the next step never came']
    if a and int(a[1]) > 240: bad.append('it came only after %s s' % a[1])
    if 'BAL ERROR' in out or re.search(r'lua_errors [1-9]', done): bad.append('Lua errors')
    return bad


def judge(way, out, done=''):
    """what is wrong in one flight"""
    bad = []; a = re.search(r'WAY attack after (\d+) s, film of ship (\w+), scouts (\w+)', out); o = re.search(r'WAY objective ships (\d+) squadrons (\d+) floor (\w+)', out)
    if 'WAY %s begins' % way not in out: return ['the way never began']
    if not a: return ['the main attack never came']
    if way == 'other' and a[2] == '1' and a[3] == '0': return ['the bombs hit nothing: fly it again']
    if (a[2] == '1') == (way == 'other') or a[2] == 'nil': bad.append('film of ship ' + a[2])
    if way == 'guns' and a[3] in ('0', 'dead'): bad.append('it came only when the scouts were empty or gone, not by the guns')
    if not o: bad.append('the objective never opened')
    elif o.groups() != ('6', '6', 'false'): bad.append('objective opens with %s ships, %s squadrons, floor %s' % o.groups())
    if not re.search(r'BAL USN01@%s (won|lost)' % way, out): bad.append('no end')
    if 'BAL ERROR' in out or re.search(r'lua_errors [1-9]', done): bad.append('Lua errors')
    return bad


def selftest():
    good = 'BAL USN01@%s start\nWAY %s begins\nWAY attack after 40 s, film of ship %s, scouts %s, health 1.00\nWAY objective ships 6 squadrons 6 floor false\nBAL USN01@%s won t=900\n'
    right = {w: good % (w, w, '4' if w == 'other' else '1', 'dead' if w == 'lost' else '1', w) for w in WAYS}; o = right['other']; bad = ['%s: %s' % (w, judge(w, t)) for w, t in right.items() if judge(w, t)]
    wrong = [('other', o.replace('ship 4', 'ship 1')), ('other', re.sub('WAY attack[^\n]*\n', '', o)), ('other', o.replace('ships 6', 'ships 5')), ('other', o.replace('false', 'true')), ('other', o.replace('won', 'on')),
             ('guns', right['guns'].replace('ship 1', 'ship nil')), ('guns', right['guns'].replace('scouts 1', 'scouts 0')), ('other', o.replace('ship 4, scouts 1', 'ship 1, scouts 0')), ('lost', right['leader'])]
    bad += ['plant %d not found' % i for i, (w, t) in enumerate(wrong) if not judge(w, t)]
    if not judge('other', o, 'USN01@other_r1 WON | lua_errors 2 |'): bad.append('plant errors not found')
    good = 'WAY begins\nWAY next after 70 s\n'; wrong2 = [('', ''), ('WAY begins\n', ''), (good.replace('70', '700'), ''), (good + 'BAL ERROR', ''), (good, '| lua_errors 1 |')]
    bad += ['next: ' + str(judge_next(good, '| lua_errors 0 |'))] if judge_next(good, '| lua_errors 0 |') else []; bad += ['plant next %d not found' % i for i, x in enumerate(wrong2) if not judge_next(*x)]; wrong += wrong2
    for b in bad: print('FAIL ' + b)
    print('waitfor_flights selftest: %s (%d plants)' % ('FAIL' if bad else 'PASS', len(wrong) + 1)); return 1 if bad else 0


def stub(dirs):
    """the mission with the flight's script behind it, the stand-in player wins it"""
    import tempfile
    here = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(here, '..', 'checks', 'mission_run')); import mission_run as X
    game = X.Game(dirs[:-1], dirs[-1]); info = next(i for i in game.missions() if i['id'] == 'USN01'); bot = open(os.path.join(here, 'autoplay.lua'), encoding='latin-1').read(); bad = 0
    with tempfile.TemporaryDirectory() as d:
        for w in WAYS:
            plan = os.path.join(d, 'plan.lua'); open(plan, 'w').write('local n = 0\nreturn function()\nif Mission.ScoutBomba and not BAL.did then P.empty(Mission.ScoutBomba, 1) end\nif BAL.did and not Mission.MainAttack then local s = %s if s then P.damage(s, 0.8, "BOMB") end end\n'
                'if Mission.MainAttackHere then n = n + 1 if n > 90 then P.sink(Mission.Convoy) end end\nif P.is("primary", 3) == "open" then P.sink(Mission.Nells) end\nend\n' % {'other': 'Mission.Convoy[4]', 'leader': 'Mission.ConLeader'}.get(w, 'nil'))
            m = X.Mission(game, info, d); m = X.Mission(game, info, d, m.text + '\nBAL = { id = "USN01@%s", %s }\n' % (w, M['USN01@' + w]['bal']) + bot); r = m.run('plan', play=plan); f = judge(w, r.out)
            bad += bool(f); print('%s USN01@%s %s' % ('FAIL' if f else 'PASS', w, '; '.join(f))); [print('    ' + l[:200]) for l in r.out.split('\n') if f and ('WAY' in l or 'BAL E' in l or 'FAULT' in l)]
        for i, v in NEXT.items():
            plan = os.path.join(d, 'plan.lua'); open(plan, 'w').write('return function() if IsListenerActive("hit", "HornetHit") and P.t() > 90 then P.damage("Hornet", 0.5) end if BAL.next and not BAL.end_ then BAL.end_ = P.t() end if BAL.end_ and P.t() > BAL.end_ + 5 then P.stop() end end\n')
            info = next(x for x in game.missions() if x['id'] == i.split('@')[0]); m = X.Mission(game, info, d); m = X.Mission(game, info, d, m.text + '\nBAL = { id = "%s", %s }\n' % (i, v['bal']) + bot); r = m.run('plan', play=plan); f = judge_next(r.out)
            bad += bool(f); print('%s %s %s' % ('FAIL' if f else 'PASS', i, '; '.join(f))); [print('    ' + l[:200]) for l in r.out.split('\n') if f and ('WAY' in l or 'BAL E' in l or 'FAULT' in l or 'STEP' in l)]
    return 1 if bad else 0


def main():
    if sys.argv[1:2] == ['--stub']: return stub(sys.argv[2:])
    if sys.argv[1:] == ['--selftest']: return selftest()
    read = lambda p: open(p, encoding='latin-1').read() if os.path.isfile(p) else ''; bad = 0
    for i in M:
        runs = [d for d in sorted(os.listdir(sys.argv[1])) if d.startswith(i + '_r')]
        if not runs: print('MISSING ' + i); bad += 1
        for d in runs: p = os.path.join(sys.argv[1], d); t = read(p + '/out.txt'), read(p + '/done.txt'); f = judge_next(*t) if i in NEXT else judge(i.split('@')[1], *t); bad += bool(f); print('%s %s %s' % ('FAIL' if f else 'PASS', d, '; '.join(f)))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
