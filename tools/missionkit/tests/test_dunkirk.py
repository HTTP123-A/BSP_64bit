"""test_dunkirk.py - every offline check of WW2DUNK "Dunkirk: Operation Dynamo", with their plants.

  python -B tests/test_dunkirk.py STAGE COMPILED WORKDIR [--part data|kit|mock|rules|wish|hold|sunk|later|bot] [--jobs 2]     STAGE = a data stage with layer newmis that has WW2DUNK (r4_dunk.py),
                                                                                    COMPILED = what mk.py compile missions/ww2_dunkirk.json --src STAGE --out wrote
The parts do not depend on each other (run them side by side); without --part all run in turn. Logs in WORKDIR.
  data   newmis N1-N9 on the stage (faults of a stage without fonts, movies and pictures are listed, not hidden: they are N5 / N6 of files this machine lacks)
  kit    validate and its plants
  mock   idle, loss of the destroyers, a ferry sunk early on three difficulties, a fresh start from every checkpoint, random hits
  rules  D1 .. D12 below on the idle runs, each with a planted fault
  wish   D16 .. D25: the owner's wish read literally, and the review of 25.12., each with a planted fault
  sunk   D15: the player's ship is lost, twice
  later  D26 .. D32: the mole in stage 4, a fresh start from a checkpoint, planes that can no longer be shot down, a ship the player leaves
  hold   D14: a fresh start and a start from every checkpoint with the flight bot behind the script
  bot    the flight bot in its three styles in the rough fight (estimate_dunkirk.py): D1, D3, D5, D7, D13 on those runs, with plants
D1 no man is made or forgotten: beach + aboard + home + lost = men_total in every status line, and what a sunk ship carried is in the lost
D2 every ship that sails home arrives before the time limit of the last stage (fault of 25.12.: four boats had places outside exit_range)
D3 waves of the routes not taken never come, those of the chosen one do
D4 a raider nobody hunts goes home (25.12.: one submarine sank ship after ship until the mission was lost)
D5 when the player's destroyer leaves the mole with men aboard, the stage ends within 60 s (25.12.: it waited for the others to be full)
D6 a ship that comes home is no contact: the faster clock is not stopped by it (25.12.)
D8 a hit costs men and stops the loading: a ferry hit to half her hull loses a quarter of the men she carries, and loads nobody for hit_stop_s
D9 squadrons leave over their own side (review 25.12.: the game does not read the sides of the scene header, the Hurricanes went home over the enemy)
D10 planes that drop one after the other still count as a raid that got through (review: a rack is loaded again after 60 s)
D11 a ship at her place lies still after a checkpoint (review: she came back under way, nobody told her to stop, and she loaded nobody)
D12 the rubber boat keeps its marker after a checkpoint (review)
D13 the ships do not cast off with so few men that one hit on the way ends the mission, as long as they can load more (25.12.: a careful player lost with 3,992)
D14 the player holds a living ship of his side from the first second and after every load, before the bot selects one (25.12.: four missions started without a unit for
    the player and the judge passed them; here the script's part, the side in the scene header is N2 / R12, the game itself is a flight: R14)
D15 the player holds a living ship at every moment: his ship is sunk, then the next one, also in a fresh start from a checkpoint that was saved after the first loss; each loss is
    said, at most 2 s without a ship, a unit whose role is not the player's cannot be taken (the game refuses it silently) (review of 25.12.: after the second loss he had none)
D16 passing needs all of it: 4,000 men, 12 planes, one submarine, one personnel ship with half her hull; what cannot be reached any more ends the mission at once with its own text
D17 torpedo boats and a submarine stand at the way out of whichever route is taken, near its end and seaward, and fight when the ships come; no torpedo bombers
D18 planes that leave the map (the game: Dead, KillReason "exitzone") are not shot down; a squadron counts as many planes as it has
D19 every raid gets over its target, and fighters stay there for strafe_stay_s: the time counts from the arrival (it counted from the start of the flight: they turned back before the beach)
D20 a raider is taken off the map only out of sight of every ship (sea_gone_range from the nearest one, not from the mole)
D21 route Z is the shortest and Y the longest, from the assembly point to the way out, as the texts say; the points of the script are those of the scene
D22 no wave of a finished stage comes in a later quiet one
D23 the rubber boat is not on the water before the pilot is
D24 full destroyers do not wait at the mole for the end of the stage
D25 the counters that decide about passing are on the screen from the first minute, and none about ships that are not there yet
D26 stage 4 does not end before the other destroyers were at the mole, unless the player takes his ship away from there
D27 "the player's destroyer leaves" means from the mole or the beach: one that is still on her way in has not left
D28 a squadron that was on its way home when the game was saved does not attack a second time after the load
D29 a submarine is told once, not again after every load
D30 when 12 planes cannot be reached any more, the mission ends then, not at the end of the way home
D31 a destroyer that was full and is hit loads again when the player takes her
D32 a ship the player leaves on the way home goes on from where she is, not from the first corner
D7 careful and average players need 25 to 40 minutes of their own time (estimate, not a flight)
No game runs here: guns, damage, AI, pictures and frame times are not tested."""
import argparse, json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); NEWMIS = os.path.join(os.path.dirname(KIT), 'newmis')
sys.path.insert(0, KIT); sys.path.insert(0, HERE)
import mk_mock, estimate_dunkirk as ED                                           # noqa: E402
JS = os.path.join(KIT, 'missions', 'ww2_dunkirk.json'); fails = []


def note(name, ok, text=''):
    print('%-52s %s%s' % (name, 'PASS' if ok else 'FAIL', '  | ' + text[:260] if text else ''), flush=True)
    if not ok: fails.append(name)


def run(name, cmd, work, has=None, known=None, cwd=KIT):
    r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=cwd, env=dict(os.environ, NEWMIS_ONLY3='WW2DUNK', PYTHONIOENCODING='utf-8')); t = r.stdout + r.stderr
    open(os.path.join(work, re.sub(r'\W+', '_', name) + '.txt'), 'w', encoding='utf-8').write(t)
    if known is not None:                                                         # faults of files this machine does not have: named in the result, everything else fails
        bad = [l for l in t.splitlines() if l.startswith('FAIL')]; mine = [l for l in bad if not re.search(known, l)]
        note(name, not mine and bool(t.strip()) and 'Traceback' not in t, mine[0] if mine else '%d faults of missing files (movies, pictures, glyphs)' % len(bad)); return t
    ok = r.returncode == 0 and (has is None or re.search(has, t) is not None); last = [l for l in t.splitlines() if l.strip()]
    note(name, ok, re.search(has, t).group(0) if ok and has else '' if ok else (last[-1] if last else 'no output')); return t


