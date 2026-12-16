#!/usr/bin/bash
# lg_test.sh [copy] NAME "ini line;ini line" "steps" : lg_test.ps1 without PowerShell on this PC. Package on the laptop LG in C:\BSP_test\one64, steps: probe.cpp, results -> obj/pkg/lg/NAME. Only when LG was given to you.
# SW="aiplanner=0;gui_cpp=0" before the command: other module switches for this run only.
# Refuses while a game runs there. Ends nothing by force: says what is left at the end.
cd "$(dirname "$0")/.."; H="${LG_HOST:?set LG_HOST=user@host of the test laptop}"; S="/c/Windows/System32/OpenSSH/ssh.exe -o BatchMode=yes -o ConnectTimeout=10 $H"; C="/c/Windows/System32/OpenSSH/scp.exe -q -o BatchMode=yes"; R=C:/BSP_test/one64; W='C:\BSP_test\one64'
left() { $S "tasklist /NH" < /dev/null | tr -d '\r' | grep -iE "^(bsp|battlestations|boot|replay|probe)" | awk '{print $1,$2}'; }
copy=; [ "$1" = copy ] && { copy=1; shift; }; n=$1; l=$(left); [ -n "$l" ] && { echo "REFUSED: running on LG: $l"; exit 1; }
if [ $copy ]; then rm -f obj/pkg/p.tar; /c/Windows/System32/tar.exe -cf obj/pkg/p.tar -C obj/pkg BSP64 probe.exe || exit 1; $C obj/pkg/p.tar $H:$R/p.tar || exit 1; $S "cd /d $W && rmdir /s /q BSP64\\bin 2>nul & tar -xf p.tar && del p.tar && certutil -hashfile BSP64\\bin\\boot.exe SHA256 | findstr /v :" < /dev/null; fi
T=obj/pkg/lgtmp; mkdir -p $T; { sed 's/\r$//; s|^game=.*|game=C:\\BSP_test|' obj/pkg/BSP64/boot.ini; echo; echo "$2" | tr ';' '\n'; } | sed 's/$/\r/' > $T/boot.ini; printf '@echo off\r\n"%s\\probe.exe" "%s\\BSP64\\Battlestations Pacific x64.exe" "%s\\out" %s\r\necho done > "%s\\fin.txt"\r\n' "$W" "$W" "$W" "$3" "$W" > $T/go.cmd
cp obj/pkg/BSP64/bin/clean/replace.ini $T/replace.ini; for x in ${SW//;/ }; do sed -i "s/^${x%%=*}=.*/$x\r/; \$a $x" $T/replace.ini; done; $C $T/replace.ini $H:$R/BSP64/bin/clean/replace.ini
$S "cd /d $W && (if exist out rmdir /s /q out) & (if exist fin.txt del fin.txt)" < /dev/null; $C $T/boot.ini $H:$R/BSP64/boot.ini && $C $T/go.cmd $H:$R/go.cmd || exit 1
$S "schtasks /create /tn BSPONE64 /tr $W\\go.cmd /sc once /st 23:59 /it /f >nul && schtasks /run /tn BSPONE64" < /dev/null | tail -1
for i in $(seq 100); do sleep 5; $S "if exist $W\\fin.txt echo FIN" < /dev/null 2>/dev/null | grep -q FIN && break; done; $S "schtasks /delete /tn BSPONE64 /f" < /dev/null > /dev/null
rm -rf obj/pkg/lg/$n; mkdir -p obj/pkg/lg/$n; $C -r "$H:$R/out/*" "$H:$R/BSP64/logs/*" obj/pkg/lg/$n; grep -v "before:\|front: in" obj/pkg/lg/$n/probe.txt; l=$(left); echo "left on LG: ${l:-nothing}"; grep -aE "STOP|game ends|sound and films|ms an update|MISSION RESULT" obj/pkg/lg/$n/guest64.log | tail -8 | cut -c1-220; ls obj/pkg/lg/$n/*.jpg > /dev/null 2>&1 && python obj/pkg/sheet.py $n; true
