#!/bin/bash
# media_run.sh [au|film|imp|all] - plan P3/P4/L6 (linux_p): the Linux side of the media tests on big (no game, no device, no window; seconds).
# imp (plan L6): the same banks and films through the import entry points (imports/imp_fmod.cpp, imp_films.cpp on media_rt.cpp); goldens from
# media_win.py imp_au (IMP_GOLD, default out/job/media of the repo) and film_golden.txt.
# Stages imports/audio + imports/fsb.h + imports/films + clean/linux/media and the goldens made on the PC by media_win.py (E:\bsp_linux_native\media)
# to big ~/bsp_ci/agents/linux_p_media, builds with media.mk (gcc/g++), runs each test against its golden and once with its plant.
# First lines: LONGDOUBLE PASS + LONGDOUBLE PLANT CAUGHT (long_double_check.py, on the PC). Last lines: AU PASS|FAIL ..., AU PLANT CAUGHT|MISSED, FILM PASS|FAIL ..., FILM PLANT CAUGHT|MISSED,
# IMPAU PASS|FAIL, IMPAU PLANT sample|pop CAUGHT|MISSED, IMPFILM PASS|FAIL, IMPFILM PLANT CAUGHT|MISSED; then MEDIA PASS|FAIL. Exit 0 / 1.
#   bash src/x64/clean/linux/media/media_run.sh            (from the repo root or anywhere)
H="$(cd "$(dirname "$0")" && pwd)"; X="$(cd "$H/../../.." && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"
G="${MEDIA_GOLD:-/e/bsp_linux_native/media}"; WHAT="${1:-all}"; IG="${IMP_GOLD:-$X/../../out/job/media}"
LD=$(python -B "$H/long_double_check.py" | tail -1); LP=$(python -B "$H/long_double_check.py" --plant | tail -1); echo "$LD"; echo "$LP"   # MSVC 64 / gcc 80 bits
S="$G/stage/x64"; rm -rf "$G/stage" && mkdir -p "$S/imports" "$S/clean/linux" || exit 2
cp -r "$X/imports/audio" "$X/imports/fsb.h" "$S/imports/" && cp -r "$X/imports/films" "$S/imports/" && rm -rf "$S/imports/films/bink64/obj" && cp -r "$X/clean/linux/media" "$S/clean/linux/" || exit 2
mkdir -p "$G/stage/gold" && cp "$G"/au_golden.f32 "$G"/film_golden.txt* "$G/stage/gold/" 2>/dev/null
if [ "$WHAT" = imp ] || [ "$WHAT" = all ]; then   # the shims and the headers they name (imp.h, quit.h, guest.h still include windows.h: Linux stub of clean/linux/native)
  mkdir -p "$S/runtime" "$S/clean/linux/native" && cp "$X"/imports/imp_fmod.cpp "$X"/imports/imp_films.cpp "$X"/imports/fmod_*.h "$X"/imports/imp.h "$X"/imports/live.h "$S/imports/" &&
  cp "$X"/runtime/guest.h "$X"/runtime/x32lift.h "$X"/runtime/quit.h "$S/runtime/" && cp -r "$X"/clean/linux/native/compat_gcc.h "$X"/clean/linux/native/inc "$S/clean/linux/native/" || exit 2
  cp "$IG"/imp_au_golden.f32 "$S/../gold/" 2>/dev/null || echo "no $IG/imp_au_golden.f32 (python -B clean/linux/media/media_win.py imp_au OUT on the PC)"