# ---------------------------------------------------------------- the rules: log text -> list of faults
def d1(log, m):
    bad = []; total = m['rules']['men_total']
    for b, a, h, l, s in re.findall(r'status t \d+ stage \d+ .*?beach (-?\d+) aboard (-?\d+) home (-?\d+) lost (-?\d+) sum (-?\d+)', log):
        if abs(int(s) - total) > 3 or abs(int(b) + int(a) + int(h) + int(l) - total) > 4: bad.append('beach %s aboard %s home %s lost %s sum %s, want %d' % (b, a, h, l, s, total))
    sunk = sum(int(n) for n in re.findall(r'DUNK sunk \w+ with (\d+)', log)); e = re.search(r'DUNK end \w+ \w+ home \d+ lost (\d+)', log)
    if e and int(e[1]) < sunk - 3: bad.append('%s men lost, the sunk ships carried %d' % (e[1], sunk))
    if not re.search(r'status t \d+ .* sum ', log): bad.append('no status line with the men')
    return bad


def d2(log, m):
    s, e = re.search(r'([\d.]+) MK \S+ stage 5 start', log), re.search(r'([\d.]+) MK \S+ stage 5 done', log)
    if not s or not e: return ['stage 5 did not start or end']
    limit = max(x.get('t', 0) for x in m['stages'][4]['end']['any']); late = re.findall(r'(?m)^ *%s DUNK home (\w+)' % re.escape(e[1]), log)
    return ['stage 5 ended by its time (%.0f s): still at sea %s' % (float(e[1]) - float(s[1]), late)] if float(e[1]) - float(s[1]) >= limit - 1 else []


ONLY = dict({'StukaX': 'X', 'StrafeZ': 'Z'}, **{g + r: r for r in 'XYZ' for g in ('Sub', 'SBoat')})
def d3(log, m):
    r = re.search(r'([\d.]+) DUNK route (\w)', log)
    if not r: return [] if re.search(r'DUNK end lost', log) else ['no route was taken']      # lost before a buoy was reached
    t5 = float(re.search(r'([\d.]+) MK \S+ stage 5 start', log)[1]); end = float((re.search(r'([\d.]+) MK \S+ (?:won|lost)', log) or re.search(r'([\d.]+) MOCK END', log))[1])
    at = {w['group']: w['at']['t'] for w in m['stages'][4]['waves']}; came = set(re.findall(r'DUNK wave (\w+) [1-9]', log)); bad = []
    for g, x in ONLY.items():
        if x != r[2] and g in came: bad.append('wave %s of route %s came on route %s' % (g, x, r[2]))
        if x == r[2] and g not in came and t5 + at[g] < end - 5: bad.append('wave %s never came on its route %s' % (g, x))
    return bad


def d4(log, m):
    e = float(re.search(r'([\d.]+) MOCK END', log)[1]); bad = []
    for g, names, stay in (('SubA', ('U62',), 'SubA'), ('SubB', ('U60',), 'SubB'), ('SBoatA', ('SBoatA1', 'SBoatA2'), 'SBoatA')):
        w = re.search(r'([\d.]+) DUNK wave %s (\d)' % g, log)
        if not w: continue
        for n in names[:int(w[2])]:
            k = re.search(r'([\d.]+) KILL %s ' % n, log)
            if not k and e - float(w[1]) > m['rules']['sea_stay_s'][stay] + 1500: bad.append('%s came at %s s and is still there at %.0f s' % (n, w[1], e))
    return bad


def d5(log, m):
    a = re.search(r'([\d.]+) DNK does leave', log); b = re.search(r'([\d.]+) MK \S+ stage 4 done', log)
    if not a or not b: return ['the player never left the mole, or stage 4 did not end']
    # out of reach of mole and beach first (some 500 m), then cast_off_s
    return ['left at %s s, stage 4 ended at %s s' % (a[1], b[1])] if float(b[1]) - float(a[1]) > 120 else []


def d13(log, m):
    x = re.findall(r'DUNK cast off with (\d+) aboard and home, room for (\d+)', log[:log.find(' stage 4 done')])
    return ['cast off with %s men while there was room for %s at the mole; the goal is %d' % (h, r, m['rules']['bronze']) for h, r in x[-1:] if int(r) > 0 and int(h) < m['rules']['bronze'] * m['rules']['cast_margin'] - 80]


def d6(log, m):
    home = {n for n in re.findall(r'DUNK home (\w+)', log)}
    return ['contact "%s hit" is her own way home' % n for n in re.findall(r'contact (\w+) hit', log) if n in home and re.search(r'DUNK home %s .*\n(?:.*\n){0,12}.*contact %s hit' % (n, n), log)][:3]


def d7(mins): return ['%.0f minutes, want 25 to 40' % x for x in mins if not 25 <= x <= 40][:3]


def d8(log, m):
    lost = [int(x) for x in re.findall(r'status t \d+ .*? lost (\d+) ', log)]
    return [] if lost and max(lost) >= 100 else ['a ferry hit to 50 %% of her hull at the mole: %s men lost' % (max(lost) if lost else 'no')]


def d9(log, m):
    r = re.findall(r'RETREAT (\w+) side (\d) to (\w)\d', log); bad = ['%s (side %s) leaves over %s' % x for x in r if x[2] not in ('NW' if x[1] == '0' else 'ES')]
    have = {x[1] for x in r}
    return bad if have == {'0', '1'} else bad + ['no squadron of side %s left: nothing was checked' % ({'0', '1'} - have)]


def d10(log, m): return [] if 'DUNK mole hit' in log else ['three dive bomber squadrons dropped on the mole, plane after plane: no hit was counted']


STILL = '''
TEST_think = luaDunk_think
luaDunk_think = function(this, msg)
	local back = TEST_think(this, msg)
	if not Mission.Ships or not (MKR and MKR.started) then return back end
	TEST_from = TEST_from or GameTime()
	if GameTime() - TEST_from >= 40 and not TEST_done then
		TEST_done = true
		luaDunkEach(function(s, u) if u and s.state == "load" and s.kind ~= "own" then print(string.format("STILL %s %.1f m/s, %.0f m from her place", s.name, GetEntitySpeed(u), luaDunkFar(u and GetPosition(u).x, GetPosition(u).z, DUNK.slot[s.name]))) end end)
	end
	return back
end
'''
def d11(log, m):
    r = re.findall(r'STILL (\w+) ([\d.]+) m/s, (\d+) m', log)
    return ['%s sails with %s m/s 40 s after the load, %s m from her place' % x for x in r if float(x[1]) > m['rules']['still_speed'] or int(x[2]) > m['rules']['arrive_m'] + 60] if r else ['no ship was at her place: nothing was checked']


