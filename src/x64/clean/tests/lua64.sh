# own\lua64.cpp against the translated Lua: bash clean/tests/lua64.sh CW JOB...   (jobs: python lua64_jobs.py clean\obj\t\luajobs N SEED; LINK=1 = build the test first)
cd "$(dirname "$0")/../.."; if [ -n "$LINK" ]; then for k in 1 2 3 4 5 6 7 8 9; do python -B clean/tests/run_lua64.py | tail -8 | tee clean/obj/t/lua_link.txt; grep -q ^linked clean/obj/t/lua_link.txt && break; sleep 8; done; fi
export MEMCAP_MB=${MEMCAP_MB:-1024}   # hard cap of the process (Job object, set by the test itself; without it the test does not start)
cw=$1; shift; bad=0; for j in "$@"; do rm -f clean/obj/t/lua_$j.txt; timeout 150 ./clean/obj/t/lua64test.exe "${EXE:-C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe}" $cw clean/obj/t/luajobs/$j.job > clean/obj/t/lua_$j.txt 2>&1 || bad=1; grep -a -v "^OPEN\|\] \(image\|imports\|clean\|guest thr\)\|^x64 Lua\|^lua64test" clean/obj/t/lua_$j.txt | cut -c1-520 | head -${HEAD:-12}; done
echo "lua64.sh $cw: $([ $bad = 0 ] && echo ok || echo FAIL)"; exit $bad
