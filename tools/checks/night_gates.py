"""night_gates.py - no main objective of a night mission waits for eyes alone (24.12.2026, nightbal).
Night came to 24 missions with the day clock: eyes reach 0.3 of their day range. A script whose next main objective opens only when a unit is
IDENTIFIED (AddListener "recon", newLevel 2: eyes only, radar gives level 1) then hangs until somebody runs into it (ALT01), and a main objective
with a time limit on units nobody sees yet runs out (JM10). Rules, for the single player script of every scene that is dark (own/mission/day_clock.h:
the hour of SetDayTime, else the light of the scene; the scene table is tests/day_clock/scenes.tsv):
  G1  a function that adds a primary objective can be reached from the script's start without going through the callback of a recon listener
  G2  a function that adds a primary objective ON UNITS and starts a clock that fails the mission: some function makes that table of units known
      (SetForcedReconLevel)
  python -B tools/checks/night_gates.py DATA [BASE ..] [--plant] [--list]  |  --selftest (the plants alone, no data)     DATA = overlay / game folder, the first folder that has a file wins
Exit 0 ok, 1 fault, 2 no data."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'src', 'x64', 'clean', 'tests', 'day_clock'))
# (script, function): why it may wait for eyes
MAY = {}
START = re.compile(r'luaStageInit|luaStageInitMulti|\w*[Tt]hink|luaInit\w*|luaMain\w*')


def find(rel, dirs):
    """the first folder's file of that name; the letters' case does not matter"""
    for base in dirs:
        cur = base
        for part in rel.split('/'):
            hit = next((os.path.join(cur, x) for x in (os.listdir(cur) if os.path.isdir(cur) else []) if x.lower() == part.lower()), None)     # the name as it is on disk
            if not hit: break
            cur = hit
        else: return cur
    return None


def dark(row):
    """the scene is night for eyes: day_clock.h (a script's hour wins; then the hour of a battle known to day_clock.h; a dark horizon without a sun is 0:00)"""
    hour = re.search(r'"%s",\s*([\d.]+)f' % re.escape(row[0]), open(os.path.join(REPO, 'src/x64/clean/own/mission/day_clock.h'), encoding='utf-8').read())
    if hour and row[5] == '-': return not 7 <= float(hour[1]) <= 19
    if row[5] != '-': return not 7 <= float(row[5]) <= 19
    return row[4] == '-' and row[1] != '-' and .2126 * float(row[1]) + .7152 * float(row[2]) + .0722 * float(row[3]) < .15


def strip(t): return re.sub(r'--[^\n]*', '', re.sub(r'--\[\[.*?\]\]', '', t.replace('\r', ''), flags=re.S))
def functions(t):
    """{name: body} of the functions that start a line"""
    at = [(m.start(), m[1]) for m in re.finditer(r'^[ \t]*(?:local[ \t]+)?function[ \t]+([\w.]+)[ \t]*\(', t, re.M)]
    out = {}
    for i, (a, n) in enumerate(at): out[n] = out.get(n, '') + t[a:at[i + 1][0] if i + 1 < len(at) else len(t)].split('\n', 1)[-1]
    return out


def reached(fs, start, without=()):
    seen, todo = set(), [n for n in start if n in fs and n not in without]
    while todo:
        n = todo.pop()
        if n in seen: continue
        seen.add(n); todo += [w for w in set(re.findall(r'\w+', fs[n])) if w in fs and w not in seen and w not in without]
    return seen


def known(table, body):
    """the function makes the units of this table known: SetForcedReconLevel(TABLE.. or in a loop over it"""
    t = re.escape(table) + r'\b'
    return bool(re.search(r'SetForcedReconLevel\(\s*' + t, body) or re.search(r'\bin\s+i?pairs\((?:\s*luaRemoveDeadsFromTable\()?\s*' + t + r'\s*\)+\s*do(?:(?!\bpairs\().)*?SetForcedReconLevel', body, re.S))


def faults(name, text):
    t = strip(text); fs = functions(t); start = [n for n in fs if START.fullmatch(n)]; bad = []; adds = re.compile(r'\bluaObj_Add\(\s*"primary"\s*,\s*(\d+)')
    listener = re.compile(r'AddListener\(\s*"recon".*?\}\s*\)', re.S)
    gates = set(re.findall(r'"callback"\]\s*=\s*"(\w+)"', ' '.join(listener.findall(t))))
    everything = reached(fs, start); free = reached({n: listener.sub('', b) for n, b in fs.items()}, start)      # the same without the listeners
    for n in sorted(everything - free):
        for k in adds.findall(fs[n]):
            if (name, n) not in MAY: bad.append('G1 %s: primary objective %s (%s) opens only when a unit is seen: %s' % (name, k, n, ', '.join(sorted(g for g in gates if n in reached(fs, [g])))))
    for n, body in sorted(fs.items()):
        if n not in everything: continue
        on = re.search(r'\bluaObj_Add\(\s*"primary"\s*,\s*\d+\s*,(?!\s*GetPosition).*?(Mission\.\w+)', body)
        clock = [c for c in re.findall(r'\bluaDelay\(\s*(\w+)', body) if re.search(r'\bluaMissionFailed\b|\bluaMissionFailedNew\b', fs.get(c, ''))]
        if on and clock and (name, n) not in MAY and not any(known(on[1], fs[x]) for x in everything):
            bad.append('G2 %s: %s gives a primary objective on %s with a time limit (%s), nothing makes these units known' % (name, n, on[1], clock[0]))
    return bad


def scripts(dirs):
    """[(scene, script as the scene writes it, path)] of the dark scenes"""
    import scenes
    out = []
    for row in scenes.read():
        if not dark(row) or '/multi/' in '/' + row[0]: continue
        p = find('universe/scenes/' + row[0] + '.scn', dirs)
        if not p: continue
        s = scenes.value(open(p, encoding='latin1').read(), 'StageScript').replace('\\', '/').replace('//', '/')
        q = find('scripts/missions/' + s + '.lua', dirs) if s else None
        if q: out.append((row[0], s.lower(), q))
    return out


def check(dirs, over=None):
    seen, bad = scripts(dirs), []
    for _, name, p in seen: bad += faults(name, (over or {}).get(name) or open(p, encoding='latin1', newline='').read())
    return seen, bad


PLANT = ('function luaStageInit()\n CreateScript("luaInit")\nend\nfunction luaInit(this)\n luaDelay(luaIn, 4)\nend\nfunction luaIn()\n AddListener("recon", "L", {\n ["callback"] = "luaSeen",\n ["newLevel"] = {2},\n })\n%s\nend\n'
         'function luaSeen()\n Blackout(true, "luaNext", 1)\nend\nfunction luaNext()\n luaObj_Add("primary", 2, Mission.Fleet)\n%s\nend\nfunction luaOut()\n luaMissionFailed()\nend\nfunction luaLate()\n luaSeen()\nend\n')
def plants():
    """scripts with and without the faults: (what, text, the rule that must speak or None)"""
    return [('an objective behind eyes only', PLANT % ('', ''), 'G1'), ('the same with a clock beside it', PLANT % (' luaDelay(luaLate, 600)', ''), None),
            ('the way in a comment', PLANT % (' --luaDelay(luaLate, 600)', ''), 'G1'), ('a time limit on units nobody knows', PLANT % (' luaDelay(luaLate, 600)', ' luaDelay(luaOut, 180)'), 'G2'),
            ('the same, units known', PLANT % (' luaDelay(luaLate, 600)', ' luaDelay(luaOut, 180)\n SetForcedReconLevel(Mission.Fleet[1], 2, PARTY_JAPANESE)'), None),
            ('other units known', PLANT % (' luaDelay(luaLate, 600)', ' luaDelay(luaOut, 180)\n SetForcedReconLevel(Mission.Forts[1], 2, PARTY_JAPANESE)'), 'G2')]


def selftest():
    rc = 0
    for what, text, rule in plants():
        got = faults('plant', text); ok = [g[:2] for g in got] == ([rule] if rule else []); rc |= not ok
        print('plant %-40s %s' % (what, ('caught' if rule else 'quiet, right') if ok else 'WRONG: %s' % got))
    return rc


def main(a):
    dirs = [x for x in a if not x.startswith('--')]
    if '--selftest' in a: return selftest()
    if not dirs: print(__doc__); return 2
    seen, bad = check(dirs)
    if len(seen) < 10: print('night_gates: only %d night scripts found in %s' % (len(seen), dirs)); return 2
    if '--list' in a: print('\n'.join('%s  %s' % x[:2] for x in seen))
    for b in bad: print('FAIL ' + b)
    print('night_gates: %s, %d night scripts, %d faults' % ('FAIL' if bad else 'PASS', len(seen), len(bad))); rc = 1 if bad else 0
    return rc | (selftest() if '--plant' in a else 0)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
