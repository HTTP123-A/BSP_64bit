# grade_keys.py - flight check of the mod keys (B20.51): every key the flight pressed in a ship must have done its job.
#   python -B tools/keys/grade_keys.py GUEST64_LOG [--need 5,6,G,T] [--selftest]
# Lines (own/weapons/parts/weapon_groups.cpp): 5 -> "weapon groups: key 275 ->", 6 -> "weapon groups: key 276 ->", G -> "weapon groups: G ->",
# T -> "target pick:", B -> "shell kinds: B ->" (only a ship with artillery). Missing line = the key did nothing (the B20.51 bug: a Controls row
# that the saved profile did not name stayed unbound, and the row's empty slots replaced the action's built-in key).
# Last line: "keys: PASS 5=2 6=1 G=1 T=2" or "keys: FAIL ... (no line for T)"; exit 0 / 1.
import re, sys
LINES = {'5': r'weapon groups: key 275 ->', '6': r'weapon groups: key 276 ->', 'G': r'weapon groups: G ->', 'T': r'target pick: ', 'B': r'shell kinds: B ->'}

def grade(text, need):
    n = {k: len(re.findall(LINES[k], text)) for k in LINES}
    miss = [k for k in need if not n[k]]
    seen = ' '.join('%s=%d' % (k, n[k]) for k in LINES if k in need or n[k])
    return (not miss), 'keys: %s %s%s' % ('FAIL' if miss else 'PASS', seen, ' (no line for %s)' % ', '.join(miss) if miss else '')

def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    need = '5,6,G,T'
    for a in sys.argv[1:]:
        if a.startswith('--need='): need = a.split('=', 1)[1]
    need = [k for k in need.split(',') if k]
    if '--selftest' in sys.argv:
        good = '[ 1.0 t1] weapon groups: key 275 -> group 6, type 970\n[ 2.0 t1] weapon groups: key 276 -> group 7, type 973\n' \
               '[ 3.0 t1] weapon groups: G -> group 6, type 972\n[ 4.0 t1] target pick: X -> 00000000\n'
        ok, _ = grade(good, need)
        bad, _ = grade(good.replace('target pick', 'target peek'), need)          # plant: T did nothing
        if not ok or bad: sys.exit('grade_keys: FAIL selftest (good %s, plant without T %s)' % (ok, bad))
        if not args: print('grade_keys: selftest ok (1 plant caught)'); return
    if not args: sys.exit('usage: grade_keys.py GUEST64_LOG [--need=5,6,G,T] [--selftest]')
    ok, line = grade(open(args[0], encoding='latin1').read(), need)
    print(line)
    sys.exit(0 if ok else 1)

if __name__ == '__main__':
    main()
