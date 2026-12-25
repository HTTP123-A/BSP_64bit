"""player_check.py OUT TREE - the verdict of every flight of player_fly.sh; writes OUT/player.tsv, one line a flight. A flight that was not flown is named, never counted as passed.
PASS needs, whatever the flight is for:
  - the game came to its end BY ITSELF with exit code 0 ("QUIT: code 0, ExitProcess" or "... the game's entry point returned"): quit_all of the script ("end"),
    the time limit (99) or the script's own patience (5 = the game did not end, 6 = the player did not get where he wanted) are no end of a game
  - every stop of the way out closed in time, no STOP, no guest fault, no effect that outlives its mission (own/effects/live_effects.cpp), nothing about the C library's atexit functions left undone ("not finished after")
  - every step reached, every mark of input.txt in the log, in its order
  - every save file (player, game, quick) decodes and is a whole Lua table; what flights.txt asks of the settings is there (a value at its default is not written)
  - everything the renderer drew had its content (run/bsp_r4lib.log, "UNWRITTEN VB"): after full screen / a new size the game makes a new graphics device and writes its
    buffers back; L20.13 lost them there and the menu had no background and no buttons (25.12). The mouse pointers of the menu are known to be drawn once before
  python3 -B player_check.py --windows PACKAGE RUN_DIR...     the same for the Windows flights of tools/win4060/flights/PLAYER_QUIT.sh (guest64.log, hidden_run.txt)
  python3 -B player_check.py --selftest        the judge on made-up flights with planted faults, and flights.txt / steps/ against the input script's own steps"""
import glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); BOOT = 'src/x64/clean/linux/boot'
sys.path.insert(0, os.path.join(TREE, BOOT))
from m6_check import mask, unpack

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop|found problems|terminate called|Segmentation|NOT closed in time|not finished after|effects outlive the mission|TEXT KEY without a text, shown to the player: (?!FE\.taclib_nounlock\s*$|[^\s<>]+_pc\s*$)|call of [0-9A-F]{8}\b')
LOST = re.compile(r'INPUT .*(NOT reached|NOT there|did not get there|push failed|does not open|unknown step|no SDL scancode)|INPUT quit: the game is still there')
END = re.compile(r"QUIT: code (\d+), (ExitProcess|the game's entry point returned)")
FIELD = re.compile(r'(\t+)\["?([^"\]]*)"?\] = (\{|"(?:[^"\\]|\\.)*",|-?[\d.]+(?:e[-+]?\d+)?,|true,|false,)$')
KINDS = {'sound', 'films', 'wide', 'profile', 'readonly', 'term', 'kill', 'first', 'empty', 'fires', 'ciws', 'missiles'}
SAVES = ('player', 'game', 'quick')


def table(text):
    """a save text as {name: value or the table in it}; ValueError when it is not one whole Lua table"""
    lines = text.split('\n')
    if not re.fullmatch(r'\w+ = \{', lines[0]): raise ValueError('no table')
    depth, top = 1, {}; inside = [top]
    for i, line in enumerate(lines[1:], 1):
        if line == '\t' * (depth - 1) + ('}' if depth == 1 else '},'):
            depth -= 1; inside.pop()
            if depth == 0:
                if any(lines[i + 1:]): raise ValueError('text behind the table')
                return top
            continue
        m = FIELD.match(line)
        if not m or len(m[1]) != depth: raise ValueError('line %d: %s' % (i, line[:40]))
        if m[3] != '{': inside[-1][m[2]] = m[3][:-1].strip('"')
        else: inside.append(inside[-1].setdefault(m[2], {})); depth += 1
    raise ValueError('the table does not end')


def saves(folder):
    """-> ({kind: fields of the newest one}, [what is wrong], a player folder is marked valid)"""
    got, bad, valid, files = {}, [], False, []
    for d, _, names in os.walk(folder):
        files += [(os.path.getmtime(os.path.join(d, n)), d, n) for n in names]
        if 'player' in names and 'valid' in names: valid = True
    for _, d, n in sorted(files):                                           # by time over all profiles: the last one counts
        if n.endswith('.g64new'): bad.append('a half written file is left: ' + n)
        if n not in SAVES: continue
        try: got[n] = table(unpack(open(os.path.join(d, n), 'rb').read()).decode('latin1'))
        except ValueError as e: bad.append('%s does not decode: %s' % (n, e))
    return got, bad, valid


