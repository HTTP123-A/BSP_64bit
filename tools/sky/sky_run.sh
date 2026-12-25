#!/bin/bash
# sky_run.sh NAME - ONE hidden sky flight, the part that runs ON the A40 (sent by fly_sky.sh, never on big; model: ng2_visuals tools/visuals/lx_run.sh).
# Everything of it lies in $BASE/runs/NAME (RAM). job/ = what fly_sky.sh sent: job.env, sky_tail.lua, ini_set.py [bsp_user.ini].
# job.env: ID PKGV(pkg|pkg_new|..) LAYER(0|1|folder) LEVEL(High|Low|Medium|Ultra) RENDER ROPT W H PERF(0|1) ONLY(views, a+e1) SHOTS SPEED PLAY TAIL_SCRIPT CUSTOM(tail file: then a flight of another rig) INI ENVX
set -u; N=${1:?run}; BASE=/dev/shm/t2home/bsp_ci/agents/ng2sky; O=$BASE/runs/$N; J=$O/job; GAME=${SKY_GAME:-/dev/shm/t2home/bsp_ci/gamedata_t4}
export HOME=/dev/shm/t2home; renice -n 19 $$ > /dev/null 2>&1
die() { echo "RUN INFRA $N $*" | tee -a $O/remote.txt; touch $O/done; exit 2; }
[ "$(hostname)" = PowerEdge-R760xa ] || die "not the A40"
ID=; PKGV=pkg; LAYER=0; LEVEL=High; RENDER=; ROPT=; W=1920; H=1080; PERF=0; ONLY=; SHOTS=; SPEED=; PLAY=; TAIL_SCRIPT=; CUSTOM=; INI=; ENVX=; LIMIT=; FIRST=; STEP=
. $J/job.env || die "job.env"
PK=$BASE/$PKGV; [ -x $PK/bsp.sh ] && [ -d $GAME/scripts ] || die "no package $PK or no game data"
case "$LAYER" in 0) LAY=;; 1) LAY=$BASE/layer/overlay;; *) LAY=$LAYER;; esac
[ -z "$LAY" ] || [ -d "$LAY" ] || die "no layer $LAY"
case "$ID" in USN16) TS=scripts/missions/usn/LOMP/09_samar.lua;; LOMP07) TS=scripts/missions/usn/LOMP/07_Komandorski.lua;; PRCP08) TS=scripts/missions/COTP-USN/usn_12_indochina.lua;;
  USN19) TS=scripts/missions/COTP-USN/PRCPUS/prcp_14_okinawa.lua;; USN02) TS=scripts/missions/usn/usn_2_java.lua;; IJN15) TS=scripts/missions/ijn/ijn_15_midway.lua;; *) TS=;; esac
