#!/bin/bash
# shake_stage_win.sh [VARIANTS] - the packages of the shake flights on Windows (default "before after plant") for the shared kit: a program of shake_relink_win.py +
#   shake_tail.lua (SHK_TAIL, the same file the Linux flights use) on TRN9 + bsp_user.ini. Only those files travel; the rest is copied ON the machine from
#   SHK_BASE, the staged data package of the build the program is made from (B20.13c = pkg_a3705227bc19, its exe is C:/BSP/w/t4's freeze/boot.exe).
#   SHK_BIN = the staged package of the release the program is made from, when SHK_BASE (scripts and layers) is an older one; SHK_VER = its name.
#   plantN = the program "afterN" with [render] hull_decals_plant=1 (the ship pose of the picture before): its flight must FAIL.
set -e; HERE=$(cd "$(dirname "$0")" && pwd); R=$(cd "$HERE/../.." && pwd); K=${HD_WINKIT:-/d/BSP_work/kit/tools/win4060}; WORK=${SHK_WORK:-/d/BSP_work/max_decaljit/win}; P=$WORK/winpkg; VS=${1:-before after plant}
LP=${SHK_PKG:-/c/BSP/tmp/b2013c_pt/B20.13c_data_94146e83}; BASE=${SHK_BASE:-pkg_a3705227bc19}; TAIL=${SHK_TAIL:-$HERE/shake_tail.lua}; MM=${W4060_MACHINE:-win4060}; S=scripts/missions/traininggrounds/community_allied.lua; mkdir -p "$P"
for v in $VS; do X=$v; PL=0; case $v in plant*) X=after${v#plant}; PL=1;; esac; A=$P/SHK_$v/BSP64; rm -rf "${P:?}/SHK_$v"; mkdir -p "$A/bin/boot" "$A/user"
  cp -r "$LP/BSP64/user/scripts" "$A/user/"; mkdir -p "$A/user/$(dirname $S)"   # the runner compares the number of script files
  { cat "${BSP_GAME:-C:/BSP/BSP_Source/out/game}/$S"; echo; tr -d '\r' < "$TAIL"; } > "$A/user/$S"; cp "$R/out/shake_win/$X/boot.exe" "$A/Battlestations Pacific x64.exe"
  echo "SHK_$v ${SHK_VER:-B20.13c} $(cat "$R/out/shake_win/$X/what.txt")" > "$A/bin/build.txt"
  printf '[damage_fx]\r\nhull_decals=1\r\nquality=3\r\nlog_marks=200\r\n[damage_model]\r\nlog_hits=3000\r\nai_expected=0\r\n[render]\r\nhull_decals_probe=30000\r\n' > "$A/bin/boot/bsp_user.ini"; [ $PL = 0 ] || printf 'hull_decals_plant=1\r\n' >> "$A/bin/boot/bsp_user.ini"
  (cd "$A" && sha256sum "Battlestations Pacific x64.exe" bin/build.txt) > "$P/SHK_$v/SHA256.txt"; done
export W4060_MACHINE=$MM G=${G:-C:/BSP/g2d_wt}; L=; for v in $VS; do L="$L'SHK_$v=$(python -B "$K/../../v/$(tr -d '\r\n' < "$K/../../current")/tools/win4060/pkg_key.py" "$P/SHK_$v" | tr -d '\r')',"; done; echo "keys $L"; [ "${SHK_KEYS_ONLY:-0}" = 1 ] && exit 0
HERE="$K/../../v/$(tr -d '\r\n' < "$K/../../current")/tools/win4060"; . "$HERE/machine.sh"; mload $MM; T=$WORK/st_$$.tgz; (cd "$P" && tar -czf "$T" $(for v in $VS; do echo SHK_$v; done)); ls -la "$T"; PUT "$T" "$M_RF/shake_st.tgz"; rm "$T"
BINL=; [ -z "$SHK_BIN" ] || BINL="robocopy '$M_SHARE\\$SHK_BIN\\BSP64\\bin' (\$q+'\\BSP64\\bin') /MIR /MT:8 /NFL /NDL /NJH /NJS /NP | Out-Null"      # the program's own files (list of native functions, shaders) of its release: SHK_BASE's fit only its own exe
WR_T=900 Wr "\$t='$M_ROOT\\shake_st'; New-Item -ItemType Directory -Force \$t | Out-Null; tar -xzf '$M_ROOT\\shake_st.tgz' -C \$t; Remove-Item '$M_ROOT\\shake_st.tgz'
foreach(\$x in ${L%,}){ \$n,\$h=\$x.Split('='); \$p='$M_SHARE\\pkg_'+\$h; if(Test-Path \$p){\$n+' have '+\$h; continue}; if(-not (Test-Path '$M_SHARE\\$BASE\\_staged.txt')){'NO BASE $BASE'; break}; \$q=\$p+'.part_shake'; robocopy '$M_SHARE\\$BASE\\BSP64' (\$q+'\\BSP64') /E /MT:8 /NFL /NDL /NJH /NJS /NP | Out-Null
 $BINL
 robocopy (\$t+'\\'+\$n+'\\BSP64') (\$q+'\\BSP64') /E /IS /IT /NFL /NDL /NJH /NJS /NP | Out-Null
 'staged by shake '+(Get-Date -Format s)+' from $BASE' | Set-Content (\$q+'\\_staged.txt'); Rename-Item \$q ('pkg_'+\$h); \$n+' '+\$h+' '+@(Get-ChildItem \$p -Recurse -File).Count+' files '+(Get-Content (\$p+'\\BSP64\\bin\\build.txt'))+' exe '+(Get-FileHash (\$p+'\\BSP64\\Battlestations Pacific x64.exe')).Hash.Substring(0,12)+' '+((Get-Content (\$p+'\\BSP64\\bin\\boot\\bsp_user.ini')) -join ' ') }
Remove-Item -Recurse -Force \$t"
