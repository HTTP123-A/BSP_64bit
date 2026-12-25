# shown_altitude.py - every altitude the player reads is on the scale of the distances (1000 / [scale_fire] shown_metres_per_km times the machine's metres).
#   python -B tools/checks/shown_altitude.py [--plant] [--data DIR ..]      exit 0 ok, 1 fault, 2 plant missed. DIR = folders with scripts/ (the first one wins)
#   C1 our C++ (own/, not the translated files): a statement that writes text or digits and has a height in it - a .y of a place, height, altitude, climb, or a
#      variable that got one - has it through shown::altitude (own/menu/shown_altitude.h)
#   C2 that function takes its factor from [scale_fire] shown_metres_per_km, and the hook of the plane's HUD (609BD0) writes the game's own needles and digits again
#   L1 a script line that shows a height (DisplayScores and the like with a .y) has the same factor: tools/scale_release_stage/altitude_layer.py
#   T1 a text that names an altitude is in TEXTS with the metres of its script, and says factor x metres in every language
# A submarine's depth is no altitude (real metres, shown as they are): names with depth are not looked at.
import os, re, subprocess, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
sys.path[:0] = [REPO + '/tools/scale_release_stage']
import altitude_layer
OWN, SHOWN, HUD = 'src/x64/clean/own/', 'src/x64/clean/own/menu/shown_altitude.h', 'src/x64/clean/own/menu/hud_readouts.cpp'
NOT_OURS = re.compile(r'/(generated|lanec)_')
WRITES = re.compile(r'\b(?:snprintf|swprintf|sprintf|setText|setDigits|drawText|to_string)\s*\(|\b0x43B2F0\b|HudCounter_SetDigits')
LOG = re.compile(r'\b(?:glog|say|tell|Log\w*|line2log)\s*\(')
HEIGHT = re.compile(r'\b(?:place|pos|position|world|where|p|at)\w*(?:\(\))?\.y\b|\b(?:height|altitude|climb)\w*\b(?!\s*\()', re.I)
THROUGH = re.compile(r'shown::(?:altitude|digits)\s*\(|\baltitude\s*\(')
OPEN = {}
TEXTS = {'L.8113370c04a0f28c': 50, 'L.d9a100fe834ac86c': 50}                 # 08_lightning_strike.lua: if pos.y > 50
NAMES_ALTITUDE = re.compile(r'(?:below|above|under|altitude(?: of)?|height(?: of)?)\s+(\d[\d,. ]*)\s?(?:m|metres|meters|ft|feet)\b', re.I)
DEPTH = re.compile(r'submarine|\bdepth|submerge|periscope', re.I)
LUA_SHOWS = re.compile(r'\b(?:DisplayScores|MissionNarrative\w*|ShowHint|AddHint|SetDebugText|luaDisplayScore\w*)\s*\(')


def read(p): return open(REPO + '/' + p, 'rb').read().decode('utf-8', 'replace').replace('\r', '')
def bare(t): return re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)
def statements(t):
    """(line, text) of what stands between ; { and }, strings kept whole"""
    at, line = 0, 1
    for m in re.finditer(r'"(?:[^"\\\n]|\\.)*"|[;{}]', t):
        if m[0][0] == '"': continue
        part = t[at:m.start()]; yield line + part.count('\n', 0, len(part) - len(part.lstrip())), part.strip(), m[0]
        line += part.count('\n'); at = m.end()


def cpp_faults(files):
    out = []
    for f, t in files.items():
        if not HEIGHT.search(t) or not WRITES.search(t): continue
        carries = set()                                                     # variables of this function that hold machine metres of height
        depth = 0
        for line, s, end in statements(bare(t)):
            code = re.sub(r'"(?:[^"\\]|\\.)*"', '""', s)
            depth += {'{': 1, '}': -1}.get(end, 0)
            if end == '}' and depth <= 1: carries.clear()
            left = re.sub(r'\b\w*(?:depth|texture|screen|line|glyph)\w*\b', '', code, flags=re.I)
            raw = bool(HEIGHT.search(left)) or any(re.search(r'\b%s\b' % v, left) for v in carries)
            if not raw or THROUGH.search(code): continue
            got = re.match(r'(?:const\s+)?(?:float|double|auto|int|long)\s+(?:const\s+)?(\w+)\s*=(?!=)', code)
            if got: carries.add(got[1])
            if WRITES.search(code) and not LOG.search(code):
                if f in OPEN and OPEN[f][0] in code: continue
                out.append('C1 %s:%d a height without shown::altitude: %s' % (f, line, re.sub(r'\s+', ' ', s)[:110]))
    return out


def scale_faults(files):
    out, t, h = [], bare(files[SHOWN]), bare(files[HUD])
    if not re.search(r'metres \* \(1000\.0f / metresPerKm\)', t) or 'scale_fire::settings().shownMetresPerKm' not in t: out.append('C2 %s: the factor is not 1000 / shown_metres_per_km' % SHOWN)
    if len(re.findall(r'\baltitudeGauge\s*\(', h)) < 2: out.append('C2 %s: nothing writes the needles and digits of the plane HUD again' % HUD)
    return out


def lua_faults(files, factor):
    out = []
    for f, t in files.items():
        for i, l in enumerate(t.split('\n')):
            l = l.split('--')[0]
            if LUA_SHOWS.search(l):
                out += ['L1 %s:%d a height is shown without the factor %g: %s' % (f, i + 1, factor, l.strip()[:110]) for m in re.finditer(r'\w+\.y\b(\s*\*\s*([\d.]+))?', l) if not m[2] or float(m[2].rstrip('.')) != factor]
    return out


