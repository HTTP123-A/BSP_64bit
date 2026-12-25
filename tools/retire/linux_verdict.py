"""linux_verdict.py OUT TREE - the verdict of every flight of linux_fly.sh; writes OUT/flights.tsv, one line a flight. A flight that fails is named, never counted as passed.
PASS = the release checks for the release flights (m3_check, m4_check, m5_check, the m1 rule of rel_fly.sh); for a mission: loaded, MISSION RESULT after the wanted game time, ended by the test,
exit code 0, no guest fault / STOP; for a menu flight: the script came to its end, no fault; for save / load: m6_check. Every flight must also have its calls.txt with every address of its count_calls.txt.
ENDED = the mission ended by itself before the time was over (lost: the game asks "restart mission?") without a fault: no pass, its counts are of a real battle.
  python -B linux_verdict.py --selftest"""
import os, re, sys

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop|found problems|terminate called|Segmentation')


def judge(kind, log, rc, want, counted, asked):
    """-> (verdict, facts)"""
    bad = [l.strip() for l in log.splitlines() if BAD.search(l)]; why = []
    if not counted: why.append('no calls.txt')
    elif asked - counted: why.append('%d addresses not counted' % len(asked - counted))
    result = re.search(r'MISSION RESULT (\S+): (\d+) s game time in (\d+) s real, (\d+) frames.*?entities now \d+, most (\d+), player unit alive in (\d+) %.*?kinds (\w+)', log)
    facts = 'game %s s in %s s, %s frames, most %s entities, player alive %s %%' % result.group(2, 3, 4, 5, 6) if result else ''
    ended = re.search(r'MISSION ended by itself at ([\d.]+) s', log)
    if ended: facts += ('; ' if facts else '') + 'mission ended by itself at %s s' % ended.group(1)
    if bad: return 'FAIL', '%s; %d fault lines: %s' % (facts, len(bad), bad[0][:160])
    if want:
        if 'MISSION loaded: id' not in log: why.append('mission not loaded')
        if not result: why.append('no MISSION RESULT')
        elif result.group(6) == '0': why.append('the player had no unit')
        elif int(result.group(2)) < want: why.append('game time %s < %d' % (result.group(2), want))
        if 'QUIT: code 0, end of the test' not in log: why.append('not ended by the test')
    elif kind == 'menu' and 'QUIT: code 0, end of the input script' not in log: why.append('the script did not end the run')
    if rc != 0 and not (kind == 'boot' and rc == 99): why.append('rc %s' % rc)
    if want and why and ended and not result and 'no calls.txt' not in why: return 'ENDED', facts + '; ' + '; '.join(why)
    return ('FAIL' if why else 'PASS'), '; '.join(x for x in [facts] + why if x)


def flight(out, tree, name, kind, test):
    d = os.path.join(out, name); text = lambda p: open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''
    log = text(d + '/out.txt'); m = re.search(r'rc=(\d+) sec=(\d+)', text(d + '/rc.txt'))
    if not m: return 'NOT FLOWN', '', '', 0, 0
    counted = {l.split()[0] for l in text(d + '/run/boot/calls.txt').splitlines() if l}; asked = set(text(d + '/run/boot/count_calls.txt').split()) - {'*'}
    play = re.search(r'play=(\d+)', test); boot = sys.path[0]
    verdict, facts = judge('boot' if name == 'R_m1' else kind, log, int(m.group(1)), int(play.group(1)) if play else 0, counted, asked)
    sys.path.insert(0, tree + '/src/x64/clean/linux/boot')
    if name == 'R_m1' and 'MARK 584AE0 main menu: top page: done' not in log: verdict, facts = 'FAIL', facts + '; main menu not reached'
    if name == 'R_m3': import m3_check; ok, f, why = m3_check.verdict(log); verdict = verdict if ok else 'FAIL'; facts = '; '.join(x for x in ['m3_check ' + ('PASS' if ok else 'FAIL'), ', '.join(f), facts] + why if x)
    if name == 'R_m4': import m4_check; r = m4_check.verdict(log); ok = r[0]; verdict = verdict if ok else 'FAIL'; facts = 'm4_check ' + ('PASS' if ok else 'FAIL %s' % (r[2],)) + '; ' + facts
    if name == 'R_m5': import m5_check; ok, f, why = m5_check.verdict(log, 60, 780); verdict = verdict if ok else 'FAIL'; facts = 'm5_check ' + ('PASS' if ok else 'FAIL') + '; ' + '; '.join([facts] + why)
    if name == 'S_SAVE' and not re.search(r'lua: CKPT saved true', log): verdict, facts = 'FAIL', facts + '; no "CKPT saved true"'
    if name == 'S_LOAD' and not re.search(r'lua: CKPT load done true', log): verdict, facts = 'FAIL', facts + '; no "CKPT load done true"'
    return verdict, facts, m.group(1), int(m.group(2)), len(counted)


def selftest():
    good = 'MISSION loaded: id X\nMISSION RESULT X: 180 s game time in 200 s real, 9000 frames, frame, entities now 3, most 9, player unit alive in 100 % of the frames, kinds 40, now yes\nQUIT: code 0, end of the test\n'
    a = {'00401000', '00402000'}; run = lambda log=good, rc=0, counted=a: judge('mission', log, rc, 180, counted, a)[0]
    assert run() == 'PASS'
    plants = {'guest fault': run(good + 'guest fault C0000005\n'), 'no result': run(good.replace('MISSION RESULT', 'MISSION')), 'short': run(good.replace('180 s game', '90 s game')), 'rc': run(rc=139),
              'no unit for the player': run(good.replace('alive in 100 %', 'alive in 0 %')), 'one address not counted': run(counted={'00401000'}), 'no counts': run(counted=set()), 'cut off': run(good.replace('QUIT: code 0', 'QUIT: code 99'))}
    assert all(v == 'FAIL' for v in plants.values()), plants
    assert judge('mission', 'MISSION loaded: id X\nMISSION ended by itself at 90.0 s\n', 99, 180, a, a)[0] == 'ENDED'
    print('LINUX_VERDICT SELFTEST PASS: %d planted faults caught' % len(plants))


def main():
    if '--selftest' in sys.argv: return selftest()
    out, tree = sys.argv[1], sys.argv[2]; rows = []
    for l in open(tree + '/tools/retire/linux_flights.txt', encoding='utf-8'):
        p = [x.strip() for x in l.split('|')]
        if l.startswith('#') or len(p) < 7: continue
        verdict, facts, rc, sec, counted = flight(out, tree, p[0], p[1], p[2]); rows.append((p[0], p[1], verdict, str(rc), str(sec), str(counted), p[6], facts.replace('\t', ' ')))
        print('%-10s %-9s rc %-3s %5s s, %s counted; %s' % (p[0], verdict, rc, sec, counted, facts))
    with open(out + '/flights.tsv', 'w', encoding='utf-8', newline='\n') as f:
        f.write('flight\tkind\tverdict\trc\tseconds\tcounted\twhat\tfacts\n' + ''.join('\t'.join(r) + '\n' for r in rows))


if __name__ == '__main__':
    sys.exit(main())
