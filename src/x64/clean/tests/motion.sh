# own\motion.cpp against the translation: bash tests/motion.sh ROUNDS SEED   (LINK=1 = build the test first). Four runs: x87 at 24 and 53 bits with the exe's heel
# (must be equal in every bit), then the ships with HEEL2 (only the torque may differ)
cd "$(dirname "$0")/.."; [ -z "$LINK" ] || python tests/run_motion.py | tail -8 || exit 1
I='C:/BSP/BSP_Source/config/game/bsp_ultra.ini'; sed 's/^model *=.*/model=0/' "$I" > obj/t/heel0.ini; W="$(cygpath -w "$PWD/obj/t/heel0.ini")"; T=./clean/obj/t/motiontest.exe; X="${EXE:-C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe}"; cd ..; bad=0
for cw in 007F 027F; do G64_INI="$W" $T "$X" $1 $2 $cw > clean/obj/t/motion.log || bad=1; grep -v "^OPEN\|^\[.*\(import\|image\|shipphys\|settings\|guest thread\|clean C\)" clean/obj/t/motion.log; done
HEEL2=1 G64_INI="$(cygpath -w "$I")" $T "$X" $1 $2 007F > clean/obj/t/motion.log || bad=1; grep "ships:\|allowed\|DIFF\|STOP" clean/obj/t/motion.log; echo "motion.sh: $([ $bad = 0 ] && echo ok || echo FAIL)"; exit $bad
