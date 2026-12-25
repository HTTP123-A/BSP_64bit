"""siege_judge.py - the verdict of SIEGE_REL.sh: python -B siege_judge.py PACKAGE PLAY_S [OUT_DIR=out/w4060]; env ONLY = battles; --selftest = plants
A battle passes when it ended by itself, without STOP / fault, in the right scene, with the mission clock at 3/4 of PLAY, and WITHOUT ANY LUA ERROR.
24.12 (siege11): "attempt to index a nil value" in luaInitQAS11Mission was only printed as a number, the line still said PASS, while the whole
siege script had died at its first spawnpoint (the carriers were outside the mode's box, tools/checks/mode_boxes.py)."""
import os, re, sys, tempfile

BATTLES = (('siege11', 'scene11.scn'), ('siege1', 'scene1.scn'), ('island', None), ('row3', None), ('row4', None))
LUA = re.compile(r"attempt to (?:index|call|perform|compare|concatenate|get|yield)\b|bad argument #\d+ to|stack traceback:|lua error", re.I)


def lua_errors(engine):
    """[(line number, text)] of every Lua error in an engine.log; a traceback belongs to the error just above it"""
    r = []; last = -9
    for i, l in enumerate(engine.splitlines(), 1):
        if LUA.search(l):
            if not ('stack traceback' in l.lower() and i - last <= 3): r.append((i, l.strip()))
            last = i
    return r


def judge(d, scene, play):
    """(faults, summary) of one flight folder"""
    t = lambda f: open(os.path.join(d, f), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(d, f)) else ''
    g, e, v = t('guest64.log'), t('engine.log'), t('VERDICT.txt').lstrip('\ufeff'); why = []
    c = [float(x) for x in re.findall(r'mission clock ([\d.]+)', g)]; sc = re.findall(r'Loading scene \S*/multi/(\S+)', e); lua = lua_errors(e)
    if not v.startswith('PASS'): why.append('verdict: ' + (v[:90].strip() or 'none'))
    s = re.search(r'.*(STOP:|guest fault).*', g)
    if s: why.append(s[0][:150])
    other = re.findall(r'Loading scene (\S+\.scn)', e)
    if not sc and other: why.append('the menu started %s instead of a skirmish battle: a menu row moved, the key steps are out of date' % other[-1].split('/')[-1])
    elif not sc: why.append('the menu never started the battle (keys lost or menu fault, see shots)')
    elif scene and sc[-1].lower() != scene: why.append('scene %s loaded' % sc[-1])
    if not c or max(c) < 0.75 * play: why.append('mission clock only %.0f s of %.0f' % (max(c) if c else 0, play))   # the battle waits PLAY s of WALL time; a slow hidden machine runs the clock slower (21/12: win4060 reached 347 of 370 s, no fault)
    if lua: why.append('Lua error, engine.log:%d %s' % (lua[0][0], lua[0][1][:140]))
    mode = re.findall(r'_scene\d+[A-Z]\w*', e)
    return why, '%s, clock %.0f s, lua errors %d' % ((sc[-1] if sc else '-') + (' ' + mode[-1] if mode else ''), max(c) if c else 0, len(lua))


def main(package, play, out='out/w4060'):
    bad = 0; r = []; only = os.environ.get('ONLY', 'siege11 siege1 island').split()
    for n, scene in BATTLES:
        if n not in only: continue
        why, what = judge(os.path.join(out, 'SREL_' + n), scene, play); bad += bool(why)
        r.append('%s %s (%s)%s' % (n, 'FAIL' if why else 'ok', what, (': ' + '; '.join(why)) if why else ''))
    if not r: bad = 1; r = ['no battle judged (ONLY=%s)' % ' '.join(only)]
    print('SIEGE_REL', 'FAIL' if bad else 'PASS', os.path.basename(package), '|', ' | '.join(r)); return int(bool(bad))


def selftest():
    good = {'VERDICT.txt': 'PASS exit 0', 'guest64.log': 'mission clock 100.0\nmission clock 361.5\n', 'engine.log': 'Loading scene universe/scenes/missions/multi/scene11.scn\nmission start\n'}
    err = 'attempt to index a nil value\nstack traceback:\n\t[C]: in function `DeactivateSpawnpoint\'\n'
    plants = {'lua error at start (siege11 24.12)': {'engine.log': good['engine.log'] + err}, 'bad argument': {'engine.log': good['engine.log'] + "bad argument #1 to `ipairs' (table expected, got nil)\n"},
              'STOP': {'guest64.log': good['guest64.log'] + 'STOP: x\n'}, 'other scene': {'engine.log': 'Loading scene universe/scenes/missions/multi/scene1.scn\n'},
              'short clock': {'guest64.log': 'mission clock 100.0\n'}, 'no verdict': {'VERDICT.txt': ''}, 'no logs': {k: '' for k in good}}
    def run(files):
        with tempfile.TemporaryDirectory() as d:
            for k, t in dict(good, **files).items(): open(os.path.join(d, k), 'w').write(t)
            return judge(d, 'scene11.scn', 370)[0]
    bad = ['good flight refused: %s' % run({})] if run({}) else []
    bad += ['plant not caught: ' + n for n, p in plants.items() if not run(p)]
    if len(lua_errors(err)) != 1: bad.append('one error counted as %d' % len(lua_errors(err)))
    print('siege_judge selftest: ' + ('FAIL ' + '; '.join(bad) if bad else 'good flight passes, %d plants caught' % len(plants))); return int(bool(bad))


if __name__ == '__main__': sys.exit(selftest() if '--selftest' in sys.argv else main(sys.argv[1], float(sys.argv[2]), *sys.argv[3:4]))
