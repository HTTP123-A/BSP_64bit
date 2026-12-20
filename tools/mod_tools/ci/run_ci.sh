#!/usr/bin/env bash
# BSP CI offline (bậc U0, MOD\LO_TRINH_ENGINE_CPP_2026-12-07.md mục 3c) trên máy Ubuntu.
# Bản gốc: MOD\tools\ci\run_ci.sh (máy chính); MOD\tools\ci\run_ubuntu_ci.ps1 chép nó sang ~/bsp_ci/run_ci.sh rồi gọi.
#
#   ~/bsp_ci/run_ci.sh [--no-sync] [--only mmod,ocean,msl,classdb,bsptool,harness] [--setup-venv]
#
# Đồng bộ: máy chính đẩy ~/bsp_ci/incoming/src.tgz (+ samples.tgz) qua scp; bước sync giải nén vào ~/bsp_ci/src và
# ~/bsp_ci/samples (thay hẳn bản cũ). Build ở ~/bsp_ci/build (riêng thư viện biển build trong cây nguồn
# src/migrate/ocean/build/x64 để verify\match.py tìm thấy). Kết quả: ~/bsp_ci/out/report.md + out/logs/*.log.
# Chỉ ghi trong ~/bsp_ci. Không sudo, không tải gì từ mạng (trừ --setup-venv: pip vào ~/bsp_ci/venv, phải được cho phép).
set -u
CI="${BSP_CI:-$HOME/bsp_ci}"
SRC="$CI/src"; SAMPLES="$CI/samples"; B="$CI/build"; OUT="$CI/out"; LOGS="$OUT/logs"; VENV="$CI/venv"
SYNC=1; ONLY="mmod,ocean,msl,classdb,bsptool,harness,guns,collide,luasys,clang,native64_soak,native64_cmake"; SETUP_VENV=0   # bước ABI (abi) nằm trong phần msl
while [ $# -gt 0 ]; do
  case "$1" in
    --no-sync) SYNC=0 ;;
    --only) ONLY="$2"; shift ;;
    --setup-venv) SETUP_VENV=1 ;;
    *) echo "tham số lạ: $1"; exit 2 ;;
  esac
  shift
done
want() { case ",$ONLY," in *",$1,"*) return 0 ;; esac; return 1; }

rm -rf "$OUT"; mkdir -p "$OUT" "$LOGS" "$B"
T0=$(date +%s.%N)
ROWS="$OUT/.rows"; SKIPS="$OUT/.skips"; : > "$ROWS"; : > "$SKIPS"
NFAIL=0; NPASS=0; NSKIP=0

# step <phần> <bước> <lệnh...> : chạy lệnh (bash -c), ghi log riêng, đo thời gian, ghi 1 dòng bảng
step() {
  local sec="$1" name="$2"; shift 2
  local log="$LOGS/${sec}__$(echo "$name" | tr -c 'A-Za-z0-9_.-' '_').log"
  local t1 t2 rc
  t1=$(date +%s.%N)
  { echo "\$ $*"; echo; } > "$log"
  bash -c "$*" >> "$log" 2>&1; rc=$?
  t2=$(date +%s.%N)
  local dt; dt=$(awk -v a="$t1" -v b="$t2" 'BEGIN{printf "%.1f", b-a}')
  local note; note=$(grep -E '^(NOTE|RESULT):' "$log" | tail -1 | sed -E 's/^(NOTE|RESULT): *//' | tr '|' '/' | cut -c1-160)
  if [ $rc -eq 0 ]; then NPASS=$((NPASS+1)); echo "| $sec | $name | ĐẠT | ${dt} s | $note |" >> "$ROWS"
  else NFAIL=$((NFAIL+1)); echo "| $sec | $name | **LỖI** (rc $rc) | ${dt} s | $note — log \`logs/$(basename "$log")\` |" >> "$ROWS"
    echo "FAIL $sec/$name (rc $rc), log $log" >&2
  fi
  return $rc
}
skip() {   # skip <phần> <mục> <lý do>
  NSKIP=$((NSKIP+1)); echo "| $1 | $2 | $3 |" >> "$SKIPS"
}

# ------------------------------------------------------------------------------------------------ 0. đồng bộ
if [ $SYNC -eq 1 ]; then
  if [ -f "$CI/incoming/src.tgz" ]; then
    step sync "giải nén nguồn" "rm -rf '$CI/src.new' && mkdir -p '$CI/src.new' && tar -xzf '$CI/incoming/src.tgz' -C '$CI/src.new' \
      && rm -rf '$SRC' && mv '$CI/src.new' '$SRC' && mv -f '$CI/incoming/src.tgz' '$CI/incoming/last_src.tgz' \
      && echo \"NOTE: \$(find '$SRC' -type f | wc -l) file\""
  else
    skip sync "giải nén nguồn" "không có incoming/src.tgz mới: dùng nguồn đã có trong ~/bsp_ci/src"
  fi
  if [ -f "$CI/incoming/samples.tgz" ]; then
    step sync "giải nén mẫu" "rm -rf '$SAMPLES' && tar -xzf '$CI/incoming/samples.tgz' -C '$CI' \
      && mv -f '$CI/incoming/samples.tgz' '$CI/incoming/last_samples.tgz' && echo \"NOTE: \$(find '$SAMPLES' -type f | wc -l) file mẫu\""
  fi
