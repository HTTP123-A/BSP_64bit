#!/bin/bash
# make_trap_rt.sh (16.12, fault-sim agent 3): OUR copy of autocpp_ora's rt headers with guest accessors that refuse the judge's own writable memory, and
# core.a (the lifted exe) rebuilt with them into ~/bsp_ci/agents/faultsim/trap/. autocpp_ora itself is only read.
# Why: the judge is linked low (0x70000000, small code model: everything must stay below 2 GB), so a wild exe pointer can land in the judge's .data/.bss/heap
# (died rows 009C31A0, 00708D20, 009C7300). With these accessors an exe access in [__data_start, LOW) or [LOW+LOWN, 0xC0000000) calls fs_wild(): it logs the
# address once per process and the access then faults at 0xFFFFF000 (a guest fault: "exe faults at address FFFFF000"). Armed only when the judge sets
# fs_trap_n1/n2 (ORA_TRAP_HOST=1, o4fs7+); unarmed it costs one compare per access.
set -e; A=$HOME/bsp_ci/agents/autocpp_ora; T=$HOME/bsp_ci/agents/faultsim/trap; J=${1:-10}; mkdir -p $T/o
rm -rf $T/rt.new; cp -r $A/rt $T/rt.new; cp -r $A/rt_gcc $T/ 2>/dev/null || true
python3 - $T/rt.new/x32lift.h <<'PY'
import sys; p = sys.argv[1]; s = open(p).read()
old = 'static inline u8&  m8 (u32 a) { return *(u8*) (X32_GB + a); }'
assert old in s
new = ('extern "C" { extern unsigned fs_trap_lo1, fs_trap_n1, fs_trap_lo2, fs_trap_n2; unsigned char* fs_wild(unsigned a); }\n'
       'static inline u8* x32_gp(u32 a) { if (__builtin_expect((u32)(a - fs_trap_lo1) < fs_trap_n1 || (u32)(a - fs_trap_lo2) < fs_trap_n2, 0)) return fs_wild(a); return X32_GB + a; }   // faultsim trap copy\n'
       'static inline u8&  m8 (u32 a) { return *(u8*) x32_gp(a); }')
s = s.replace(old, new)
for t in ['u16', 'u32', 'u64', 'float', 'double']:
    import re
    s = re.sub(r'(static inline %s&\s*m\w+\s*\(u32 a\) \{ return \*\(%s\*\)\s*)\(X32_GB \+ a\);' % (t, t), r'\1x32_gp(a);', s)
open(p, 'w').write(s); print('trap accessors:', s.count('x32_gp(a)'))
PY
rm -rf $T/rt; mv $T/rt.new $T/rt
F="-std=c++20 -I$T/rt -I$T/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie"
ls $A/gen/*.cpp | nice -n 19 xargs -P $J -I{} sh -c "o=$T/o/\$(basename {} .cpp).o; [ -f \$o ] && [ \$o -nt $T/rt/x32lift.h ] && exit 0; g++ $F -O1 -c {} -o \$o || echo BAD {}"
rm -f $T/core.a; ar crs $T/core.a $T/o/*.o; echo "trap core.a: $(ls $T/o/*.o | wc -l) objects"
