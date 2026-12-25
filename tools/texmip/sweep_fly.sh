#!/bin/bash
# sweep_fly.sh NAME (on the Linux flight machine): ONE flight of the shimmer sweep, then its judge. $SWEEP_BASE/in/NAME.env says:
#   CLASSES="ID:LENGTH ..." (about 12)   PKGV= package folder under pkgs/   MASKS= name of an earlier flight of the SAME scene whose ship masks are taken
#   (for a package without the shim_mask switch)   ROPT= more renderer options   DISTS SHOT MASK W H SPEED SCENE_ARGS KEEP=1 (keep the pictures) PLANTS=1
#   TEX= folder laid over models/textures (calibration only; empty = the textures of the game data)
# Fixed step (SPEED/20 s a picture), stock textures, default picture settings (MSAA x4, no upscaler). Every MASKth picture the ships are drawn plain magenta.
# Needs in $SWEEP_BASE/tools: sweep_scene.py sweep_judge.py and the flight runner ($SWEEP_RUNNER, which keeps the number of flights at once down).
# Result in runs/NAME: shim.txt, shim.json, masks.npz, pic/ID_DIST.png (picture | flicker map x 16). The pictures are deleted after the judge.
BASE=${SWEEP_BASE:?folder with in/ runs/ tools/ pkgs/}; GAME=${SWEEP_GAME:?game data}; RUNNER=${SWEEP_RUNNER:?flight runner script}; N=${1:?name}; cd $BASE || exit 2
CLASSES=; DISTS=2,5; SHOT=22; ROPT=; PKGV=; MASK=7; MASKS=; SPEED=0.3333; SCENE_ARGS=; KEEP=; PLANTS=; TEX=; W=1280; H=720
. in/$N.env; O=$BASE/runs/$N; J=$O/job; rm -rf $O; S=scripts/missions/traininggrounds/community_allied.lua; mkdir -p $J/save/$(dirname $S)
B=$(find $GAME/scripts -ipath "*/${S#scripts/}" | head -1)
read -r _ FROM SECS NS < <(python3 -B tools/sweep_scene.py $J/save/$S "$B" "$(echo $CLASSES | tr ' ' ',')" --dists $DISTS --shot $SHOT $SCENE_ARGS)
[ -n "$NS" ] || { echo "SWEEP INCONCLUSIVE no scene"; exit 2; }
[ -z "$TEX" ] || { mkdir -p $J/save/models; ln -s $TEX $J/save/models/textures; }
PLAY=$(python3 -c "print(int(22+$SECS+3))")
cat > $J/job.env <<E
MISSION=TRN9; PLAY=$PLAY; LIMIT=1500; W=$W; H=$H; SPEED=$SPEED; TEST_EXTRA="fixed=1"; SHOTS="burst_clock=$FROM\nburst_secs=$SECS\nburst_every=1"
ROPT="shim=1,shim_mask=$MASK${ROPT:+,$ROPT}"; PKGV=$PKGV
E
cp tools/ini_set.py tools/xrun.sh $RUNNER $J/; bash $J/$(basename $RUNNER) $N > $O/runner.txt 2>&1
G=$O/run/guest64.log; ORD=$(grep -a "SWEEP order" $G | tail -1 | sed 's/.*SWEEP order //'); echo "$ORD" > $O/order.txt; grep -a 'lua: SWEEP' $G > $O/sweep.log
[ -z "$MASKS" ] || for i in $(seq 180); do [ -f runs/$MASKS/judged ] && break; sleep 5; done      # that flight may still be in the air
A="$O/shots --order-file $O/order.txt --asked $(echo $CLASSES | tr ' ' ',') --shot $SHOT --mask-every $MASK ${MASKS:+--masks $BASE/runs/$MASKS/masks.npz}"; export OPENBLAS_NUM_THREADS=2
nice python3 -B tools/sweep_judge.py $A --json $O/shim.json --save-masks $O/masks.npz --pics $O/pic > $O/shim.txt 2>&1; echo "judge exit $?" >> $O/shim.txt
[ -n "$PLANTS" ] && { nice python3 -B tools/sweep_judge.py $A --plant > $O/plant.txt 2>&1; echo "plant exit $?" >> $O/plant.txt; nice python3 -B tools/sweep_judge.py $A --plant-noship > $O/noship.txt 2>&1; echo "noship exit $?" >> $O/noship.txt; }
echo "ropt '$ROPT' pkg ${PKGV:-pkg} | $(ls $O/shots | wc -l) pictures | spawned $(grep -ac 'SWEEP spawned' $G) of $(echo $CLASSES | wc -w) | faults $(grep -acE 'guest fault|STOP:' $G) | $(grep -a '^RUN' $O/remote.txt | cut -c1-60)" >> $O/shim.txt
[ -n "$KEEP" ] || [ ! -f $O/shim.json ] || rm -rf $O/shots      # no result: the pictures stay for a second look
rm -rf $O/save $O/state $O/pkg $J/save; touch $O/judged
