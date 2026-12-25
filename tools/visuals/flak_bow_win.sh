#!/bin/bash
# flak_bow_win.sh NAME JOBDIR - an fxstage_tail.lua job (job.env + tail.lua) flown HIDDEN on win4060 slot 2 with the KIT's runner and only what it supports
#   (24.12: the kit has no W4060_DELTA / W4060_PKGKEY; it ignores them without a word, so a job sent that way flies the bare package).
#   The stage goes as W4060_OVERLAY = one file the package does not have, laid into this run's BSP64\user:
#     unlocks.lua    the game's file (read by luamw_init.lua in every Lua state) + a hook that runs tail.lua the moment the mission script defines lua_Think
#   The settings must be in the package: user\bsp_ultra.ini is NOT read on Windows (FX_WGOOD 24.12: "settings: ...\bin\bsp_ultra.ini" at 0.035 s, before the
#   overlay folder is known). VIS_PK = a hard-linked variant of TRAIN3_data with its own bin/bsp_ultra.ini and an own line in SHA256.txt (the kit's package key
#   does not see the contents of the ini). INI= of job.env is only checked against the package here: a difference is refused.
#   Results: D:/BSP_work/ng2_visuals/runs/win/NAME. Never wrap it in timeout (it holds the machine's lock).
main() {
N=${1:?name}; JD=$(cd "${2:?job dir}" && pwd) || exit 2; case "$N" in *[!A-Za-z0-9_]*) echo "bad run name '$N'"; exit 2;; esac
HERE=$(cd "$(dirname "$0")" && pwd); PK=${VIS_PK:-D:/BSP_work/train3/package/TRAIN3_data}; GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; RT=${VIS_OUT:-D:/BSP_work/ng2_visuals/runs/win}
MISSION=; PLAY=60; LIMIT=; SHOTS=; W=1280; H=720; INI=; . <(tr -d '\r' < "$JD/job.env"); [ -n "$MISSION" ] || { echo "RUN INFRA $N no MISSION"; exit 2; }
[ ! -e "$PK/BSP64/user/unlocks.lua" ] || { echo "RUN INFRA $N the package has its own user/unlocks.lua: the overlay would lose"; exit 2; }
D=$JD/overlay; rm -rf "${D:?}"; mkdir -p "$D"
python -B - "$PK/BSP64/bin/bsp_ultra.ini" $INI <<'PY' || { echo "RUN INFRA $N the package's settings are not the job's"; exit 2; }
import re, sys
have, sec = {}, ''
for l in open(sys.argv[1], encoding='utf-8', errors='replace'):
    m = re.match(r'\s*\[([^\]]+)\]', l); sec = m[1].lower() if m else sec
    m = re.match(r'\s*([A-Za-z0-9_]+)\s*=\s*([^;\s]*)', l)
    if m: have[sec + '.' + m[1].lower()] = m[2]
bad = [kv for kv in sys.argv[2:] if have.get(kv.split('=')[0].lower()) != kv.split('=')[1]]
if bad: print('not in the package:', ' '.join(bad)); sys.exit(1)
PY
{ cat "$GAME/unlocks.lua"; printf '\nif type(rawset) == "function" and type(rawget) == "function" and type(setmetatable) == "function" and not rawget(_G, "FXS_INSTALL") then\nrawset(_G, "FXS_INSTALL", function()\n'
  cat "$JD/tail.lua"; printf '\nend)\nif not getmetatable(_G) then setmetatable(_G, { __newindex = function(t, k, v) rawset(t, k, v); if k == "lua_Think" and not rawget(t, "FXS_IN") then rawset(t, "FXS_IN", true); local ok, e = pcall(FXS_INSTALL); print("FXSHOOK installed: " .. tostring(ok) .. " " .. tostring(e)) end end }) end\nend\n'; } > "$D/unlocks.lua"
SC=$(printf '%s' "$SHOTS" | sed -n 's/.*shot_clock=\([0-9]*\).*/\1/p'); mkdir -p "$RT/out"; [ -f "$RT/out/win4060_ssh.txt" ] || cp C:/BSP/g2d_wt/out/win4060_ssh.txt "$RT/out/"
G=$RT W4060_MACHINE=${VIS_MACHINE:-win4060_2} W4060_OVERLAY="$(cygpath -m "$D")" W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-7000} BSP_TESTDLL=${BSP_TESTDLL:-D:/BSP_work/ng2_visuals/testdll/bsp_test.dll} \
  W4060_HR_ARGS="-Res ${W}x$H -Shots 999999999 -ShotClock ${SC:-0}" bash D:/BSP_work/kit/tools/win4060/w4060_run.sh $N "$PK" $MISSION $PLAY "" ${LIMIT:-$((PLAY + 600))} > "$RT/r_$N.txt" 2>&1; r=$?
rm -rf "${RT:?}/$N"; mv "$RT/out/w4060/$N" "$RT/$N" 2>/dev/null; mkdir -p "$RT/$N/job"; cp "$JD/job.env" "$RT/$N/job/"; cp "$RT/r_$N.txt" "$RT/$N/remote.txt"
echo "RUN $N rc $r | $(tail -n1 "$RT/r_$N.txt" | cut -c1-420) | $(ls "$RT/$N/shots" 2>/dev/null | wc -l) pictures"; exit $r
}
main "$@"
