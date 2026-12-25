"""quit_check.py GUEST64_LOG EXIT_CODE - did the player's way out work (quit_mission.txt, quit_options.txt)? The options were accepted, WinMain came back, the
program ended itself with code 0. quit_check.py --plant: five broken logs must fail. Prints QUIT PASS / QUIT FAIL: reasons."""
import re, sys


def faults(t, code):
    out = [] if code == 0 else ['the program ended with code %s' % code]
    out += ['STOP: ' + m for m in re.findall(r'STOP: (.*)', t)[:3]]
    if 'INPUT mark accepted' not in t: out.append('the options were never accepted')
    if 'INPUT mark EXIT GAME' not in t: out.append('EXIT GAME was never pressed')
    if 'WinMain: done' not in t: out.append('WinMain did not come back')
    if not re.search(r'QUIT: code 0, ExitProcess', t): out.append('no "QUIT: code 0, ExitProcess": ' + (re.findall(r'QUIT: .*', t) or ['no end at all'])[-1])
    return out


def main(a):
    if a == ['--plant']:
        good = 'INPUT mark accepted\nINPUT mark EXIT GAME\nMARK 8F81F0 WinMain: done, eax 0\nQUIT: code 0, ExitProcess\n'
        bad = [(good, 3), (good + 'STOP: call of 00BF5B81: no C++ there\n', 0), (good.replace('INPUT mark accepted\n', ''), 0), (good.replace('WinMain: done', ''), 0),
               (good.replace('ExitProcess', 'end of the input script'), 0)]
        ok = not faults(good, 0) and all(faults(*b) for b in bad); print('QUIT PLANTS ' + ('CAUGHT' if ok else 'MISSED')); return not ok
    bad = faults(open(a[0], encoding='utf-8', errors='replace').read(), int(a[1])); print('QUIT FAIL: ' + '; '.join(bad) if bad else 'QUIT PASS'); return bool(bad)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