def options(folder):
    for d, _, names in os.walk(folder):
        if 'options.txt' in names: return dict(l.split(None, 1) for l in open(os.path.join(d, 'options.txt'), encoding='latin1').read().splitlines() if len(l.split(None, 1)) == 2)
    return {}


RULE = re.compile(r'([^=!;]+)(!?)=(.+)')


def differs(have, rule):
    """a rule KEY=VALUE, KEY!=VALUE, KEY=- (not written = at its default) or KEY=* (there, and a list has something in it); KEY goes into tables with A/B/C -> what is wrong or ''"""
    key, no, want = RULE.fullmatch(rule).groups(); value = have
    for k in key.split('/'): value = value.get(k, '-') if isinstance(value, dict) else '-'
    if isinstance(value, dict): value = '{%d entries}' % len(value) if value else '{}'
    same = value not in ('-', '{}', '') if want == '*' else value.strip() == want
    return '' if same != bool(no) else '%s is %s, wanted %s%s' % (key, value, 'not ' if no else '', want)


def bound(have):
    """the keys of the keyboard (device 0) that the settings bind to something"""
    return {a['key'] for page in have.get('keyboardSetup', {}).values() for row in page.get('inputSettings', {}).values() for a in row.values() if a.get('deviceType') == '0' and 'key' in a}


def repeats(have, key):
    """a list of the save in which nothing may stand twice (a hint shown once is noted once)"""
    value = have
    for k in key.split('/'): value = value.get(k, {}) if isinstance(value, dict) else {}
    seen = list(value.values()) if isinstance(value, dict) else []; more = sorted({v for v in seen if seen.count(v) > 1})
    return '%s has twice: %s' % (key, ', '.join(more)) if more else ''


def judge(log, rc, script, wants, folder, lua=''):
    """-> [what is wrong]; empty = PASS"""
    why = []; lines = log.splitlines(); wants = [w.strip() for w in wants.split(';') if w.strip()]
    code = next((int(w[3:]) for w in wants if w.startswith('rc ')), 0)
    faults = [l.strip() for l in lines if BAD.search(l)]; lost = [l.strip() for l in lines if LOST.search(l)]
    if faults: why.append('%d fault lines: %s' % (len(faults), faults[0][:160]))
    if lost: why.append(lost[0][:160])
    ends = END.findall(log); first = next((l.strip() for l in lines if 'QUIT: code' in l), 'no QUIT line')
    if 'testend' in wants:   # mission=: the test's own list of missions ends the game after the last one, once the script has left it for the menu
        if 'QUIT: code 0, end of the test' not in first or 'INPUT mark the mission is left' not in log: why.append('not left for the menu, then ended by the test: ' + first[:120])
    elif code == 0 and (not ends or ends[0][0] != '0' or 'QUIT: code 0' not in first): why.append('the game did not end by itself: ' + first[:120])
    if code == 137:                                                         # killed: the game had no time for a word
        if ends or 'QUIT: code' in log: why.append('not killed, it ended by itself: ' + first[:120])
    elif code and 'QUIT: code %d,' % code not in first: why.append('wanted an end with code %d: %s' % (code, first[:120]))
    if rc != code: why.append('exit code %s, wanted %d' % (rc, code))
    at = 0
    for m in [l[5:].strip() for l in script.splitlines() if l.startswith('mark ')]:
        m = m.split('#')[0].strip(); p = log.find('INPUT mark ' + m, at)
        if p < 0: why.append('not reached: "%s"' % m); break
        at = p + 1
    got, bad, valid = saves(folder); why += bad; opt = options(folder)
    for w in wants:
        word, _, rest = w.partition(' ')
        if word in SAVES: why += ['no %s file of a profile' % word] if word not in got else [x for x in [differs(got[word], rest)] if x]
        elif word == 'once': why += [x for x in [repeats(got.get('player', {}), rest)] if x]
        elif word == 'bound': why += [] if rest in bound(got.get('quick', {})) else ['key %s is bound to nothing' % rest]
        elif word == 'nofile': why += ['there is a file ' + rest] if glob.glob(glob.escape(folder) + '/**/' + rest, recursive=True) else []
        elif word == 'file': why += [] if any(os.path.isfile(f) and os.path.getsize(f) for f in glob.glob(glob.escape(folder) + '/**/' + rest, recursive=True)) else ['no file %s, or an empty one' % rest]
        elif word == 'opt': why += ['no options.txt'] if not opt else [x for x in [differs(opt, rest)] if x]
        elif word == 'saved': why += [x for x, no in (('no player file', 'player' not in got), ('no quick file', 'quick' not in got), ('no profile is marked valid', not valid)) if no]
        elif word == 'times':   # N TEXT: at least N lines with TEXT (a flight of N changes with burning ships proves nothing for a change without smoke)
            n, _, text = rest.partition(' '); have = max(sum(text in l for l in t.splitlines()) for t in (log, lua)); why += [] if have >= int(n) else ['%d times in the log, wanted %s: %s' % (have, n, text)]
        elif word == 'never': why += ['in the log: ' + rest] if rest in log or rest in lua else []
        elif word == 'log': why += [] if rest in log or rest in lua else ['not in the log: ' + rest]
        elif word == 'twice': why += [] if sum(rest in l for l in lines) > 1 else ['not twice in the log: ' + rest]
        elif word not in ('rc', 'testend'): why.append('flights.txt asks for something unknown: ' + w)
    return why


