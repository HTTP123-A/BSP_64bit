#!/bin/bash
# a40_fly.sh NAME "test.ini keys;..." "boot.ini extra lines;..." step step ...
# Headless flight of the x64 game on the A40 under Wine 11 + DXVK on Xvfb (Wine/DXVK - logic only: never judge fps or pictures from here).
# Same steps as autotrain/tour.py (probe.exe presses keys inside Wine). Package: pkg/BSP64, data: game/. Output: runs/NAME.
# One flight at a time (flock). Picks the A40 with the most free memory (needs >= 6 GB free), nice 19.
B=$HOME/bsp_farm/bspgame; cd $B || exit 2
NAME=${1:?name}; TINI=$2; BINI=$3; shift 3
exec 9>$B/flight.lock; flock -w ${A40_LOCK_WAIT:-3600} 9 || { echo "INFRA: flight lock busy"; exit 2; }
bash $HOME/bsp_farm/bin/disk_guard.sh fly 2>&1 9>&- || { echo "INFRA: disk guard refused the flight (tools/a40/disk_guard.sh: >= 40 GB free on the shared /E)"; exit 2; }   # 23.12: runs/ untouched 2 days go first
. $B/env.sh
pgrep -f "Xvfb :${XDISP:-77}" >/dev/null || { nohup nice -n19 Xvfb :${XDISP:-77} -screen 0 1920x1080x24 -nolisten tcp > $B/xvfb.log 2>&1 & sleep 2; }
read IDX BUS FREE < <(nvidia-smi --query-gpu=index,pci.bus_id,memory.free --format=csv,noheader,nounits | tr -d ',' | sort -k3 -n -r | head -1)
[ "${FREE:-0}" -ge 6000 ] || { echo "INFRA: no A40 with 6 GB free (best $IDX: $FREE MB), others are busy: wait"; exit 2; }
B4=$(echo $BUS | sed 's/^0000//; s/^\(....\):\(..\):\(..\)\.\(.\)$/\1_\2_\3_\4/' | tr 'A-F' 'a-f')
export DRI_PRIME=pci-$B4 MESA_VK_DEVICE_SELECT_FORCE_DEFAULT_DEVICE=1
O=$B/runs/$NAME; rm -rf $O; mkdir -p $O; P=$B/${A40_PKG:-pkg}/BSP64; [ -d "$P" ] || { echo "INFRA: no package $P"; exit 2; }
mkdir -p $WINEPREFIX/dosdevices; ln -sfn $B $WINEPREFIX/dosdevices/g:
[ -f $P/boot.ini.base ] || cp $P/boot.ini $P/boot.ini.base
{ sed 's/\r$//; s/^game=.*/game=G:\\game/' $P/boot.ini.base; echo; echo box=0; echo "$BINI" | tr ';' '\n' | grep .; } | sed 's/$/\r/' > $P/boot.ini
SHM=/dev/shm/bsp_farm/bspgame; mkdir -p $SHM; U=$(du -sm /dev/shm/bsp_farm | cut -f1); [ "$U" -le 25000 ] || { echo "INFRA: /dev/shm/bsp_farm holds $U MB (limit 30 GB): move old runs out of $SHM/logs first"; exit 2; }
# 17/12: the package's whole logs folder (guest64.log, calls.txt, captures + snapshot) lives in RAM: writes to the shared /E disk (often 100 % busy)
# 19/12 faultsim4: cpp_globals.txt (capture_calls.txt gfile=boot\\cpp_globals.txt) is copied too: without it no global was ever captured.
# stalled the game for minutes and made the quit miss its 20 s (exit 259). The train's own logs folder stays as logs_disk (capture_calls.txt read from it).
[ -L $P/logs ] || { [ -d $P/logs ] && mv $P/logs $P/logs_disk; }; mkdir -p $P/logs_disk/boot
L=$SHM/logs/$NAME; rm -rf $L; mkdir -p $L/boot/captures; ln -sfn $L $P/logs
cp $P/logs_disk/boot/capture_calls.txt $P/logs_disk/boot/cpp_globals.txt $L/boot/ 2>/dev/null; [ -n "$A40_COUNT_KEEP" ] && cp $P/logs_disk/boot/count_calls.txt $L/boot/ 2>/dev/null
rm -rf $P/bin/test
[ -n "$A40_COUNT_KEEP" ] || printf '*\r\n' > $P/logs/boot/count_calls.txt
if [ -n "$TINI" ] || [ -n "$A40_TESTALWAYS" ]; then mkdir -p $P/bin/test; cp $B/tools/bsp_test.dll $P/bin/test/; { echo enabled=1; echo "$TINI" | tr ';' '\n' | grep .; } | sed 's/$/\r/' > $P/bin/test/test.ini; cp $P/bin/test/test.ini $O/; fi
echo "Wine/DXVK - logic only: never judge fps or pictures of this run, never compare its images with the Lenovo" > $O/LABEL.txt
echo "$(date +%T) flight $NAME on GPU $IDX ($BUS, $FREE MB free) - Wine/DXVK - logic only" | tee $O/a40.txt
T0=$(date +%s)
timeout -k 30 ${A40_TIMEOUT:-2400} nice -n19 wine 'G:\tools\probe.exe' "G:\\$(echo ${A40_PKG:-pkg} | tr / '\\')\\BSP64\\Battlestations Pacific x64.exe" "G:\\runs\\$NAME\\out" "$@" > $O/wine_stdout.txt 2>&1 9>&-; RC=$?
echo "$(date +%T) wine rc=$RC after $(( $(date +%s) - T0 )) s" | tee -a $O/a40.txt
wineserver -k 2>/dev/null; sleep 2
cp -r $O/out/* $O/ 2>/dev/null; cp $L/*.log $L/*.txt $O/ 2>/dev/null; cp $L/boot/calls.txt $O/ 2>/dev/null
if [ -n "$(ls $L/boot/captures)" ]; then mv $L/boot/captures $O/captures; fi; rm -rf $L   # 17/12 coordinator: /dev/shm is shared RAM - captures move to the run folder on disk after the run (the game wrote them to RAM)

l=$O/guest64.log; echo "SUMMARY $NAME (Wine/DXVK - logic only): guest64 lines $(wc -l < $l 2>/dev/null), guest faults $(grep -ac 'guest fault' $l 2>/dev/null), STOP $(grep -ac STOP $l 2>/dev/null), K2_DEAD_CALL $(grep -ac K2_DEAD_CALL $l 2>/dev/null), K3 [$(grep -a 'K3: ' $l 2>/dev/null | tail -1 | grep -o '[0-9]* bypass')], start-file exit [$(grep -a 'exit code of the start file' $O/probe.txt 2>/dev/null | tail -1 | grep -o 'file -\?[0-9]*')]" | tee -a $O/a40.txt
