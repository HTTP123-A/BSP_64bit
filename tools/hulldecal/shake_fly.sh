#!/bin/bash
# shake_fly.sh RUN PKG KIND [UPSCALER] - one flight of the hull decal shake proof (shake_tail.lua on TRN9), Linux, A40, hidden. PKG = a package folder of relink_lx.sh.
#   KIND real = the computer's own uneven frame times (no pictures in a row: a burst cuts every frame to one fixed step, shake_clock.sh); slow = uneven frame times with
#   pictures (shake_clock.sh); fixed = every picture is 1/60 s of game time (the test driver's fixed=1, speed=1/3), with pictures
#   plant = real + [render] hull_decals_plant=1 (the ship pose of the picture before: shake_judge.py must FAIL it); plantslow, plantfixed = the same with pictures.
#   Even frame times make the plant's lag even, the marks sit 0.25 m off and stand still (flight 25.12): its pictures need plantslow.
#   SHK_PLANT=2: the other plant, the motion of turrets and guns ignored. SHK_FAR=metres: everything so much farther from the map's centre
#   UPSCALER taa | fsr2 ([render] upscaler=, quality native). SHK_RES (3840x2160), SHK_BURST="clock:secs" = every picture of these mission seconds as PNG (default 108:2.6, real and plant none)
# Result: the A40 judges the pictures and logs where they lie (shake_judge.py); WORK/<RUN> gets logs, verdict and marked pictures, never the raw pictures.
HERE=$(cd "$(dirname "$0")" && pwd); RUN=${1:?run}; PKG=${2:?package}; KIND=${3:-real}; UP=$4
WORK=${SHK_WORK:-D:/BSP_work/max_decaljit}; J=$WORK/jobs/$RUN; RES=${SHK_RES:-3840x2160}; B=$SHK_BURST; PRE=
TE=; RE="hull_decals_probe=30000"; IN="damage_fx.hull_decals=1 damage_fx.quality=3 damage_model.log_hits=3000 damage_model.ai_expected=0 damage_fx.log_marks=200"
case $KIND in plant*) RE="$RE hull_decals_plant=${SHK_PLANT:-1}";; esac
case $KIND in real|plant) ;; slow|plantslow) B=${B:-108:4.6}; PRE='bash $J/shake_clock.sh $O 160; ENVX="LD_PRELOAD=$O/clock.so SHAKE_SLOW=$O/slow"';; fixed|plantfixed) TE="fixed=1;speed=0.33333"; B=${B:-108:2.6};; *) echo "real, slow, fixed, plant, plantslow or plantfixed"; exit 2;; esac
[ -z "$UP" ] || RE="$RE upscaler=$UP upscaler_quality=native"
SH=; [ -z "$B" ] || SH="burst_clock=${B%:*}\\nburst_secs=${B#*:}\\nburst_every=1"
rm -rf "${J:?}"; mkdir -p "$J"; tr -d '\r' < "$HERE/shake_tail.lua" | sed "s/^SHK.far = 0 /SHK.far = ${SHK_FAR:-0} /" > "$J/tail.lua"; tr -d '\r' < "$HERE/shake_judge.py" > "$J/shake_judge.py"; tr -d '\r' < "$HERE/shake_clock.sh" > "$J/shake_clock.sh"
cat > "$J/job.env" <<EOF2
MISSION=TRN9; PLAY=${SHK_PLAY:-196}; LIMIT=${SHK_LIMIT:-2400}; W=${RES%x*}; H=${RES#*x}; SHOTS="$SH"; TEST_EXTRA="$TE"; TAIL_SCRIPT=scripts/missions/traininggrounds/community_allied.lua
INI="$IN"; RENDER="$RE"; PKGDIR=$PKG
$PRE
EOF2
LXF_OUT=$WORK/lx LXF_SLOTS=${LXF_SLOTS:-2} LXF_KEEP=1 bash "$WORK/kit/a40_feat.sh" fly "$RUN" "$J" > "$J/fly.txt" 2>&1; rc=$?; tail -12 "$J/fly.txt"; exit $rc
