"""test_ask.py - mk_ask.py / mk_words.py: small scripts with the words they must give, planted faults, then every mission of the data.

  python -B tests/test_ask.py [part of a mission id ...]     exit 1 on a fault. Without BSP_GAME only the small scripts and the planted faults run

A sentence is right when it says what the Lua says; the small scripts hold the traps (else, not (a == b), dead functions, comments, functions defined twice ...).
Every check of a whole answer (audit) is proven with a planted fault: an answer spoilt on purpose must be caught."""
import copy, json, os, sys, time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import mk_ask as A                                                                             # noqa: E402

bad = []
def check(name, ok, more=''):
    if not ok: bad.append(name); print('FAIL', name, more)


def unit(n, side, cat='ship', kind='Cruiser', x=0, z=0): return dict(name=n, side=side, cat=cat, type=kind, x=x, z=z, **{'class': kind, 'class_id': 1, 'hidden': False})
JS = dict(player_party='Allied', units=[unit('Yamato', 'Japanese', kind='BattleShip'), unit('Kaga', 'Japanese'), unit('Akagi', 'Japanese'), unit('Hiryu', 'Japanese'), unit('Hood', 'Allied'), unit('Bomber', 'Japanese', 'plane', 'DiveBomber')],
          bases=[dict(name='Henderson', side='Allied', x=3000, z=-4000, type='AirField')], points=[dict(name='Exit', x=9000, z=0)], paths=[],
          objectives=[dict(level='primary', n=1, text='Sink Yamato', targets=[]), dict(level='primary', n=2, text='Second', targets=[]), dict(level='secondary', n=1, text='Hold', targets=[])])
HEAD = '''function luaStageInit() CreateScript("luaInit") end
function luaInit(this)
  Mission = this
  Mission.Yamato = FindEntity("Yamato")
  Mission.Hood = FindEntity("Hood")
  Mission.Field = FindEntity("Henderson")
  Mission.Exit = FindEntity("Exit")
  Mission.CVs = {FindEntity("Kaga"), FindEntity("Akagi"), FindEntity("Hiryu")}
  Mission.Difficulty = GetDifficulty()
  Mission.StartTime = GameTime()
  luaObj_Add("primary", 1)
  SetThink(this, "luaThink")
end
'''
def think(body, rest=''): return HEAD + 'function luaThink(this, msg)\n  if Mission.EndMission then return end\n' + body + '\nend\n' + rest
def read(body, rest=''): return A.read(JS, think(body, rest), 'scripts/missions/test.lua')
def ends(r, how=None): return [e['vi'] for e in r['ends'] if how in (None, e['how'])]


