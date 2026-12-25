#!/bin/bash
# TRAINING.sh PACKAGE_DIR [MACHINE=lenovo] [RUN=TRN_1]  - hidden menu flight of the Single Player row "Training" (B20.9 TRAINROW; carrier4 24.12).
#   training_steps.txt: Single Player, every row down to Training, open it, all 14 ranges, BACK (Training still selected), open again, start one range, play
#   ~40 s, pause menu -> quit (main menu, as in the exe), Training again, a range that ends by itself (training_end_tail.lua) -> main menu (as in the exe), Training again,
#   BACK, Challenges with its 8 missions, BACK, main menu.
#   PACKAGE_DIR needs the release data (missiontree.lua group 5). The copy (TRN_PKG_ROOT, default D:/BSP_work/carrier4) gets the all-unlocked save, it is deleted at the end.
#   The copy is made of hard links when it is on the package's disk (seconds instead of 20 min on a busy HDD); a file we change is removed first, never written in place.
#   JUDGE_ONLY=1: no flight. Pictures: out/w4060/<RUN>_look; one summary line "TRAINING PASS|FAIL ..." from training_judge.py.
main() {
H=$(cd "$(dirname "$0")" && pwd); export G=${G:-$(cd "$H/../../.." && (pwd -W 2>/dev/null || pwd))}; PK=${1:?package dir}; M=${2:-lenovo}; RUN=${3:-TRN_1}
SAVE=${TRN_SAVE:-D:/BSP_work/b2011/save_all_unlocked/save/0}; T=${TRN_PKG_ROOT:-D:/BSP_work/carrier4}/pkg_$RUN
if [ "$JUDGE_ONLY" != 1 ]; then
  rm -rf "${T:?}"; mkdir -p "$T"; { cp -rl "$PK/BSP64" "$PK/SHA256.txt" "$T/" 2>/dev/null || { rm -rf "${T:?}/BSP64" "$T/SHA256.txt"; cp -r "$PK/BSP64" "$PK/SHA256.txt" "$T/"; }; } || { echo "TRAINING FAIL $RUN package copy failed"; exit 2; }
  U=$T/BSP64/user/user_folders/csidl_5/Battlestations-Pacific/save/0; rm -rf "$U"; mkdir -p "$U"; cp "$SAVE"/* "$U/" || { echo "TRAINING FAIL $RUN no save"; exit 2; }
  S=scripts/missions/TrainingGrounds/community_japan.lua; src=$PK/BSP64/user/$S; [ -f "$src" ] || src=${BSP_GAME:-C:/BSP/BSP_Source/out/game}/$S   # range 14 ends by itself after 40 s
  { cat "$src"; echo; cat "$H/training_end_tail.lua"; } > "$T/end.lua"; rm -f "$T/BSP64/user/$S" "$T/SHA256.txt"; mkdir -p "$T/BSP64/user/$(dirname $S)"; mv "$T/end.lua" "$T/BSP64/user/$S"
  { cat "$PK/SHA256.txt"; echo "training $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)"; } > "$T/SHA256.txt"
  export TMPDIR=/d/BSP_work/tmp; mkdir -p $TMPDIR   # not D:/...: GNU tar takes "D:" for a host name (TRN_1: the results were not unpacked)
  bash "$H/UNITSEL.sh" "$T" "$RUN" "$M" "$H/training_steps.txt" ${TRN_POLL:-2400}; rm -rf "${T:?}"
fi
python -B "$H/training_judge.py" "$G/out/w4060/$RUN" "$G/out/w4060/${RUN}_look" "$G/out/w4060/${RUN}_pages.txt"
}
main "$@"