TAIL_SCRIPT=${TAIL_SCRIPT:-$TS}; [ -n "$TAIL_SCRIPT" ] || die "no script for mission '$ID'"
NV=8; [ -z "$ONLY" ] || NV=$(tr '+' '\n' <<< "$ONLY" | wc -l); PLAY=${PLAY:-$((${FIRST:-21} + ${STEP:-10} * NV + 4))}; LIMIT=${LIMIT:-$((PLAY + 600))}
mkdir -p $O/shots $O/save $O/run/boot
# the layer = the game's user overlay (the save folder, G64_OVERLAY): a file there wins over the same path of the data, any spelling. Plain copies: nothing is written through a link.
if [ -n "$LAY" ]; then cp -r --no-preserve=links,mode "$LAY/." $O/save/ || die "layer copy"; (cd $LAY && find -L . -type f -print0 | sort -z | xargs -0 sha256sum) | sha256sum | cut -c1-16 > $O/layer_id.txt; echo "$(find $O/save -type f | wc -l) files" >> $O/layer_id.txt; fi
F=$(find $GAME -ipath "$GAME/$TAIL_SCRIPT" | head -1); [ -f "$F" ] || die "no $TAIL_SCRIPT in the game data"
R=${F#$GAME/}; L=$(find $O/save -ipath "$O/save/$R" | head -1); [ -z "$L" ] || { cp "$L" $O/own.lua; rm -f "$L"; F=$O/own.lua; }   # the layer brings this script itself: the tail goes behind that one
mkdir -p "$O/save/$(dirname $R)"
{ cat "$F"; echo; if [ -n "$CUSTOM" ]; then cat $J/tail.lua; else echo "SKY = { id = \"$ID\"${ONLY:+, only = \"$ONLY\"}${FIRST:+, first = $FIRST}${STEP:+, step = $STEP} }"; cat $J/sky_tail.lua; fi; } > "$O/save/$R"
P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $P5/options.txt
printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=0\r\n' > $O/save/xlive_stub.ini
# the level = the menu's own preset as the game writes it (fly/lv/levels from video_model.h), the RENDER keys after it (a later key wins)
cat $BASE/fly/lv/out/$LEVEL.ini > $O/run/boot/bsp_user.ini 2>/dev/null || die "no level $LEVEL"
{ printf '[render]\r\n'; for kv in $RENDER; do printf '%s\r\n' "$kv"; done; } > $O/r.add
python3 -B - $O/run/boot/bsp_user.ini $O/r.add <<'PY' || die "bsp_user.ini"
import sys
s = {}; o = []
for p in sys.argv[1:]:
    c = None
    for l in open(p, newline='').read().replace('\r', '').split('\n'):
        l = l.strip()
        if l.startswith('['): c = l[1:l.index(']')]; (c in s) or o.append(c); s.setdefault(c, {})
        elif '=' in l and c and l[0] not in ';#': k, v = l.split('=', 1); s[c][k.strip()] = v.strip()
open(sys.argv[1], 'w', newline='').write(''.join('[%s]\r\n%s' % (n, ''.join('%s=%s\r\n' % x for x in s[n].items())) for n in o))
PY
P=$PK
if [ -n "$INI" ]; then cp -al $PK $O/pkg || die "package links"; cp $PK/game/bsp_ultra.ini $O/ini.new && python3 -B -I $J/ini_set.py $O/ini.new $INI || die "ini $INI"; mv -f $O/ini.new $O/pkg/game/bsp_ultra.ini; P=$O/pkg; fi
ST=$(XDG_DATA_HOME=$O/state $PK/bsp.sh --selftest 2>&1 | tail -1); case "$ST" in *"SELFTEST PASS"*) ;; *) die "package self-test: $ST";; esac
mkdir -p $O/state/bsp; : > $O/state/bsp/selftest_ok_$(sha256sum $P/MANIFEST.tsv | cut -c1-16)
# GPU: lowest (memory MiB + 100 x utilization %, + 3000 for each flight of ours that has just taken it); 7 GB must be free; at most 4 flights of ours at once
# PERF=1 waits for a card of its own among our flights and takes GPU=n when the job names one (an A B A B row must stay on one card)
exec 9> $BASE/gpu.lock; GPU=${GPU:-}
while :; do flock 9; k=0; own=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && { k=$((k + 1)); [ -n "$GPU" ] && [ "$(cut -d' ' -f1 $q)" = "$GPU" ] && own=1; }; done; [ $k -lt 4 ] && { [ $PERF = 0 ] || [ $own = 0 ]; } && break; flock -u 9; sleep 3; done
G=$(nvidia-smi --query-gpu=index,pci.bus_id,memory.used,utilization.gpu,memory.free --format=csv,noheader,nounits | while IFS=', ' read -r i b m u f; do
  [ -z "$GPU" ] || [ "$i" = "$GPU" ] || continue; [ "$f" -ge 6000 ] || continue; k=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && [ "$(cut -d' ' -f1 $q)" = $i ] && k=$((k + 1)); done; echo "$((m + 100 * u + 3000 * k)) $i $b $u"; done | sort -n | head -1)