# ---------------------------------------------------------------- one condition -> its words
SAY = [
    ('Mission.Yamato.Dead', 'Yamato chìm'),
    ('not Mission.Yamato.Dead', 'Yamato còn nổi'),
    ('Mission.Field.Dead', 'Henderson bị phá hủy'),
    ('table.getn(luaRemoveDeadsFromTable(Mission.CVs)) == 0', 'mọi tàu trong nhóm CVs (3 tàu: Kaga, Akagi, Hiryu) đã chìm'),
    ('table.getn(luaRemoveDeadsFromTable(Mission.CVs)) <= 1', 'nhóm CVs (3 tàu: Kaga, Akagi, Hiryu) còn không quá 1 tàu'),
    ('luaObj_IsActive("primary", 1) and Mission.Yamato.Dead', 'mục tiêu chính 1 đang mở và Yamato chìm'),
    ('luaObj_GetSuccess("primary", 1) == nil', 'mục tiêu chính 1 chưa ngã ngũ'),
    ('Mission.Field.Party == PARTY_JAPANESE', 'Henderson về tay Nhật'),
    ('not (Mission.Field.Party == PARTY_JAPANESE)', 'Henderson chưa về tay Nhật'),
    ('Mission.Field.Party ~= PARTY_JAPANESE', 'Henderson chưa về tay Nhật'),
    ('luaGetDistance(Mission.Hood, Mission.Exit) < 9000', 'Hood cách điểm Exit dưới 9 km'),
    ('luaGetDistance(Mission.Hood, Mission.Exit) >= 800', 'Hood cách điểm Exit từ 800 m trở lên'),
    ('not (luaGetDistance(Mission.Hood, Mission.Exit) < 800)', 'Hood cách điểm Exit từ 800 m trở lên'),
    ('GetHpPercentage(Mission.Hood) < 0.25', 'Hood còn dưới 25% máu'),
    ('Mission.Difficulty == 2', 'độ khó Lão luyện'),
    ('Mission.Difficulty ~= 0', 'độ khó Thường hoặc Lão luyện'),
    ('not (Mission.Yamato.Dead and Mission.Hood.Dead)', 'Yamato hoặc Hood còn nổi'),
    ('not (Mission.Yamato.Dead or Mission.Hood.Dead)', 'Yamato và Hood đều còn nổi'),
    ('GameTime() - Mission.StartTime > 600', 'đã qua 10 phút từ đầu trận'),
    ('luaRnd(1, 4) == 1', 'gặp may (25% cơ hội)'),
]
def words():
    c = A.ctx_of(JS, think(''))
    for e, want in SAY: got, ok = A.say(e, c); check('say ' + e, ok and got == want, '\n     want %s\n     got  %s %s' % (want, got, ok))
    got, ok = A.say('Mission.Yamato.Weird > 7', c); check('say unknown', not ok and got == '[Mission.Yamato.Weird > 7]', got)
    got, ok = A.say('Mission.Yamato.Dead and Mission.Nowhere.X > 7', c); check('say half known', not ok and got.startswith('Yamato chìm và [') and 'Mission.Nowhere.X > 7' in got, got)


