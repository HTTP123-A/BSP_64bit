# test_swap_path.py - swap.py's readable-file path forms all normalise to the own/-relative form, and a missing file is refused.
#   python -B tools/build/test_swap_path.py   (exit 0 = ok)
import os, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swap_path
root = tempfile.mkdtemp(); own = os.path.join(root, 'src', 'x64', 'clean', 'own', 'menu'); os.makedirs(own)
open(os.path.join(own, 'x.cpp'), 'w').close()
bad = []
for form in ['menu/x.cpp', 'own/menu/x.cpp', 'src/x64/clean/own/menu/x.cpp', 'menu\\x.cpp', 'own\\menu\\x.cpp', './menu/x.cpp', '"own/menu/x.cpp"',
             os.path.join(root, 'src', 'x64', 'clean', 'own', 'menu', 'x.cpp'), os.path.join(root, 'src', 'x64', 'clean', 'own', 'menu', 'x.cpp').replace('\\', '/')]:
    try: got = swap_path.normalize(form, root)
    except ValueError as e: got = 'ERR ' + str(e)
    if got != 'menu/x.cpp': bad.append((form, got))
for form in ['menu/missing.cpp', 'own/menu/missing.cpp', '../x.cpp', os.path.join(root, 'elsewhere.cpp'), 'own/own/menu/x.cpp']:
    try: got = swap_path.normalize(form, root); bad.append((form, 'accepted as ' + got))
    except ValueError: pass
print('bad forms: %s' % bad if bad else 'all path forms ok, missing/outside refused')
sys.exit(1 if bad else 0)