def empty(log):
    """bsp_r4lib.log -> [what is wrong]: vertex buffers that were drawn without ever getting their bytes"""
    ids = {m[1] for m in re.finditer(r'UNWRITTEN VB (\d+) \([^)]*\) drawn.* vs (\w+)', log) if not m[2].startswith('guicursor')}
    return ['%d vertex buffers drawn without content' % len(ids)] if ids else []


def windows(log, run):
    """guest64.log and hidden_run.txt of one flight of tools/win4060/flights/PLAYER_QUIT.sh -> [what is wrong]"""
    m = re.search(r'exit code (-?\d+) after', run); why = []
    if 'stop event' in run: why.append('ended by the stop event of the runner, not by the game')
    if 'signed in as' not in log: why.append('nobody signed in')
    return why + (judge(log, int(m[1]), '', '', os.devnull) if m else ['no exit code'])


def flights(tree):
    for l in open(tree + '/tools/linuxfly/player/flights.txt', encoding='utf-8'):
        p = [x.strip() for x in l.split('|')]
        if not l.startswith('#') and len(p) >= 8: yield p


def script_steps(tree):
    """the steps the input script knows, read from its own source"""
    return set(re.findall(r's\.op == "(\w+)"', open(tree + '/' + BOOT + '/input_script_linux.cpp', encoding='utf-8').read()))


