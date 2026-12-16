#!/bin/bash
# make_core_gen.sh DIR [JOBS] (16.12 fault-sim agent 4): OUR oracle core.a from a CURRENT lifter gen (e.g. C:\BSP\g2e_wt\out\gen as gen_g2e.tar in DIR),
# version-tagged by DIR name (core_<tree><rev>_<date>). The 14.12 fn_ora/autocpp_ora core.a stays untouched for A/B.
# The judge needs TK(addr) (budget + current block, rt/x32lift.h) at every function head (after REGS_) and every label, as the oracle gen of 14.12 has them:
# the current lifter writes plain gen (the game's), so they are added here (same rule: 150 REGS_ + 701 labels in g_110 -> 851 TK in both).
# TRAP=1: compile with our trap rt (faultsim/trap/rt) into core_trap.a as well.
set -e; D=$1; J=${2:-10}; A=$HOME/bsp_ci/agents/autocpp_ora; T=$HOME/bsp_ci/agents/faultsim/trap; cd $D; [ -d gen ] || tar xf gen_g2e.tar
mkdir -p gen_tk o; python3 - <<'PY'
import os, re
n = 0
for f in sorted(os.listdir('gen')):
    if not f.endswith('.cpp'): continue
    s = open('gen/' + f, encoding='latin1').read().split('\n'); o = []; cur = None
    for l in s:
        m = re.match(r'(?:static )?void [fb]_([0-9A-F]{8})\(Cpu& c', l)
        if m: cur = m.group(1)
        if l.strip() == 'REGS_' and cur: l = l + ' TK(0x%su);' % cur; n += 1
        else:
            m = re.match(r'^L_([0-9A-F]{8}):;\s*$', l)
            if m: l = 'L_%s:; TK(0x%su);' % (m.group(1), m.group(1)); n += 1
        o.append(l)
    open('gen_tk/' + f, 'w', encoding='latin1', newline='\n').write('\n'.join(o))
print('TK added:', n)
PY
# 16.12 (Linux host, frame 239): the lifter puts the functions a run asked for later (gen_more.py) into g_900.cpp more_table[]; the game's rt.cpp looks there
# first, the oracle rt (autocpp_ora/rt.cpp) only in exe_table[] -> x32::find missed e.g. f_00973D10 (vtable target). Merge more_table into exe_table (more wins).
python3 - <<'PY'
import re, os
t = open('gen_tk/g_table.cpp', encoding='latin1').read()
if '// faultsim: more_table merged' not in t:
    m9 = open('gen_tk/g_900.cpp', encoding='latin1').read(); i = m9.index('extern const Entry more_table[] = {'); j = m9.index('};', i)
    more = re.findall(r'\{0x([0-9A-F]{8})u, (f_[0-9A-F]{8}|b_[0-9A-F]{8}|[\w:]+), &(s_[0-9A-F]{8})\}', m9[i:j])
    a = t.index('extern const Entry exe_table[] = {'); b = t.index('};', a); body = t[a:b]
    rows = re.findall(r'\{0x([0-9A-F]{8})u, ([\w:]+), &(\w+)\}', body); E = {int(v, 16): (v, f, s) for v, f, s in rows}; n0 = len(E)
    for v, f, s in more: E[int(v, 16)] = (v, f, s)
    decl = ''.join('void %s(Cpu&); extern Fn %s;\n' % (f, s) for v, f, s in more if f.startswith(('f_', 'b_')))
    new = 'extern const Entry exe_table[] = {\n' + ''.join('{0x%su, %s, &%s},\n' % E[k] for k in sorted(E))
    tail = t[b:]; tail = re.sub(r'extern const u32 exe_table_n = \d+;', 'extern const u32 exe_table_n = %d;' % len(E), tail, 1)
    head = t[:a]; k = head.index('namespace x32 {') + len('namespace x32 {\n'); head = head[:k] + '// faultsim: more_table merged (%d entries, %d new)\n' % (len(more), len(E) - n0) + decl + head[k:]
    open('gen_tk/g_table.cpp', 'w', encoding='latin1', newline='\n').write(head + new + tail); rm = [x for x in ('o/g_table.o', 'ot/g_table.o') if os.path.exists(x)]; [os.remove(x) for x in rm]
    print('more_table merged: %d entries, %d new in exe_table (%d -> %d)' % (len(more), len(E) - n0, n0, len(E)))
PY
F="-std=c++20 -I$A/rt -I$A/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie"
ls gen_tk/*.cpp | nice -n 19 xargs -P $J -I{} sh -c "o=o/\$(basename {} .cpp).o; [ -f \$o ] && exit 0; g++ $F -O1 -c {} -o \$o || echo BAD {}"
rm -f core.a; ar crs core.a o/*.o; echo "core.a: $(ls o/*.o | wc -l) objects"
if [ "${TRAP:-0}" = 1 ]; then mkdir -p ot; FT="${F/-I$A\/rt /-I$T/rt }"; ls gen_tk/*.cpp | nice -n 19 xargs -P $J -I{} sh -c "o=ot/\$(basename {} .cpp).o; [ -f \$o ] && exit 0; g++ $FT -O1 -c {} -o \$o || echo BAD {}"; rm -f core_trap.a; ar crs core_trap.a ot/*.o; echo "core_trap.a: $(ls ot/*.o | wc -l)"; fi