fi
ARGS=("$G/stage/x64" "$G/stage/gold"); [ "$WHAT" != film ] && ARGS+=("$G/banks"); [ "$WHAT" != au ] && [ -d "$G/films" ] && ARGS+=("$G/films")
CMD="cd x64 && bad=
if [ $WHAT = au ] || [ $WHAT = all ]; then
  make -j8 -f clean/linux/media/media.mk au_mix_test > ../au_make.log 2>&1 || { echo 'AU BUILD FAILED'; grep -E 'error' ../au_make.log | head -20; bad=\"\$bad au-build\"; }
  if [ -x au_mix_test ]; then
    nice -n 10 ./au_mix_test ../banks ../au_linux.f32 --golden ../gold/au_golden.f32 > ../au_run.txt 2>&1; grep -E '^AU (MIX|DIFF|PASS|FAIL)' ../au_run.txt; grep -q '^AU PASS' ../au_run.txt || bad=\"\$bad au\"
    AU_PLANT=sample nice -n 10 ./au_mix_test ../banks ../au_plant.f32 --golden ../gold/au_golden.f32 --expect-fail > ../au_plant.txt 2>&1; grep -q '^AU PLANT CAUGHT' ../au_plant.txt && echo 'AU PLANT CAUGHT' || { echo 'AU PLANT MISSED'; bad=\"\$bad au-plant\"; }
  fi
fi
if [ $WHAT = film ] || [ $WHAT = all ]; then
  make -j8 -f clean/linux/media/media.mk libbink64.so film_hash_test > ../film_make.log 2>&1 || { echo 'FILM BUILD FAILED'; grep -E 'error' ../film_make.log | head -20; bad=\"\$bad film-build\"; }
  if [ -x film_hash_test ]; then
    F=\"../films/fe_eidos.bik ../films/us_intro_head.bik\"
    nice -n 10 ./film_hash_test \$PWD/libbink64.so ../film_linux.txt --golden ../gold/film_golden.txt \$F > ../film_run.txt 2>&1; grep -E '^FILM' ../film_run.txt; grep -q '^FILM PASS' ../film_run.txt || bad=\"\$bad film\"
    FILM_PLANT=pixel nice -n 10 ./film_hash_test \$PWD/libbink64.so ../film_plant.txt --golden ../gold/film_golden.txt --expect-fail \$F > ../film_plant.txt.log 2>&1; grep -q '^FILM PLANT CAUGHT' ../film_plant.txt.log && echo 'FILM PLANT CAUGHT' || { echo 'FILM PLANT MISSED'; bad=\"\$bad film-plant\"; }
  fi
fi
if [ $WHAT = imp ] || [ $WHAT = all ]; then
  make -j8 -f clean/linux/media/media.mk libbink64.so imp_fmod_test imp_film_test > ../imp_make.log 2>&1 || { echo 'IMP BUILD FAILED'; grep -E 'error' ../imp_make.log | head -20; bad=\"\$bad imp-build\"; }
  if [ -x imp_fmod_test ]; then
    nice -n 10 ./imp_fmod_test ../banks ../imp_au_linux.f32 --golden ../gold/imp_au_golden.f32 > ../imp_au_run.txt 2>&1; grep -E '^IMPAU (MIX|DIFF|PASS|FAIL)' ../imp_au_run.txt; grep -q '^IMPAU PASS' ../imp_au_run.txt || bad=\"\$bad imp-au\"
    for P in sample pop; do IMPAU_PLANT=\$P nice -n 10 ./imp_fmod_test ../banks ../imp_au_plant.f32 --golden ../gold/imp_au_golden.f32 --expect-fail > ../imp_au_plant_\$P.txt 2>&1; grep -q '^IMPAU PLANT CAUGHT' ../imp_au_plant_\$P.txt && echo \"IMPAU PLANT \$P CAUGHT\" || { echo \"IMPAU PLANT \$P MISSED\"; bad=\"\$bad imp-au-plant-\$P\"; }; done
  fi
  if [ -x imp_film_test ]; then
    F=\"../films/fe_eidos.bik ../films/us_intro_head.bik\"
    nice -n 10 ./imp_film_test \$PWD/libbink64.so ../imp_film_linux.txt --golden ../gold/film_golden.txt \$F > ../imp_film_run.txt 2>&1; grep -E '^IMPFILM' ../imp_film_run.txt; grep -q '^IMPFILM PASS' ../imp_film_run.txt || bad=\"\$bad imp-film\"
    IMPFILM_PLANT=pixel nice -n 10 ./imp_film_test \$PWD/libbink64.so ../imp_film_plant.txt --golden ../gold/film_golden.txt --expect-fail \$F > ../imp_film_plant.log 2>&1; grep -q '^IMPFILM PLANT CAUGHT' ../imp_film_plant.log && echo 'IMPFILM PLANT CAUGHT' || { echo 'IMPFILM PLANT MISSED'; bad=\"\$bad imp-film-plant\"; }
  fi
fi
echo \"MEDIA \$( [ -z \"\$bad\" ] && echo PASS || echo FAIL\$bad )\""
bash "$MOD/tools/autotest/ub.sh" big linux_p_media "$CMD" "${ARGS[@]}" | tee "$G/media_run_last.txt"
grep -q '^MEDIA PASS' "$G/media_run_last.txt" && [ "${LD:0:15}" = "LONGDOUBLE PASS" ] && [ "$LP" = "LONGDOUBLE PLANT CAUGHT" ]
