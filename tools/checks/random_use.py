r"""random_use.py - the random numbers of the Lua scripts are used as the game gives them (25.12, SmokeV2 of commandhelpers.lua).

  python -B tools/checks/random_use.py --selftest            our scripts, the edits of the data layers, the stand-ins of the tests, a run in the game's Lua, plants
  python -B tools/checks/random_use.py DATA                  the scripts of a data folder (with scripts/) as they lie there, a finished stage for example, and the real
                                                             functions of commandhelpers.lua in the game's Lua
  python -B tools/checks/random_use.py DATA --tree [--plant] the same as this tree would build them (layer lua_fix, scripts of tools/newmis); --plant: DATA from
                                                             before 25.12 has to fail without that
What the game gives (0x88C160, own/script/world.cpp random(), the same C++ on Windows and Linux):
  random()  a whole number 0..32766   random(n)  0..n (not 1..n)   random(a, b)  a..b, whole, bounds cut to whole numbers   three arguments: nothing (nil)
  math.random and math.randomseed do not exist. luaRnd() of commandhelpers.lua passes its arguments on, luaSmartRand() of smartweapons.lua is a real 0..1.
Rules: U1 random() / luaRnd() without arguments (wanted is 0..1: write random(0, 1000) / 1000)   U2 math.random   U3 more than two arguments
  U4 one argument (Lua's own gives 1..n, the game 0..n: write both bounds)   U5 a bound that is a fraction   U6 a comparison that no number of the range
  fulfils, or with a fraction   U7 a stand-in of the engine whose random() is not like the engine's   U8 a home-made generator: the game's Lua
  counts in 24 bits, a product over 2^24 loses its end and the numbers go round in a small circle. exit 0 ok, 1 fault, 2 plant missed"""