# ---------------------------------------------------------------- a small script -> its ends
WIN, LOSS = 'luaMissionCompletedNew(Mission.Hood, "won")', 'luaMissionFailedNew(Mission.Hood, "lost")'
SMALL = [
    ('two arms', '  if Mission.Yamato.Dead then %s elseif Mission.Hood.Dead then %s end' % (WIN, LOSS), '', ['Yamato chìm'], ['Hood chìm']),
    ('else', '  if Mission.Yamato.Dead then return else if Mission.Hood.Dead then %s end end' % LOSS, '', [], ['Yamato còn nổi và Hood chìm']),
    ('else of a chain is the whole condition', '  if Mission.EndMission then return end\n  if Mission.Yamato.Dead then\n    if Mission.Hood.Dead then %s elseif Mission.Field.Dead then %s else %s end\n  end' % (LOSS, LOSS, WIN), '',
     ['Yamato chìm và Hood còn nổi và Henderson chưa bị phá hủy'], ['Yamato và Hood đều chìm', 'Yamato chìm và Henderson bị phá hủy']),
    ('return above', '  if not Mission.Yamato.Dead then return end\n  %s' % WIN, '', ['Yamato chìm'], []),
    ('comment', '  -- if Mission.Hood.Dead then %s end\n  --[[ if Mission.Field.Dead then %s end ]]\n  if Mission.Yamato.Dead then %s end' % (LOSS, LOSS, WIN), '', ['Yamato chìm'], []),
    ('a function nobody calls', '  if Mission.Yamato.Dead then %s end' % WIN, 'function luaNever() if Mission.Hood.Dead then %s end end\n' % LOSS, ['Yamato chìm'], []),
    ('defined twice, the last counts', '  luaLook()', 'function luaLook() if Mission.Hood.Dead then %s end end\nfunction luaLook() if Mission.Field.Dead then %s end end\n' % (LOSS, LOSS), [], ['Henderson bị phá hủy']),
    ('delay', '  if Mission.Yamato.Dead then luaDelay(luaWon, 5) end', 'function luaWon() %s end\n' % WIN, ['Yamato chìm'], []),
    ('who calls with what', '  if Mission.Yamato.Dead then luaEnd(true) elseif Mission.Hood.Dead then luaEnd(false) end', 'function luaEnd(won) if won then %s else %s end end\n' % (WIN, LOSS), ['Yamato chìm'], ['Hood chìm']),
    ('a flag set elsewhere', '  if Mission.Yamato.Dead then Mission.Sunk = true end\n  if Mission.Sunk then %s end' % WIN, '', ['Yamato chìm'], []),
    ('a once-only flag says nothing', '  if Mission.Yamato.Dead and not Mission.Done then Mission.Done = true; %s end' % WIN, '', ['Yamato chìm'], []),
    ('a flag that is never set', '  if Mission.Ghost then %s end\n  if Mission.Yamato.Dead then %s end' % (LOSS, WIN), '', ['Yamato chìm'], None),
    ('multiplayer only', '  if Mission.Skirmish then %s end\n  if Mission.Yamato.Dead then %s end' % (LOSS, WIN), '', ['Yamato chìm'], []),
    ('counted in a loop', '  local n = 0\n  for i, u in pairs(Mission.CVs) do if u.Dead then n = n + 1 end end\n  if n >= 2 then %s end' % WIN, '', ['Ít nhất 2 tàu trong nhóm CVs (3 tàu: Kaga, Akagi, Hiryu) chìm'], []),
    ('levels one after another', '  if Mission.Difficulty == 0 then return elseif Mission.Difficulty == 1 then %s elseif Mission.Difficulty == 2 then %s end' % (WIN, LOSS), '', ['Độ khó Thường'], ['Độ khó Lão luyện']),
    ('countdown', '  if Mission.Yamato.Dead and not Mission.C then Mission.C = true; Countdown("x", 1, 180, "luaLost") end', 'function luaLost() %s end\n' % LOSS, [], ['Đồng hồ đếm lùi 3 phút (chạy từ lúc Yamato chìm) hết giờ']),
    ('long delay', '  if Mission.Yamato.Dead and not Mission.C then Mission.C = true; luaDelay(luaLost, 60) end', 'function luaLost() %s end\n' % LOSS, [], ['60 giây sau khi Yamato chìm']),
    ('the mission is over: not said', '  if not Mission.Over and Mission.Yamato.Dead then luaWon() end', 'function luaWon() Mission.Over = true; %s end\n' % WIN, ['Yamato chìm'], []),
    ('neither of two', '  if Mission.Hood.Dead then Mission.A = true end\n  if Mission.Field.Dead then Mission.A = true end\n  if Mission.Yamato.Dead and not Mission.A then %s end' % WIN, '', ['Yamato chìm và chưa có lúc nào (Hood chìm hoặc Henderson bị phá hủy)'], []),
    ('sunk once is sunk', '  if Mission.Hood.Dead then Mission.A = true end\n  if Mission.Yamato.Dead and not Mission.A then %s end' % WIN, '', ['Yamato chìm và Hood còn nổi'], []),
    ('given at the first look', '  if not Mission.First then Mission.First = true; luaObj_Add("secondary", 1) end\n  if Mission.Yamato.Dead then %s end' % WIN, '', ['Yamato chìm'], []),
    ('the nearest of them', '  local _, d = luaNearest(Mission.Hood, Mission.CVs)\n  if d and d < 3000 then %s end' % LOSS, 'function luaNearest(u, set) local best, bd; for _, r in ipairs(set) do local d = luaGetDistance(u, r); if not bd or d < bd then best, bd = r, d end end; return best, bd end\n', [], ['Hood cách nhóm CVs (3 tàu: Kaga, Akagi, Hiryu) dưới 3 km']),
    ('listener', '  if not Mission.L then Mission.L = true; AddListener("kill", "k", {["callback"] = "luaKilled", ["entity"] = {Mission.Yamato}, ["lastAttacker"] = {}, ["lastAttackerPlayerIndex"] = {}}) end', 'function luaKilled() %s end\n' % WIN, ['Yamato chìm'], []),
]
def small():
    for name, body, rest, win, loss in SMALL:
        r = read(body, rest)
        for how, want in (('win', win), ('loss', loss)):
            if want is not None: got = ends(r, how); check('%s: %s' % (name, how), got == want, '\n     want %s\n     got  %s' % (want, got))
        for f in audit(r, think(body, rest)): check(name, False, f)
        if 'given' in name: check(name + ': added', not r['objectives'][2]['added'].startswith('Không'), r['objectives'][2]['added'])
    r = read('  if Mission.Ghost then %s end' % LOSS); check('a flag that is never set is quoted', len(ends(r)) == 1 and not r['ends'][0]['ok'] and 'Mission.Ghost' in ends(r)[0] and r['unread'], ends(r))
    # zones and numbers
    t = think('  if luaGetDistance(Mission.Hood, Mission.Exit) < 60*20 then %s end\n  if not Mission.S then Mission.S = true; luaDelay(luaLate, 90) end' % WIN, 'function luaLate() luaObj_Add("secondary", 1) end\n'); r = A.read(JS, t)
    z = r['zones']; check('zone', len(z) == 1 and z[0]['r'] == 1200 and z[0]['who'] == ['Hood'] and z[0]['at'] == dict(name='Exit', x=9000, z=0) and z[0]['op'] == '<' and z[0]['what'] == 'Hood cách điểm Exit dưới 1,2 km → thắng nhiệm vụ', z)
    n = {x['text']: x for x in r['numbers']}; check('numbers', set(n) == {'60*20', '90'} and n['60*20']['value'] == 1200 and n['60*20']['unit'] == 'm' and n['90']['unit'] == 's' and z[0]['num'] == n['60*20']['id'], n)
    # a phase variable
    r = read('''  if Mission.MissionPhase == 1 and Mission.Yamato.Dead then Mission.MissionPhase = 2; luaObj_Completed("primary", 1); luaObj_Add("primary", 2)
  elseif Mission.MissionPhase == 2 and Mission.Field.Party == PARTY_JAPANESE then %s end''' % LOSS + '\n  if not Mission.F then Mission.F = true; Mission.MissionPhase = 1 end')
    s = r['steps']; check('steps', [x['n'] for x in s] == [1, 2] and [(w['to'], w['vi']) for w in s[0]['waits']] == [(2, 'Yamato chìm')] and [(w['to'], w['vi']) for w in s[1]['waits']] == [('loss', 'Henderson về tay Nhật')] and s[1]['start']['vi'] == 'Yamato chìm', json.dumps(s, ensure_ascii=False))
    o = r['objectives']; check('objectives', [w['vi'] for w in o[0]['done']] == ['Yamato chìm'] and o[1]['added'] == 'Yamato chìm' and o[2]['added'] == 'Không bao giờ được giao', json.dumps(o, ensure_ascii=False))
    k = dict(copy.deepcopy(JS), format='missionkit/1', mk=dict(key_prefix='mk_t_', hooks=dict(stage='luaHook'), think='luaThink'), rules=dict(near=2500, fields={'Home': 'men brought home', 'Gone': 'Hood sunk', 'Odd': 'a text nobody has put into Vietnamese'}), strings=dict(mk_t_a=dict(vi='Chặng đầu', en='First')),
             groups=[dict(id='Raid', side='Japanese', units=['Kaga', 'Akagi'], leader='Kaga', spawn='wave')],
             stages=[dict(n=1, title='mk_t_a', start=dict(t=0), end=dict(any=[dict(t=90), dict(when='Mission.Home >= 5')]), objectives=['primary/1'], waves=[dict(group='Raid', side='Japanese', at=dict(t=30))]),
                     dict(n=2, title='mk_t_b', start=dict(after=1, delay=5), end=dict(all=[dict(t=60), dict(when='Mission.Odd')]), objectives=['primary/2'], waves=[])])
    t = think('  local R = MK.rules\n  MK_Tick()\n  if luaGetDistance(Mission.Hood, Mission.Exit) < R.near then %s end\n  if MK_StageDone(2) then %s end' % (LOSS, WIN), 'function luaHook(n, what)\n  if n == 1 and what == "done" then luaObj_Completed("primary", 1) end\nend\n')
    r = A.read(k, t); s = r['steps']; check('kit steps', [x['title'] for x in s] == ['Chặng đầu', 'Bước 2'] and [(w['to'], w['vi'], w['time']) for w in s[0]['waits']][:2] == [(2, '90 giây sau khi bước bắt đầu', 90.0), (2, 'Số người đã về tới nhà là ít nhất 5', None)]
        and s[0]['appears'][0]['t'] == 30 and s[0]['appears'][0]['units'] == ['Kaga', 'Akagi'] and s[1]['start']['vi'] == '5 giây sau khi bước 1 xong' and '“a text nobody has put into Vietnamese”' in s[1]['waits'][0]['vi'] and not s[1]['waits'][0]['ok'], json.dumps(s, ensure_ascii=False))
    check('kit ends', ends(r) == ['Hood cách điểm Exit dưới 2,5 km', 'Bước 2 đã xong'] and [w['vi'] for w in r['objectives'][0]['done']] == ['Bước 1 xong'], (ends(r), r['objectives'][0]))
    for f in audit(r, t): check('kit', False, f)
    t = think('  MK_Tick()\n  if Mission.Hood.Dead then\n    if not Mission.Gone then Mission.GoneT = GameTime() end\n    Mission.Gone = true\n  end\n  if Mission.Gone and GameTime() - Mission.GoneT > 8 then %s end' % LOSS, 'function luaHook(n, what)\nend\n')
    e = [x['vi'] for x in A.read(k, t)['ends'] if x['how'] == 'loss']; check('kit once-only field', e and not any('còn nổi' in x for x in e) and any('8 giây' in x for x in e), e)