MARK = '''
TEST_add = luaObj_Add
TEST_unit = luaObj_AddUnit
luaObj_AddUnit = function(level, n, u, ...) print(string.format("MARK %s/%s %s", tostring(level), tostring(n), u and u.Name or "none")); return TEST_unit(level, n, u, ...) end
luaObj_Add = function(level, n, trg, ...) print(string.format("MARK %s/%s %s", tostring(level), tostring(n), type(trg) == "table" and (trg.Name or trg[1] and trg[1].Name) or "none")); return TEST_add(level, n, trg, ...) end
'''
def d12(log, m): return [] if 'MARK hidden/1 Raft' in log else ['the objective came back without the rubber boat: %s' % (re.findall(r'MARK hidden/1 \w+', log) or ['not at all'])[0]]


# planted faults on the compiled script: (rule, name, old text, new text)
PLANTS = [(d1, 'D1 men_from_nowhere', '\t\t\tmen.beach = men.beach - n\n\t\t\tif s.kind == "own"', '\t\t\tif s.kind == "own"'),
          (d2, 'D2 place_out_of_reach', '(math.mod(s.i - 1, 4) - 1.5) * 220', '(s.i - 2) * 220'),
          (d3, 'D3 all_routes', 'if DUNK.only[group] and DUNK.only[group] ~= Mission.Route then n = 0 end', ''),
          (d4, 'D4 raider_stays', 'Mission.Leaving[b.Name] or t - from >= stay or', 'Mission.Leaving[b.Name] or'),
          (d9, 'D9 zones_of_the_game', '\tluaDunkZones()\n', ''),
          (d6, 'D6 home_is_a_hit', 'if MKR.tc.hull then MKR.tc.hull[u.ID] = nil end', '')]


def script(m, stage): return open(mk_mock.script_of(m, stage), encoding='latin-1').read().replace('\r', '')


def part_data(a, m):
    run('newmis N1-N9', [sys.executable, '-B', os.path.join(NEWMIS, 'layer.py'), '--out', a.stage, '--check', '--no-remote', '--no-loc'], a.work, known=r'^FAIL N5 .*(movie|picture) .* missing|^FAIL N6 .* codes missing in the atlas', cwd=os.getcwd())      # the folder of the world tools is found from there


def part_kit(a, m):
    t = run('validate', [sys.executable, '-B', 'mk.py', '--from', a.stage, 'validate', JS], a.work, known='^$')
    run('validate plants', [sys.executable, '-B', 'mk.py', '--from', a.stage, 'validate', JS, '--plants'], a.work)


def part_mock(a, m):
    if a.plants: run('mock plants', [sys.executable, '-B', 'mk.py', 'mock', JS, '--stage', a.compiled, '--scenario', 'broken_convoy', '--difficulty', '1', '--tmax', '7000', '--plants'], a.work, has=r'mock plants: \d+ of \d+ caught'); return
    run('mock: idle, losses, checkpoints, random', [sys.executable, '-B', 'mk.py', 'mock', JS, '--stage', a.compiled, '--seeds', '6', '--tmax', '7000', '--log', os.path.join(a.work, 'mock')], a.work)


def part_rules(a, m):
    s = script(m, a.compiled); logs = {d: mk_mock.run(m, a.compiled, 'idle', d, 1, 7000, s) for d in (0, 1, 2)}
    for d, l in logs.items(): open(os.path.join(a.work, 'idle_%d.log' % d), 'w', encoding='latin-1', errors='replace').write(l)
    for f in (d1, d3, d4, d9): b = [x for l in logs.values() for x in f(l, m)]; note('%s on three idle runs' % f.__name__.upper(), not b, '; '.join(b[:2]))
    calm = world(m, ALL + WAYOUT); home = mk_mock.run(calm, a.compiled, 'w', 1, 1, 7000, s)
    for f in (d2, d6): b = f(home, m); note('%s on a run without enemies at the way out' % f.__name__.upper(), not b and 'DUNK end won' in home and 'timecomp x4 on' in home[home.find('DUNK route'):], '; '.join(b[:2]))
    hit = dict(want='won', hits=[{'unit': 'RoyalDaffodil', 'from': 240, 'per_min': 1.0, 'floor': 0.5}]); mh = json.loads(json.dumps(m)); mh['mk']['mock']['scenarios'] = {'hit': hit}; mh['stages'][0]['waves'] = []
    s8 = s.replace('local w = MK.rules.strength[group]', 'if group ~= "Boats" then return {} end local w = nil', 1)                       # no fighters over the beach: every man lost is lost by the hit
    b = d8(mk_mock.run(mh, a.compiled, 'hit', 1, 1, 1000, s8), m); note('D8 a hit costs men', not b and s8 != s, '; '.join(b))
    b = d8(mk_mock.run(mh, a.compiled, 'hit', 1, 1, 1000, s8.replace('NMT = {', 'function GetHpPercentage() return 1 end\nNMT = {', 1)), m); note('plant D8 hits_ignored', bool(b), 'caught: ' + b[0] if b else 'MISSED')
    # D10: only the raid on the mole, its planes drop 40 s apart: the first is loaded again before the third drops
    gap = 'MOCK.drop_gap = 40\n'; old, new = 'local empty = bombs and a.full > 0 and (left == 0 or (a.fell or 0) >= a.full * a.n / 3)', 'local empty = bombs and left == 0'
    b = d10(mk_mock.run(m, a.compiled, 'idle', 1, 1, 420, s + gap), m); note('D10 a raid one by one', not b, '; '.join(b))
    b = d10(mk_mock.run(m, a.compiled, 'idle', 1, 1, 420, s.replace(old, new, 1) + gap), m); note('plant D10 all_empty_at_once', bool(b) and old in s, 'caught: ' + b[0] if b else 'MISSED')
    # D11, D12: a fresh start from each checkpoint of the idle run; ships come in under way (MOCK.drift)
    sv = mk_mock.saves(logs[1]); old = 'if (GetEntitySpeed(u) or 0) > MK.rules.still_speed and t >= (s.stop or 0) then s.stop = t + 5; NavigatorStop(u) end'
    back = lambda k, text: mk_mock.run(m, a.compiled, 'idle', 1, 1, 60, text, resume=sv[k])
    drift = 'MOCK.drift = 5\n' + STILL; b, seen = [], 0
    for k in sorted(sv):
        l = back(k, s + drift); x = d11(l, m); seen += 'STILL' in l
        if 'STILL' in l: b += ['checkpoint %d: %s' % (k, y) for y in x]
    note('D11 still after a load', not b and seen > 0, '; '.join(b[:2]) or '%d checkpoints with ships at their places' % seen)
    b = [x for k in sorted(sv) for l in [back(k, s.replace(old, '', 1) + drift)] if 'STILL' in l for x in d11(l, m)]; note('plant D11 nobody_stops_her', bool(b) and old in s, 'caught: ' + b[0] if b else 'MISSED')
    down = [k for k in sorted(sv) if re.search(r'"pilot"\]="down"', sv[k])]; b = [x for k in down for x in d12(back(k, s + MARK), m)]; note('D12 the rubber boat keeps its marker', bool(down) and not b, '; '.join(b[:2]) or 'checkpoints %s' % down)
    s12 = s.replace('if Mission.Pilot == "down" then luaObj_AddUnit("hidden", 1, luaDunkRaft()) end', '', 1); b = d12(back(down[-1], s12 + MARK), m) if down else []; note('plant D12 no_target', bool(b) and s12 != s, 'caught: ' + b[0] if b else 'MISSED')
    for f, name, old, new in PLANTS:
        if old not in s: note('plant ' + name, False, 'not placed'); continue
        b = f(mk_mock.run(calm if f in (d2, d6) else m, a.compiled, 'w' if f in (d2, d6) else 'idle', 1, 1, 7000, s.replace(old, new, 1)), m); note('plant ' + name, bool(b), 'caught: ' + b[0] if b else 'MISSED')


