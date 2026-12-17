# wraps_gen.py R - on the Linux host, before make: writes clean/wrap/<name>.cpp for every wrap unit of linux_sources.txt, the same text
# port.py build writes on Windows (port.wrap_text) but from g++'s preprocessor (the flags F of linux_sim.mk, R = the oracle folder, plus the
# module's include folders). The words __fastcall/__thiscall/... stay (-DBSP_KEEP_CC): port.entries() finds the entries by them.
# A wrap is written only when its text changes (make rebuilds only those). Exit 1 when a module does not preprocess.
import os, re, subprocess, sys, concurrent.futures as cf
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(H); sys.path.insert(0, C)
import port
R = sys.argv[1]
mk = open('linux_sim.mk').read()
F = re.search(r'^F=(.*)$', mk, re.M)[1].replace('$(R)', R).split()
names = [l.strip()[5:-4] for l in open('linux_sources.txt') if l.startswith('wrap/')]
def one(name):
    m = port.MOD[name]
    r = subprocess.run(['g++', '-E', '-DBSP_KEEP_CC'] + F + ['-Iclean/gen_src/' + x for x in m['inc']] + ['clean/gen_src/' + m['src']], capture_output=True)
    if r.returncode or not r.stdout: return name, 0, r.stderr.decode('latin1')[-600:]
    s, E = port.wrap_text(name, r.stdout.decode('latin1'), 'gen_src/' + m['src'])
    w = os.path.join(C, 'wrap', name + '.cpp'); os.makedirs(os.path.dirname(w), exist_ok=True)
    if not os.path.exists(w) or open(w, encoding='latin1').read() != s: open(w, 'w', encoding='latin1', newline='\n').write(s)
    return name, len(E), ''
bad = 0
with cf.ThreadPoolExecutor(8) as p:
    for name, n, e in p.map(one, names):
        if e: bad += 1; print('wraps_gen: %s FAILED\n%s' % (name, e))
print('wraps_gen: %d wraps, %d failed' % (len(names), bad))
sys.exit(1 if bad else 0)