import os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE)); LUA = os.path.join(HERE, 'random_use.lua')
sys.path[:0] = [os.path.join(HERE, 'mission_run'), os.path.join(ROOT, 'tools', 'scale_release_stage')]
CALL = re.compile(r'(?<![\w.:])(random|luaRnd|luaSmartRand)\s*\('); MATH = re.compile(r'\bmath\s*(?:\.\s*|\[\s*["\'])random(?:seed)?\b')
TOKEN = re.compile(r'--\[(=*)\[|--[^\n]*|\[(=*)\[|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
HEAD = re.compile(r'(?m)^[ \t]*(?:local[ \t]+)?function[ \t]+([\w.:]+)|^[ \t]*([\w.]+)[ \t]*=[ \t]*function\b')
OWN = re.compile(r'%\s*\(?\s*(?:\d{8,}|0x[0-9a-fA-F]{7,}|2\s*\^\s*(?:2[5-9]|[3-9]\d))'); NUMBER = r'-?\s*(?:\d+\.?\d*|\.\d+)'
OPS = {'<': lambda a, b: a < b, '>': lambda a, b: a > b, '<=': lambda a, b: a <= b, '>=': lambda a, b: a >= b, '==': lambda a, b: a == b, '~=': lambda a, b: a != b}
# looked at and right, or left on purpose: (rule, file, function, call or comparison) -> why. A line that no longer meets its fault is a fault itself.
KNOWN = {
    ('U1', 'commandhelpers.lua', 'luaRnd', 'random()'): 'hands the number on',
    ('U4', 'commandhelpers.lua', 'luaRnd', 'random(min)'): 'hands the number on',
    ('U1', 'commandhelpers.lua', 'luaPickRnd', 'luaRnd()'): 'only compared with other numbers of the same kind',
    ('U5', 'commandhelpers.lua', 'luaGenerateFishSchool', 'luaRnd(-trgEnt.Class.Width*1.5,trgEnt.Class.Width*1.5)'): 'metres: a whole number is meant (math.floor round it)',
    ('U5', 'commandhelpers.lua', 'luaGenerateFishSchool', 'luaRnd(-trgEnt.Class.Length*1.5,trgEnt.Class.Length*1.5)'): 'metres: a whole number is meant (math.floor round it)',
    ('U5', 'bsm_02_defense_of_the_philippines.lua', 'luaInvasionWaveSpawned', 'luaRnd(3*unit.Class.MaxSpeed/4,unit.Class.MaxSpeed)'): 'metres a second: the speed is a whole number between the two, as meant',
    ('U6', 'siege02.lua', 'luaQAS2CheckWaves', 'randomnumber >= 14'): 'sold script: the range ends at 13, the paratroops are left out of the waves; no 0..1 is meant',
    ('U6', 'usn_14_battle_of_okinawa.lua', 'luaUS14Counterattack', 'randomAttack == 2'): 'sold script: luaRnd(1,1), the second kind of counterattack is switched off; no 0..1 is meant',
}
# stand-ins of the engine in tests that are still wrong: the owner of the file has to change them; each is named in every run, and one that is right again must go
OPEN = {}


def code(t):
    """the text with its comments and the insides of its strings blank, every place kept"""
    out, at = [], 0
    blank = lambda s: re.sub(r'[^\n]', ' ', s)
    while True:
        m = TOKEN.search(t, at)
        if not m: out.append(t[at:]); return ''.join(out)
        out.append(t[at:m.start()]); eq = m[1] if m[1] is not None else m[2]; e = m.end()
        if eq == '':                                                   # [[ ]]: the game's Lua counts pairs inside
            deep, e = 0, len(t)
            for q in re.compile(r'\[\[|\]\]').finditer(t, m.start()):
                deep += 1 if q[0] == '[[' else -1
                if not deep: e = q.end(); break
        elif eq is not None: e = t.find(']' + eq + ']', e); e = len(t) if e < 0 else e + len(eq) + 2
        s = t[m.start():e]; out.append(blank(s) if s.startswith(('--', '[')) else s[0] + blank(s[1:-1]) + s[-1]); at = e


def arguments(c, at):
    """([texts], the place behind the bracket) of the call whose ( ends at `at`"""
    deep, start, out = 1, at, []
    for i in range(at, len(c)):
        if c[i] in '([{': deep += 1
        elif c[i] in ')]}':
            deep -= 1
            if not deep: last = c[start:i].strip(); return out + ([last] if last or out else []), i + 1
        elif c[i] == ',' and deep == 1: out.append(c[start:i].strip()); start = i + 1
    return out, len(c)


def value(e):
    """the number a constant expression is, else None"""
    if not re.fullmatch(r'[-+*/().\d\s]+', e): return None
    try: return float(eval(e, {'__builtins__': {}}))
    except Exception: return None


def fraction(e):
    v = value(e)
    if v is not None: return v != int(v)
    return bool(re.search(r'(?<![\w.])\d*\.\d+|/', re.sub(r'(?:math\.(?:floor|ceil)|luaRound)\s*\((?:[^()]|\([^()]*\))*\)', '1', e)))


def scan(name, text):
    """[(rule, file, function, what, line)]"""
    c = code(text); out = []; base = os.path.basename(name).lower(); heads = [(m.start(), m[1] or m[2]) for m in HEAD.finditer(c)]
    def add(rule, at, what): out.append((rule, base, next((n for a, n in reversed(heads) if a <= at), '-'), what, c.count('\n', 0, at) + 1))
    def compare(at, what, op, bound, lo, hi, turned=False):
        b = value(bound); f = OPS[op]
        if b is None or hi - lo > 40000: return
        if b != int(b) or not any(f(b, v) if turned else f(v, b) for v in range(lo, hi + 1)): add('U6', at, '%s %s %s' % ((bound, op, what) if turned else (what, op, bound)))
    for m in MATH.finditer(text):                                          # in the text itself: math["random"] is a string
        if c[m.start()] == 'm' and not re.match(r'\s*=\s*nil\b', c[m.end():]): add('U2', m.start(), re.sub(r'\s', '', m[0]))
    for m in OWN.finditer(c): add('U8', m.start(), re.sub(r'\s', '', c[c.rfind('\n', 0, m.start()) + 1:m.end()]))
    for m in CALL.finditer(c):
        if re.search(r'function\s+$', c[:m.start()][-20:]): continue
        a, end = arguments(c, m.end()); what = '%s(%s)' % (m[1], ','.join(re.sub(r'\s+', '', x) for x in a)); share = m[1] == 'luaSmartRand'
        if not a:
            if not share and not re.match(r'\s*[/%]', c[end:]): add('U1', m.start(), what)
            continue
        if len(a) > 2: add('U3', m.start(), what); continue
        if len(a) == 1: add('U4', m.start(), what); continue
        if any(fraction(x) for x in a): add('U5', m.start(), what); continue
        lo, hi = value(a[0]), value(a[1])
        if lo is None or hi is None: continue
        lo, hi = sorted((int(lo), int(hi))); q = re.match(r'\s*([<>]=?|[=~]=)\s*(%s)(?![\w.]|\s*[*/])' % NUMBER, c[end:])
        if q: compare(m.start(), what, q[1], q[2].replace(' ', ''), lo, hi)
        q = re.search(r'(?<![\w.])(%s)\s*([<>]=?|[=~]=)\s*$' % NUMBER, c[:m.start()][-40:])
        if q and not re.match(r'\s*[-+*/%]', c[end:]): compare(m.start(), what, q[2], q[1].replace(' ', ''), lo, hi, True)
        v = re.search(r'([\w.]+)\s*=\s*$', c[:m.start()][-80:])                 # name = random(a, b): its comparisons as far as the function goes, until it is set again
        if not v or not re.match(r'\s*(?:[;\n]|$|end\b|\))', c[end:]): continue
        stop = min([p for p, _ in heads if p > end] + [len(c)]); rest = c[end:stop]; again = re.search(r'(?<![\w.])%s\s*=(?!=)' % re.escape(v[1]), rest); rest = rest[:again.start()] if again else rest
        for q in re.finditer(r'(?<![\w.])%s\s*([<>]=?|[=~]=)\s*(%s)(?![\w.]|\s*[*/])' % (re.escape(v[1]), NUMBER), rest): compare(end + q.start(), v[1], q[1], q[2].replace(' ', ''), lo, hi)
    return out


def told(rows, whole=False):
    """the faults as text without the known ones; whole: a known one that is not there any more is a fault, too, when its file was read (whole = the files read)"""
    low = {(r, f, n.lower(), re.sub(r'\s', '', w)): k for k in KNOWN for r, f, n, w in [k]}; used = set(); bad = []
    for r, f, n, w, line in rows:
        k = low.get((r, f, n.lower(), re.sub(r'\s', '', w)))
        if k: used.add(k)
        else: bad.append('%s %s:%d %s: %s' % (r, f, line, n, w))
    return bad + ['KNOWN is out of date: %s' % (k,) for k in KNOWN if whole and k[1] in whole and k not in used]


# ---- what lies in git
def listed():
    """the Lua files of git, without the one that is the test here"""
    r = subprocess.run(['git', '-C', ROOT, 'ls-files', '--', 'tools', 'src/x64/clean', 'data'], capture_output=True, text=True)
    names = r.stdout.split('\n') if r.returncode == 0 else [os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, '/') for top in ('tools', 'src/x64/clean', 'data') for d, _, fs in os.walk(os.path.join(ROOT, top)) for f in fs]
    return sorted(n for n in names if n.endswith(('.lua', '.luarecipe')) and '_retired' not in n and n != 'tools/checks/random_use.lua' and os.path.isfile(os.path.join(ROOT, n)))