def list_faults(rows, steps, part):
    """flights.txt and steps/ against what the runner and the input script understand; part(name) = its text or None"""
    bad, names = [], []
    for n, kind, test, parts, args, limit, wants, what in (r[:8] for r in rows):
        if n in names: bad.append(n + ': twice')
        for k in kind.split():
            if k.startswith('after:'): bad += [] if k[6:] in names else ['%s goes on from %s, which does not stand before it' % (n, k[6:])]
            elif k not in KINDS and k not in ('tail:win', 'tail:lose', 'tail:save', 'tail:continue') and not k.startswith('script:'): bad.append('%s: unknown kind %s' % (n, k))
        text = ''
        for p in parts.split('+'):
            t = part(p)
            if t is None: bad.append('%s: no steps/%s.txt' % (n, p)); continue
            text += t
        ops = [l.split('#')[0].split() for l in text.splitlines() if l.split('#')[0].strip()]
        bad += sorted({'%s: the input script knows no step "%s"' % (n, o[0]) for o in ops if o[0] not in steps})
        if any(o[0] == 'end' for o in ops): bad.append(n + ": 'end' leaves out the game's own end; use quit")
        if not ops or ops[-1][0] != 'quit': bad.append(n + ': the last step is not quit')
        if 'strict' not in [o[0] for o in ops] and any(o[0] in ('screen', 'row', 'prompt') for o in ops): bad.append(n + ': not strict')
        said = [o[0] for o in ops if o[0] not in ('mark', 'w')]
        for this, after in zip(said, said[1:]):   # 004CA2F0: the game asks "quit?" when its window is closed, only the films of the start end at once
            if this == 'close' and after != ('quit' if 'films' in kind.split() else 'prompt'): bad.append(n + ': close, and nobody answers the question (or one in a film, where none comes)')
        menu = False                                                        # 0x59054F: a mission that is left ends in the MAIN menu; only a row in a list of missions asks "continue from the checkpoint?" (0x599340)
        for o in ops:
            if o[:2] == ['state', '5']: menu = True
            elif o[0] in ('screen', 'back', 'row', 'state'): menu = False
            elif o[0] == 'prompt' and menu: bad.append(n + ': waits for a question right after a mission, but the game stands in the main menu'); break
        if not limit.isdigit(): bad.append(n + ': no time limit')
        for w in filter(None, (x.strip() for x in wants.split(';'))):
            word, _, rest = w.partition(' ')
            if word not in SAVES + ('opt', 'saved', 'log', 'never', 'times', 'testend', 'twice', 'once', 'file', 'nofile', 'bound', 'rc') or (word in SAVES + ('opt',) and not RULE.fullmatch(rest)) or (word in ('once', 'file', 'nofile', 'bound', 'never') and not rest) or (word == 'times' and not re.fullmatch(r'\d+ .+', rest)): bad.append('%s: unknown condition %s' % (n, w))
        names.append(n)
    return bad


