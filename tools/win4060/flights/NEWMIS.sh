#!/bin/bash
# NEWMIS.sh PACKAGE_DIR DATA_DIR [MISSIONS="WW2SAVO WW2RPLT PW02"; round 2 (newmis2): WW2TASS WW2DMST PW04; round 3 (newmis3): WW2JAVA WW2CESP WW2KMDR] [RUN=RUN]  - hidden flights of the new missions (tools/newmis, B20.8 NEWMIS).
#   PACKAGE_DIR: a game package with BSP64 (exe), e.g. C:/BSP/g2d_wt/out/package/B20.7. DATA_DIR: the stage folder of the newmis layer
#   (D:/BSP_work/b208/data_newmis): its overlay\ becomes the package's BSP64\user overlay (the whole B20.8 data, user_folders of the package kept).
#   Each mission script in the test package gets NMA = { think, own, foe } + tools/win4060/flights/newmis_tail.lua: auto-play for the player's side
#   (every own ship free-attacks the nearest enemy), one status line every 30 s. One flight per mission (fly_any.sh: win4060 or lg, hidden, locks),
#   clock x4 (W4060_SPEED), up to NEWMIS_WAIT s real after MISSION start, pictures every 20 s of mission clock.
#   PASS per mission = mission started (runner), "NEWMIS <id> start" in the log, 0 Lua errors, NMA lines for >= 180 s of mission clock,
#   the objectives shown (p1 A/OK in an NMA line), and the auto-play WON ("NEWMIS <id> won") - else FAIL with the reason.
main() {
SELF=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; export G; cd "$G" || exit 2
PK=${1:?package dir}; DATA=${2:?data dir}; MS=${3:-WW2SAVO WW2RPLT PW02}; RUN=${4:-RUN}; H=$G/tools/win4060; O=${NEWMIS_O:-out/package_test}; T=$O/newmis_pkg_${RUN}_${MS// /_}; mkdir -p $O out/w4060   # NEWMIS_O: e.g. D:/BSP_work/x (C: full, 23.12; set TMPDIR there too)
rm -rf "${T:?}"; cp -r "$PK" "$T" || exit 2
cp -r "$DATA/overlay/." "$T/BSP64/user/" || exit 2
declare -A THINK=([WW2SAVO]=luaSavo_think [WW2RPLT]=luaPlate_think [PW02]=luaP02_think [WW2TASS]=luaTassa_think [WW2DMST]=luaDStrait_think [PW04]=luaP04_think)
declare -A FILE=([WW2SAVO]=ww2_savo_island [WW2RPLT]=ww2_river_plate [PW02]=pw_p02_chumonchin_chan [WW2TASS]=ww2_tassafaronga [WW2DMST]=ww2_denmark_strait [PW04]=pw_p04_wolmido)
declare -A OWN=([WW2SAVO]='"Chokai","Aoba","Kako","Kinugasa","Furutaka","Tenryu","Yubari","Yunagi"' [WW2RPLT]='"Exeter","Ajax","Achilles"' [PW02]='"Juneau","Jamaica","BlackSwan"'
                [WW2TASS]='"Naganami","Makinami","Oyashio","Kuroshio","Kagero","Kawakaze","Suzukaze","Takanami"' [WW2DMST]='"Bismarck","PrinzEugen"'
                [PW04]='"Mansfield","DeHaven","Swenson","Collett","Gurke","Henderson","Toledo","Rochester","Jamaica","Kenya"')
declare -A FOE=([WW2SAVO]='"Canberra","Chicago","Bagley","Patterson","Vincennes","Quincy","Astoria","Helm","Wilson","Blue","RalphTalbot"' [WW2RPLT]='"GrafSpee"'
                [PW02]='"G5_1","G5_2","G5_3","G5_4","Gunboat_1","Gunboat_2","Ammo_1","Ammo_2","Ammo_3","Ammo_4","Ammo_5","Ammo_6"'
                [WW2TASS]='"Fletcher","Perkins","Maury","Drayton","Minneapolis","NewOrleans","Pensacola","Honolulu","Northampton","Lamson","Lardner"'
                [WW2DMST]='"Hood","PrinceOfWales","Norfolk","Suffolk"'
                [PW04]='"Battery_1","Battery_2","Battery_3","Battery_4","Battery_5","Battery_6","Battery_7","Battery_8"')
declare -A PRIO=([WW2SAVO]='"Canberra","Chicago","Vincennes","Quincy","Astoria"' [WW2RPLT]='' [PW02]='"G5_1","G5_2","G5_3","G5_4"' [WW2TASS]='"Minneapolis","NewOrleans","Pensacola","Honolulu","Northampton"'
                [WW2DMST]='"Hood","PrinceOfWales"' [PW04]='')
declare -A NOMOVE=([PW04]=true)   # shore batteries: the ships keep the mission's course orders, auto-play only picks targets
declare -A STAND=([WW2SAVO]=3000 [WW2RPLT]=5000 [PW02]=2500 [WW2TASS]=5000 [WW2DMST]=7000 [PW04]=3500)   # a player keeps the cruisers out of point-blank range of Graf Spee's 11-inch guns
for m in "${!FILE[@]}"; do
  S="$T/BSP64/user/scripts/missions/newmis/${FILE[$m]}.lua"; [ -f "$S" ] || { echo "NEWMIS: no $S"; exit 2; }
  printf '\n-- ==== NEWMIS flight tail ====\nNMA = { think = "%s", own = { %s }, foe = { %s }, prio = { %s }, stand = %s, nomove = %s }\n' "${THINK[$m]}" "${OWN[$m]}" "${FOE[$m]}" "${PRIO[$m]}" "${STAND[$m]}" "${NOMOVE[$m]:-false}" >> "$S"; cat "$SELF/newmis_tail.lua" >> "$S"
done
for m in $MS; do   # B20.12 NEWMIS3: round-3 missions (tools/newmis/r3_*.py) bring their own auto-play config (FLIGHT, tools/newmis/flight_tail.py)
  [ -n "${FILE[$m]:-}" ] && continue
  S=$(grep -l "NEWMIS $m start" "$T"/BSP64/user/scripts/missions/newmis/*.lua 2>/dev/null | head -1); [ -n "$S" ] || { echo "NEWMIS: no script of $m"; exit 2; }
  python -B "$G/tools/newmis/flight_tail.py" $m >> "$S" || exit 2
done
# the package is cached on the machine by the hash of SHA256.txt: hash every overlay file (R2 of 23/12 reused the R1 package with the old scenes)
echo "newmis $(cd "$T/BSP64/user" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-16) data $(basename "$DATA")" >> "$T/SHA256.txt"
W=${NEWMIS_WAIT:-660}
STEPS="until:MISSION start:180;w:20;key:13;w:3;key:13;w:$W;end"
RC=0
for m in $MS; do
  N=NEWMIS_${m}_$RUN; rm -rf "out/w4060/${N:?}"
  W4060_SPEED=${W4060_SPEED:-4} FLY_ANY_WAIT=${FLY_ANY_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 20" \
    bash $H/fly_any.sh $N "$T" $m 3000 "$STEPS" $((W + 600)) > $O/r_$N.txt 2>&1
  E=out/w4060/$N/engine.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-200)
  st=$(grep -ac "NEWMIS $m start" $E 2>/dev/null); won=$(grep -a "NEWMIS $m won" $E 2>/dev/null | head -1 | cut -c1-80); lost=$(grep -a "NEWMIS $m lost" $E 2>/dev/null | head -1)
  last=$(grep -a "NMA t " $E 2>/dev/null | tail -1 | sed 's/.*NMA /NMA /'); tmax=$(echo "$last" | awk '{print $3}'); obj=$(grep -a "NMA t " $E 2>/dev/null | grep -c " p1 \(A\|OK\)")
  le=$(grep -aci "lua error\|LUA ERR\|NMA ERROR\|attempt to \(call\|index\|compare\|perform\)" $E 2>/dev/null)
  w=""; [ "${st:-0}" -ge 1 ] || w="$w no NEWMIS start line;"; [ "${le:-1}" = 0 ] || w="$w ${le:-?} Lua errors;"; [ "${tmax:-0}" -ge 180 ] 2>/dev/null || w="$w NMA lines only to ${tmax:-none} s;"
  [ "${obj:-0}" -ge 1 ] || w="$w objectives never active;"; [ -n "$won" ] || w="$w auto-play did not win (${lost:-no end});"
  case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
  echo "NEWMIS $m $([ -z "$w" ] && echo PASS || echo FAIL) |${w:- $won, last: $last} | out/w4060/$N"
  [ -z "$w" ] || RC=1
done
rm -rf "${T:?}"; exit $RC
}
main "$@"