fi
[ -d "$SRC" ] || { echo "không có nguồn ở $SRC (chạy từ máy chính: run_ubuntu_ci.ps1)"; exit 2; }

# ------------------------------------------------------------------------------------------------ môi trường
GCC="$(gcc --version | head -1)"; CMAKE="$(cmake --version 2>/dev/null | head -1)"
M32=0
if echo 'int main(){return 0;}' | g++ -m32 -x c++ - -o "$B/.m32test" >/dev/null 2>&1; then M32=1; fi
rm -f "$B/.m32test"
if command -v clang++ >/dev/null 2>&1; then CLANG="$(clang++ --version | head -1)"; else CLANG=""; fi
if [ $SETUP_VENV -eq 1 ]; then
  step env "tạo venv + pip" "python3 -m venv '$VENV' && '$VENV/bin/pip' install -q pytest unicorn capstone numpy \
    && echo \"NOTE: \$('$VENV/bin/pip' list 2>/dev/null | grep -iE '^(pytest|unicorn|capstone|numpy) ' | tr -s ' ' | paste -sd ',')\""
fi
# Python: ưu tiên ~/bsp_ci/venv (user tự cài), rồi $BSP_CI_PY, rồi python có sẵn trên máy (conda env, venv khác của user:
# CHỈ ĐỌC — không cài thêm, PYTHONDONTWRITEBYTECODE để không ghi .pyc vào đó), cuối cùng python3 hệ thống.
export PYTHONDONTWRITEBYTECODE=1
PY_CANDS=()
[ -x "$VENV/bin/python" ] && PY_CANDS+=("$VENV/bin/python")
[ -n "${BSP_CI_PY:-}" ] && PY_CANDS+=("$BSP_CI_PY")
for p in "$HOME"/miniconda3/envs/*/bin/python "$HOME"/dolacga_venv/bin/python; do [ -x "$p" ] && PY_CANDS+=("$p"); done
PY_CANDS+=(python3)
py_has() { local p="$1"; shift; "$p" -s -c "import importlib.util as u, sys; sys.exit(0 if all(u.find_spec(m) for m in sys.argv[1:]) else 1)" "$@" >/dev/null 2>&1; }
find_py() { for p in "${PY_CANDS[@]}"; do py_has "$p" "$@" && { echo "$p"; return 0; }; done; return 1; }
PY_OCEAN="$(find_py pytest unicorn numpy || true)"; PY_CLASSDB="$(find_py pytest || true)"; PY_HARNESS="$(find_py unicorn || true)"
PY=python3
has_py() { py_has "$PY" "$1"; }
PYVER="$("$PY" --version 2>&1)"
PY_SCAN=""
for p in "${PY_CANDS[@]}"; do
  PY_SCAN+="${PY_SCAN:+; }\`${p/#$HOME/~}\`: $(for m in pytest unicorn capstone numpy; do py_has "$p" $m && printf '%s ' $m; done)"
done

CXX="g++ -std=c++17 -O2"
W="-Wall -Wno-unused -Wno-misleading-indentation"

# ------------------------------------------------------------------------------------------------ 1. mmodlib / mmodtool
if want mmod; then
  M="$SRC/migrate/mmod"; O="$B/mmod"; MS="$SAMPLES/mmod"
  rm -rf "$O"; mkdir -p "$O"
  if step mmod "build x64 (mmodlib, mmodtool, mmodtest)" "cd '$O' && $CXX $W -c '$M/mmod.cpp' -o mmod.o && ar rcs libmmod.a mmod.o \
      && $CXX $W '$M/mmodtool.cpp' libmmod.a -o mmodtool -pthread && $CXX $W '$M/mmodtest.cpp' libmmod.a -o mmodtest"; then
    step mmod "roundtrip mẫu (tree + typed byte-exact)" "cd '$O' && ./mmodtool roundtrip '$MS' --report roundtrip.md --threads 8 2>&1 | tee rt.txt \
      && grep -q 'mismatches 0' rt.txt && grep -q 'typed codec failures: 0' rt.txt && echo \"RESULT: \$(head -1 rt.txt)\""
    step mmod "mmodtest (API sửa)" "cd '$O' && ./mmodtest '$MS'/* && echo \"RESULT: \$(ls '$MS' | wc -l) file, all passed\""
    step mmod "check (validator)" "cd '$O' && ./mmodtool check '$MS' > check.txt 2>&1; rc=\$?; tail -3 check.txt; echo \"RESULT: \$(grep -E 'files, ' check.txt | tail -1)\"; exit \$rc"
    cp "$O/roundtrip.md" "$OUT/mmod_roundtrip.md" 2>/dev/null
  fi
  if [ $M32 -eq 1 ]; then
    step mmod "build x86 (-m32) + roundtrip" "mkdir -p '$O/x86' && cd '$O/x86' && $CXX -m32 $W '$M/mmodtool.cpp' '$M/mmod.cpp' -o mmodtool -pthread \
      && ./mmodtool roundtrip '$MS' | tee rt.txt && grep -q 'mismatches 0' rt.txt"
  else
    skip mmod "build x86 (-m32)" "máy không có multilib (thiếu libgcc/libstdc++ 32-bit; cài g++-multilib cần sudo)"
  fi
  skip mmod "roundtrip toàn bộ 1716 model" "không chép thư mục game sang Ubuntu; chỉ $(ls "$MS" 2>/dev/null | wc -l) mẫu trong ~/bsp_ci/samples/mmod (toàn bộ: build.ps1 -Test trên Windows)"
fi

# ------------------------------------------------------------------------------------------------ 2. thư viện biển
if want ocean; then
  R="$SRC/migrate/ocean"; O="$R/build/x64"; CF="$CXX -Wall -fPIC -ffp-contract=off -I$R/include"
  rm -rf "$O"; mkdir -p "$O"
  # -ffp-contract=off: không gộp FMA (tương đương /fp:precise của MSVC), bắt buộc để khớp làm tròn từng phép của x87
  if step ocean "build x64 (lib .a/.so, ocean_cli, shadow_selftest, codex_cli)" "cd '$O' \
      && for f in ocean_scalar ocean_sse2 ocean_foam \$( [ -f '$R/src/ocean_host.cpp' ] && echo ocean_host ); do $CF -c '$R/src/'\$f.cpp -o \$f.o || exit 1; done \
      && $CF -mavx2 -mfma -c '$R/src/ocean_avx2.cpp' -o ocean_avx2.o \
      && ar rcs libbspocean_s.a *.o \
      && g++ -shared -o libbspocean.so *.o \
      && $CF '$R/tools/ocean_cli.cpp' libbspocean_s.a -o ocean_cli \
      && $CF '$R/tools/shadow_selftest.cpp' libbspocean_s.a -o shadow_selftest \
      && $CXX -Wall -ffp-contract=off -I'$SRC/agents/codex/ocean_fft/cpp' '$R/tools/codex_cli.cpp' '$SRC/agents/codex/ocean_fft/cpp/ocean.cpp' -o codex_cli \
      && rm -f *.o && echo \"NOTE: libbspocean.so xuất \$(nm -D libbspocean.so | grep -c ' T bspo_') hàm C bspo_*\""; then
    step ocean "shadow_selftest (ghi log + dump)" "d=\$(mktemp -d '$B/shadow.XXXX') && '$O/shadow_selftest' \"\$d\" && ls -la \"\$d\" && rm -rf \"\$d\""
    if [ -n "$PY_OCEAN" ]; then
      if [ -f "$SAMPLES/bsp_vanilla.exe" ]; then
        step ocean "verify pytest (Unicorn chạy byte exe vs lib x64)" "cd '$R/verify' && BSP_VANILLA_EXE='$SAMPLES/bsp_vanilla.exe' \
          '$PY_OCEAN' -m pytest -q -rs -p no:cacheprovider --deselect test_host.py::test_pack_matches_exe_real_spectrum --deselect test_host.py::test_pack_mutation_caught --deselect test_host.py::test_pack_matches_exe_random_spectrum 2>&1 | tee pytest.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(tail -1 pytest.txt)\"; exit \$rc"
      else
        skip ocean "verify pytest" "thiếu ~/bsp_ci/samples/bsp_vanilla.exe (bản exe tham chiếu cho Unicorn)"
      fi
    else
      skip ocean "verify pytest (Unicorn vs lib)" "bỏ qua: thiếu gói — không python nào trên máy có đủ pytest+unicorn+numpy (chờ user tạo ~/bsp_ci/venv)"
    fi
  fi
  if [ $M32 -eq 1 ]; then
    step ocean "build x86 (-m32) ocean_cli" "mkdir -p '$R/build/x86' && cd '$R/build/x86' && $CF -m32 -msse2 -mfpmath=sse '$R/tools/ocean_cli.cpp' '$R/src/ocean_scalar.cpp' '$R/src/ocean_sse2.cpp' '$R/src/ocean_foam.cpp' -o ocean_cli"
  else
    skip ocean "build x86 (lib x86, ocean_cli x86)" "máy không có multilib -m32; match.py tự tắt so sánh x86 khi không có build/x86"
  fi
  skip ocean "ocean_bench (mã exe chạy native)" "chỉ Windows x86: nạp exe vào 0xB00000 trong tiến trình Win32 (VirtualAlloc, /BASE cố định)"
  skip ocean "foam_gpu_check + test_hlsl_matches_cpu" "D3D11 + d3dcompiler (WARP/GPU): chỉ Windows"
  skip ocean "test_host: test_pack_matches_exe_{real,random}_spectrum, test_pack_mutation_caught" "phụ thuộc Windows: dump ocean_shadow_1.bin của laptop + exe game trong thư mục Steam (đường dẫn tuyệt đối trong test_host.py; không sửa nguồn session khác)"
  skip ocean "bspocean.dll (/LD)" "trên Linux thay bằng libbspocean.so (cùng hàm C bspo_*), ctypes dùng .so"
fi

# ------------------------------------------------------------------------------------------------ 3. native/src/shared (MSL)
if want msl; then
  SH="$SRC/native/src/shared"; T="$SRC/native/test/msl"; O="$B/msl"
  rm -rf "$O"; mkdir -p "$O"
  step msl "header tự đứng (-Wall -Wextra)" "for h in r4_ipc.h msl_core.h msl_step.h msl_dryhost.h msl_luahost.h msl_stepglue.h; do \
      echo \"#include \\\"\$h\\\"\" | $CXX -Wall -Wextra -Werror -I'$SH' -fsyntax-only -x c++ - || exit 1; done; echo 'NOTE: 6 header, 0 cảnh báo'"
  if step msl "build msl_fuzz" "cd '$O' && $CXX -Wall -Wextra -I'$SH' '$T/msl_fuzz.cpp' -o msl_fuzz"; then
    step msl "msl_fuzz 2000 → msl_ref.py (msl_core vs Lua chép tay)" "cd '$O' && ./msl_fuzz 2000 | python3 '$T/msl_ref.py' | tee ref.txt; rc=\${PIPESTATUS[1]}; echo \"RESULT: \$(head -1 ref.txt)\"; exit \$rc"
  fi
  # ABI 32/64: các header IPC portable có static_assert cỡ/offset; x64 kiểm ở đây, x86 cần -m32 (Legacy32_ ở ultra\features là Windows)
  OI="$SRC/migrate/ocean/include"
  step abi "static_assert IPC x64 (r4_ipc, msl_core, ocean_ipc, bsp_ocean_shadow)" "for h in '$SH/r4_ipc.h' '$SH/msl_core.h' '$OI/ocean_ipc.h' '$OI/bsp_ocean_shadow.h'; do \
      echo \"#include \\\"\$h\\\"\" | $CXX -I'$SH' -I'$OI' -fsyntax-only -x c++ - || exit 1; done; echo 'NOTE: 4 header, static_assert đúng ở x64'"
  if [ $M32 -eq 1 ]; then
    step abi "static_assert IPC x86 (-m32)" "for h in '$SH/r4_ipc.h' '$SH/msl_core.h' '$OI/ocean_ipc.h' '$OI/bsp_ocean_shadow.h'; do \
      echo \"#include \\\"\$h\\\"\" | $CXX -m32 -I'$SH' -I'$OI' -fsyntax-only -x c++ - || exit 1; done; echo 'NOTE: 4 header, static_assert đúng ở x86 (CHƯA THỬ trên máy này trước 08/12)'"
    step abi "msl_fuzz -m32: cỡ struct 32 = 64" "cd '$O' && $CXX -m32 -I'$SH' '$T/msl_fuzz.cpp' -o msl_fuzz32 \
      && a=\$(./msl_fuzz32 1 | head -1 | sed 's/, pointer.*//') && b=\$(./msl_fuzz 1 | head -1 | sed 's/, pointer.*//') && echo \"\$a\" && [ \"\$a\" = \"\$b\" ] && echo \"RESULT: \$a\""
  else
    skip abi "ABI 32-bit (static_assert IPC x86, Legacy32_)" "**KHÔNG kiểm được ABI 32-bit**: máy không có multilib -m32. Chỉ kiểm x64; static_assert x86 (gồm Legacy32_ trong ultra) chỉ được kiểm khi build Windows x86"
  fi
  if [ -e /usr/lib/x86_64-linux-gnu/liblua5.2.so.0 ]; then
    if step msl "build step_diff (liblua5.2 hệ thống)" "cd '$O' && $CXX -Wall -I'$SH' '$T/step/step_diff.cpp' -l:liblua5.2.so.0 -o step_diff \
        && cp '$T/stage/smartweapons.lua' '$T/step/step_world.lua' '$T/step/mutate.sh' ."; then
      step msl "step_diff 50 seed x 600 tick (msl_step vs smartweapons.lua thật)" "cd '$O' && ./step_diff smartweapons.lua step_world.lua 50 600 | tee sd.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(grep 'C++ vs Lua' sd.txt)\"; exit \$rc"
      step msl "step_diff --control shadow" "cd '$O' && ./step_diff --control shadow '$T/stage/smartweapons.lua' step_world.lua | tee c1.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(grep MslStepCheck c1.txt | sed 's/^ *//')\"; exit \$rc"
      step msl "step_diff --control native" "cd '$O' && ./step_diff --control native '$T/stage_native/smartweapons.lua' step_world.lua | tee c2.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(grep MslStepCheck c2.txt | sed 's/^ *//')\"; exit \$rc"
      # mốc MSL2_PLAN_2026-12-07.md: 18 đột biến, 13 bị bắt (5 lọt là đã biết) -> ít hơn 13 = hồi quy
      step msl "mutate.sh (đột biến Lua phải bị bắt, mốc >= 13/18)" "cd '$O' && bash mutate.sh | tee mut.txt; n=\$(sed -nE 's/^caught ([0-9]+) of ([0-9]+)/\\1/p' mut.txt); \
        echo \"RESULT: \$(tail -1 mut.txt) (mốc 13; lọt: \$(grep -c '^MISSED' mut.txt))\"; [ -n \"\$n\" ] && [ \"\$n\" -ge 13 ]"
    fi
  else
    skip msl "step_diff / mutate" "không có /usr/lib/x86_64-linux-gnu/liblua5.2.so.0"
  fi
  skip msl "msl_bridge_test" "Windows x86: API Lua giả ở địa chỉ exe + hook.cpp/luabridge (__fastcall, user32), build_bridge_test.ps1"
  skip msl "native/test/ocean/ocean_glue_test" "Windows x86: hook byte exe (windows.h, VirtualProtect, _vsnprintf_s)"
