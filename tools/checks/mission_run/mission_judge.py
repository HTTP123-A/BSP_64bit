"""mission_judge.py - what mission_run.py makes of the runs: plays the missions, sorts the faults, KNOWN list, self-test."""
import argparse, collections, concurrent.futures, fnmatch, json, os, re, sys, tempfile, threading
import mission_run as X

PLAN = [('win', 1, 1), ('rout', 1, 1), ('rout', 1, 2), ('loss', 1, 1), ('mixed', 1, 1), ('mixed', 1, 2), ('idle', 1, 1)]
ENDS = os.path.join(X.HERE, 'ends')                                                             # ends/ID_won.lua, ends/ID_lost.lua: the way there, where the stand-in players do not find it
NO_END = 'a training range: no win and no defeat, it is over when the player leaves'
KNOWN = [                                                                                       # mission or *, rule, part of the place or the text, why it is no fault
    ('*', 'R6', 'ReloadCue', 'the loading sound of the guns (commandhelpers.lua): it starts again from nothing, only the first click after a load is missing'),
    ('*', 'R7', 'Betty', 'a squadron of level bombers flies home over the border, no objective counts it'),
    ('ESMP08', 'R7', 'enemy planes that flew', 'the US strikes fly back to their carriers after the drop, no objective counts them'),
    ('MP39_Escort', 'R1', 'escort10.lua:919', 'the last line of the step: with a shipyard gone only the hint for the AI is left out'),
    ('MP35_Escort', 'R1', 'escort07.lua:7', 'a class to be loaded early without its number: it is loaded when its first unit comes'),
    ('*_Competitive', 'R2', 'own side dead, never lost', 'the points decide when the time is up, not who is left'),
    ('MP29_Siege', 'R2', 'never won', 'the stand-in player gives the headquarters away; with it held and the attackers sunk as they come their pool is empty and it is won'),
    ('MP907_Siege', 'R2', 'never won', 'as MP29_Siege; with the Akagi sunk and the headquarters held it is won'),
    ('MP32_Escort', 'R2', 'own side dead, never lost', 'the four transport planes arrive before the stand-in player has shot them down; with all four shot down it is lost'),
    ('MP35_Competitive', 'R2', 'never won', 'the Akagi sunk = every player has lost, and the stand-in player always sinks her; with her afloat it is won'),
    ('MP93*_IC2v2', 'R2', '', 'co-op maps with a story: the stand-in player does not follow it; cases/ holds a win and a loss of each'),
    ('TRN*', 'R2', '', NO_END),
    ('USN07', 'R4', 'primary', 'Victory() marks both as done in the same step, just after the end; the medal is its own'),
    ('ESMP03', 'R4', 'Locate the US carriers', 'the stand-in player sinks what nobody has seen; in the game the planes see her first'),
    ('LOMP05', 'R4', 'Locate the Japanese carrier fleet', 'as ESMP03'),
    ('*_Siege', 'R2', 'own side dead, never lost', 'the headquarters and the resources decide; the stand-in player takes the bases of a side without units'),
]
FRAME = re.compile(r'([\w.-]+\.lua):(\d+)')


def lua_error(text):
    """'error [where] file:line: message < trace' -> (place in the mission's script or a shared file, the message, the frames)"""
    m = re.match(r'error \[(.*?)\] (.*)', text); body = m[2] if m else text; parts = body.split(' < '); msg = parts[0].split(': ', 1)[-1]
    own = [f for p in parts for f in FRAME.findall(p) if f[0] != 'world.lua' and not f[0].startswith(('0', 'shared')) and '_scn_' not in f[0]]
    own = [f for i, f in enumerate(own) if i == 0 or f != own[i - 1]]
    first = own[0] if own else ('?', '0'); mission = next((f for f in own if f[0] not in ('commandhelpers.lua', 'timetable.lua', 'luamw_init.lua', 'fundamentals.lua')), first)
    return '%s:%s' % mission, re.sub(r'\d+\.\d+', '#', msg)[:110], '%s:%s' % first, m[1] if m else ''


def often(r, f):
    place = re.search(r'\] ([^\s:]*:\d+)', f); n = r.counts.get(place[1], 0) if place else 0; return n


