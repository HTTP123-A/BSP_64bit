"""apply_check.py GUEST64_LOG BSP_R4LIB_LOG EXIT_CODE - the flight apply_options.txt: Accept on every options page, then the way out. Every page came back, no STOP,
and after each new graphics device everything that is drawn has its content again: L20.13 drew the menu without its background and buttons after Accept on the
Video page, because the buffers the game wrote back were never sent to the renderer ("UNWRITTEN VB").
--plant: broken logs must fail. Prints APPLY PASS / APPLY FAIL: reasons."""
import re, sys


def faults(t, r, code):
    out = [] if code == 0 else ['the program ended with code %s' % code]
    out += ['STOP: ' + m for m in re.findall(r'STOP: (.*)', t)[:3]]
    out += ['page %d was not accepted' % n for n in range(1, 8) if 'INPUT mark page %d accepted' % n not in t]
    if not re.search(r'QUIT: code 0, ExitProcess', t): out.append('the way out did not end the program')
    if len(re.findall(r'^.*\breset: back buffer', r, re.M)) < 4: out.append('no new graphics device: the Video page was not changed')
    empty = re.findall(r'UNWRITTEN VB (\d+) \(\d+ bytes[^)]*\) drawn', r)
    if empty: out.append('%d buffers drawn without content after a new graphics device (first %s)' % (len(empty), empty[0]))
    return out


def main(a):
    if a == ['--plant']:
        t = ''.join('INPUT mark page %d accepted\n' % n for n in range(1, 8)) + 'QUIT: code 0, ExitProcess\n'; r = '[x] reset: back buffer 1280x720\n' * 4
        bad = [(t, r, 3), (t + 'STOP: call of 00C2B50F: no C++ there\n', r, 0), (t.replace('page 3 accepted', ''), r, 0), (t.replace('ExitProcess', 'end of the input script'), r, 0),
               (t, r[:40], 0), (t, r + '[04:30:37.301] UNWRITTEN VB 4882 (96 bytes, usage 0) drawn, frame 2112, stream 0\n', 0)]
        ok = not faults(t, r, 0) and all(faults(*b) for b in bad)
        print('APPLY PLANTS %s: %d broken logs' % ('caught' if ok else 'MISSED', len(bad))); return 0 if ok else 1
    f = faults(open(a[0], encoding='utf-8', errors='replace').read(), open(a[1], encoding='utf-8', errors='replace').read(), int(a[2] or -1))
    print('APPLY FAIL: ' + '; '.join(f) if f else 'APPLY PASS: 7 pages accepted, everything drawn has its content'); return 1 if f else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
