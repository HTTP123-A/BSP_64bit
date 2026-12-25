#!/bin/bash
# fx_lx.sh - A40 flights of the sun / storm jobs when the link is slow (24.12: ~50 KB/s a stream): the pictures stay on the A40, the judges run THERE
# (python3 with numpy and PIL), and only the logs and small JPEGs come back. Same package, same lx_run.sh, same run folders as lx_feat.sh.
#   fx_lx.sh fly NAME JOBDIR            one flight, waits; the run stays on the A40 until clean
#   fx_lx.sh judge JUDGE.py NAME [ARGS] the judge of this folder on the run folder there (@X in ARGS = the run folder of X)
#   fx_lx.sh logs NAME                  logs and job -> runs/lx/NAME (the logs of the run, engine.log with the Lua lines as lx_feat.sh does)
#   fx_lx.sh pics NAME [WIDTH] [REGEX]  shots as JPEG q92 (WIDTH 0 = full size) -> runs/lx/NAME/shots;   sheet NAME [COLS] [REGEX] -> runs/lx/sheet_NAME.jpg
#   fx_lx.sh png NAME FRAMEFILE OUT     one picture untouched;   clean NAME...
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}"; A=${A%$'\r'}; BASE=/dev/shm/t2home/bsp_ci/agents/ng2vis; OUT=${LXF_OUT:-D:/BSP_work/ng2_visuals/runs/lx}
HERE=$(cd "$(dirname "$0")" && pwd); S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }
R() { P 'bash -s'; }
for x in "$2"; do case "$x" in *[!A-Za-z0-9_.]*) echo "bad name '$x'"; exit 2;; esac; done
case $1 in
fly) n=$2; JD=$3; [ -f "$JD/job.env" ] || { echo "no $JD/job.env"; exit 2; }; T=$(mktemp -d); cp -r "$JD/." $T/; tr -d '\r' < "$JD/job.env" > $T/job.env; [ -f "$JD/lx_run.sh" ] || cp $HERE/lx_run.sh $T/; [ -f "$JD/ini_set.py" ] || cp $HERE/../win4060/flights/ini_set.py $T/
  tar -C $T -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { echo "RUN INFRA $n upload failed"; exit 2; }; rm -rf "$T"
  echo "cd $BASE/runs/$n && (setsid nohup bash job/lx_run.sh $n > runner.txt 2>&1 < /dev/null &); echo started" | R | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  for i in $(seq 60); do d=$(echo "for i in \$(seq 20); do [ -f $BASE/runs/$n/done ] && { echo DONE; cat $BASE/runs/$n/remote.txt; exit; }; sleep 5; done; echo WAIT" | R 2>/dev/null); case "$d" in DONE*) echo "$d"; break;; esac; done
  echo "cd $BASE/runs/$n && cp run/*.log . && cp run/boot/bsp_user.ini . 2>/dev/null; cp run/d3d9.ini job/job.env . ; grep -a '\] lua: \|[Ll]ua error\|LUA ERR' guest64.log | sed 's/\] lua: /] [lua] /' >> engine.log; ls shots | wc -l" | R;;
judge) j=$2; n=$3; shift 3; a="$*"; q=$BASE/fxj_$$; tar -C $HERE -cf - $j $(cd $HERE && ls *_judge.py *_common.py | grep -vx "$j") | P "mkdir -p $q && tar -C $q -xf -"
  echo "export HOME=/dev/shm/t2home; cd $BASE/runs; nice python3 -B $q/$j $n ${a//@/$BASE/runs/}; rm -r $q" | R;;
logs) mkdir -p "$OUT/$2"; P "cd $BASE/runs/$2 && tar -czf - *.log *.txt *.ini job.env job" | tar -C "$OUT/$2" -xzf -; ls "$OUT/$2" | wc -l;;
pics) mkdir -p "$OUT/$2/shots"; { echo "cd $BASE/runs/$2; rm -rf jpg; mkdir jpg; python3 - ${3:-960} '${4:-.}' <<'PYEOF' >&2"; cat <<'PY'
import glob,os,re,sys
from PIL import Image
w=int(sys.argv[1])
for p in glob.glob('shots/*.png'):
    if not re.search(sys.argv[2],p): continue
    m=Image.open(p).convert('RGB'); m=m.resize((w,w*m.height//m.width),Image.LANCZOS) if w else m; m.save('jpg/'+os.path.basename(p)[:-4]+'.jpg',quality=92)
PY
echo PYEOF; echo "tar -C jpg -cf - ."; } | R | tar -C "$OUT/$2/shots" -xf -; ls "$OUT/$2/shots" | wc -l;;
sheet) { echo "cd $BASE/runs/$2; python3 - ${3:-6} '${4:-.}' <<'PYEOF'"; cat <<'PY'
import glob,re,sys
from PIL import Image,ImageDraw
c=int(sys.argv[1]); f=sorted([p for p in glob.glob('shots/*.png') if re.search(sys.argv[2],p)],key=lambda p:int(re.search(r'frame_(\d+)',p)[1])); w=1920//c; h=w*9//16
s=Image.new('RGB',(c*w,-(-len(f)//c)*(h+12))); d=ImageDraw.Draw(s)
for i,p in enumerate(f): x,y=i%c*w,i//c*(h+12); s.paste(Image.open(p).convert('RGB').resize((w,h)),(x,y)); d.text((x+2,y+h),p[6:],fill=(255,255,255))
s.save('sheet.jpg',quality=85)
PY
echo PYEOF; echo "cat sheet.jpg"; } | R > "$OUT/sheet_$2.jpg"; ls -la "$OUT/sheet_$2.jpg";;
png) P "cat $BASE/runs/$2/shots/$3" > "$4"; ls -la "$4";;
clean) shift; for n in "$@"; do case "$n" in ''|*[!A-Za-z0-9_]*) continue;; esac; echo "rm -rf $BASE/runs/$n"; done | R;;
*) sed -n 2,10p "$0"; exit 2;;
esac