def judge(runs):
    """rule, place, text of what is wrong in the runs of one mission"""
    out = collections.OrderedDict()
    def add(rule, place, text, r): out.setdefault((rule, place, text), []).append(r.name.split('_', 1)[1] if '_' in r.name else r.name)
    for r in runs:
        if not r.finished: add('R0 harness', 'run', 'did not finish: exit %s %s' % (r.code, r.out[-160:].replace('\n', ' ')), r)
        for f in r.faults:
            if f.startswith('error'): place, msg, first, where = lua_error(f); add('R1 error', place, msg + (' (in %s)' % first if first != place else '') + ' [%s]' % re.sub(r'\d{4,}', '#', where) + (' EVERY TIME' if often(r, f) > 20 else ''), r)
            elif f.startswith('save'): add('R6 save', 'global', re.sub(r'\d{4,}', '#', f[5:])[:140], r)
            elif f.startswith('flood'): add('R8 flood', 'units', f[6:][:140], r)
            else: add('R5 no_unit', f.split(' ')[0], re.sub(r'\d{4,}', '#', f.split(' ', 1)[-1])[:140], r)
        for l in r.lost:
            if l.startswith('function'): add('R6 save', 'function', re.sub(r'\d{4,}', '#', l)[:120], r)
        if len(r.ends) > 1: add('R3 two_ends', 'end', '+'.join(r.ends), r)
        for o in r.open: add('R4 open_goal', 'win', o, r)
        if 'won' in r.ends:
            gone = [x.rsplit(' ', 1)[0] for k, w, x in r.rows if k == 'EXIT' and w <= r.end_time and 'side %d)' % r.enemy in x]
            planes = [x for x in gone if re.search(r'\((\w*Fighter|\w*Bomber|\w*[Pp]lane|Kamikaze)\b', x)]                # said apart: a known flight home must not hide a ship that got away
            for what, those in (('ships that sailed', [x for x in gone if x not in planes]), ('planes that flew', planes)):
                if those: add('R7 left', 'won', 'enemy %s off the map before the win: ' % what + ', '.join(those[:6]), r)
    good = [r for r in runs if r.scenario in ('win', 'rout')]
    if good and not any('won' in r.ends for r in runs): add('R2 no_end', 'win', 'never won: ' + '; '.join('%s %s' % (r.scenario, r.ends or 'no end') for r in good), good[0])
    bad = [r for r in runs if r.scenario == 'loss']
    if bad and not any('lost' in r.ends for r in runs): add('R2 no_end', 'loss', 'own side dead, never lost: %s' % (bad[0].ends or 'no end'), bad[0])
    return out


def known(ident, rule, place, text):
    for who, r, part, why in KNOWN:
        if rule.startswith(r) and part in place + ' ' + text and fnmatch.fnmatchcase(ident, who): return why


def verdict(lines, case):
    """what a case (--play) says: BROKEN when the plan itself failed, whatever else it said; FAIL also when a function of the mission failed that the plan called; NOTHING when no check was reached"""
    plan = [s for s in lines if s.startswith('FAULT\t') and 'error [plan' in s]; said = [s.split('\t')[0] for s in lines if s.startswith(('PASS\t', 'FAIL\t'))]
    first = [re.search(r'error \[plan[^\]]*\] (?:.*?[/\\])?([^/\\:]+):\d+: ', s) for s in plan]                  # the file where it failed
    broken = [s for s, f in zip(plan, first) if not f or f[1] in ('world.lua', os.path.basename(case))]
    return 'BROKEN ' + broken[0].strip() if broken else 'FAIL' if plan or 'FAIL' in said else 'PASS' if said else 'NOTHING'


def report(m, runs, log):
    found = judge(runs); found = collections.OrderedDict((k, v) for k, v in found.items() if not known(m.info['id'], *k)); lines = ['%-8s %-9s %s  %s' % (m.info['id'], m.info['side'], m.rel.replace('scripts/missions/', ''), ' '.join('%s:%s' % (r.scenario, '+'.join(r.ends) or '-') for r in runs))]
    for (rule, place, text), who in found.items(): lines.append('    %s | %s | %s | %d runs: %s' % (rule, place, text, len(who), ' '.join(w[-14:] for w in who[:3])))
    print('\n'.join(lines), flush=True)
    if log:
        for r in runs: open(os.path.join(log, r.name + '.log'), 'w', encoding='utf-8').write(r.out)
    return bool(found)


def plans(ident): return [p for p in (os.path.join(ENDS, '%s_%s.lua' % (ident, e)) for e in ('won', 'lost')) if os.path.isfile(p)]