# ---------------------------------------------------------------- checks of a whole answer
def audit(r, text):
    """the faults of an answer against the script it was made from"""
    out = []; lines = text.split('\n'); steps = [s['n'] for s in r['steps']]
    def src(o, what):
        q = str(o.get('src') or '')
        if q.startswith('lua:'):
            if not q[4:].isdigit() or not 0 < int(q[4:]) <= len(lines): out.append('%s: no such line %s' % (what, q))
        elif not q.startswith(('json:', 'MK:')): out.append('%s without src' % what)
    def words(v, what, ok=True):
        if not v or not isinstance(v, str): out.append('%s without words' % what); return
        if A.W.HOLE in v or '\x01' in v: out.append('%s: raw text %r' % (what, v[:80]))
        if ok and '[dòng ' in v: out.append('%s: a quote counted as said: %r' % (what, v[:80]))
        if not ok and '[' not in v and '“' not in v: out.append('%s: not said and no quote: %r' % (what, v[:80]))
    ids = [n['id'] for n in r['numbers']]
    for i, n in enumerate(r['numbers']):
        l = lines[n['line'] - 1] if 0 < n['line'] <= len(lines) else ''
        if l[n['col']:n['col'] + n['len']] != n['text'] or not n['text'] or len(n['text']) != n['len']: out.append('number %s: %r is not at line %d col %d' % (n['id'], n['text'], n['line'], n['col']))
        elif A.eval_num(n['text']) != n['value']: out.append('number %s: value' % n['id'])
        if n['id'] != i or n['unit'] not in ('s', 'm', 'n', '%', 'other'): out.append('number %s: id or unit' % n['id'])
    if len({(n['line'], n['col']) for n in r['numbers']}) != len(ids): out.append('a number twice')
    for i, z in enumerate(r['zones']):
        src(z, 'zone %d' % i); words(z['what'], 'zone %d' % i)
        if z['id'] != i or z['op'] not in '<>' or z['num'] is not None and z['num'] not in ids or not isinstance(z['who'], list): out.append('zone %d: fields' % i)
    if not steps or len(set(steps)) != len(steps): out.append('steps: numbers')
    for s in r['steps']:
        words(s['title'], 'title'); words(s['start'].get('vi'), 'start', 'dòng' not in s['start'].get('vi', '')); src(s['start'], 'start')
        for w in s['waits']:
            words(w['vi'], 'wait', w['ok']); src(w, 'wait')
            if w['to'] not in steps + ['win', 'loss', None]: out.append('wait to %r' % w['to'])
        for w in s['appears']: words(w['vi'], 'appears', '[' not in w['vi']); src(w, 'appears')
    for o in r['objectives']:
        words(o['added'], 'added', '[' not in o['added'])
        for w in o['done'] + o['fail']: words(w['vi'], 'objective', w['ok']); src(w, 'objective')
    for e in r['ends']:
        words(e['vi'], 'end', e['ok']); src(e, 'end')
        if e['how'] not in ('win', 'loss'): out.append('end: %r' % e['how'])
    for u in r['unread']:
        src(u, 'unread')
        if not u['text'] or not u['why']: out.append('unread without text')
    try: json.dumps(r)
    except (TypeError, ValueError) as x: out.append('no JSON: %s' % x)
    return out


