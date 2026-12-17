"""a40_compare.py A40_RUN_DIR LENOVO_RUN_DIR - logic comparison of an A40 flight with a Lenovo flight of the same train and steps.
Wine/DXVK - LOGIC ONLY: no fps, no pictures. Compares the gate's base checks (start-file exit, STOP, guest faults, K3, K2_DEAD_CALL),
mission lines, Lua/engine error lines and the set of called functions in calls.txt (count_calls '*'). Prints one verdict line per check."""
import re, sys
def rd(p):
    try: return open(p, encoding='utf-8', errors='replace').read()
    except OSError: return ''
def facts(d):
    g, pr, en = rd(d + '/guest64.log'), rd(d + '/probe.txt'), rd(d + '/engine.log')
    m = re.findall(r'exit code of the start file (-?\d+)', pr); k3 = re.findall(r'K3: .*?(\d+) bypass', g)
    calls = {}
    for l in rd(d + '/calls.txt').splitlines():
        p = l.split()
        if len(p) == 2 and p[1].isdigit(): calls[p[0]] = int(p[1])
    return dict(exit=m[-1] if m else None, stop=len(re.findall(r'STOP', g)), faults=g.count('guest fault'), k3=k3[-1] if k3 else None,
                dead=g.count('K2_DEAD_CALL'), start='MISSION start IJN12' in g or bool(re.search(r'MISSION start \w+', g)), loaded='MISSION loaded' in g,
                played=len(re.findall(r'MISSION played', g)), exit_real='MISSION real exit' in g, quit0='QUIT: ExitProcess(0)' in g,
                luaerr=len(re.findall(r'(?i)lua.*error|error.*\.lua', g + en)), engerr=len(re.findall(r'(?i)error', en)),
                called={a for a, n in calls.items() if n > 0}, ncalls=len(calls))
a, b = facts(sys.argv[1]), facts(sys.argv[2])
print('A40 vs Lenovo (Wine/DXVK - logic only)')
for k in ('exit', 'stop', 'faults', 'k3', 'dead', 'start', 'loaded', 'played', 'exit_real', 'quit0', 'luaerr', 'engerr', 'ncalls'):
    print('%-10s A40 %-8s Lenovo %-8s %s' % (k, a[k], b[k], 'same' if a[k] == b[k] else 'DIFF'))
oa, ob = a['called'], b['called']
print('called functions: A40 %d, Lenovo %d, both %d, only A40 %d, only Lenovo %d (overlap %.1f%% of the Lenovo set)' % (len(oa), len(ob), len(oa & ob), len(oa - ob), len(ob - oa), 100.0 * len(oa & ob) / max(1, len(ob))))
ok = a['exit'] == '0' and a['stop'] == 0 and a['faults'] == 0 and a['k3'] == '0' and a['dead'] == 0
print('VERDICT base checks on A40: %s' % ('PASS' if ok else 'FAIL'))
