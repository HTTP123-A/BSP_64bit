"""m5_check.py - linux_m5 (plan M5): the verdict of one hidden mission run of bsp_boot_rows with the linked test driver (m5_mission.sh -> RUN/boot.txt).
  python3 m5_check.py boot.txt [--play 300] [--frames 4000]        prints 'M5 PASS ...' or 'M5 FAIL ...', exit 0 / 1
  python3 m5_check.py boot.txt --plant                              the check must FAIL on planted faults made from that same (passing) log: CAUGHT / MISSED
PASS = the mission loaded (state 13), a MISSION RESULT line with >= PLAY s game time and >= FRAMES frames, the player's unit alive in >= 50 % of the
frames, no guest fault / unhandled / STOP / import without shim, and the run ended by the test (QUIT: code 0, end of the test)."""
import re
import sys

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop')


def verdict(text, play=300.0, frames=4000):
    why = []
    if 'MISSION loaded: id' not in text:
        why.append('no mission loaded')
    m = re.search(r'MISSION RESULT (\S+): (\d+) s game time in (\d+) s real, (\d+) frames.*?entities now (\d+), most (\d+), player unit alive in (\d+) %', text)
    if not m:
        why.append('no MISSION RESULT')
        facts = ''
    else:
        mid, gt, real, fr, ents, most, alive = m.group(1), float(m.group(2)), m.group(3), int(m.group(4)), m.group(5), m.group(6), int(m.group(7))
        facts = f'{mid}: {gt:.0f} s game time in {real} s real, {fr} frames, entities {ents} (most {most}), player alive {alive} %'
        if gt < play:
            why.append(f'game time {gt:.0f} < {play:.0f}')
        if fr < frames:
            why.append(f'frames {fr} < {frames}')
        if alive < 50:
            why.append(f'player alive {alive} %')
    bad = [l for l in text.splitlines() if BAD.search(l)]
    if bad:
        why.append(f'{len(bad)} fault lines, first: {bad[0].strip()[:120]}')
    if 'QUIT: code 0, end of the test' not in text:
        why.append('not ended by the test')
    return (not why), facts, why


def main():
    a = sys.argv[1:]
    if not a:
        print(__doc__)
        return 2
    text = open(a[0], encoding='utf-8', errors='replace').read()
    play = float(a[a.index('--play') + 1]) if '--play' in a else 300.0
    frames = int(a[a.index('--frames') + 1]) if '--frames' in a else 4000
    if '--plant' in a:
        ok, _, _ = verdict(text, play, frames)
        if not ok:
            print('M5 PLANT: the base log does not pass, nothing to plant on')
            return 1
        plants = {
            'no result (mission stopped early)': '\n'.join(l for l in text.splitlines() if 'MISSION RESULT' not in l),
            'game time short': re.sub(r'(MISSION RESULT \S+: )\d+( s game time)', r'\g<1>120\2', text),
            'guest fault': text + '\n[  1.0 t1] guest fault at 0059A2C0: read of 00000008\n',
            'not loaded': text.replace('MISSION loaded: id', 'MISSION load: id'),
            'no clean end': text.replace('QUIT: code 0, end of the test', 'QUIT: code 3, limit'),
        }
        missed = [k for k, t in plants.items() if verdict(t, play, frames)[0]]
        print('M5 PLANT ' + ('CAUGHT (all %d planted faults fail the check)' % len(plants) if not missed else 'MISSED: ' + ', '.join(missed)))
        return 0 if not missed else 1
    ok, facts, why = verdict(text, play, frames)
    print(('M5 PASS ' if ok else 'M5 FAIL ') + facts + ('' if ok else ' | ' + '; '.join(why)))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