fi

# ------------------------------------------------------------------------------------------------ 4. classdb (Codex)
if want classdb; then
  C="$SRC/agents/codex/classdb"
  if [ -n "$PY_CLASSDB" ]; then
    step classdb "pytest (parse bảng class mẫu, build, round trip)" "cd '$C' && '$PY_CLASSDB' -m pytest -q -p no:cacheprovider 2>&1 | tee pytest.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(tail -1 pytest.txt)\"; exit \$rc"
  else
    skip classdb "pytest" "bỏ qua: thiếu gói — không python nào trên máy có pytest (chạy smoke tương đương bằng python3)"
    step classdb "smoke không pytest (parse + build + round trip)" "cd '$C' && '$PY' -c \"
from pathlib import Path
from classdb import build
from lua51_data import parse_file
from regen_check import round_trip
S = Path('samples'); files = sorted(S.rglob('*.lua'))
assert files and all(parse_file(p).assignments for p in files)
db = build(S); n = sum(db['counts'].values())
rt = [round_trip(S / 'classtables' / m / (k + '.lua'))[1] for m in ('arcade', 'realistic') for k in ('deviceclasses', 'bulletclasses')]
assert all(x > 0 for x in rt)
print('RESULT: %d file lua, %d bản ghi, round trip %s' % (len(files), n, rt))
\""
  fi