def d14(log, m):
    q = re.search(r'OKT holds (.+) party (\S+) player (\S+) t', log)
    return [] if q and q[1] in ('Icarus', 'Vanquisher', 'Windsor') and q[2] == q[3] else ['the player holds %s' % (q.group(0)[10:] if q else 'an unknown unit: no line "OKT holds"')]


# the player's ship is sunk at each of SINK seconds of this run; the game's rule for a selection is built in. The longest time without a living ship and the texts are printed
SINK = """
do
	local role, pick, got, think, gap, worst, n = {}, SetSelectedUnit, GetSelectedUnit, luaDunk_think, 0, 0, 0
	local setrole = SetRoleAvailable
	SetRoleAvailable = function(u, r, who) role[u.Name] = who; return setrole(u, r, who) end
	SetSelectedUnit = function(u) if role[u.Name] == PLAYER_ANY then pick(u) else print("REFUSED " .. u.Name) end end
	luaDunk_think = function(this, msg)
		local back = think(this, msg)
		if not (MKR and MKR.started) or this.EndMission then return back end
		TEST_t0 = TEST_t0 or GameTime()
		local t, u = GameTime() - TEST_t0, got()
		if u and not u.Dead then gap = 0 else gap = gap + GetThinkStep(); if gap > worst then worst = gap end end
		if SINK[1] and t >= SINK[1] and u and not u.Dead then table.remove(SINK, 1); n = n + 1; print("SUNK " .. u.Name); Kill(u) end
		if t >= 100 and not TEST_said then TEST_said = true; print(string.format("HOLDS %s sunk %d gap %.1f", u and not u.Dead and u.Name or "none", n, worst)) end
		return back
	end
end
"""
def sink(at): return 'TEST_last = nil\nfunction GetThinkStep() local t = GameTime(); local d = t - (TEST_last or t); TEST_last = t; return d end\nSINK = { %s }\n' % ', '.join(map(str, at)) + SINK
def d15(log, m, sunk):
    q = re.search(r'HOLDS (\w+) sunk (\d) gap ([\d.]+)', log)
    if q and int(q[2]) < sunk and q[1] == 'none': return ['the player holds no ship after %s of %d losses' % (q[2], sunk)]
    if not q or int(q[2]) != sunk: return ['the ships were not sunk: nothing was checked']
    said = len(re.findall(r'DUNK flag \w+ after', log))
    return (['after loss %d the player holds none' % sunk] if q[1] == 'none' else []) + (['%s s without a ship' % q[3]] if float(q[3]) > 2 else []) + (['%d losses, %d told' % (sunk, said)] if said != sunk else [])


def part_sunk(a, m):
    s = script(m, a.compiled); go = lambda text, at, tmax=130, **k: mk_mock.run(m, a.compiled, 'idle', 1, 1, tmax, text + sink(at), **k)
    b = d15(go(s, (30, 60)), m, 2); note('D15 two ships lost', not b, '; '.join(b))
    sv = mk_mock.saves(mk_mock.run(m, a.compiled, 'idle', 1, 1, 7000, s + sink((30,)))); b = ['checkpoint %d: %s' % (k, x) for k in sorted(sv) for x in d15(go(s, (30,), resume=sv[k]), m, 1)]
    note('D15 one lost before a checkpoint, one after', not b and len(sv) == 4, '; '.join(b[:2]) or '%d checkpoints' % len(sv))
    old = 'if not sel or sel == old then return end'; x = s.replace('local old = Mission.MyShip\n', 'local old = Mission.MyShip\n\tif Mission.TestOnce then return end\n', 1).replace('\tMission.MyShip = sel\nend', '\tMission.TestOnce = old ~= nil\n\tMission.MyShip = sel\nend', 1)
    b = d15(go(x, (30, 60)), m, 2); note('plant D15 only_the_first_loss', bool(b) and x != s and old in s, 'caught: ' + b[0] if b else 'MISSED')
    x = s.replace('this.AllOwn = (loaded or 1) >= 4 or not luaDunkAlive(MK_Unit("Icarus"))', 'this.AllOwn = (loaded or 1) >= 4', 1).replace('SetRoleAvailable(o, EROLF_ALL, PLAYER_ANY)', '', 1).replace('if old and old ~= o then luaDunkHandOver() end', '', 1)
    b = d15(go(x, (30,), resume=sv[1]), m, 1) if 1 in sv else []; note('plant D15 role_forgotten_after_a_load', bool(b) and x != s, 'caught: ' + b[0] if b else 'MISSED')


