"""m3_check.py - plan M3: verdict of one m3_input.sh run of m3_scenario.txt (RUN/boot.txt). Input only: every step of the way is an SDL event.
  python3 m3_check.py boot.txt            'M3 PASS ...' / 'M3 FAIL ...', exit 0 / 1
PASS needs (the meter lines of input_script_linux.cpp between the scenario's marks):
  input only     no autostart (no 'test: linked driver'); the mission reached (state 13) and a player unit
  menus          every menu mark passed; back at the main menu (state 5) after 'pause menu' / 'confirm'
  speed          'slow down' lowers the speed by >= 3 from the highest speed of its window, 'speed up' raises it by >= 2 from the lowest one (the Zero
                 answers the throttle slowly: what the step before left over is not counted against the key)
  rudder         'rudder left' turns left, 'rudder right' turns right: >= 4 degrees from the furthest heading to the other side in its window (the plane
                 still swings on from the step before), AND at the end of the window, the key still down, it still turns that way at >= 4 degrees a second
                 (a swing of its own dies out; see TURN / RATE)
  DirectInput    the keys held were in the game's keyboard state (W 11, S 1F, A 1E, D 20) and the fire button in its mouse state
  pause          the mission clock stands still while the pause menu (Escape) is open
  pad            the virtual controller is connected and its right trigger was seen pressed
  all events     every pushed event taken by the game's input layer (it also takes SDL's own, e.g. the pad arriving), none dropped; no fault; the script ended the run (QUIT code 0)
G64_INPUT_PLANT=drop runs drop every key event: the check must FAIL (m3_input.sh M3_PLANT=1 reports CAUGHT / MISSED)."""
import re
import sys

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop')
M = re.compile(r'INPUT meter( \(step\))? t ([\d.]+) state (-?\d+) clock (-?[\d.]+) unit (\w+) pos \S+ \S+ alt (-?\d+) heading (-?[\d.]+) speed ([\d.]+) shells \d+ events (\d+) pushed (\d+) dropped (\d+) focus \w+ di kb (\d+)/\d+(?: \[([^\]]*)\])? mouse (\d+)/\d+.* pad(.*)$')

# rudder limits, from real flights (tests/m3_judge/flights, 24.12). With the key: 7.6 .. 12.3 degrees from the extreme (right), 7 .. 11 degrees a second at the end.
# Without it: a bank left over turns the plane by up to 1.5 degrees a second either way, a released rudder swings back by at most 3.2 degrees at 1.9 a second,
# and after A alone the heading runs on 16.5 degrees to the LEFT in the 'rudder right' window: the old rule (2 degrees, either way) took that for D.
TURN, RATE = 4.0, 4.0


def parse(text):
    marks, cur = {}, None
    for line in text.splitlines():
        m = re.search(r'INPUT mark (.*)', line)
        if m:
            cur = m.group(1).split(':')[0].strip(); marks.setdefault(cur, []); continue
        m = M.search(line)
        if m and cur is not None:
            marks[cur].append(dict(step=bool(m.group(1)), t=float(m.group(2)), state=int(m.group(3)), clock=float(m.group(4)), unit=m.group(5), heading=float(m.group(7)),
                                   speed=float(m.group(8)), events=int(m.group(9)), pushed=int(m.group(10)), dropped=int(m.group(11)), kb=int(m.group(12)), keys=(m.group(13) or '').split(),
                                   mouse=int(m.group(14)), pad=m.group(15)))
    return marks


def last_step(rows):
    s = [r for r in rows if r['step']]
    return s[-1] if s else None


def turn(before, rows, sign):
    """(degrees turned to the sign's side (+1 right, -1 left) from the furthest heading to the other side, degrees a second over the last >= 0.5 s)"""
    rows = ([before] if before else []) + rows
    if len(rows) < 2: return None
    x = [0.0]
    for a, b in zip(rows, rows[1:]): x.append(x[-1] + sign * ((b['heading'] - a['heading'] + 180) % 360 - 180))   # unwrapped: + = to the key's side
    k = max([i for i, r in enumerate(rows) if rows[-1]['t'] - r['t'] >= 0.5], default=0)
    return x[-1] - min(x), (x[-1] - x[k]) / max(rows[-1]['t'] - rows[k]['t'], 0.1)


