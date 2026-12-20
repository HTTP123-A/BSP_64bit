# mission_counts.py - check of the mission scripts that the menu offers (20/12): a step that waits for "exactly N left" is missed when two units die within one check, and the mission may never end.
#   python -B tools/checks/mission_counts.py [--game DIR] [--selftest] [--write]     DIR = folder with scripts/ and universe/ (default C:/BSP/BSP_Source/out/game)
# Each such test in a menu script must be in mission_counts.tsv (script, class, hash of the line: the scripts belong to the mod, their text is not kept here). Exit 1 = a test nobody looked at, or one of class WIN (can block the victory).
# PIN = a line that must stay in the script (the repair of a flagship sunk before the script watched her, which blocked the victory of Guadalcanal; no count test shows that kind).
# The script of a mission is the StageScript line of its scene, not the file with the scene's name: two repairs went into scripts that no menu mission uses.
import glob, hashlib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); LIST = HERE + '/mission_counts.tsv'
GAME = sys.argv[sys.argv.index('--game') + 1] if '--game' in sys.argv else 'C:/BSP/BSP_Source/out/game'
TEST = re.compile(r'(?:getn\s*\(.*\)|#\s*[\w.]+|\b[\w.]*(?:Count|count|Alive|alive)\w*)\s*==\s*[1-9]\d*\b')
def key(c): return hashlib.sha1(c.encode('utf-8')).hexdigest()[:12]
def text(p): return open(p, 'rb').read().decode('latin-1')
def menu_scripts():
    t = re.sub(r'--\[\[.*?\]\]', '', text(GAME + '/scripts/datatables/missiontree.lua'), flags=re.S); used = {}
    scenes = {p.replace('\\', '/').lower().split('/missions/', 1)[1]: p for p in glob.glob(GAME + '/universe/Scenes/missions/**/*.scn', recursive=True)}
    for m in re.finditer(r'^\s*\["sceneFile"\]\s*=\s*([^\n]+)', t, re.M):
        n = ''.join(re.findall(r'"([^"]+)"', m[1])).lower().replace('universe/scenes/missions/', '')
        if n in scenes:
            for s in re.findall(r'StageScript\s*=\s*S\s*"([^"]+)"', text(scenes[n])): used[re.sub(r'\\+', '/', s).lower()] = n
    return used
def hits():
    files = {p.replace('\\', '/').lower().split('/missions/', 1)[1][:-4]: p for p in glob.glob(GAME + '/scripts/missions/**/*.lua', recursive=True)}; out = []
    for s in sorted(menu_scripts()):
        if s in files:
            for k, l in enumerate(re.sub(r'--\[\[.*?\]\]', lambda m: '\n' * m[0].count('\n'), text(files[s]), flags=re.S).splitlines(), 1):
                c = ' '.join(l.split('--')[0].split())
                if TEST.search(c): out.append((s, c, k))
    return out
def lost_pins(known):
    files = {p.replace('\\', '/').lower().split('/missions/', 1)[1][:-4]: p for p in glob.glob(GAME + '/scripts/missions/**/*.lua', recursive=True)}
    return ['repair lost: %s  %s' % k for k, v in known.items() if v == 'PIN' and (k[0] not in files or k[1] not in text(files[k[0]]))]
def problems(found, known):
    bad = []
    for s, c, k in found:
        w = known.get((s, key(c)))
        if w is None: bad.append('not looked at: %s:%d  %s' % (s, k, c[:150]))
        elif w == 'WIN': bad.append('can block the victory: %s:%d  %s' % (s, k, c[:150]))
    return bad
if __name__ == '__main__':
    found = hits(); known = {(r[0], r[2]): r[1] for r in (l.rstrip('\r\n').split('\t') for l in open(LIST, encoding='utf-8')) if len(r) == 3} if os.path.exists(LIST) else {}
    if '--write' in sys.argv: print('\n'.join('%s\t%d\t%s' % (s, k, c) for s, c, k in found)); sys.exit(0)
    bad = problems(found, known) + lost_pins(known) if found else ['no test found at all: wrong folder %s ?' % GAME]
    print('\n'.join(bad[:40])); print('mission_counts: %d tests in the scripts of the menu, %d to look at' % (len(found), len(bad)))
    if '--selftest' in sys.argv and not bad:
        s, c, k = found[0]
        assert problems(found + [(s, 'if table.getn(planted) == 3 then', 1)], known), 'plant: a new test is not seen'
        assert problems(found, {**known, (s, key(c)): 'WIN'}), 'plant: a WIN row is not seen'
        assert lost_pins({(s, 'function planted_pin()'): 'PIN'}), 'plant: a lost repair is not seen'
        print('mission_counts selftest: ok (3 plants caught)')
    sys.exit(1 if bad else 0)