# ---------------------------------------------------------------- the wish: short runs with the kills given, each rule with its plant
ALL = ('U62', 'StukaA1', 'StukaA2', 'StukaA3', 'LevelA1', 'StukaB1')                      # a submarine and five squadrons
WAYOUT = ('U9X', 'SBoatX1', 'SBoatX2', 'SBoatX3')                                        # with them gone the convoy sails home with a fast clock
def world(m, sink, ferry=None):
    x = json.loads(json.dumps(m)); x['mk']['mock']['scenarios'] = {'w': dict(want='won', hits=[{'unit': u, 'from': 2300 if u in WAYOUT else 560 if u == 'StukaB1' else 300, 'per_min': 60.0, 'floor': 0} for u in sink] + [{'unit': u, 'from': 200, 'per_min': 1.0, 'floor': 0.3} for u in ferry or ()])}
    return x
ROUTE = '\nTEST_r = luaDunkRoute\nluaDunkRoute = function(t) if MK_Stage() == 5 and not Mission.Route then local g = GetPosition(MK_Unit("Gate%s")); PutTo(luaDunkMine(), { x = g.x, y = 0, z = g.z }) end return TEST_r(t) end\n'
SEEN = """
TEST_wave = luaDunkWave
luaDunkWave = function(g, units, re)
	if string.find(g, "^S%a+[XYZ]$") and not string.find(g, "^St") then for _, u in ipairs(units) do
		local e, a, p = GetPosition(MK_Unit("Exit" .. Mission.Route)), DUNK.assembly, GetPosition(u)
		print(string.format("STANDS %s %.0f from the way out, %.0f from the ships, the way out %.0f", u.Name, luaDunkFar(p.x, p.z, { e.x, e.z }), luaDunkFar(p.x, p.z, a), luaDunkFar(e.x, e.z, a)))
	end end
	return TEST_wave(g, units, re)
end
"""
EXIT = """
TEST_home = PilotRetreat
PilotRetreat = function(u) TEST_home(u); print("LEAVES " .. u.Name); u.Dead = true; u.KillReason = "exitzone" end
"""
SCORE = """
TEST_scores = DisplayScores
DisplayScores = function(box, x, a, b) local l = "SHOWS " .. tostring(MK_Stage()) .. " " .. tostring(a) .. " | " .. tostring(b); if l ~= TEST_l then TEST_l = l; print(l) end return TEST_scores(box, x, a, b) end
"""
FULL = """
TEST_cast = luaDunkCast
luaDunkCast = function(t)
	if MK_Stage() == 4 and not TEST_put then TEST_put = true; local q = DUNK.slot.Icarus; PutTo(MK_Unit("Icarus"), { x = q[1], y = 0, z = q[2] }) end
	if MK_Stage() == 4 then for _, n in ipairs(DUNK.own) do local s = Mission.Ships[n]; local d = math.min(s.cap - s.men, Mission.Men.beach); s.men = s.men + d; Mission.Men.beach = Mission.Men.beach - d end; luaDunkCount() end
	return TEST_cast(t)
end
"""
def ended(log): return (re.findall(r'DUNK end (\w+ \w+)', log) or ['not at all'])[0]


