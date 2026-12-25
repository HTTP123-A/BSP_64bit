# layout_input_linux.py OUT.txt quick|six - G64_INPUT script (keys only, so it works at every resolution and language) that walks the unit selection
# pages and, on every page, moves the selection down to the last row and back up: every scroll place of the list and both help texts are seen by
# the game's own layout line (order_of_battle layout ...), read by layout_judge.py. Marks: <mission>_UNITS (as opened), _LAST (last row), _TOP (back up).
import sys
out, what = sys.argv[1:3]; o = ['# written by layout_input_linux.py ' + what, 'state 5 120', 'w 6', 'mark main', 'key Return', 'w 5', 'move -3000 -3000 1', 'key Return', 'w 7']
def keys(k, n, w=0.7):
    for _ in range(n): o.extend(['key ' + k, 'w %.2f' % w])
def page(m, rows, moves):
    k, n = moves; keys(k, n)
    o.extend(['mark %s_brief' % m, 'key Return', 'w 6', 'key Return', 'w 6', 'mark %s_UNITS' % m, 'key Return', 'w 6'])
    keys('Down', rows - 1, 0.35); o.extend(['mark %s_LAST' % m, 'w 3'])
    keys('Up', rows - 1, 0.35); o.extend(['mark %s_TOP' % m, 'w 3', 'mark %s_back' % m])
    for _ in range(3): o.extend(['key Escape', 'w 4'])
page('IJN20', 18, ('Up', 10)); page('IJN19', 25, ('Up', 1))
if what == 'six':
    page('IJN26', 22, ('Down', 7)); o.extend(['mark jc_back', 'key Escape', 'w 5', 'key Down', 'w 1.2', 'key Return', 'w 7'])
    page('USN19', 12, ('Up', 1)); page('USN03', 10, ('Up', 20)); page('BSM03', 1, ('Up', 6))
o.extend(['mark done', 'w 1', 'end']); open(out, 'w', newline='\n').write('\n'.join(o) + '\n')
print(len(o), 'lines, waits %.0f s' % sum(float(x[2:]) for x in o if x.startswith('w ')))