def rd(p): return open(p, 'rb').read().decode('latin-1')


def edits():
    """(layer:file, new text) of every script edit of the data layers"""
    import ijnwin_layer, lua_fix_layer, mislogic_layer, nightbal_layer, sweep_edits
    for f, e in lua_fix_layer.EDITS.items(): yield from (('lua_fix:%s.lua' % f, new) for _, new in e)
    for f, e in sweep_edits.EDITS.items(): yield from (('sweepdata:' + f, x[2]) for x in e)
    for f, e in nightbal_layer.EDITS.items(): yield from (('nightbal:' + f, x[1]) for x in e)
    for _, f, pairs, _, _ in mislogic_layer.blocks(rd(mislogic_layer.EDITS)): yield from (('mislogic:' + f, x[3]) for x in pairs)
    for m in ijnwin_layer.missions().values():
        for f, e in getattr(m, 'LUA', {}).items(): yield from (('ijnwin:' + f, new) for _, new in e)


STAND_IN = re.compile(r'(?m)^[ \t]*function[ \t]+((?:\w+\.)?random)[ \t]*\(a, b(?:, c)?\)(?:[^\n]*\bend[ \t]*(?=--|\r?$)|.*?^end\b)', re.S)


# ---- the game's Lua
def run(kind, text):
    """[faults] of random_use.lua for this text; it starts with the kind of the text"""
    import mission_run
    with tempfile.TemporaryDirectory(prefix='random_use_') as d:
        d = d.replace(os.sep, '/'); open(d + '/text.lua', 'wb').write(text.encode('latin-1')); open(d + '/start.lua', 'wb').write(('KIND = "%s"\nTEXT = "%s/text.lua"\nassert(loadfile("%s"))()\n' % (kind, d, LUA.replace(os.sep, '/'))).encode('latin-1'))
        r = subprocess.run([mission_run.vm(), d + '/start.lua'], capture_output=True, text=True, encoding='latin-1', timeout=300); o = r.stdout + r.stderr
    if r.returncode or not re.search(r'(?m)^DONE', o): sys.exit('FAIL random_use: the run of "%s" stopped (no judgement): %s' % (kind, o[-700:]))
    if '-v' in sys.argv: print(o.strip())
    return re.findall(r'(?m)^FAIL (.*?)\r?$', o)