fi

# ------------------------------------------------------------------------------------------------ 4b. bsptool (MOD\tools\bsptool)
if want bsptool; then
  BT="$SRC/tools/bsptool"
  if [ ! -d "$BT/tests" ]; then
    skip bsptool "pytest" "không có nguồn tools/bsptool trong ~/bsp_ci/src (đẩy lại bằng run_ubuntu_ci.ps1)"
  elif [ -n "$PY_CLASSDB" ]; then
    # dùng parser Codex ở src/agents/codex/classdb (cùng gói nguồn); test chạy trên thư mục tạm của pytest, không cần game
    step bsptool "pytest (install/uninstall/ini/verify, classdb fix, new-plane, clone)" "cd '$BT' && rm -rf '$B/bsptool_tmp' && '$PY_CLASSDB' -m pytest -q -rs -p no:cacheprovider --basetemp '$B/bsptool_tmp' 2>&1 | tee pytest.txt; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(tail -1 pytest.txt)\"; exit \$rc"
  else
    skip bsptool "pytest" "bỏ qua: thiếu gói — không python nào trên máy có pytest"
  fi
  skip bsptool "LuaCheck thật (test_luacheck_blocks)" "Windows: LuaCheck.cs qua PowerShell Add-Type; trên Linux các test khác dùng stub chấp nhận mọi file (tests/conftest.py)"
  skip bsptool "đích main/laptop thật" "Windows: thư mục game, tasklist, lap.ps1/ssh laptop; pytest chỉ dùng đích local:<thư mục tạm>"
