"""crew_judge.py - verdict of a CREWS.sh flight (deck crew + AA crews, own/ships/deck_crew.cpp, gun_crew.h; tail crews_tail.lua).

  python -B tools/win4060/flights/crew_judge.py RUN_DIR      RUN_DIR has guest64.log and engine.log; one line "CREWS PASS|FAIL ...", exit 0 / 1
  python -B tools/win4060/flights/crew_judge.py --plant      a good made-up flight must PASS, every planted fault must FAIL for its own reason

The numbers are the game's own line "deck_crew: N ships known (M at battle stations), F post figures shown ..", written every 60 mission seconds
from the first tick (report k = second 60 k). The tail has the camera at the lonely Fletcher at 60 (peace), 120 (battle stations),
240 (three AA mounts destroyed, 9 men) and 300 (enemies gone 75 s: peace), so F there is this one ship's men. The log cannot say where a man stands (in the air, overboard): look at the pictures."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, '../../../src/x64/clean/own/ships/deck_crew.cpp')
REPORT = re.compile(r'deck_crew: (\d+) ships known \((\d+) at battle stations\), (\d+) post figures shown \(most in a frame (\d+)\), (\d+) paths')
CLASS = re.compile(r'deck_crew: gun crews: class (\w+) gets (\d+) posts at (\d+) mounts')
FAULTS = ('STOP:', 'guest fault', 'K2_DEAD_CALL')
KILLED = (22, 23, 28)                      # three Bofors of 3 men (crews_tail.lua CR_KILL)
LUA = re.compile(r'CRW ERROR|LUA ERR|lua error|attempt to ', re.I)


def judge(guest, engine):
    bad, facts = [], []
    for word in FAULTS:
        n = sum(word in l for l in guest)
        if n: bad.append(f'{n} x "{word}"')
    lua = [l for l in engine if LUA.search(l) and not re.search(r'CRW mount \d+ .* destroyed attempt', l)]   # flight C1's tail asked IsFailure, not in this game
    if lua: bad.append(f'{len(lua)} Lua errors: {lua[0].strip()[-120:]}')
    if not any('deck_crew: on, deck=2' in l for l in guest): bad.append('no line "deck_crew: on, deck=2"')
    classes = [(int(m[2]), int(m[3])) for l in guest if (m := CLASS.search(l))]
    posts = sum(p for p, _ in classes)
    if not posts: bad.append('0 gun crew posts')
    if not any('gun crews placed' in l for l in guest): bad.append('gun crews never placed')
    facts.append(f'{len(classes)} classes, {posts} gun crew posts')
    if not any('CRW done' in l for l in engine): bad.append('the tail did not reach its end')
    r = [tuple(map(int, m.groups())) for l in guest if (m := REPORT.search(l))]
    if len(r) < 6: return bad + [f'only {len(r)} report lines, 6 needed'], facts
    peace, alarm, dead, after = r[1], r[2], r[4], r[5]
    facts.append('figures / ships at battle stations: peace %d / %d, alarm %d / %d, 3 mounts destroyed %d / %d, peace again %d / %d'
                 % (peace[2], peace[1], alarm[2], alarm[1], dead[2], dead[1], after[2], after[1]))
    if peace[1]: bad.append(f'{peace[1]} ships at battle stations in peace')
    if not peace[2]: bad.append('no figure on deck in peace')
    if not alarm[1]: bad.append('no ship at battle stations after the alarm')
    # the "battle stations ship .." line shares a cap of 40 lines with the class lines (deck_crew.cpp kLogLines): 14 classes at load use it up, so only a note
    facts.append('"battle stations" lines: %d' % sum('deck_crew: battle stations ship' in l for l in guest))
    if alarm[2] < peace[2] + 6: bad.append(f'the gun crews did not fill up: {peace[2]} -> {alarm[2]} figures')
    if not max(x[4] for x in r): bad.append('no walking path seen')
    gone = [n for n in KILLED if any(re.search(rf'CRW mount {n} at 238: (gone|dead true|dead false hp 0\b)', l) for l in engine)]
    if len(gone) < len(KILLED): bad.append(f'only mounts {gone} of {list(KILLED)} were destroyed')
    elif not alarm[2] - 12 <= dead[2] <= alarm[2] - 7: bad.append(f'destroyed mounts keep their men: {alarm[2]} -> {dead[2]} figures (9 less expected)')
    if after[1] >= dead[1]: bad.append(f'no stand down: {dead[1]} -> {after[1]} ships at battle stations')
    return bad, facts


def line(bad, facts): return f"CREWS {'FAIL' if bad else 'PASS'} | {'; '.join(bad + facts)}"
def read(path): return open(path, encoding='utf-8', errors='replace').read().splitlines() if os.path.exists(path) else []


def made_up():
    rep = lambda n, a, f, p=3: f'[ 1.0 t1] deck_crew: {n} ships known ({a} at battle stations), {f} post figures shown (most in a frame 40), {p} paths; wraps 0.5 us per call'
    guest = ['[ 0.2 t1] deck_crew: on, deck=2 (0 off, 1 sparse, 2 full), cull 600 m', '[ 9.0 t1] deck_crew: gun crews: class 20F00190 gets 28 posts at 14 mounts (18 guns, 8 posts of its own)',
             '[ 9.1 t1] deck_crew: gun crews placed ship 214C52B0 side 0 ', rep(0, 0, 0), rep(1, 0, 22), '[ 95.0 t1] deck_crew: battle stations ship 214C52B0 side 0 ',
             rep(1, 1, 35), rep(3, 3, 40), rep(3, 3, 26), rep(3, 2, 19)]
    engine = [f'INFO [lua] CRW mount {n} at 238: dead false hp 0' for n in KILLED] + ['INFO [lua] CRW done t 304.0']
    return guest, engine, rep


def plant():
    src = open(SOURCE, encoding='utf-8').read()
    stale = [w for w in ('ships known (%d at battle stations), %d post figures shown (most in a frame %d), %d paths', 'gun crews: class %08X gets %d posts at %d mounts',
                         '"battle stations"', '"gun crews placed"', 'deck_crew: on, deck=%d') if w not in src]
    g, e, rep = made_up()
    swap = lambda rows, i, new: rows[:i] + [new] + rows[i + 1:]
    drop = lambda rows, word: [l for l in rows if word not in l]
    cases = [('a good flight', g, e, None), ('no alarm', drop(swap(g, 6, rep(1, 0, 22)), 'battle stations ship'), e, 'no ship at battle stations'), ('0 posts', drop(g, 'gets 28'), e, '0 gun crew posts'),
             ('nobody on deck', swap(g, 4, rep(1, 0, 0)), e, 'no figure on deck'), ('alarm in peace', swap(g, 4, rep(1, 1, 22)), e, 'in peace'),
             ('crews do not fill up', swap(g, 6, rep(1, 1, 22)), e, 'did not fill up'), ('men at a destroyed mount', swap(g, 8, rep(3, 3, 35)), e, 'keep their men'),
             ('mounts not destroyed', g, [l.replace('hp 0', 'hp 1') for l in e], 'were destroyed'), ('no stand down', swap(g, 9, rep(3, 3, 19)), e, 'no stand down'),
             ('no path', [re.sub(r'\d+ paths', '0 paths', l) for l in g], e, 'no walking path'), ('feature off', drop(g, 'on, deck=2'), e, 'no line "deck_crew: on'),
             ('a guest fault', g + ['[ 99 t1] guest fault at 00497B80'], e, 'guest fault'), ('a STOP', g + ['[ 99 t1] STOP: x'], e, 'STOP:'),
             ('a Lua error', g, e + ['CRW ERROR attempt to index nil'], 'Lua errors'), ('cut short', g[:6], e, 'report lines'), ('tail not finished', g, drop(e, 'CRW done'), 'did not reach')]
    wrong = 0
    for name, guest, engine, want in cases:
        bad, _ = judge(guest, engine)
        ok = not bad if want is None else any(want in b for b in bad)
        wrong += not ok
        print(('ok   ' if ok else 'WRONG'), name, '->', '; '.join(bad) or 'PASS')
    if stale: print('WRONG the source no longer writes:', stale)
    print(f"CREW_JUDGE PLANT {'FAIL' if wrong or stale else 'PASS'} | {len(cases)} cases, {wrong} wrong, {len(stale)} stale texts")
    return 1 if wrong or stale else 0


if __name__ == '__main__':
    if len(sys.argv) != 2: sys.exit(__doc__)
    if sys.argv[1] == '--plant': sys.exit(plant())
    found = judge(read(os.path.join(sys.argv[1], 'guest64.log')), read(os.path.join(sys.argv[1], 'engine.log')))
    print(line(*found)); sys.exit(1 if found[0] else 0)
