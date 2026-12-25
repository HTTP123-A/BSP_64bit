r"""save_globals.py - rule R6 without playing (24.12): a mission script must not keep in a global of its own what a later function reads.
A save keeps thisTable, Mission, MissionGlobals and MessageSender (own/mission/script_state.cpp); every other global is made again by loading the script files.
A global that one function sets and another function reads is nil after a load: the read is an error, or the unit it stood for is forgotten.
The compiled script tells which function sets and which reads a global (vm_globals in lua_vm.cpp), so no reading of the text is needed.
  python -B save_globals.py [OVERLAY ..] GAME      every script a player can open
KNOWN: cases that were looked at, each with the reason why nothing is lost."""
import os, re, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mission_run as X

SAVED = {'thisTable', 'Mission', 'MissionGlobals', 'MessageSender', 'MultiScore', 'LobbySettings', 'recon'}      # the last three the game itself makes again
KNOWN = {
    ('*', 'Dialogues'): 'luaEngineMovieInit makes it for the speech ten seconds into the loading film, before anybody can save',
    ('06_crucial_cargo.lua', 'SubC1Attack'): 'luaSubC1CheckObjectives makes the function anew every step, just before it is called',
    ('usn_03_battle_of_santa_cruz.lua', 'selectedunit'): 'only the ship the player had before the film; without one the script takes another',
    ('usn_06_guadalcanal_2nd_battle.lua', 'pEntity'): 'left over from another function; as the unit of a lost mission it may be nil',
}


def places(rels, game):
    """{script: [(line of the function, 'set' / 'get', global, line)]}"""
    with tempfile.TemporaryDirectory() as d:
        run = os.path.join(d, 'run.lua')
        with open(run, 'w', encoding='latin-1') as f:
            f.write('for i, n in ipairs(arg) do local f, e = loadfile(n); if not f then print(i, "SYNTAX", e) else for _, r in ipairs(vm_globals(f)) do print(i, r[1], r[2], r[3], r[4]) end end end\n')
        import subprocess
        out = {r: [] for r in rels}
        for at in range(0, len(rels), 40):
            part = rels[at:at + 40]; r = subprocess.run([X.vm(), run, *(game.path(x) for x in part)], capture_output=True, text=True, encoding='latin-1')
            if r.returncode: raise RuntimeError(r.stdout[-300:])
            for line in r.stdout.splitlines():
                c = line.split('\t')
                if c[1] == 'SYNTAX': raise RuntimeError(line)
                out[part[int(c[0]) - 1]].append((int(c[1]), c[2], c[3], int(c[4])))
    return out


def lost(rows, shared=()):
    """{global: ({functions that set it}, [lines that read it elsewhere])}"""
    top = {n for f, k, n, _ in rows if f == 0 and k == 'set'} | set(shared) | SAVED; sets = {}; first = {}
    for f, k, n, l in rows:
        if k == 'set' and f and n not in top: sets.setdefault(n, set()).add(f); first[f, n] = min(l, first.get((f, n), l))
    out = {}
    for f, k, n, l in rows:
        if k == 'get' and f and n in sets and not (f in sets[n] and first[f, n] <= l): out.setdefault(n, (sets[n], []))[1].append(l)
    return out


def check(game):
    rels = sorted({m['script'] if m.get('script') else game.script(X.mk.parse_scene(m['scene'], game.data.text(m['scene']))) for m in game.missions() + game.multi() if m['scene'] in game.data.files} - {None})
    shared = sorted(r for r in game.data.files if r.startswith('scripts/global/') and r.endswith('.lua')); made = {n for rows in places(shared, game).values() for f, k, n, _ in rows if k == 'set'}
    out = []
    for rel, rows in places(rels, game).items():
        for n, (fs, ls) in sorted(lost(rows, made).items()):
            key = (rel.split('/')[-1], n)
            out.append((rel, n, sorted(fs), ls, KNOWN.get(key) or KNOWN.get(('*', n))))
    return rels, out


def main(dirs):
    rels, got = check(X.Game(dirs[:-1], dirs[-1])); bad = [g for g in got if not g[4]]
    for rel, n, fs, ls, _ in bad: print('FAIL R6 %s: the global %s is set in the function of line %s and read in line %s: a load loses it' % (rel, n, ', '.join(map(str, fs)), ', '.join(map(str, ls[:6]))))
    print('save_globals: %s (%d scripts, %d lost globals, %d known)' % ('FAIL' if bad else 'PASS', len(rels), len(bad), len(got) - len(bad))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else __doc__)
