# cov_build.sh BUILD [JOBS=14]: exe-side branch coverage for EVERY row the build's judge runs (the judge's |sides; grade.py: TESTED needs >= 90 %).
# Rows = "judge list" under the build's switches (sw.ini, else all=1); sources by aaa7's coverage_.sources (autocpp_gen; read only), written to builds/BUILD/cov,
# objects builds/BUILD/o_cov (build_judge.sh links them instead of autocpp_judge/o/cov). The RUDDER_LAG caves (00811890, 0122F203) keep no coverage copy:
# their copy would be the old translation (push ADDR; ret made a return), see heapguard/rudder_fix.cpp.
cd ~/bsp_ci/agents/faultsim/builds/$1 || exit 2; J=${2:-14}; A=$HOME/bsp_ci/agents/autocpp_ora; SW=sw.ini; [ -f $SW ] || SW=sw_all.txt; [ -f $SW ] || echo all=1 > $SW
(B=$PWD; cd ~/bsp_ci/agents/faultsim && ORA_SWITCHES=$B/$SW $B/judge list 2>/dev/null) | cut -f1 | grep -E '^[0-9A-F]{8}$' | grep -v -e 00811890 -e 0122F203 > cov_rows.txt
rm -rf cov o_cov; mkdir -p o_cov
python3 - <<'PY'
import sys, os, types, shutil; AG = os.path.expanduser("~/bsp_ci/agents/autocpp_gen/T/agents/sub/autocpp/autocpp"); sys.path.insert(0, AG); sys.dont_write_bytecode = True
# 16.12: coverage_.py is READ from the autocpp_gen tree (another agent's, never written): its g_patch.cpp and its index cache come from our own folder covtool/
CT = os.path.expanduser("~/bsp_ci/agents/faultsim/covtool"); os.makedirs(CT, exist_ok=True)
if not os.path.exists(CT + "/g_patch.cpp"): shutil.copy(os.path.expanduser("~/bsp_ci/agents/autocpp_judge/ora_fs/g_patch.cpp"), CT + "/g_patch.cpp")   # the judge's own copy (make_fsjudge.py)
src = open(AG + "/coverage_.py").read().replace("CA=H+'/../obj/auto/gen_index2.pkl'", "CA=%r" % (CT + "/gen_index2.pkl")).replace("[H+'/../judge_src/gen/g_patch.cpp']", "[%r]" % (CT + "/g_patch.cpp"))
coverage_ = types.ModuleType("coverage_"); coverage_.__file__ = AG + "/coverage_.py"; exec(compile(src, AG + "/coverage_.py", "exec"), coverage_.__dict__)
V = [int(l, 16) for l in open('cov_rows.txt') if l.strip()]; os.makedirs('cov', exist_ok=True); d = coverage_.sources(V)
[open(k, 'w').write(v) for k, v in d.items()]; print('coverage copies: %d rows asked, %d files' % (len(V), len(d)))
PY
python3 ~/bsp_ci/agents/faultsim/builds/covcmp.py cov   # compare-guided boundary cases: fs_cmp() at every compare with a memory operand (judge ORA_CMP_EDGE)
F="-std=c++20 -I$A/rt -I$A/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fno-pie -O1"
ls cov/*.cpp | nice -n 19 xargs -P $J -I{} sh -c "python3 $HOME/bsp_ci/agents/faultsim/builds/ccwrap.py g++ $F -c {} -o o_cov/\$(basename {} .cpp).o || echo BAD {}"
echo "coverage objects: $(ls o_cov/*.o | wc -l) of $(ls cov/*.cpp | wc -l)"
