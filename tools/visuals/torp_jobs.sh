#!/bin/bash
# torp_jobs.sh - writes the job folders TORP_* of J9 (torpedoes out of the tubes): USN02 Java Sea by day, one destroyer fires at one 1.5 km abeam, the camera rides beside her.
J=${TORP_JOBS:-D:/BSP_work/ng2_visuals/jobs}; H=$(cd "$(dirname "$0")" && pwd)
mk() { # NAME SHOOTER TARGET ORDER CAM LOOK MOVE   (MIS, SCRIPT, THINK: another mission)
  mkdir -p $J/$1; rm -rf $J/$1/save
  printf 'MISSION=%s; PLAY=%s; LIMIT=700; W=%s; H=%s; SHOTS="burst_clock=%s\\nburst_secs=%s\\nburst_every=%s"; TAIL_SCRIPT=scripts/missions/usn/%s.lua\n' ${MIS:-USN02} ${PLAY:-40} ${W:-1280} ${HH:-720} ${AT:-21} ${SECS:-9} ${EV:-4} ${SCRIPT:-usn_2_java} > $J/$1/job.env
  { echo "TORP = { think = '${THINK:-lua_Think}', skip = true, shooter = '$2', target = '$3', t0 = 19, t1 = 30, ahead = 300, abeam = 1500, order = '$4', cam = { $5 }, look = { $6 }, move = '$7' }"; cat $H/torp_tail.lua; } > $J/$1/tail.lua; }
nofx() { mkdir -p $J/$1/save/scripts/datatables/autoload; cp $H/torp_plant_nofx.lua $J/$1/save/scripts/datatables/autoload/zz_torp_plant_nofx.lua; }
. "${1:-$H/torp_jobs.list}"