def planted():
    """each fault must be caught by audit(), and a wrong reading by the small scripts"""
    t = think('  if luaGetDistance(Mission.Hood, Mission.Exit) < 1200 then %s end\n  if Mission.Yamato.Odd > 3 then %s end\n  if not Mission.G then Mission.G = true; GenerateObject("Kaga") end' % (WIN, LOSS)); r = A.read(JS, t); check('clean', not audit(r, t), audit(r, t))
    def bend(f): q = copy.deepcopy(r); f(q); return q
    for name, f in {
        'number moved by one column': lambda q: q['numbers'][0].update(col=q['numbers'][0]['col'] + 1),
        'number on another line': lambda q: q['numbers'][0].update(line=1),
        'number with a wrong value': lambda q: q['numbers'][0].update(value=7),
        'number twice': lambda q: q['numbers'].append(dict(q['numbers'][0], id=1)),
        'zone without src': lambda q: q['zones'][0].update(src=''),
        'zone to a number that is not there': lambda q: q['zones'][0].update(num=99),
        'src behind the end': lambda q: q['ends'][0].update(src='lua:99999'),
        'raw hole': lambda q: q['ends'][0].update(vi=A.W.HOLE),
        'quote counted as said': lambda q: [e.update(ok=True) for e in q['ends']],
        'not said, no quote': lambda q: [e.update(vi='Yamato chìm') for e in q['ends']],
        'empty words': lambda q: q['steps'][0]['waits'][0].update(vi=''),
        'end of an unknown kind': lambda q: q['ends'][0].update(how='draw'),
        'wait for a step that is not there': lambda q: q['steps'][0]['waits'][0].update(to=9),
        'no JSON': lambda q: q.update(stat={1, 2}),
    }.items(): check('planted: ' + name, audit(bend(f), t), 'not caught')
    global bad                                                                                 # a reader that loses a `not` must fail the small scripts
    keep, bad, real, out = bad, [], A.Ask.dead, sys.stdout
    A.Ask.dead = lambda s, e, pol, env, c: real(s, e, True, env, c); sys.stdout = open(os.devnull, 'w')
    try: words(); small()
    finally: A.Ask.dead = real; sys.stdout.close(); sys.stdout = out; n = len(bad); bad = keep
    check('planted: a lost `not`', n >= 4, 'only %d checks saw it' % n)


