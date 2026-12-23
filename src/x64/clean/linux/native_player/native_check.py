"""native_check.py LOG [--profile] [--expect-fail] - verdict on a bsp_native run (native_run.sh). Last line: NATIVE PASS | NATIVE FAIL <reasons>.
Fault class it guards (new 21.12): the game runs but its state does not reach the screen, or the card does not hold what was sent
(lost frames, an empty picture, a picture that changes on the way through the card); (P1, 21.12) a Win32 import of the frame still answered by
the oracle's stand-in (no lock, a fixed thread id, a counter for a clock) instead of Linux: no "serve posix" line, a lock stuck, or, in a profiled run
(SERVE_PROFILE=1), any translated target, including import stubs 0x06000000-0x0603FFFF (plant: SERVE_POSIX=0); and (a40, 21.12) the process's own heap or a
driver sitting on guest addresses below 4 GB, so the snapshot cannot be mapped whole ("lost N KB"; plant NATIVE_PLANT=early on the A40). Plant: NATIVE_PLANT=blank (native_run.sh plant) hands
the renderer frames without actors; this check must then FAIL ("nothing of the game drawn"). --expect-fail turns that into exit 0.
A run that stopped before the frames it was asked for fails, with the stop line of the game.
--profile: the run was asked to count the translated targets, so a log without that list fails.
Exit 0 pass, 1 fail, 2 no verdict possible (no log)."""
import re
import sys


def verdict(text, profiled=False):
    bad = []
    boot = re.search(r'^native: boot (\d+) ms: platform (.+?), renderer (\S+) on (.+?), (\d+)x(\d+)$', text, re.M)
    if not boot:
        return ['no boot line']
    first = re.search(r'^native: first frame (\d+) at \d+ ms: game digest ([0-9a-f]+), (\d+) actors, (\d+) pixels drawn, picture [0-9a-f]+, read back (\w+)', text, re.M)
    end = re.search(r'^native: end: (\d+) game frames handed, (\d+) shown .* (\d+) not shown$', text, re.M)
    served = re.search(r'^serve: (\d+) frames reached', text, re.M)
    if not first:
        bad.append('no first frame')
    else:
        if int(first.group(3)) == 0 or int(first.group(4)) == 0:
            bad.append('nothing of the game drawn (%s actors, %s pixels)' % (first.group(3), first.group(4)))
        if first.group(5) != 'equal':
            bad.append('read back %s' % first.group(5))
    if not end:
        bad.append('no end line')
    else:
        handed, shown, lost = int(end.group(1)), int(end.group(2)), int(end.group(3))
        if handed == 0 or shown != handed or lost:
            bad.append('%d frames handed, %d shown, %d not shown' % (handed, shown, lost))
        if served and int(served.group(1)) != handed:
            bad.append('serve reached %s frames, %d handed to the renderer' % (served.group(1), handed))
    lost = re.search(r'^serve: snapshot .*, lost (\d+) KB', text, re.M)
    if lost and int(lost.group(1)):
        bad.append('the snapshot lost %s KB at load (something of this process sits on guest addresses; plant NATIVE_PLANT=early on the A40)' % lost.group(1))
    if not served:
        bad.append('the game did not serve (no "serve: N frames reached")')
    asked = re.search(r'^serve: (\d+) frames of ', text, re.M)
    if served and not asked:
        bad.append('no line with the frames asked for')
    elif served and int(served.group(1)) != int(asked.group(1)):
        bad.append('stopped after %s of %s frames' % (served.group(1), asked.group(1)))
    stop = re.search(r'^serve: the stay of frames .*', text, re.M)
    if stop:
        bad.append(stop.group(0)[:200])
    posix = re.search(r'^serve posix: (\d+) import entries to Linux \((.*?)\), (\d+) calls, (\d+) locks stuck', text, re.M)
    if not posix:
        bad.append('kernel32 not on Linux (no "serve posix" line: SERVE_POSIX=0 or an older build)')
    elif int(posix.group(4)):
        bad.append('%s critical sections stuck over 1 s (see "posix: critical section" lines)' % posix.group(4))
    targets = re.search(r'^serve translated targets by calls \((?P<count>\d+)\):\n((?:  +\d+\. .*\n?)*)', text, re.M)
    if targets:
        count = int(targets.group('count'))
        calls = re.search(r'^serve calls through the call table: (\d+) translated, (\d+) ours', text, re.M)
        if not calls or int(calls.group(2)) == 0:
            bad.append('the profile counted no calls')
        print('NATIVE profile: %d exe targets' % count)
        if count:
            bad.append('%d translated targets in the frame' % count)
        stubs = [m.group(1) for m in re.finditer(r'\d+\. (060[0-3][0-9A-F]{4}) ', targets.group(2))]
        if stubs:
            bad.append('Win32 imports still answered by the oracle: %s (name them: NATIVE_STUBS=%s)' % (', '.join(stubs), ','.join(stubs)))
    elif profiled:
        bad.append('no list of translated targets in a profiled run')
    return bad


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    try:
        text = open(sys.argv[1], encoding='utf-8', errors='replace').read()
    except OSError as e:
        print('NATIVE INFRA: %s' % e)
        return 2
    bad = verdict(text, '--profile' in sys.argv)
    print('NATIVE ' + ('PASS' if not bad else 'FAIL: ' + '; '.join(bad)))
    if '--expect-fail' in sys.argv:
        print('NATIVE PLANT ' + ('CAUGHT' if bad else 'MISSED'))
        return 0 if bad else 1
    return 0 if not bad else 1


if __name__ == '__main__':
    sys.exit(main())
