# own\crt.cpp against the translated C library: bash clean/tests/crt.sh ROUNDS SEED   (LINK=1 = build the test first; it waits while the runtime is being compiled)
cd "$(dirname "$0")/../.."; if [ -n "$LINK" ]; then for k in 1 2 3 4 5 6 7 8 9; do python -B clean/tests/run_crt.py | tail -4 | tee clean/obj/t/crt_link.txt; grep -q ^linked clean/obj/t/crt_link.txt && break; sleep 12; done; fi
bad=0; for cw in 007F 027F; do ./clean/obj/t/crttest.exe "${EXE:-C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe}" $1 $2 $cw > clean/obj/t/crt_$cw.txt 2>&1 || bad=1; grep -v "^OPEN\|\] \(image\|imports\|clean\|guest thr\)" clean/obj/t/crt_$cw.txt | cut -c1-420 | head -60; done
echo "crt.sh: $([ $bad = 0 ] && echo ok || echo FAIL)"; exit $bad