PARTS = ('luaRnd', 'luaGenerateObjectsDelayed', 'luaGenerateObjectsDelayedTimer', 'luaSpawnDelayed', 'luaSpawnDelayedTimer', 'luaSpawn', 'luaMassKillDelayed', 'luaMassKillDelayedTimer',
         'luaSmokeV2RadarFull', 'luaSmokeV2RadarQ', 'luaSmokeV2Blocked', 'luaSmokeV2Hidden')
def parts(text, timetable, smart):
    t = text.replace('\r\n', '\n'); out = [re.search(r'(?ms)^SmokeV2 = \{.*?^\}', t)[0], timetable.replace('\r\n', '\n'), re.search(r'(?ms)^(?:SmartRandSeed = \d+\n)?function luaSmartRand\(.*?^end\b', smart.replace('\r\n', '\n'))[0]]
    for n in PARTS:
        m = re.search(r'(?ms)^function %s\(.*?^end\b' % n, t)
        if not m: raise ValueError('commandhelpers.lua has no function ' + n)
        out.append(m[0])
    return '\n'.join(out)


def on_data(data, cure):
    import lua_fix_layer
    top = next((os.path.join(data, n) for n in os.listdir(data) if n.lower() == 'scripts'), None); rows, seen, help_, table, smart, n = [], set(), None, None, None, 0; ours = os.path.join(ROOT, 'tools', 'newmis', 'lua')
    if not top: return ['no scripts in ' + data]
    for d, _, fs in os.walk(top):
        for f in sorted(fs):
            if not f.lower().endswith('.lua'): continue
            p = os.path.join(d, f); t = rd(p); rel = os.path.relpath(p, data).replace(os.sep, '/')
            low = rel.lower(); seen.add(f.lower()); n += 1
            if cure: t = rd(os.path.join(ours, f.lower())) if '/newmis/' in low and os.path.isfile(os.path.join(ours, f.lower())) else lua_fix_layer.fix(rel, t)
            if low == 'scripts/global/commandhelpers.lua': help_ = t
            if low == 'scripts/global/timetable.lua': table = t
            if low == 'scripts/global/smartweapons.lua': smart = t
            if 'random' in t or 'luaRnd' in t or 'luaSmartRand' in t or OWN.search(t): rows += [(rel, r) for r in scan(rel, t)]
    bad = told([r for _, r in rows], seen)
    if help_ and table and smart: bad += ['run: ' + x for x in run('data', parts(help_, table, smart))]
    else: bad.append('no commandhelpers.lua / timetable.lua / smartweapons.lua')
    print('random_use: %d scripts read%s' % (n, ' as this tree builds them' if cure else '')); return bad


# ---- plants
PLANTS = {'U1': ('if random() < p then end', 'local delay = 0.1 + luaRnd()', 'see = p > random( )'), 'U2': ('local x = math.random()', 'math.randomseed(1)', 'x = math["random"](3)'),
          'U3': ('local dir = random(1,2,3)',), 'U4': ('local u = t[random(table.getn(t))]', 'if luaRnd(1) == 1 then end'),
          'U5': ('local k = random(0.5, 1.5)', 'local v = luaRnd(MaxSpeed / 2, MaxSpeed)', 'x = random(0, 0.9)'),
          'U8': ('SEED = (SEED * 16807) % 2147483647', 's = (s * 69069 + 1) % 2^32'),
          'U6': ('if random(0, 1) < 0.3 then end', 'local r = luaRnd(1, 3)\nif r == 4 then end', 'if 0.5 > random(1, 100) then end', 'local r = random(1, 100)\n\tif x and r <= 0.25 then end')}
RIGHT = ('if random(0, 1000) / 1000 < p then end', 'local r = random(1, 100)\nif r < 5 then end\nr = 0.5\nif r < 0.7 then end', 'local t = luaRnd(0.5*60, 5*60)', '-- random() < 0.3\n--[[ if x[[1]] then random() end ]]',
         'print("random() < 0.5")', 'if luaSmartRand() < 0.5 then end', 'local s = random() / 32767', 'if random(1, 2) == 2 then end', 'function luaRndSpawn() end', 'local v = random(math.floor(x / 2), x)',
         'if luaRnd(1, 3) >= 3 then end', 'x = random(-2, 2) * 0.5', 'local random = luaRnd(1, 4)\nif random == 4 then end')