def part_wish(a, m):
    import concurrent.futures as cf
    s = script(m, a.compiled); R = m['rules']; go = lambda text, tmax=7000, w=m, sc='idle', d=1: mk_mock.run(w, a.compiled, sc, d, 1, tmax, text)
    J = []                                                                        # (rule, what, log maker, judge, plant name, planted text or None)
    def job(name, f, judge, plant=None, g=None): J.append((name, f, judge, plant, g))
    # D16
    def end(want): return lambda log: [] if ended(log) == want else ['the mission ended "%s", want "%s"' % (ended(log), want)]
    for name, sink, ferry, want, old, new in (
            ('all of it done', ALL, ('RoyalDaffodil',), 'won home', None, None), ('no submarine', ALL[1:], (), 'lost submarines', 'elseif Mission.SubsSunk < Mission.SubsGoal', 'elseif false'),
            ('too few planes', ALL[:3], (), 'lost planes', '< Mission.DownGoal then luaDunkEnd', '< 0 then luaDunkEnd'),
            ('both personnel ships at 30 %', ALL, ('RoyalDaffodil', 'LadyOfMann'), 'lost ferries', 'Mission.FerriesFit < R.ferries_wanted', 'false')):
        w = world(m, sink, ferry); w['mk']['mock']['scenarios']['w']['want'] = want.split()[0]
        x = s.replace(old, new) if old else None
        job('D16 ' + name, lambda t, w=w: go(t, w=w, sc='w'), end(want), 'not_asked' if old else None, x)
    # D17
    def d17(r):
        def f(log):
            p = re.findall(r'STANDS (\w+) (\d+) from the way out, (\d+) from the ships, the way out (\d+)', log); sub = [x for x in p if x[0].startswith('U')]; boats = [x for x in p if x[0].startswith('SBoat')]
            bad = [] if sub and boats else ['route %s: %d submarines and %d torpedo boats at the way out' % (r, len(sub), len(boats))]
            bad += ['%s stands %s m from the way out %s' % (x[0], x[1], r) for x in p if int(x[1]) > 2500 or int(x[2]) < int(x[3])]
            return bad + ([] if 'Torp' not in ' '.join(re.findall(r'wave (\w+) ', log)) else ['torpedo bombers'])
        return f
    for r in 'XYZ': job('D17 at the way out of ' + r, lambda t, r=r: go(t + ROUTE % r + SEEN, w=world(m, ALL), sc='w'), d17(r), 'only_on_route_Y' if r != 'Y' else None, s.replace('SBoat%s = "%s", Sub%s = "%s"' % (r, r, r, r), 'SBoat%s = "Y", Sub%s = "Y"' % (r, r), 1) if r == 'X' else s.replace('SBoatZ = "Z", SubZ = "Z"', 'SBoatZ = "Y", SubZ = "Y"', 1))
    # D18
    def d18(log):
        n = len(re.findall(r'LEAVES ', log)); x = [int(v) for v in re.findall(r' down (\d+) boats', log)]
        return (['no squadron left'] if n < 4 else []) + (['%d squadrons left the map, %d planes count as shot down' % (n, max(x))] if x and max(x) else [])
    job('D18 those that leave are not shot down', lambda t: go(t + EXIT, 1500), d18, 'counted_as_kills', s.replace(' and u.KillReason ~= "exitzone" then Mission.Down', ' then Mission.Down', 1))
    # D19
    def d19(log):
        at = {n: (float(v), float(t)) for n, v, t in re.findall(r'DUNK raid (\w+) over the target ([\d.]+) s after the start t ([\d.]+)', log)}; t0 = float((re.findall(r'([\d.]+) MK \S+ stage 1 start', log) or [0])[0])
        came = {u: g for g in re.findall(r'DUNK wave (\w+) [1-9]', log) for u in next(x['units'] for x in m['groups'] if x['id'] == g) if re.search('^(Level|Stuka|Strafe)', g)}
        gone = {n: float(t) for t, n in re.findall(r'([\d.]+) RETREAT (\w+) ', log)}; bad = []
        for n, t in gone.items():
            if n not in came: continue
            if n not in at: bad.append('%s turned back before the target' % n)
            elif n.startswith('Strafe') and t - t0 - at[n][1] < R['strafe_stay_s'] - 10: bad.append('%s stayed %.0f s' % (n, t - t0 - at[n][1]))
        return bad if len(at) >= 8 else bad + ['only %d squadrons came over a target' % len(at)]
    job('D19 the raids get there and stay', lambda t: go(t), d19, 'time_from_the_start', s.replace('or a.at and t - a.at >= (bombs and R.raid_stay_s or R.strafe_stay_s) or', 'or t - a.t >= (bombs and R.raid_stay_s or R.strafe_stay_s) or', 1))
    # D20
    def d20(log):
        x = [(n, int(d)) for n, d in re.findall(r'DUNK raider (\w+) is away, (\d+) m', log)]
        return ['%s is taken away %d m from a ship' % q for q in x if q[1] < R['sea_gone_range']] if x else ['no raider got away: nothing was checked']
    job('D20 away means out of sight', lambda t: go(t), d20, 'range_from_the_mole', s.replace('elseif near > MK.rules.sea_gone_range then', 'elseif luaDunkFar(x, z, DUNK.slot.LadyOfMann) > 4000 then', 1))
    # D21
    P = {p['name']: (p['x'], p['z']) for p in m['points']}
    def d21(text):
        pts = {r: [tuple(map(float, q)) for q in re.findall(r'\{ (-?\d+), (-?\d+) \}', re.search(r'routes = \{.*?%s = \{(.*?\}) \}' % r, text)[1])] for r in 'XYZ'}; L = {}
        for r, w in pts.items(): q = [P['Assembly']] + w; L[r] = sum(((b[0] - c[0]) ** 2 + (b[1] - c[1]) ** 2) ** 0.5 for b, c in zip(q, q[1:]))
        return ([] if L['Z'] < L['X'] - 300 and L['X'] < L['Y'] - 300 else ['lengths %s' % {k: round(v) for k, v in L.items()}]) + ['the end of %s is not the point of the scene' % r for r, w in pts.items() if w[-1] != P['Exit' + r]]
    job('D21 Z short, X, Y long', lambda t: t, d21, 'old_places', s.replace('Z = { { 5000, -2400 } }', 'Z = { { 4000, 200 } }', 1))
    # D23
    def d23(log):
        w, p = re.search(r'([\d.]+) RAFT', log), re.search(r'([\d.]+) DIALOG \S*(?:dlg_pilot|last fighter)', log)
        return ['the rubber boat was never there'] if not w else [] if not p or float(w[1]) >= float(p[1]) - 60 and float(w[1]) > 600 else ['the rubber boat is there at %s s' % w[1]]
    raft = '\nTEST_think = luaDunk_think\nluaDunk_think = function(this, msg) local u = FindEntity("Raft"); if u and not u.Dead and not TEST_raft then TEST_raft = true; print("RAFT") end return TEST_think(this, msg) end\n'
    job('D23 no rubber boat before the pilot', lambda t: go(t + raft, 2600), d23, 'there_from_the_start', s.replace('	luaDunkZones()\n', '	luaDunkZones()\n	luaDunkRaft()\n', 1))
    # D24
    def d24(log):
        b, e = re.search(r'([\d.]+) MK \S+ stage 4 start', log), re.search(r'([\d.]+) MK \S+ stage 4 done', log)
        return ['stage 4 did not run'] if not b or not e else [] if float(e[1]) - float(b[1]) < 150 else ['all three are full, stage 4 lasts %.0f s' % (float(e[1]) - float(b[1]))]
    job('D24 full ships cast off', lambda t: go(t + FULL), d24, 'waits_for_the_time', s.replace("	end																							-- a full ship at the mole waits for the others only while they have room", '	elseif mine then near = true end', 1))
    # D25
    key = lambda k: re.escape(next(v for v in m['strings'] if v == 'mk_dunk_' + k))
    def d25(log):
        one = re.findall(r'SHOWS 1 (.*)', log); return ([] if any(re.search(key('score_men') + r' \| .*' + key('score_pass'), l) for l in one) else ['stage 1 does not show what counts: %s' % one[:2]]) + (['stage 1 speaks of the little ships'] if any(re.search(key('score_boats'), l) for l in one) else [])
    job('D25 the counters', lambda t: go(t + SCORE, 200), d25, 'little_ships_too_early', s.replace('if n == 2 or n == 3 then one = NMT.score_boats', 'if n <= 3 then one = NMT.score_boats', 1))
    if 'score_pass' in s and 'mk_dunk_score_pass' not in s: J[-1] = ('D25 the counters', lambda t: t, lambda t: ['the lines have no lockit key'], None, None)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        good = [ex.submit(f, s) for _, f, _, _, _ in J]; bad = [ex.submit(f, g) if p and g != s else None for _, f, _, p, g in J]
        for (name, f, judge, p, g), x, y in zip(J, good, bad):
            log = x.result(); b = judge(log); note(name, not b, '; '.join(b[:2]))
            open(os.path.join(a.work, re.sub(r'\W+', '_', name) + '.log'), 'w', encoding='latin-1', errors='replace').write(log)
            if p: b = [q for q in judge(y.result()) if 'nothing was checked' not in q] if y else []; note('plant %s %s' % (name.split()[0], p), bool(b), 'caught: ' + b[0] if b else 'MISSED' if y else 'not placed')


# ---------------------------------------------------------------- second reading of 25.12.: the mole in stage 4, loads, planes, a ship the player leaves
STEP = """
TEST_n, TEST_think = {}, luaDunk_think
function ONCE(k) if TEST_n[k] then return false end TEST_n[k] = true return true end
function SAIL(u, x, z, v) NavigatorMoveToPos(u, { x = x, y = 0, z = z }); SetShipSpeed(u, v or 15) end
function OFF(u, x, z) local p = GetPosition(u); return luaDunkFar(p.x, p.z, { x, z }) end
function NAMED(k) if MK_Stage() == 4 then for _, n in ipairs(DUNK.own) do local s = Mission.Ships[n]; if s.where and s.where ~= "far" and ONCE("at" .. n) then print("ATMOLE " .. n) end end end end
luaDunk_think = function(this, msg)
	local b = TEST_think(this, msg)
	if Mission and Mission.Ships and MKR and MKR.started and not Mission.EndMission then NAMED(); STEP(MK_Time(), MK_Stage()) end
	return b
end
"""
MOLE = 'local u = MK_Unit("Icarus"); if t > 5 and ONCE("go") then SAIL(u, 9780, -4860) end if OFF(u, 9780, -4860) < 100 and ONCE("stop") then NavigatorStop(u) end\n'