def same_twice():
    """a page made twice is the same byte for byte: a set of names has another order in every process, so the answer is made in three of them"""
    import hashlib, subprocess
    code = "import sys, json; sys.path[:0] = [%r, %r]\nimport mk_ask, test_ask as T\nif sys.argv[1] == 'off': mk_ask.in_order = lambda names, fns: set(names)\nprint(json.dumps(mk_ask.read(T.JS, sys.stdin.read(), 'scripts/missions/test.lua')))" % (str(Path(__file__).resolve().parent.parent), str(Path(__file__).resolve().parent))
    rest = '\n'.join('function luaPart%d()\n  if luaGetDistance(Mission.Hood, Mission.Exit) < %d then luaDelay(luaPart%d, %d) end\nend' % (i, 1000 + i, (i + 1) % 8, 10 + i) for i in range(8))
    text = think('  if Mission.Yamato.Dead then luaPart0() end', rest)
    def made(how):
        out = [subprocess.run([sys.executable, '-B', '-c', code, how], input=text, capture_output=True, encoding='utf-8', env=dict(os.environ, PYTHONHASHSEED=str(n), PYTHONIOENCODING='utf-8')) for n in (1, 2, 3)]
        for p in out: check('made in a process of its own', p.returncode == 0 and '"numbers": [{' in p.stdout, p.stderr[-300:])
        return len({hashlib.sha256(p.stdout.encode()).hexdigest() for p in out})
    check('the same answer in every process', made('on') == 1); check('planted: functions in the order of a set', made('off') > 1, 'not caught')


