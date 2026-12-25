# layout_steps_windows.py OUT.txt quick|six|modern - the walk of layout_input_linux.py as steps of hidden_run.ps1 (posted keys only; longer rests for a picture every few seconds)
import sys
out, what = sys.argv[1:3]; o = ['w:8', 'key:13', 'w:5', 'move:-5000:-5000', 'key:13', 'w:8']
def keys(k, n, w): o.extend(x for _ in range(n) for x in ('key:%d' % k, 'w:%.2f' % w))
def page(rows, k, n, leave=True):
    keys(k, n, .7); o.extend(['key:13', 'w:7', 'key:13', 'w:7', 'key:13', 'w:9'])
    if not leave: return
    keys(40, rows - 1, .4); o.append('w:8'); keys(38, rows - 1, .4); o.append('w:8'); keys(27, 3, 4)
if what == 'modern':
    page(18, 38, 10, False); keys(40, 11, .6); keys(39, 40, .5); o.append('w:8')
else:
    page(18, 38, 10); page(25, 38, 1)
    if what == 'six': page(22, 40, 7); o.extend(['key:27', 'w:5', 'key:40', 'w:1.2', 'key:13', 'w:7']); page(12, 38, 1); page(10, 38, 20); page(1, 38, 6)
o.append('done'); open(out, 'w', newline='\r\n').write('\n'.join(o) + '\n')
print(len(o), 'steps, waits %.0f s' % sum(float(x[2:]) for x in o if x.startswith('w:')))