def part_later(a, m):
    import concurrent.futures as cf
    s = script(m, a.compiled); go = lambda text, step, tmax=7000, sc='idle', **k: mk_mock.run(m, a.compiled, sc, 1, 1, tmax, text + STEP + 'function STEP(t, n) %s end\n' % step, **k); J = []
    when = lambda log, x: (lambda q: float(q[1]) if q else None)(re.search(r'(?m)^ *([\d.]+) ' + x, log))
    # D26: the player's ship is full before stage 4 begins, the others are still on their way in
    def d26(log):
        t, at = when(log, 'DUNK cast off'), [when(log, 'ATMOLE ' + n) for n in ('Vanquisher', 'Windsor')]
        return ['they never cast off'] if t is None else [] if None not in at and max(at) < t else ['cast off at %.0f s, the others came to the mole at %s' % (t, at)]
    J.append(('D26 the others come in first', lambda x: go(x, MOLE), d26, 'only_those_at_the_mole', s.replace(' or not held and not s.was) then near', ') then near', 1)))
    # D27: with a few men aboard she comes back to the mole in stage 4: that is no leaving
    step = MOLE + 'local s = Mission.Ships.Icarus; if s.men >= 60 and ONCE("north") then SAIL(u, 10600, -1700) end if n == 4 and ONCE("s4") then TEST_t = t end if TEST_t and t - TEST_t > 60 and ONCE("back") then SAIL(u, 9780, -4860, 12) end'
    def d27(log):
        t, at = when(log, 'DUNK cast off'), when(log, 'ATMOLE Icarus'); return ['she never came to the mole'] if t is None and at is None else [] if t is None else [] if at and at < t else ['cast off at %.0f s, she was at the mole at %s' % (t, at)]
    J.append(('D27 leaving is only from the mole', lambda x, step=step: go(x, step), d27, 'far_is_left', s.replace('if mine and mine.was and mine.where == "far" then', 'if mine and mine.where == "far" then', 1)))
    # D28: a fresh start from every checkpoint
    base = go(s, ''); sv = mk_mock.saves(base); left = {k: set(re.findall(r'RETREAT ((?:Stuka|Level|Strafe)\w+)', base[:base.find('CPSAVE %d ' % k)])) for k in sv}
    back = lambda x: {k: go(x, '', 400, resume=sv[k]) for k in sorted(sv)}
    def d28(L):
        bad = ['checkpoint %d: %s attacks a second time' % (k, n) for k, l in L.items() for n in re.findall(r'DUNK raid (\w+) over the target', l) if n in left[k]]
        return bad if any(left.values()) else ['no squadron was on its way home at a save: nothing was checked']
    J.append(('D28 a raid that is over stays over', back, d28, 'all_come_again', s.replace('if was and was.leaves then', 'if false then', 1)))
    def d28b(L): return ['checkpoint %d: the submarine is told again' % k for k, l in L.items() if len(re.findall(r'DIALOG \S*dlg_sub\b(?!_)', l)) > len(re.findall(r'DUNK wave Sub[AB] [1-9]', l))]
    J.append(('D29 a submarine is told once', back, d28b, 'after_every_load', s.replace('if not restored then luaDunkSay(NMT.dlg_sub) end', 'luaDunkSay(NMT.dlg_sub)', 1)))
    # D30: route Y, only the submarine is sunk: when no plane is left and none will come, the mission is over
    step = 'local u = MK_Unit("U62"); if t > 200 and u and not u.Dead and ONCE("u") then Kill(u) end if n == 5 and not Mission.Route and ONCE("g") then local g = GetPosition(MK_Unit("GateY")); PutTo(MK_Unit("Icarus"), { x = g.x, y = 0, z = g.z }) end'
    def d30(log):
        w, e, l = when(log, 'DUNK wave StukaE'), when(log, r'DUNK end lost planes'), [float(x) for x in re.findall(r'(?m)^ *([\d.]+) RETREAT Stuka', log)]
        return ['the mission ended "%s"' % ended(log)] if e is None or not l else [] if not when(log, 'MK \\S+ stage 5 done') else ['the last raid turned home at %.0f s, the mission went on to %.0f s' % (max(l), e)]
    J.append(('D30 too few planes left to shoot down', lambda x, step=step: go(x, step), d30, 'told_at_the_end', s.replace('elseif Mission.Down + luaDunkPlanes() < Mission.DownGoal then', 'elseif false then', 1)))
    # D31: full once, hit, then taken by the player at the mole: she loads again
    step = 'local v, s = MK_Unit("Vanquisher"), Mission.Ships.Vanquisher; if n == 4 and s.state == "out" and ONCE("o") then TEST_t = t end if TEST_t and t - TEST_t > 3 and ONCE("hit") then AddDamage(v, 0.4 * v.Class.HP) end if TEST_t and t - TEST_t > 6 and ONCE("sel") then SetSelectedUnit(v); NavigatorStop(v); print("TAKEN") end if TEST_t and t - TEST_t > 90 and ONCE("p") then print(string.format("AGAIN %.0f of %d", s.men, s.cap)) end'
    def d31(log): q = re.search(r'AGAIN (\d+) of (\d+)', log); return ['she was never full: nothing was checked'] if not q else [] if int(q[1]) >= int(q[2]) - 1 else ['90 s after the hit she has %s of %s men' % q.groups()]
    J.append(('D31 a ship that was hit loads again', lambda x, step=step: go(x, step, sc='ferry_sunk'), d31, 'never_again', s.replace('if stage == 4 and s.state == "out" then s.state = "load" end', '', 1)))
    # D32: route Y, a ship the player has steered past the first corner goes on from there
    step = ('local u, v = MK_Unit("Icarus"), MK_Unit("Vanquisher"); if n == 5 and not Mission.Route and ONCE("g") then local g = GetPosition(MK_Unit("GateY")); PutTo(u, { x = g.x, y = 0, z = g.z }); NavigatorStop(u) end if Mission.Route and ONCE("r") then TEST_t = t end '
            'if TEST_t and t - TEST_t > 5 and ONCE("sel") then SetSelectedUnit(v); PutTo(v, { x = 11700, y = 0, z = 1300 }) end if TEST_t and t - TEST_t > 10 and ONCE("back") then SetSelectedUnit(u); TEST_b = t end if TEST_b and t - TEST_b > 60 and ONCE("p") then print(string.format("NORTH %.0f", GetPosition(v).z)) end')
    def d32(log): q = re.search(r'NORTH (-?\d+)', log); return ['she was never left: nothing was checked'] if not q else [] if int(q[1]) > 1300 else ['left at z 1300, 60 s later she is at z %s: back to the first corner' % q[1]]
    J.append(('D32 she goes on from where she is', lambda x, step=step: go(x, step, sc='ferry_sunk'), d32, 'the_old_corner', s.replace('s.leg, s.aim = nil, nil', '', 1)))
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        runs = [(ex.submit(f, s), ex.submit(f, g) if g != s else None) for _, f, _, _, g in J]
        for (name, f, judge, p, g), (x, y) in zip(J, runs):
            log = x.result(); b = judge(log); note(name, not b, '; '.join(b[:2])); open(os.path.join(a.work, re.sub(r'\W+', '_', name) + '.log'), 'w', encoding='latin-1', errors='replace').write(log if isinstance(log, str) else '\n'.join(log.values()))
            b = [q for q in judge(y.result()) if 'nothing was checked' not in q] if y else []; note('plant %s %s' % (name.split()[0], p), bool(b), 'caught: ' + b[0] if b else 'MISSED' if y else 'not placed')


