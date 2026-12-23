"""m3_check.py - plan M3: verdict of one m3_input.sh run of m3_scenario.txt (RUN/boot.txt). Input only: every step of the way is an SDL event.
  python3 m3_check.py boot.txt            'M3 PASS ...' / 'M3 FAIL ...', exit 0 / 1
PASS needs (the meter lines of input_script_linux.cpp between the scenario's marks):
  input only     no autostart (no 'test: linked driver'); the mission reached (state 13) and a player unit
  menus          every menu mark passed; back at the main menu (state 5) after 'pause menu' / 'confirm'
  speed          'slow down' lowers the speed by >= 3, 'speed up' raises it by >= 2 from the lowest speed in its window (the Zero answers the throttle slowly)
  rudder         'rudder left' and 'rudder right' turn the heading by >= 2 degrees each
  DirectInput    the keys held were in the game's keyboard state (W 11, S 1F, A 1E, D 20) and the fire button in its mouse state
  pause          the mission clock stands still while the pause menu (Escape) is open
  pad            the virtual controller is connected and its right trigger was seen pressed
  all events     every pushed event taken by the game's input layer (it also takes SDL's own, e.g. the pad arriving), none dropped; no fault; the script ended the run (QUIT code 0)
G64_INPUT_PLANT=drop runs drop every key event: the check must FAIL (m3_input.sh M3_PLANT=1 reports CAUGHT / MISSED)."""
import re
import sys

BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop')
M = re.compile(r'INPUT meter( \(step\))? t ([\d.]+) state (-?\d+) clock (-?[\d.]+) unit (\w+) pos \S+ \S+ alt (-?\d+) heading (-?[\d.]+) speed ([\d.]+) shells \d+ events (\d+) pushed (\d+) dropped (\d+) focus \w+ di kb (\d+)/\d+(?: \[([^\]]*)\])? mouse (\d+)/\d+.* pad(.*)$')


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


def verdict(text):
    why, facts = [], []
    marks = parse(text)
    if 'test: linked driver' in text: why.append('autostart was on (G64_TEST): not input only')
    if 'INPUT state 13 reached' not in text: why.append('the mission was not reached by input')
    if 'INPUT unit there' not in text: why.append('no player unit')
    def delta(name, field, before):
        a, b = last_step(marks.get(before, [])), last_step(marks.get(name, []))
        return None if not a or not b else b[field] - a[field]
    order = list(marks)
    def prev(name):
        i = order.index(name) if name in order else -1
        return order[i - 1] if i > 0 else None
    for name, want in (('slow down', -3), ('speed up', 2)):
        rows = marks.get(name, [])   # speed up: the rise from the lowest speed in its window (the Zero still slows from the S before it)
        d = (delta(name, 'speed', prev(name)) if name == 'slow down' else (rows[-1]['speed'] - min(r['speed'] for r in rows))) if rows else None
        facts.append(f'{name} {d:+.1f}' if d is not None else f'{name} ?')
        if d is None or (d > want if want < 0 else d < want): why.append(f'{name}: speed change {d}')
    for name in ('rudder left', 'rudder right'):
        d = delta(name, 'heading', prev(name)) if name in marks else None
        if d is not None: d = (d + 180) % 360 - 180
        facts.append(f'{name} {d:+.1f} deg' if d is not None else f'{name} ?')
        if d is None or abs(d) < 2: why.append(f'{name}: heading change {d}')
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