def both_ends(game, infos, folder, jobs):
    """every mission has to be played to 'won' and to 'lost': by its plan in ends/, or by a stand-in player. A mission without a proof of one of them is named"""
    TRY = {'won': [('win', 1), ('rout', 1), ('rout', 2), ('mixed', 1), ('mixed', 2)], 'lost': [('loss', 1), ('mixed', 1), ('mixed', 2), ('idle', 1), ('rout', 1), ('win', 1)]}
    def one(i):
        m = X.Mission(game, i, folder); bad = []
        if not m.ok: return ['%s SKIP %s' % (i['id'], m.why)]
        for end, tries in TRY.items():
            plan = os.path.join(ENDS, '%s_%s.lua' % (i['id'], end)); seen = []
            for s, n in [('plan', 1)] if os.path.isfile(plan) else tries:
                r = m.run(s, 1, n, **({'play': plan} if s == 'plan' else {})); seen.append('%s %s' % (s, '+'.join(r.ends) or 'no end'))
                if r.ends == [end] and not (s == 'plan' and verdict(r.out.split('\n'), plan).startswith(('FAIL', 'BROKEN'))):
                    if s == 'plan':                                                             # and the same way with a save and a load on it
                        k = m.run(s, 1, n, play=plan, save=(90.0, 300.0, 700.0))
                        if k.ends != [end]: bad.append('%s is not %s any more after a save and a load: %s' % (i['id'], end, '+'.join(k.ends) or 'no end'))
                    break
            else: bad.append('%s was never %s: %s' % (i['id'], end, '; '.join(seen)))
        return bad
    infos = [i for i in infos if not i['id'].startswith('TRN')]                               # NO_END
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool: bad = [b for out in pool.map(one, infos) for b in out]
    for b in bad: print('FAIL ' + b)
    print('both ends: %s (%d missions)' % ('FAIL' if bad else 'PASS', len(infos))); return 1 if bad else 0


def main(doc):
    a = argparse.ArgumentParser(description=doc, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument('dirs', nargs='*'); a.add_argument('--only'); a.add_argument('--scenario'); a.add_argument('--difficulty', default='1')
    a.add_argument('--log'); a.add_argument('--jobs', type=int, default=3); a.add_argument('--list', action='store_true'); a.add_argument('--part'); a.add_argument('--play'); a.add_argument('--multi', action='store_true'); a.add_argument('--lobby', type=json.loads, default={}); a.add_argument('--save'); a.add_argument('--ends', action='store_true'); a.add_argument('--selftest', action='store_true'); o = a.parse_args()
    if o.selftest: import mission_selftest; return mission_selftest.main()
    game = X.Game(o.dirs[:-1], o.dirs[-1]); infos = game.multi() if o.multi else game.missions()
    if o.only: infos = [m for m in infos if m['id'] in o.only.split(',')]
    if o.part: i, n = map(int, o.part.split('/')); infos = infos[i::n]
    for m in infos: m['lobby'] = o.lobby
    if o.list:
        for m in infos: print(m['id'], m['side'], m['scene'], m['name'], sep='\t')
        return 0
    folder = o.log or tempfile.mkdtemp(prefix='mission_run_'); os.makedirs(folder, exist_ok=True)
    if o.ends: X.vm(); return both_ends(game, infos, folder, o.jobs)
    plan = [(s, int(d), n) for s, _, n in PLAN if not o.scenario or s in o.scenario.split(',') for d in o.difficulty.split(',')]
    ways = lambda ident: [] if o.play or o.scenario else [('plan', 1, 1, {'play': p, **({'save': [float(x) for x in o.save.split(',')]} if o.save else {})}) for p in plans(ident)]
    if o.play: plan = [('plan', int(d), 1, {'play': o.play}) for d in o.difficulty.split(',')]
    if o.save: plan = [(*p[:3], {**(p[3] if len(p) > 3 else {}), 'save': [float(x) for x in o.save.split(',')]}) for p in plan]
    bad = count = total = 0; X.vm()
    with concurrent.futures.ThreadPoolExecutor(o.jobs) as pool:
        def ready(i): m = X.Mission(game, i, folder); return m, [pool.submit(m.run, *p[:3], **(p[3] if len(p) > 3 else {})) for p in plan + ways(i['id'])] if m.ok else []
        waiting = collections.deque(); todo = collections.deque(infos)
        while todo or waiting:                                                                # a few scenes ahead of the runs, the report in the order of the menu
            while todo and len(waiting) < o.jobs + 1: waiting.append(ready(todo.popleft()))
            m, fs = waiting.popleft()
            if not m.ok: print('%-8s SKIP %s' % (m.info['id'], m.why), flush=True); continue
            runs = [f.result() for f in fs]; count += 1; total += len(runs); bad += report(m, runs, o.log and folder)
    print('%d missions, %d runs, %d with something to look at' % (count, total, bad)); return 1 if bad else 0