def part_hold(a, m):
    s = ED.text(m, a.compiled, 'average'); first = mk_mock.run(m, a.compiled, 'idle', 1, 1, 7000, s); sv = mk_mock.saves(first); old = 'if sel then SetSelectedUnit(sel) end'
    back = lambda text: [('checkpoint %d' % k, mk_mock.run(m, a.compiled, 'idle', 1, 1, 60, text, resume=sv[k])) for k in sorted(sv)]
    b = ['%s: %s' % (n, x) for n, l in [('start', first)] + back(s) for x in d14(l, m)]; note('D14 the player holds a ship', not b and len(sv) == 4, '; '.join(b[:2]) or 'fresh start and %d checkpoints' % len(sv))
    bare = s.replace(old, '', 1); got = [bool(d14(l, m)) for l in [mk_mock.run(m, a.compiled, 'idle', 1, 1, 60, bare)] + [l for _, l in back(bare)]]
    note('plant D14 nothing_for_the_player', old in s and all(got), 'caught on %d of %d starts' % (sum(got), len(got)))
    foe = s.replace(old, 'if sel then sel.Party = PARTY_JAPANESE SetSelectedUnit(sel) end', 1)
    l = mk_mock.run(m, a.compiled, 'idle', 1, 1, 60, foe); b = d14(l, m)                                                              # the game, and the simulator with it, gives nobody a ship of the other side: he holds none
    note('plant D14 ship_on_the_wrong_side', bool(b) and foe != s and 'SELECT Icarus has no effect' in l, 'caught: ' + b[0] if b else 'MISSED')


def part_bot(a, m):
    d = os.path.join(a.work, 'bot'); R = ED.runs(m, a.compiled, ED.STYLES, (0, 1, 2), (1, 2), a.jobs, d); ED.show(R); logs = {(r['style'], r['diff'], r['seed']): open('%s/%s_%d_%d.log' % (d, r['style'], r['diff'], r['seed']), encoding='latin-1').read() for r in R}
    b = ['%s %d %d: %s' % (r['style'], r['diff'], r['seed'], (r['errors'] or ['did not end'])[0]) for r in R if r['errors'] or not r['end']]; note('bot runs end without an error', not b, '; '.join(b[:2]))
    for f in (d1, d3): b = [x for k, l in logs.items() if re.search('stage 5 start', l) for x in f(l, m)]; note('%s on the bot runs' % f.__name__.upper(), not b, '; '.join(b[:2]))
    b = [x for k, l in logs.items() if k[0] != 'careless' and 'DNK does leave' in l and 'stage 5 start' in l for x in d5(l, m)]; note('D5 on the bot runs', not b, '; '.join(b[:2]))
    b = d7([sum(r['min'].values()) for r in R if r['style'] != 'careless' and r['end'] == 'won']); note('D7 on the bot runs', not b, '; '.join(b[:2]))
    s = ED.text(m, a.compiled, 'average'); old = 'near = near and few'
    p = d5(mk_mock.run(m, a.compiled, 'idle', 1, 1, 7000, s.replace(old, 'near = near', 1)), m) if old in s else []; note('plant D5 waits_for_the_others', bool(p), 'caught: ' + p[0] if p else 'MISSED or not placed')
    # D13: the rough world, where the ferries are lost early
    s = ED.text(m, a.compiled, 'careful', 1.8).replace('Mission.FerriesFit < R.ferries_wanted', 'false'); old = 'near = near and few';      # here only the men count, not the loss of the personnel ships
    r13 = lambda text: d13(mk_mock.run(m, a.compiled, 'idle', 1, 3, 7000, text), m)
    b = r13(s); note('D13 enough men before they cast off', not b, '; '.join(b)); p = r13(s.replace(old, 'near = false', 1)) if old in s else []; note('plant D13 off_with_too_few', bool(p), 'caught: ' + p[0] if p else 'MISSED or not placed')
    p = d7([20, 47]); note('plant D7 too short, too long', len(p) == 2)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument('stage'); ap.add_argument('compiled'); ap.add_argument('work'); ap.add_argument('--part'); ap.add_argument('--plants', action='store_true', help='--part mock: the kit\'s own planted faults instead of the runs'); ap.add_argument('--jobs', type=int, default=2)
    a = ap.parse_args(); a.stage, a.compiled, a.work = (os.path.abspath(x) for x in (a.stage, a.compiled, a.work)); m = json.load(open(JS, encoding='utf-8')); parts = dict(data=part_data, kit=part_kit, mock=part_mock, rules=part_rules, wish=part_wish, hold=part_hold, sunk=part_sunk, later=part_later, bot=part_bot)
    for p in [a.part] if a.part else parts: w = a.work; a.work = os.path.join(w, p); os.makedirs(a.work, exist_ok=True); parts[p](a, m); a.work = w
    print('DUNKIRK %s %s' % (a.part or 'all', 'PASS' if not fails else 'FAIL: ' + ', '.join(fails))); return bool(fails)


if __name__ == '__main__': sys.exit(main())
