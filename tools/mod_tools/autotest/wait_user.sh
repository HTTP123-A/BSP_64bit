# wait_user.sh DLL8 : waits until a session of the user with this DLL has played > 2 min and ended, prints the numbers
L=/c/BSP/BSP_Source/out/game/bsp_ultra.log; D=$1; O=/tmp/user_$D.log
for i in $(seq 1 900); do sleep 12
 [ $(( $(date +%s) - $(stat -c %Y $L) )) -gt 45 ] || continue
 N=$(grep -an "loaded md5 $D" $L | tail -1 | cut -d: -f1); [ -n "$N" ] || continue
 tail -n +$N $L > $O; [ $(grep -ac "r4: last 600 frames" $O) -ge 12 ] && break
done
echo "$(head -1 $O | cut -c1-12) .. $(tail -1 $O | cut -c1-12)"; grep -aE "CRASH|heapcheck_bad=[1-9]" $O | head -3; grep -a "list '" $O | cut -c1-100
grep -a "r4: last 600 frames" $O | sed -E 's/^\[([0-9:]{8}).*frames: ([0-9]+)\..*/\1:\2/' | tr '\n' ' '; echo; grep -a "frame_packet scne:" $O | tail -1 | cut -c1-450; grep -a "HITCH summary" $O | tail -2 | cut -c1-700; tail -n 1 /c/BSP/BSP_Source/out/game/bsp_entry.log | cut -c1-150
