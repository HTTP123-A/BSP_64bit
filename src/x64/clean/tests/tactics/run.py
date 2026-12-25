# run.py - builds and runs the offline test of the fleet tactics rules (own/ai/tactics.h: threat-aware targets, stand-off then close,
# fleet merge / split) and checks that the game code still calls them. No game, no install.
#   python -B src/x64/clean/tests/tactics/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/tactics/run.py --plant    the test, then every plant must fail (player.py runs this form)
import ctypes, os, re, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
OWN = 'src/x64/clean/own/'
# plants in tactics.h (TACTICS_PLANTS): see tactics_test.cpp
PLANTS = ['nearest', 'noaim', 'flipflop', 'nohold', 'lost', 'onering', 'dropgroup', 'onegroup', 'fastest', 'noprop',
          'onlyattack', 'drawnback', 'overreach', 'breakline', 'allonone', 'heavyhunts', 'emptyscreen', 'longhunt', 'alljoin', 'quickhunt', 'strays', 'noescape', 'linebreaks', 'breaksoff', 'ceasefire', 'duelfort', 'forever', 'noduty', 'insidereach', 'waitforever', 'earlyclock', 'fighters', 'airflick', 'tooclose',
          'healthygoes', 'lastgoes', 'goneforever', 'towards', 'ringzero']
# the places in the game code that run the rules: each must still call them
SITES = [(OWN + 'ai/tactics.cpp', ['tactics::decide(g.pick, group, enemies, plan, running, mayTurn, now, cfg.s)', 'stageStep(g.stage, in, s)',
                                   'tactics::duelStep(g.duel, in, s)', 'g.duel.stage == tactics::kWait && g.duel.target == target.c.id ? 1e9f', 'tactics::shootersMost(group, enemies, attacks)', '|| !mayFire(sm->unit)) continue;', 'if (!mayFire(leader)) {', 'cfg.duel && mayFire(leader)', '(mayFire(leader) || g.air.alarm)',
                                   'in.mayLeave = fit > 0 && d && settingsOf(d).mayFire', 'if (static_cast<int>(g.focused.size()) >= most) break;',
                                   '!tactics::mayReact(g_peers, g_company, me->second, c, cfg.s)', '    readPeers(now, ps);\n', 'notePick(g_peers[me->second], g);', 'reconLevel(e.unit) > 0', 'dropAim(leader, before);', 'dropAim(leader, g.pick.chosen);',
                                   'p.hunter = tactics::mayTurnOnto(group, boat, config().s);', 'leaveCompany(g, leader, plan, now);', 'dropAim(leader, before);\n                goHome(g, now);', 'tendWayBack(g, leader, isWayBackOrder(g, o)', 'isWayBackOrder(g, queued) ? g.way.plan', '!give(leader, w.order)', 'tactics::homeward({at.x, at.z}',
                                   'order.speed = w.speed; order.isSet =', '!c.known && c.id != g.pick.chosen', 'tactics::airStep(g.air, group, air, now, s, &nearest)', 'tactics::closeUpShare(g.places, s)',
                                   'tactics::retreatStep(h.st, in, cfg.s)', 'in.canEscape = tactics::escapes(way.seconds, cfg.s);', 'if (!isWayFree(zones,', 'in.isSpared = tactics::lineSpares(',
                                   'in.onItsWay = isOnItsWay(leaderId);', 'tactics::retreatAim(s.c, s.longRange, enemies,', 'lockChoice(own); keepFiring(s, h); }', 'tactics::retreatPlace(s.c, threats,', 'if (!t || addressOf(t) != aim) setFire(u, t);',
                                   'slotsByClass(ships, f.leader, s.step)', 'slotsValid(slots, ships, f.leader, s.step,', 'fleetSpeed(ships, s)',
                                   'tactics::merge(a, b, kindById)', 'tactics::split(r.f, [](u32 id)', 'tactics::orderReceiver(r.f, m)',
                                   'shouldAutoMerge(', 'wrap_fn(::game::exe::fn::fx::updateInMission, &wrapped)', 'kMergeAction = 118', 'kSplitAction = 119']),
         (OWN + 'ai/gun_ring.cpp', ['ring->range = tactics_range::bound(addressOf(ship), gameTime(), ring->range);']),
         ('src/x64/clean/replace.cpp', ['    ai_tactics_install();\n']),
         ('src/x64/clean/modules.json', ['"ai_tactics": {"own": "ai/tactics.cpp"']),
         ('src/x64/clean/linux/boot/rows.mk', ['own/ai/tactics.cpp']),
         ('config/game/bsp_ultra.ini', ['[aitactics]', 'threat_switch=1', 'react_on_way=1', 'standoff=1', 'duel=1', 'air_close_up=1', 'retreat=1', '[fleet]', 'merge_keys=1'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in (read(f) or '')]
def dying(text):                                                             # a table with a destructor: a worker at the end of the program would touch it
    return ['tactics.cpp: destroyed at exit: ' + m for m in re.findall(r'^(?:static )?(std::(?:vector|unordered_map|unordered_set|map|array)<[^;()]*?> g_\w+)', text or '', re.M)]
def main():
    out = os.path.join(C, 'obj', 't', 'tactics'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'tactics_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'tactics_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read) + dying(read(OWN + 'ai/tactics.cpp'))
    if wrong: print('FAIL tactics sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:
        if not dying('std::unordered_map<u32, int> g_x;                 // a table\n'): print('FAIL: plant not caught: a table destroyed at exit'); return 1
        for file, want in SITES:
            for w in want:
                if not sites(lambda f: (read(f) or '').replace(w, '') if f == file else read(f)): print('FAIL: site plant not caught: %s "%s"' % (file, w.strip())); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    s = subprocess.run([exe, 'sweep', '3000', '1'], capture_output=True, text=True); print(s.stdout.strip())   # random fleets / engagements (the A40 runs millions)
    if s.returncode: return s.returncode
    if '--plant' not in sys.argv: return 0
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-10s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('tactics: %d plants caught, %d game sites' % (len(PLANTS), sum(len(w) for _, w in SITES))); return 0
if __name__ == '__main__':
    sys.exit(main())