def verdict(text):
    why, facts = [], []
    marks = parse(text)
    if 'test: linked driver' in text: why.append('autostart was on (G64_TEST): not input only')
    if 'INPUT state 13 reached' not in text: why.append('the mission was not reached by input')
    if 'INPUT unit there' not in text: why.append('no player unit')
    order = list(marks)
    def prev(name):
        i = order.index(name) if name in order else -1
        return order[i - 1] if i > 0 else None
    for name, want in (('slow down', -3), ('speed up', 2)):
        rows = marks.get(name, [])   # from the extreme of the window: the Zero still slows from the S before 'speed up', and may still gain speed when S comes
        first = last_step(marks.get(prev(name), []))
        speeds = [r['speed'] for r in ([first] if first else []) + rows]
        d = (speeds[-1] - (max(speeds) if want < 0 else min(speeds))) if rows else None
        facts.append(f'{name} {d:+.1f}' if d is not None else f'{name} ?')
        if d is None or (d > want if want < 0 else d < want): why.append(f'{name}: ' + ('no speed' if d is None else f'speed change {d:+.1f}, want {want:+d}'))
    for name, sign in (('rudder left', -1), ('rudder right', 1)):
        got = turn(last_step(marks.get(prev(name), [])), marks[name], sign) if marks.get(name) else None
        if got is None: facts.append(f'{name} ?'); why.append(f'{name}: no heading'); continue
        facts.append(f'{name} {sign * got[0]:+.1f} deg')
        side = 'left' if sign < 0 else 'right'
        if got[0] < TURN: why.append(f'{name}: turned {got[0]:.1f} deg to the {side}, want {TURN:g}')
        if got[1] < RATE: why.append(f'{name}: {got[1]:.1f} deg/s to the {side} at the end of the window, want {RATE:g} (a leftover swing, or a dead rudder)')
    for name, key in (('slow down', '1F'), ('speed up', '11'), ('rudder left', '1E'), ('rudder right', '20')):
        if not any(key in r['keys'] and r['kb'] > 0 for r in marks.get(name, [])): why.append(f'{name}: DIK {key} never in the game\'s keyboard state')
    if not any(r['mouse'] > 0 for r in marks.get('fire', [])): why.append('fire: the button never in the game\'s mouse state')
    rows = [r for r in marks.get('pause menu', []) if r['state'] == 13]
    if not any(b['t'] - a['t'] > 0.8 and abs(b['clock'] - a['clock']) < 0.05 for a, b in zip(rows, rows[1:])): why.append('pause menu: the mission clock never stood still')
    pad = marks.get('pad', [])
    if not pad or all(' none' == r['pad'][:5] for r in pad): why.append('pad: not connected')
    elif not any(re.search(r'rt (\d+)', r['pad']) and int(re.search(r'rt (\d+)', r['pad']).group(1)) > 200 for r in pad): why.append('pad: right trigger never seen pressed')
    end = last_step(marks.get('back at the main menu', []))
    if not end or end['state'] != 5: why.append('not back at the main menu')
    else:
        facts.append(f"{end['pushed']} events pushed, {end['events']} taken, {end['dropped']} dropped")
        if end['dropped'] or end['events'] < end['pushed']: why.append(f"events: pushed {end['pushed']} taken {end['events']} dropped {end['dropped']}")
    bad = [l for l in text.splitlines() if BAD.search(l)]
    if bad: why.append(f'{len(bad)} fault lines: {bad[0].strip()[:100]}')
    if 'QUIT: code 0, end of the input script' not in text: why.append('the script did not end the run')
    return not why, facts, why


def main():
    if len(sys.argv) < 2:
        print(__doc__); return 2
    ok, facts, why = verdict(open(sys.argv[1], encoding='utf-8', errors='replace').read())
    print(('M3 PASS ' if ok else 'M3 FAIL ') + ', '.join(facts) + ('' if ok else ' | ' + '; '.join(why)))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