def selftest():
    import lua_fix_layer
    bad = []; miss = []; n = 0
    for f in listed():
        t = rd(os.path.join(ROOT, f)); got = scan(f, t)
        for m in STAND_IN.finditer(t): n += 1; got += [('U7', os.path.basename(f), 'random', g, t.count('\n', 0, m.start()) + 1) for g in run('stand-in', m[0])]
        left = OPEN.get(f, ((), ''))
        bad += told([x for x in got if x[0] not in left[0]]) + ['OPEN is out of date: %s has no %s any more' % (f, r) for r in left[0] if r not in {x[0] for x in got}]
        if left[0]: print('OPEN %s %s: %s' % (' '.join(left[0]), f, left[1]))
    bad += ['OPEN names no file: ' + f for f in set(OPEN) - set(listed())]
    if n < 4: bad.append('only %d stand-ins found' % n)
    seen = 0
    for f, t in edits(): seen += 1; bad += ['%s (%s)' % (x, f) for x in told(scan(f, t))]
    old, new = zip(*[e for f in ('commandhelpers', '02_mi', 'smartweapons') for e in lua_fix_layer.EDITS[f] if CALL.search(e[0]) or '% 2147483647' in e[0]])
    line = {'see': 'function see(p)\n\tlocal now, SmokeV2 = 0, {Roll = 5}\n\tlocal r = {%s}\n\treturn r.see\nend\n', 'delay': 'function delay()\n\t%s\n\treturn delay\nend\n', 'dir': 'function dir()\n\t%s\n\treturn dir\nend\n'}
    line['SmartRandSeed'] = 'SmartRandSeed = 12345\nfunction luaSmartRand(a, b)\n\tif SmartRandSeed == 12345 then SmartRandSeed = 1 + math.floor(GameTime() * 1000) % 65536 end\n\t%s\n\tif a and b then return a + math.floor(r * (b - a + 1)) end\n\treturn r\nend\n'
    make = lambda e: ''.join(line[next(k for k in reversed(line) if re.search(r'\b%s\b' % k, x))].replace('%s', x) for x in e)
    bad += ['the cured lines: ' + x for x in run('lines', make(new))]
    for i, o in enumerate(old):
        if not run('lines', make(new[:i] + (o,) + new[i + 1:])): miss.append('run of the old line %r' % o)
    for rule, texts in PLANTS.items(): miss += ['%s %r' % (rule, t) for t in texts if rule not in {r[0] for r in scan('p.lua', t)}]
    bad += ['a right line is refused: %r: %s' % (t, scan('p.lua', t)) for t in RIGHT if scan('p.lua', t)]
    for t in ('function random(a, b) if a == nil then return 0.5 end return a end', 'function random(a, b) if a == nil then return 16383 end if b == nil then return 0 end return a end', 'function random(a, b)\n\tif a == nil then return rnd() end\n\treturn 1\nend', 'function random(a, b) if a == nil then return math.floor(rnd() * 32767) end if b == nil then a, b = 1, a end return a + math.floor(rnd() * (b - a + 1)) end'):
        m = STAND_IN.search(t)
        if not m or not run('stand-in', m[0]): miss.append('U7 %r' % t[:60])
    for m in miss: print('PLANT MISSED ' + m)
    return bad, miss, 'our scripts, %d edits, %d stand-ins, %d + %d plants' % (seen, n, sum(map(len, PLANTS.values())) + 4, len(old))


def main(a):
    data = [x for x in a if not x.startswith('-')]
    if '--selftest' in a: bad, miss, what = selftest()
    elif data:
        bad, miss, what = on_data(data[0], '--tree' in a), [], data[0]
        if '--plant' in a:
            old = on_data(data[0], False)
            for x in old: print('PLANT CAUGHT ' + x)
            for need in ('luaSmokeV2Hidden: random()', 'luaSpawnDelayed: luaRnd()', 'luaSpawnAirfieldAttack: random(1,2,3)', 'run: smoke', 'run: luaSpawnDelayed', 'run: luaSmartRand', 'luaSmartRand: SmartRandSeed'):
                if not any(need in x for x in old): miss.append(need); print('PLANT MISSED ' + need)
    else: sys.exit(__doc__)
    for b in bad: print('FAIL ' + b)
    print('random_use: %s (%s)' % ('FAIL' if bad or miss else 'PASS', what)); return 1 if bad else 2 if miss else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