def selftest():
    import tempfile, zlib
    def pack(text):
        body = zlib.compress(text.encode()); return mask(len(body).to_bytes(4, 'little') + body)
    quick = 'Options = {\n\t["subtitle"] = true,\n\t["masterVolume"] = 0.400000,\n\t["keyboardSetup"] = {\n\t\t["a"] = {\n\t\t\t["inputSettings"] = {\n\t\t\t\t["b"] = {\n\t\t\t\t\t[0] = {\n\t\t\t\t\t\t["deviceType"] = 0,\n\t\t\t\t\t\t["key"] = 37,\n\t\t\t\t\t},\n\t\t\t\t},\n\t\t\t},\n\t\t},\n\t},\n\t["ClanText"] = "",\n}\n'
    player = 'PlayerProfile = {\n\t["Name"] = "one",\n\t["Bonus"] = {\n\t\t[0] = "x",\n\t\t[1] = "y",\n\t},\n\t["Odd"] = {\n\t\t[""] = 0,\n\t},\n\t["Unlocks"] = {\n\t},\n\t["Score"] = {\n\t\t["IJN01"] = {\n\t\t\t["count"] = 1,\n\t\t},\n\t},\n}\n'
    script = 'strict\nmark main menu\nkey Return\nmark QUIT   # and out\nquit 60\n'
    log = "INPUT mark main menu\nINPUT mark QUIT\nExitProcess(0) called from 00BF7A11\nQUIT: code 0, ExitProcess\nQUIT: sound closed, 12 ms\nQUIT: _exit(0), 3 guest threads were on low stacks\n"
    wants = 'saved; quick subtitle=true; quick imperial=-; quick masterVolume!=0.500000; opt Fullscreen=1; log mark QUIT; player Score/IJN01/count=1; player Bonus=*; player Unlocks!=*; player Score/IJN02/count=-; once Bonus; file valid*/first.ini; nofile second.ini; bound 37'
    def run(log=log, rc=0, wants=wants, change=None):
        with tempfile.TemporaryDirectory() as d:
            files = {'player': pack(player), 'quick': pack(quick), 'valid': b'', '../valid files/first.ini': b'x', '../../options.txt': b'Language englishauthentic\r\nFullscreen 1\r\n'}
            os.makedirs(d + '/save/0'); (change or (lambda f: None))(files)
            for k, (n, b) in enumerate(files.items()):
                p = os.path.normpath(os.path.join(d, 'save', '0', n)); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(b); os.utime(p, (1000 + k, 1000 + k))
            return judge(log, rc, script, wants, d)
    assert run() == [], run()
    assert run(log.replace('ExitProcess\n', "the game's entry point returned\n")) == []
    # no text key fault (train 8): the stock placeholder of a hidden field of the library page; NAME_pc, asked first by the game, which then takes NAME (a NAME without a text has its own line)
    assert run(log + 'TEXT KEY without a text, shown to the player: FE.taclib_nounlock\nTEXT KEY without a text, shown to the player: hints.unit_hint_fighter_pc\n') == []
    assert run(log.replace('QUIT: code 0, ExitProcess', 'QUIT: code 98, asked from outside (SIGTERM)'), 98, 'rc 98') == []
    dead = log.split('ExitProcess(0)')[0]; assert run(dead, 137, 'rc 137; twice INPUT mark') == []
    other = pack(quick.replace('0.4', '0.5')); two = lambda first: lambda f: (f.update({'../1/quick': other}), first and f.update({'quick': f.pop('quick')}))      # another profile's settings, older / newer
    assert run(change=two(True)) == [], run(change=two(True))
    cut = lambda n: lambda f: f.update({n: f[n][:-7]}); text = lambda n, t: lambda f: f.update({n: pack(t)})
    plants = {
        'the script ended the run': run(log.replace('ExitProcess\n', 'end of the input script\n')), 'time limit': run(log.replace('QUIT: code 0, ExitProcess', 'QUIT: code 99, time limit'), 99),
        'the game did not end': run(log.replace('QUIT: code 0, ExitProcess', 'INPUT quit: the game is still there after 60 s\nQUIT: code 5, the game did not end by itself'), 5),
        'a stop on the way out': run(log + 'STOP: call of 00BF5B81 (no code there)\n', 3), 'the stop, code lost': run(log + 'call of 00C2B50F\n'), 'fault': run(log + 'guest fault C0000005 at 0\n'),
        'an effect of the old mission': run(log + 'BSPCHECK effects outlive the mission: 1 of 16, FireHoseStream (Effects[1172]), 1 users\n'),
        'the name of a text whose _pc twin is asked first': run(log + 'TEXT KEY without a text, shown to the player: hints.new_hint_pc\nTEXT KEY without a text, shown to the player: hints.new_hint\n'),
        'the name of a text instead of the text': run(log + 'TEXT KEY without a text, shown to the player: <missionglobals.mk_okin_dlg_s1b>\n'),
        'a thread did not close': run(log.replace('sound closed', 'sound NOT closed in time')), 'exit hangs': run(log + 'QUIT: not finished after 20 s: _exit\n'), 'crash after the end': run(rc=139),
        'killed, but it was a quit': run(log, 137, 'rc 137'), 'dead without being killed': run(dead, 137), 'only once': run(wants='twice mark QUIT'),
        'the settings of the profile played last': run(change=two(False)),
        'step not reached': run(log.replace('INPUT mark QUIT', 'INPUT row main -1 NOT reached (time out) after 20.0 s (row 1 of 4)\nINPUT mark QUIT')), 'mark missing': run(log.replace('INPUT mark QUIT\n', '')),
        'marks in the wrong order': run(log.replace('INPUT mark main menu\nINPUT mark QUIT', 'INPUT mark QUIT\nINPUT mark main menu')), 'nothing logged': run(''),
        'profile cut off': run(change=cut('player')), 'settings cut off': run(change=cut('quick')), 'half a table': run(change=text('player', player[:-3])),
        'a line that is no field': run(change=text('quick', quick.replace('true', 'nan'))), 'no player file': run(change=lambda f: f.pop('player')), 'not marked valid': run(change=lambda f: f.pop('valid')),
        'a half written file left': run(change=lambda f: f.update({'player.g64new': b''})), 'setting not kept': run(change=text('quick', quick.replace('\t["subtitle"] = true,\n', ''))),
        'setting that should be at its default': run(change=text('quick', quick.replace('\t["subtitle"]', '\t["imperial"] = false,\n\t["subtitle"]'))), 'volume as before': run(change=text('quick', quick.replace('0.4', '0.5'))),
        'a win that was not kept': run(change=text('player', player.replace('\t\t\t["count"] = 1,\n', ''))), 'the count of the win': run(change=text('player', player.replace('["count"] = 1', '["count"] = 2'))),
        'an empty list': run(change=text('player', player.replace('\t\t[0] = "x",\n\t\t[1] = "y",\n', ''))), 'noted twice': run(change=text('player', player.replace('"y"', '"x"'))),
        'unlocked by nothing': run(change=text('player', player.replace('["Unlocks"] = {\n', '["Unlocks"] = {\n\t\t[0] = "u",\n'))),
        'a key that was not kept': run(change=text('quick', quick.replace('37', '38'))), 'the key of another device': run(change=text('quick', quick.replace('["deviceType"] = 0', '["deviceType"] = 1'))),
        'a file that should not be there': run(change=lambda f: f.update({'second.ini': b''})), 'a file of the first use missing': run(change=lambda f: f.pop('../valid files/first.ini')), 'that file empty': run(change=lambda f: f.update({'../valid files/first.ini': b''})),
        'options.txt as before': run(change=lambda f: f.update({'../../options.txt': b'Fullscreen 0\r\n'}))}
    missed = [k for k, v in plants.items() if not v]; assert not missed, missed
    drawn = '[04:26:36.679] UNWRITTEN VB 10678 (96 bytes, usage 0) drawn, frame 5172, stream 0 stride 24 off 0, vs %s.vso ps x.pso\n'
    assert not empty(drawn % 'guicursor0T3' + 'UNWRITTEN VB 7: first upload arrived AFTER it was drawn (frame 2, 0+96 bytes)\n'); plants['drawn without content'] = empty(drawn % 'guimultiply0T3'); assert plants['drawn without content']
    rows = list(flights(TREE)); steps = script_steps(TREE); read = lambda p: open('%s/steps/%s.txt' % (HERE, p), encoding='utf-8').read() if os.path.exists('%s/steps/%s.txt' % (HERE, p)) else None
    bad = list_faults(rows, steps, read); assert len(rows) >= 25 and not bad, bad
    used = {p for r in rows for p in r[3].split('+')}; idle = {f[:-4] for f in os.listdir(HERE + '/steps')} - used; assert not idle, 'steps nobody flies: %s' % idle
    good = ['X', '', '', 'a', '', '60', '', '']; have = {'a': 'strict\nscreen main 1\nquit 60\n', 'b': 'strict\nend\n', 'c': 'strict\nkeys Return\nquit\n', 'd': 'row main 1\nquit\n', 'e': 'strict\nclose\nw 1\nquit\n', 'f': 'strict\nclose\nprompt yes\nquit\n', 'g': 'strict\nprompt yes\nstate 5 90\nkey Return\nprompt yes 30\nquit\n', 'h': 'strict\nprompt yes\nstate 5 90\nscreen main 1\nrow main 0\nkey Return\nprompt yes 30\nquit\n'}.get
    assert not list_faults([good, ['F'] + good[1:3] + ['f'] + good[4:], ['G', 'films', '', 'e'] + good[4:], ['H'] + good[1:3] + ['h'] + good[4:]], steps, have)
    assert run(wants='times 1 INPUT mark QUIT') == []
    byTest = log.replace('ExitProcess\n', 'end of the test\n'); left = byTest.replace('INPUT mark QUIT', 'INPUT mark the mission is left\nINPUT mark QUIT')
    assert run(left, wants='testend') == [] and run(left) and run(byTest, wants='testend') and run(log, wants='testend')
    assert run(wants='never CONT loaded') == [] and run(wants='never mark QUIT')
    few = run(wants='times 2 INPUT mark QUIT'); assert few and '1 times' in few[0], few
    assert list_faults([good[:6] + ['times QUIT', good[7]]], steps, have)
    lists = {'a question asked for in the main menu (P_CONTINUE until 25.12)': [good[:3] + ['g'] + good[4:]], 'the end of the script': [good[:3] + ['b'] + good[4:]], 'unknown step': [good[:3] + ['c'] + good[4:]], 'no such part': [good[:3] + ['z'] + good[4:]], 'not strict': [good[:3] + ['d'] + good[4:]], 'after nobody': [['Y', 'after:Z'] + good[2:]],
             'unknown kind': [['Y', 'loud'] + good[2:]], 'closed without an answer': [good[:3] + ['e'] + good[4:]], 'an answer in a film': [['Y', 'films', '', 'f'] + good[4:]], 'unknown condition': [good[:6] + ['quick subtitle', '']], 'unknown save': [good[:6] + ['profile a=1', '']], 'a list without a name': [good[:6] + ['once', '']], 'twice': [good, good]}
    missed = [k for k, v in lists.items() if not list_faults(v, steps, have)]; assert not missed, missed
    win = 'profile: signed in as "one"\n' + log; ended = 'exit code 0 after 140 s\n'; assert windows(win, ended) == [], windows(win, ended)
    w = {'the stop event': windows(win.replace('ExitProcess\n', 'asked from outside (stop event)\n'), 'end: stop event of 1 set\nexit code 98 after 140 s'), 'no exit code': windows(win, ''),
         'nobody signed in': windows(log, ended), 'a stop at the quit': windows(win + 'STOP: call of 00BF5B81 (no code there)\n', 'exit code 3 after 140 s')}
    missed = [k for k, v in w.items() if not v]; assert not missed, missed; plants.update(w)
    print('PLAYER_CHECK SELFTEST PASS: %d flights in the list, %d planted faults caught' % (len(rows), len(plants) + len(lists)))