[ -n "$G" ] || die "no GPU with 6 GB free"
set -- $G; GI=$2; UT=$4; BUS=$(echo $3 | tr 'A-F' 'a-f' | sed 's/^0000//'); DP=pci-$(echo $BUS | tr ':.' '__'); echo "$GI $BUS $DP" > $O/gpu.txt; flock -u 9; exec 9>&-
SX="${SHOTS:-shot_clock=10}\nshot_dir=$O/shots"; [ $PERF = 0 ] || SX="$SX\ngpu_file=$O/gpu.csv\ngpu_clock=${FIRST:-21}\ngpu_until=$((PLAY - 3))\n[video]\nfps_cap=0\nvsync=0"
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI G64_INPUT DISPLAY WAYLAND_DISPLAY
export G64_TEST="mission=$ID;play=$PLAY;end=1${SPEED:+;speed=$SPEED}"; T0=$(date +%s)
env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DRI_PRIME=$DP \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="$SX" \
  ${ROPT:+BSP_RENDER_OPTIONS="$ROPT"} G64_LIMIT=$LIMIT G64_ARGS="skipLogos skipTitle" $ENVX \
  setsid nice -n 19 timeout -k 30 $((LIMIT + 200)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $O/out.txt 2>&1 &
wait $!; RC=$?
rm -rf $O/pkg
# view name <- shot: the shot taken after a "SKY view" line belongs to that view
python3 -B - $O <<'PY'
import glob, os, re, sys
o = sys.argv[1]; g = ''.join(open(p, encoding='utf-8', errors='replace').read() for p in (o + '/run/engine.log', o + '/run/guest64.log') if os.path.isfile(p))
v = sorted({(float(t), n) for n, t in re.findall(r'SKY view (\w+) t ([\d.]+)', g)}); f = open(o + '/views.tsv', 'w')
for p in sorted(glob.glob(o + '/shots/frame_*_clock*.png')):
    m = re.search(r'frame_(\d+)_clock(\d+)', p); c = int(m[2]) / 10.0; b = [n for t, n in v if t + 3 <= c]
    if b: f.write('%s\t%s\t%s\t%.1f\n' % (b[-1], os.path.basename(p), int(m[1]), c)); q = o + '/shots/' + b[-1] + '.png'; os.path.lexists(q) and os.remove(q); os.symlink(os.path.basename(p), q)
PY
# the game says nothing about a missing sky or cube file (it draws ERROR letters): look the files of the flown scene up, overlay first, any spelling
python3 -B - $O $GAME <<'PY' > $O/skyfiles.txt 2>&1
import os, re, sys
o, g = sys.argv[1:3]; t = open(o + '/run/guest64.log', errors='replace').read(); m = re.search(r'MISSION start \S+ \([^)]*\) (\S+\.scn)', t)
def find(rel):
    for r in (o + '/save', g):
        c = [r]
        for part in rel.replace('\\', '/').split('/'): c = [os.path.join(d, n) for d in c if os.path.isdir(d) for n in os.listdir(d) if n.lower() == part.lower()]
        if c: return c[0]
    return None
p = find(m[1]) if m else None; s = open(p, encoding='latin-1').read() if p else ''; print('SKYFILE scene', p)
k = lambda n: (re.findall(r'\b%s\s*=\s*S\s*"([^"]*)"' % n, s) or [''])[0]
sky, cube = k('Skybox'), k('ReflCubemap'); c = 'effects/HDR_' + cube[:-4]
for f in ['models/textures/hdr_%s_%s.dds' % (sky, x) for x in 'abc'] + [c + '.dds', c + '_ocean.dds']: 
    q = find(f); wh = [int.from_bytes(open(q, 'rb').read(20)[i:i + 4], 'little') for i in (16, 12)] if q else [0, 0]; full = 512 if f.endswith('_a.dds') else 1024
    if q and re.search(r'hdr_sky_20[123]_', f) and wh[0] < full: print('SKYFILE SMALL %s %dx%d' % (f, *wh)); continue
    print('SKYFILE ok %s <- %s' % (f, 'layer' if q.startswith(o) else 'data') if q else 'SKYFILE MISSING ' + f)
PY
echo "RUN $N rc $RC after $(($(date +%s) - T0)) s | $ID ${W}x$H $LEVEL render '$RENDER' ropt '$ROPT' | GPU $GI at $UT % | $PKGV $(sha256sum $PK/MANIFEST.tsv | cut -c1-16) | layer $([ -f $O/layer_id.txt ] && paste -sd' ' $O/layer_id.txt || echo none) | $(ls $O/shots | grep -c frame_) pictures, views $(cut -f1 $O/views.tsv | sort -u | paste -sd,)" | tee -a $O/remote.txt
grep -ahE 'MISSION (start|loaded|RESULT)|STOP:|guest fault|SKY ERROR|SKY start' $O/run/guest64.log $O/run/engine.log $O/out.txt 2>/dev/null | cut -c1-200 | sort -u | tail -8 | tee -a $O/remote.txt
touch $O/done