# ---------------------------------------------------------------- every mission
def missions(only):
    import mklib as M, mk_extract, mk_script
    from collections import Counter
    said = unread = whole = part = n = 0; kinds = Counter(); t0 = time.time(); todo = []; seen = set()
    for m in M.mission_tree():
        i = m['scene_id'].strip()
        if i.lower() not in seen and 'TrainingGrounds' not in i and not i.endswith('.scn') and M.scene_file(i): seen.add(i.lower()); todo.append(i)
    for i in todo + sorted((M.HERE / 'missions').glob('*.json')):
        name = i if isinstance(i, str) else 'kit ' + i.stem
        if only and not any(o.lower() in name.lower() for o in only): continue
        try:
            if isinstance(i, str): js = mk_extract.extract(i, A.classes(), False); rel = js['source'].get('lua'); p = rel and M.game_path(rel); text = M.read_text(p) if p else ''
            else:
                js = json.loads(i.read_text(encoding='utf-8')); rel = js['source']['lua']
                try: text = mk_script.text(js)
                except SystemExit as x: print('skip', name, x); continue                       # a recipe needs the game's script
            if not text: print('skip', name, '(no script)'); continue
            r = A.read(js, text, rel)
        except Exception as x: check(name, False, repr(x)); continue
        n += 1; f = audit(r, text); check(name, not f, '%d: %s' % (len(f), f[:3]))
        w = [w for s in r['steps'] for w in s['waits']] + [w for o in r['objectives'] for k in ('done', 'fail') for w in o[k]] + r['ends']
        said += r['stat']['said']; unread += r['stat']['unread']; whole += sum(x['ok'] for x in w); part += len(w); kinds[r['stat']['steps']] += 1
        if js.get('mk'): check(name + ': a step for every stage', len(r['steps']) == len(js['stages']) and all(s['title'] and s['waits'] for s in r['steps']) and sum(len(s.get('waves') or []) for s in js['stages']) <= sum(len(s['appears']) for s in r['steps']))
    t = time.time() - t0
    if not n: return print('no missions in this data')
    print('%d missions in %.0f s; conditions said %d, quoted as they are %d (%.0f%% said); sentences without a quote %d of %d (%.0f%%); steps from %s' % (n, t, said, unread, 100.0 * said / max(1, said + unread), whole, part, 100.0 * whole / max(1, part), dict(kinds)))
    check('time', t < 180, '%.0f s' % t)
    if not only: check('share said', said >= 0.8 * (said + unread) and whole >= 0.8 * part, 'the reader has lost ground')


if __name__ == '__main__':
    if hasattr(sys.stdout, 'reconfigure'): sys.stdout.reconfigure(encoding='utf-8')
    words(); small(); planted(); same_twice()
    if os.environ.get('BSP_GAME'): missions(sys.argv[1:])
    else: print('BSP_GAME is not set: no missions read')
    print('test_ask: %s' % ('%d FAIL' % len(bad) if bad else 'ok')); sys.exit(bool(bad))
