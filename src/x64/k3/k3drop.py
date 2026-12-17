# k3drop.py [k3/exclude.txt] : take addresses out of K3 again (the gate logged K3_BYPASS for them: the dispatcher runs another function there, e.g. boot/hooks.cpp "mark").
# Sites callVia<R>(k3_A, 0xA, ...) -> call<R>(0xA, ...) (and the Registers/Float forms), the thunk line beside the row is removed, k3_direct.h/.cpp lose A.
import os, re, sys, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); C = W + '/clean'; os.chdir(W)
drop = {l.strip().upper() for l in open(sys.argv[1] if len(sys.argv) > 1 else 'k3/exclude.txt') if l.strip()}
back = {'callVia': 'call', 'callRegistersVia': 'callRegisters', 'callFloatVia': 'callFloat', 'callFloatRegistersVia': 'callFloatRegisters'}
alt = '|'.join(sorted(drop))
site = re.compile(r'\b(callVia|callRegistersVia|callFloatVia|callFloatRegistersVia)(<[^;()]*?>)?\(k3_(%s), ' % alt)
thunk = re.compile(r'^extern "C" (?:const x32::Fn k3a_(?:%s) = .*?; extern "C" )?void k3_(%s)\(x32::Cpu& c\) \{.*// K3 direct target.*\r?\n' % (alt, alt), re.M)   # batch 5+: k3a_A = adapter; k3_A calls it
files = subprocess.run(['git', 'grep', '-l', '-E', 'k3_(%s)' % alt, '--', 'clean/own'], capture_output=True, text=True).stdout.split()
ns = nt = 0
for f in files:
    if f.endswith(('k3_direct.h', 'k3_direct.cpp')): continue
    t = open(f, encoding='latin1', newline='').read()
    u, a = site.subn(lambda m: '%s%s(' % (back[m[1]], m[2] or ''), t); u, b = thunk.subn('', u); ns += a; nt += b
    if u != t: open(f, 'w', encoding='latin1', newline='').write(u)
for f in ('clean/own/shared/k3_direct.h', 'clean/own/shared/k3_direct.cpp'):
    t = open(f, encoding='latin1', newline='').read()
    t = re.sub(r'^void k3_(%s)\(x32::Cpu& c\);(?: extern const x32::Fn k3a_\1;)?\r?\n' % alt, '', t, flags=re.M); t = re.sub(r'^    \{[^,\n]+, &k3a_(%s)\},\r?\n' % alt, '', t, flags=re.M)
    open(f, 'w', encoding='latin1', newline='').write(t)
wt = 'clean/own/shared/k3_wrap.tsv'                                       # batch 5: wrap targets (port.py writes their k3a_ into the wrap module)
if os.path.exists(wt):
    t = open(wt, encoding='latin1', newline='').read(); open(wt, 'w', encoding='latin1', newline='').write(re.sub(r'^(?:%s)\t.*\r?\n' % alt, '', t, flags=re.M))
left = subprocess.run(['git', 'grep', '-c', '-E', 'k3_(%s)' % alt, '--', 'clean/own'], capture_output=True, text=True).stdout.strip()
print('dropped %d addresses: %d sites back to call<>, %d thunks removed; left: %s' % (len(drop), ns, nt, left or 'none'))
print('files', ' '.join(files))
