"""state_reset.py KEY... --why TEXT : take rows out of big's out/gate_state.tsv, so the next gate judges them fresh (no 'the same as the previous build' for them).
KEY = VA (U3 row, 0072E6D0) or cap:VA (U5 capture row). The file is copied to out/gate_state.reset_<time> first; out/gate_state_resets.log gets one line per key (time, key, the line, why).
22.12 (B20.0): cap:0072E6D0 'diff' was written by the gate whose release it stopped (the U5 step put every row into the state); the row has a body of ours now.
   python -B state_reset.py cap:0072E6D0 --why "..."      python -B state_reset.py selftest"""
import re, subprocess, sys, time

def drop(text, keys):
    """(kept text, dropped lines)"""
    keep, gone = [], []
    for l in text.splitlines(True):
        (gone if l.split('\t')[0] in keys else keep).append(l)
    return ''.join(keep), gone

def selftest():
    t = 'cap:0072E6D0\tdiff\tg_2da0fc9c3\tx\n0072E6D0\tequal\tg_a\tx\ncap:00481640\tnobody\tg_b\tx\n'
    k, g = drop(t, {'cap:0072E6D0'})
    assert g == ['cap:0072E6D0\tdiff\tg_2da0fc9c3\tx\n'] and '0072E6D0\tequal' in k and 'cap:00481640' in k, 'only the named key goes'
    assert drop(t, {'0072E6D0'})[0].count('0072E6D0') == 1, 'a U3 key leaves the capture key of the same address'
    print('state_reset ok: 2 plants'); return 0

if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['selftest']: sys.exit(selftest())
    if '--why' not in a: print(__doc__); sys.exit(2)
    i = a.index('--why'); why = ' '.join(a[i + 1:]).strip(); keys = a[:i]
    if not why or not keys or not all(re.fullmatch(r'(?:cap:)?[0-9A-F]{8}', k) for k in keys): print(__doc__); sys.exit(2)
    sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
    import lua_static_prove; ssh = lua_static_prove.ssh                   # the gate's host and ssh (BSP_BIG / bsp_big.env / "big")
    R = '~/bsp_ci/agents/faultsim/out'; stamp = time.strftime('%Y%m%d_%H%M%S')
    py = ("import sys; keys=set(sys.argv[1].split(',')); why=sys.argv[2]; t=open('gate_state.tsv').read(); keep=[]; gone=[]\n"
          "for l in t.splitlines(True): (gone if l.split(chr(9))[0] in keys else keep).append(l)\n"
          "open('gate_state.tsv','w').write(''.join(keep)); log=open('gate_state_resets.log','a')\n"
          "[log.write('%s\\t%s\\t%s\\t%s\\n' % (sys.argv[3], l.split(chr(9))[0], l.strip().replace(chr(9), ' '), why)) for l in gone]; print('dropped', len(gone), ''.join(gone).strip())")
    r = ssh('cd %s && cp gate_state.tsv gate_state.reset_%s && python3 -c "%s" %s %s %s' % (R, stamp, py.replace('"', '\\"'), ','.join(keys), "'" + why.replace("'", '') + "'", stamp))
    print(r.stdout.strip() or r.stderr.strip()); sys.exit(r.returncode)