fi

# ------------------------------------------------------------------------------------------------ 4c. harness Unicorn vật lý (M5)
if want harness; then
  H="$SRC/migrate/harness"
  if [ ! -f "$H/run_harness.py" ]; then
    skip harness "build + fuzz" "không có nguồn migrate/harness trong ~/bsp_ci/src (đẩy lại bằng run_ubuntu_ci.ps1)"
  elif step harness "build bản C++ tham chiếu (libbsp_phys_ref.so, -ffp-contract=off)" "CXX=g++ bash '$H/build.sh'"; then
    # golden: đầu vào + đầu ra exe do Unicorn PC24 ghi trên máy chính; ở đây chỉ cần python3 + ctypes
    for g in "$H"/golden/*.jsonl.gz; do
      [ -f "$g" ] || continue
      step harness "C++ gcc ↔ đầu ra exe đã ghi ($(basename "$g"))" "cd '$H' && PYTHONDONTWRITEBYTECODE=1 python3 -s run_harness.py --check-golden '$g' --lib '$H/build/libbsp_phys_ref.so'"
    done
    if [ -z "$PY_HARNESS" ]; then
      skip harness "fuzz exe (Unicorn, PC24) ↔ C++ + đột biến opcode" "bỏ qua: thiếu gói — không python nào trên máy có unicorn (chờ ~/bsp_ci/venv)"
    elif [ ! -f "$SAMPLES/bsp_vanilla.exe" ]; then
      skip harness "fuzz exe ↔ C++" "thiếu ~/bsp_ci/samples/bsp_vanilla.exe"
    else
      # 200k mẫu mỗi ca; đột biến dùng 400 mẫu khớp đầu tiên (cần capstone, không có thì bỏ phần đột biến)
      step harness "fuzz exe (Unicorn, PC24) ↔ C++ 200k mẫu/ca + đột biến opcode" "cd '$H' && BSP_VANILLA_EXE='$SAMPLES/bsp_vanilla.exe' PYTHONDONTWRITEBYTECODE=1         '$PY_HARNESS' -s run_harness.py --n 200000 --mutate --mut-n 400 --report '$OUT/harness.md'"
    fi
  fi
fi

# ------------------------------------------------------------------------------------------------ 4d. guns B5 (guns-cpp)
if want guns; then
  G="$SRC/migrate/guns"
  if [ ! -f "$G/ci/run_guns_linux.sh" ]; then
    skip guns "fuzz guns" "không có nguồn migrate/guns trong ~/bsp_ci/src"
  elif [ -z "$PY_HARNESS" ]; then
    skip guns "fuzz guns (Unicorn PC24 ↔ C++)" "bỏ qua: thiếu gói — không python nào có unicorn"
  else
    # hồi quy nhẹ; fuzz lớn chạy riêng (nhiều SEED song song) ngoài CI
    step guns "18 hàm guns: Unicorn PC24 ↔ C++ (N=2000 SEED=1)" "PATH='$(dirname "$PY_HARNESS")':\$PATH BSP_VANILLA_EXE='$SAMPLES/bsp_vanilla.exe' bash '$G/ci/run_guns_linux.sh' 2000 1"
  fi
fi

# ------------------------------------------------------------------------------------------------ 4e. collide (collide-cpp)
if want collide; then
  if [ ! -f "$SRC/migrate/collide/tools/ci_fuzz.sh" ]; then
    skip collide "fuzz collide" "không có nguồn migrate/collide trong ~/bsp_ci/src"
  elif [ ! -x "$VENV/bin/python" ]; then
    skip collide "fuzz collide (dyn/near/dmg/handle)" "bỏ qua: chưa có ~/bsp_ci/venv (script dùng venv/bin/python)"
  else
    # hồi quy nhẹ; fuzz lớn chạy riêng bằng fuzz (--seed khác nhau mỗi máy)
    step collide "dyn/near/dmg/handle: Unicorn PC24 ↔ C++ (cỡ nhỏ)" "cd '$SRC/migrate' && BSP_VANILLA_EXE='$SAMPLES/bsp_vanilla.exe' bash collide/tools/ci_fuzz.sh --dyn 1000 --near 500 --dmg 20000 --seed 1 --jobs \$(nproc) 2>&1 | tee '$B/collide_ci.txt'; rc=\${PIPESTATUS[0]}; echo \"RESULT: \$(grep -E '^CI collide' '$B/collide_ci.txt' | tail -1)\"; exit \$rc"
  fi
fi

# ------------------------------------------------------------------------------------------------ 4f. luasys (lua-cpp B4 REPLACE 09/12)
if want luasys; then
  LS="$SRC/migrate/lua"
  if [ ! -f "$LS/test/ci_luasys.sh" ] || [ ! -f "$LS/stage/out_replace/smartweapons.lua" ]; then
    skip luasys "luasys REPLACE" "không có migrate/lua (test + stage/out_replace) trong ~/bsp_ci/src"
  else
    O="$B/luasys"
    if step luasys "build Lua 5.1.5 + vm64 + sys_diff/sys_diff_tick (gcc)" "bash '$LS/test/ci_luasys.sh' '$LS' '$O' build"; then
      step luasys "8 bộ C++ ↔ Lua qua shim thật của script stage (x64 + vm64 PC24)" "bash '$LS/test/ci_luasys.sh' '$LS' '$O' diff 10 800"
      step luasys "replace_test: 10 hệ x (Lua / C++ / =false / lỗi → về Lua), script thật đầy đủ" "bash '$LS/test/ci_luasys.sh' '$LS' '$O' replace"
    fi
  fi
fi
# ------------------------------------------------------------------------------------------------ 5. clang (khi có)
if want clang; then
  if [ -n "$CLANG" ]; then
    O="$B/clang"; rm -rf "$O"; mkdir -p "$O"
    M="$SRC/migrate/mmod"; R="$SRC/migrate/ocean"; SH="$SRC/native/src/shared"; T="$SRC/native/test/msl"
    CC="clang++ -std=c++17 -O2"
    step clang "mmodtool + roundtrip mẫu" "cd '$O' && $CC -Wall -Wno-unused '$M/mmodtool.cpp' '$M/mmod.cpp' -o mmodtool -pthread \
      && ./mmodtool roundtrip '$SAMPLES/mmod' 2>&1 | tee rt.txt && grep -q 'mismatches 0' rt.txt && echo \"RESULT: \$(head -1 rt.txt)\""
    step clang "thư viện biển + shadow_selftest" "cd '$O' && $CC -Wall -ffp-contract=off -I'$R/include' -mavx2 -mfma -c '$R/src/ocean_avx2.cpp' -o avx2.o \
      && $CC -Wall -ffp-contract=off -I'$R/include' '$R/tools/shadow_selftest.cpp' '$R/src/ocean_scalar.cpp' '$R/src/ocean_sse2.cpp' '$R/src/ocean_foam.cpp' avx2.o -o shadow_selftest \
      && d=\$(mktemp -d) && ./shadow_selftest \"\$d\" && rm -rf \"\$d\""
    step clang "msl_fuzz 2000 → msl_ref.py" "cd '$O' && $CC -Wall -Wextra -I'$SH' '$T/msl_fuzz.cpp' -o msl_fuzz && ./msl_fuzz 2000 | python3 '$T/msl_ref.py' | tee ref.txt; rc=\${PIPESTATUS[1]}; echo \"RESULT: \$(head -1 ref.txt)\"; exit \$rc"
  else
    skip clang "build bằng clang" "máy chưa có clang++ (chờ user cài)"
  fi
fi
# ------------------------------------------------------------------------------------------------ 6. native64_soak (N12, 09/12)
# bsp_native64 lõi headless trên Linux (MOD\native64\linux): build g++ -O2 + ASan/UBSan, --selftest, soak ~10 phút
# (hai thế giới cùng seed so hash mỗi phút, bộ nhớ/fd, nạp lại 600 s). Dữ liệu: ~/bsp_ci/gamedata (scripts/universe/terrain
# + *.lua gốc của thư mục game, chép bằng run_ubuntu_ci.ps1 -GameData). Hash KHÔNG so với Windows (khác STL/libm, có chủ ý).
if want native64_soak; then
  NL="$SRC/native64/linux"; GD="${BSP_GAMEDATA:-$CI/gamedata}"; O="$B/native64"
  if [ ! -f "$NL/ci_native64.sh" ]; then
    skip native64_soak "native64 Linux" "không có native64/linux trong ~/bsp_ci/src"
  elif [ ! -f "$GD/scripts/fundamentals.lua" ]; then
    skip native64_soak "native64 Linux" "không có dữ liệu game ở $GD (chạy run_ubuntu_ci.ps1 -GameData)"
  else
    rm -rf "$O"; mkdir -p "$O"; sed -i 's/\r$//' "$NL"/*.sh "$NL"/*.supp 2>/dev/null   # CRLF tu Windows
    if step native64_soak "build g++ -O2 + ASan/UBSan (+clang khi có)" "bash '$NL/ci_native64.sh' build '$SRC' '$O'"; then
      step native64_soak "selftest (-O2, ASan)" "bash '$NL/ci_native64.sh' selftest '$SRC' '$O' '$GD'"
      step native64_soak "soak ~10 phút seed 7 reload 600 (-O2 = ASan hash, A==B)" "bash '$NL/ci_native64.sh' soak '$SRC' '$O' '$GD' ${BSP_N64_SOAK_MIN:-10} '$OUT/soak_linux.json'"
    fi
  fi
fi

# ------------------------------------------------------------------------------------------------ 7. native64_cmake (N12, 09/12)
# Ban build CMake cua native64 (native64/linux/CMakeLists.txt, cung nguon/co nhu build.sh) + so hash soak 600 s seed 7
# voi ban build.sh cua phan native64_soak (neu co). Phai bang nhau: CMake khong doi ket qua.
if want native64_cmake; then
  NL="$SRC/native64/linux"; GD="${BSP_GAMEDATA:-$CI/gamedata}"; O="$B/native64_cmake"
  if [ ! -f "$NL/CMakeLists.txt" ]; then
    skip native64_cmake "native64 CMake" "khong co native64/linux/CMakeLists.txt"
  elif ! command -v cmake >/dev/null; then
    skip native64_cmake "native64 CMake" "may khong co cmake"
  else
    rm -rf "$O"; mkdir -p "$O"; sed -i 's/\r$//' "$NL"/*.S 2>/dev/null
    if step native64_cmake "cmake configure + build Release" "cmake -S '$NL' -B '$O/b' -DCMAKE_BUILD_TYPE=Release > '$O/cfg.txt' 2>&1 && cmake --build '$O/b' -j\$(nproc) > '$O/build.txt' 2>&1; rc=\$?; grep -E 'error' '$O/build.txt' | head; echo \"RESULT: \$(ls '$O/b/bsp_native64' 2>/dev/null || echo 'khong co exe') (\$(cmake --version | head -1))\"; exit \$rc"; then
      if [ -f "$GD/scripts/fundamentals.lua" ]; then
        step native64_cmake "soak 600 s seed 7: hash CMake == build.sh" "cd '$O' && ./b/bsp_native64 --game '$GD' --soak 600 --seed 7 --reload 600 --soak-json cm.json > cm.txt 2>&1 || { tail -20 cm.txt; exit 1; };           h1=\$(sed -E 's/.*\"final_hash\":\"?([^\",}]*).*/\1/' cm.json); ref='$B/native64/bsp_native64';           if [ -x \"\$ref\" ]; then \"\$ref\" --game '$GD' --soak 600 --seed 7 --reload 600 --soak-json bs.json > bs.txt 2>&1; h2=\$(sed -E 's/.*\"final_hash\":\"?([^\",}]*).*/\1/' bs.json);             echo \"RESULT: cmake \$h1 / build.sh \$h2\"; [ \"\$h1\" = \"\$h2\" ]; else echo \"RESULT: cmake \$h1 (khong co ban build.sh de so)\"; fi"
      fi
      # GL backend (render_gl): only when CMake found EGL + GLESv2 and ~/bsp_ci/gamedata_render has models (Iowa45 + Essex)
      GR="${BSP_GAMEDATA_RENDER:-$CI/gamedata_render}"
      if [ ! -x "$O/b/bsp_native64_shot" ]; then
        skip native64_cmake "render_gl shot" "khong build render_gl (may thieu EGL/GLESv2 dev)"
      elif [ ! -f "$GR/models/ships/us/Iowa45.MMOD" ]; then
        skip native64_cmake "render_gl shot" "khong co $GR/models (chep tay: n12_models.tgz)"
      else
        step native64_cmake "render_gl headless EGL: Iowa45 + Essex -> PNG" "cd '$O' && ./b/bsp_native64_shot --game '$GR' --model models/ships/us/Iowa45.MMOD --model models/ships/us/Essex.mmod --shot '$OUT/n12_gl_shot.png' > shot.txt 2>&1; rc=\$?; grep -E 'RESULT|FATAL|failed' shot.txt | tail -3; exit \$rc"
      fi
    fi
  fi