def main():
    if '--selftest' in sys.argv: return selftest()
    if sys.argv[1] == '--windows':
        t = lambda p: open(p, encoding='utf-8', errors='replace').read().lstrip('\ufeff') if os.path.exists(p) else ''
        r = {os.path.basename(d): windows(t(d + '/guest64.log'), t(d + '/hidden_run.txt')) for d in sys.argv[3:]}; ok = r and not any(r.values())
        print('PLAYER_QUIT %s %s | %s' % ('PASS' if ok else 'FAIL', os.path.basename(sys.argv[2].rstrip('/\\')), '; '.join('%s %s' % (n, 'ok' if not w else 'FAIL (%s)' % '; '.join(w)) for n, w in r.items()) or 'nothing flown')); return 0 if ok else 1
    out, tree = sys.argv[1], sys.argv[2]; text = lambda p: open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''; lines = []; bad = 0
    for p in flights(tree):
        d = os.path.join(out, p[0]); m = re.search(r'rc=(\d+) sec=(\d+)', text(d + '/rc.txt'))
        why = judge(text(d + '/out.txt'), int(m[1]), text(d + '/input.txt'), p[6], d + '/save', text(d + '/run/engine.log')) if m else []
        why += empty(text(d + '/run/bsp_r4lib.log'))
        v = 'NOT FLOWN' if not m else 'FAIL' if why else 'PASS'; bad += v == 'FAIL'
        lines.append((p[0], v, m[1] if m else '', m[2] if m else '', p[7], '; '.join(why).replace('\t', ' '))); print('%-16s %-9s %5s s  %s' % (p[0], v, lines[-1][3], lines[-1][5] or p[7]))
    with open(out + '/player.tsv', 'w', encoding='utf-8', newline='\n') as f: f.write('flight\tverdict\trc\tseconds\twhat\twhy\n' + ''.join('\t'.join(l) + '\n' for l in lines))
    print('PLAYER %s: %d passed, %d failed, %d not flown' % ('FAIL' if bad or any(l[1] == 'NOT FLOWN' for l in lines) else 'PASS', sum(l[1] == 'PASS' for l in lines), bad, sum(l[1] == 'NOT FLOWN' for l in lines)))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