def rows(name): return [l.split('\t') for l in read('data/loc/' + name).split('\n')[1:] if l]
def text_faults(tables, factor):
    """tables: {language: {key: text}}; en = strings_en with en_polish over it"""
    out = ['T1 %s names an altitude and is not in TEXTS: %s' % (k, v[:90]) for k, v in tables['en'].items() if k not in TEXTS and NAMES_ALTITUDE.search(v) and not DEPTH.search(v)]
    for k, metres in TEXTS.items():
        want = '%g' % (metres * factor)
        out += ['T1 %s %s: not %s: %s' % (k, c, want, t.get(k)) for c, t in tables.items() if want not in re.findall(r'\d+', t.get(k, ''))]
    return out


def main():
    a = sys.argv[1:]; dirs = a[a.index('--data') + 1:] if '--data' in a else [altitude_layer.GAME]
    names = subprocess.run(['git', 'ls-files', '--', OWN + '*.cpp', OWN + '*.h'], cwd=REPO, capture_output=True, text=True, check=True).stdout.split()
    cpp = {n: read(n) for n in names if not NOT_OURS.search(n)}
    factor = altitude_layer.factor()
    lua = {}
    for rel in altitude_layer.FILES:                                        # the scripts that show a height, as the layer leaves them
        d = next((d for d in dirs if os.path.isfile(os.path.join(d, rel))), None)
        if d is None: print('FAIL no %s in %s' % (rel, dirs)); return 1
        t = altitude_layer.rd(os.path.join(d, rel)); lua[rel] = t if altitude_layer.done(rel, t) else altitude_layer.edited(rel, t)[0]
    if '--data' in a:                                                       # every script of the folders
        seen = set()
        for d in dirs:
            for base, _, fs in os.walk(os.path.join(d, 'scripts')):
                for f in fs:
                    rel = os.path.relpath(os.path.join(base, f), d).replace('\\', '/').lower()
                    if f.lower().endswith('.lua') and rel not in seen:
                        seen.add(rel)
                        if rel not in lua: lua[rel] = altitude_layer.rd(os.path.join(base, f))
    en = {r[0]: r[1] for r in rows('strings_en.tsv')}; en.update({r[0]: r[1] for r in rows('en_polish.tsv') if len(r) > 1})
    tables = {'en': en, **{c: {r[0]: r[2] for r in rows(c + '.tsv') if len(r) > 2} for c in ('ja', 'zh-TW', 'th', 'vi')}}
    check = lambda c=cpp, l=lua, t=tables: cpp_faults(c) + scale_faults(c) + lua_faults(l, factor) + text_faults(t, factor)
    bad = check()
    for b in bad: print(('FAIL ' + b).encode('ascii', 'replace').decode())
    for f, (what, why) in OPEN.items():
        if what in f or re.search(r'printf[^;]*%s' % re.escape(what), re.sub(r'shown::altitude\([^)]*\)', '', cpp.get(f, ''))): print('OPEN %s: %s' % (f, why))
    print('shown altitude: %s (%d sources, %d scripts, factor %g)' % ('FAIL' if bad else 'PASS', len(cpp), len(lua), factor))
    if bad or '--plant' not in a: return 1 if bad else 0
    hud = cpp[HUD]; put = lambda s: {HUD: hud + '\nvoid planted(char* text, const Unit& unit) {\n' + s + '\n}\n'}
    rel = next(iter(lua)); key = 'L.8113370c04a0f28c'; new = 'src/x64/clean/own/menu/planted.cpp'
    plants = {'raw height': (put('    std::snprintf(text, 9, "%.0f m", unit.place.y);'), {}, {}), 'through a variable': (put('    const float up = unit.place.y;\n    std::snprintf(text, 9, "%.0f m", up);'), {}, {}),
              'a second constant': (put('    std::snprintf(text, 9, "%.0f m", unit.place.y * 2.0f);'), {}, {}), 'a climb rate': (put('    std::snprintf(text, 9, "%.0f m/s", climbRate);'), {}, {}),
              'a new file': ({new: 'void f(char* t, const V& pos) { std::snprintf(t, 9, "%.0f", pos.y); }'}, {}, {}),
              'fixed factor': ({SHOWN: cpp[SHOWN].replace('(1000.0f / metresPerKm)', '2.0f')}, {}, {}), 'no hook': ({HUD: hud.replace('altitudeGauge(', 'gone(')}, {}, {}),
              'script as it was': ({}, {rel: re.sub(r'\.y\s*\*\s*[\d.]+', '.y', lua[rel])}, {}), 'script, other factor': ({}, {rel: re.sub(r'(\.y\s*\*\s*)[\d.]+', r'\g<1>3', lua[rel])}, {}),
              'text of the machine': ({}, {}, {'ja': {key: '50m'}}), 'new text': ({}, {}, {'en': {'L.planted': 'Fly above 400 m!'}})}
    known, missed = set(bad), 0
    for name, (c, l, t) in plants.items():
        same = all(cpp.get(k) == v for k, v in c.items()) and all(lua[k] == v for k, v in l.items()) and not t
        got = set(check({**cpp, **c}, {**lua, **l}, {k: {**v, **t.get(k, {})} for k, v in tables.items()})) - known
        print('  plant %-22s %s' % (name, 'caught' if got and not same else 'NOT CAUGHT')); missed += same or not got
    return 2 if missed else 0


if __name__ == '__main__': sys.exit(main())