fi

# ------------------------------------------------------------------------------------------------ report
T1=$(date +%s.%N); TOTAL=$(awk -v a="$T0" -v b="$T1" 'BEGIN{printf "%.0f", b-a}')
META="(không có ci_meta.txt)"; [ -f "$SRC/ci_meta.txt" ] && META="$(tr -d '\r' < "$SRC/ci_meta.txt" | paste -sd ';' | sed 's/;/; /g')"
VERDICT="ĐẠT"; [ $NFAIL -gt 0 ] && VERDICT="**LỖI ($NFAIL bước)**"
{
  echo "# CI Ubuntu (U0) — $(date '+%Y-%m-%d %H:%M:%S')"
  echo
  echo "Kết luận: $VERDICT — $NPASS bước đạt, $NFAIL lỗi, $NSKIP mục bỏ qua; tổng ${TOTAL} s."
  echo
  echo "- Máy: \`$(hostname)\`, $(nproc) nhân, $(. /etc/os-release; echo "$PRETTY_NAME")"
  echo "- Trình dịch: $GCC; clang: ${CLANG:-không có}; -m32: $([ $M32 -eq 1 ] && echo có || echo 'không (thiếu multilib)'); $CMAKE"
  echo "- Python (chỉ đọc, không cài gói): ocean verify dùng ${PY_OCEAN:-không có}; classdb pytest dùng ${PY_CLASSDB:-không có}; harness dùng ${PY_HARNESS:-không có}; script khác dùng $PY ($PYVER)"
  echo "- Gói có trong từng python: $PY_SCAN"
  [ $M32 -eq 1 ] || echo "- **Không kiểm được ABI 32-bit** (static_assert IPC x86 / Legacy32_): máy chưa có multilib -m32."
  echo "- Nguồn: $META"
  echo "- Phần chạy: $ONLY"
  echo
  echo "| Phần | Bước | Kết quả | Thời gian | Ghi chú |"
  echo "|---|---|---|---|---|"
  cat "$ROWS"
  echo
  echo "## Bỏ qua (có lý do)"
  echo
  echo "| Phần | Mục | Lý do |"
  echo "|---|---|---|"
  cat "$SKIPS"
  [ $NFAIL -gt 0 ] && { echo; echo "## Đuôi log các bước lỗi"; }
} > "$OUT/report.md"
if [ $NFAIL -gt 0 ]; then
  for r in $(grep -o 'logs/[^`]*' "$ROWS"); do
    { echo; echo "### $r"; echo '```'; tail -25 "$OUT/$r"; echo '```'; } >> "$OUT/report.md"
  done
fi
rm -f "$ROWS" "$SKIPS"
cat "$OUT/report.md"
[ $NFAIL -eq 0 ]
