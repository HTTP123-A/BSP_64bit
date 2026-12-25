"""test_mouse_steps.py - review4: mouse_steps.py must not say that the steering self-test passed on a machine where it cannot run (no Windows).
  python -B tools/win4060/test_mouse_steps.py      exit 0 = holds"""
import os, subprocess, sys, types
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); import mouse_steps as M
bad = []
M.os = types.SimpleNamespace(name='posix')
if M.steering() == '': bad.append('steering() without Windows says passed')
if os.name != 'nt':
    o = subprocess.run([sys.executable, '-B', HERE + '/mouse_steps.py'], capture_output=True, text=True).stdout
    if 'self-test ok' in o or 'NOT RUN' not in o: bad.append('the line says: ' + o.strip()[-120:])
print('test_mouse_steps: ' + ('FAIL ' + '; '.join(bad) if bad else 'PASS')); sys.exit(1 if bad else 0)
