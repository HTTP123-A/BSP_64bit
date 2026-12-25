#!/bin/bash
# stage_win.sh MODELS_DIR [BASE_PKG] - three light packages (on, dbg, off) of the ammo flight for the shared kit: relink_win.py's program + ammo_tail.lua + fixed models + bsp_user.ini.
#   Only those files travel; the rest is copied ON the machine from BASE_PKG (the staged HD_PKG, default TRAIN3_data). Then HD_AMMO.sh win flies them by their key.
set -e; HERE=$(cd "$(dirname "$0")" && pwd); R=$(cd "$HERE/../.." && pwd); MD=${1:?models dir}; BASE=${2:-pkg_a22a82ad9eb9}; K=${HD_WINKIT:-/d/BSP_work/kit/tools/win4060}; P=${HD_WORK:-/d/BSP_work/hulldecal_t3}/winpkg LP=${HD_PKG:-/d/BSP_work/train3/package/TRAIN3_data}
S=scripts/missions/traininggrounds/community_allied.lua; rm -rf "${P:?}"; mkdir -p "$P"; MM=${W4060_MACHINE:-win4060}
! find "$MD/models" -iname 'salem*' -o -iname 'kirov*' -o -iname 'stereg*' | grep -q . || { echo "REFUSED: a private model in $MD"; exit 2; }
for v in on dbg off; do D=1; G2=0; [ $v = dbg ] && G2=2; [ $v = off ] && D=0; A=$P/HD_$v/BSP64; mkdir -p "$A/bin/boot" "$A/user/$(dirname $S)"
  cp -r "${HD_SCRIPTS:-$LP/BSP64/user/scripts}/." "$A/user/scripts/"   # the runner compares the number of script files
  { cat "${BSP_GAME:-C:/BSP/BSP_Source/out/game}/$S"; echo; cat "$HERE/ammo_tail.lua"; } > "$A/user/$S"; cp -r "$MD/models" "$A/user/"
  cp -l "$R/out/hulldecal_win/boot.exe" "$A/Battlestations Pacific x64.exe" 2>/dev/null || cp "$R/out/hulldecal_win/boot.exe" "$A/Battlestations Pacific x64.exe"
  echo "HD_$v $(git -C "$R" rev-parse --short=9 HEAD) (t3prep 57442efbd + 3 units)" > "$A/bin/build.txt"
  printf '[damage_fx]\r\nhull_decals=%s\r\nquality=3\r\nlog_marks=200\r\n[damage_model]\r\nlog_hits=3000\r\nai_expected=0\r\n[render]\r\nhull_decals_dbg=%s\r\n' $D $G2 > "$A/bin/boot/bsp_user.ini"
  (cd "$A" && sha256sum "Battlestations Pacific x64.exe" bin/build.txt) > "$P/HD_$v/SHA256.txt"; done
key() { local PK=$1 VAR H RP M_SHARE; . <(sed -n '/^VAR=\$(cd "\$PK/p' $K/w4060_run.sh); . <(sed -n '/^H=\$( {/p' $K/w4060_run.sh | sed 's/; RP=.*//'); echo $H; }   # the runner's own two lines
export W4060_MACHINE=$MM G=${G:-C:/BSP/g2d_wt}; L=; for v in on dbg off; do L="$L'HD_$v=$(key "$P/HD_$v")',"; done; echo "keys $L"; [ "${HD_KEYS_ONLY:-0}" = 1 ] && exit 0
HERE=$K; . $K/machine.sh; mload $MM; T=$P/st.tgz; (cd "$P" && tar -czf st.tgz HD_on HD_dbg/BSP64/bin HD_off/BSP64/bin); ls -la "$T"; PUT "$T" "$M_RF/hulldecal_st.tgz"; rm "$T"
WR_T=900 Wr "\$t='$M_ROOT\\hulldecal_st'; New-Item -ItemType Directory -Force \$t | Out-Null; tar -xzf '$M_ROOT\\hulldecal_st.tgz' -C \$t; Remove-Item '$M_ROOT\\hulldecal_st.tgz'
foreach(\$x in ${L%,}){ \$n,\$h=\$x.Split('='); \$p='$M_SHARE\\pkg_'+\$h; if(Test-Path \$p){\$n+' have '+\$h; continue}; \$q=\$p+'.part_hulldecal'; robocopy '$M_SHARE\\$BASE\\BSP64' (\$q+'\\BSP64') /E /MT:8 /NFL /NDL /NJH /NJS /NP | Out-Null
 robocopy (\$t+'\\HD_on\\BSP64') (\$q+'\\BSP64') /E /IS /IT /NFL /NDL /NJH /NJS /NP | Out-Null; robocopy (\$t+'\\'+\$n+'\\BSP64\\bin') (\$q+'\\BSP64\\bin') /E /IS /IT /NFL /NDL /NJH /NJS /NP | Out-Null
 'staged by hulldecal '+(Get-Date -Format s)+' from $BASE' | Set-Content (\$q+'\\_staged.txt'); Rename-Item \$q ('pkg_'+\$h); \$n+' '+\$h+' '+@(Get-ChildItem \$p -Recurse -File).Count+' files '+(Get-Content (\$p+'\\BSP64\\bin\\build.txt'))+' '+(Get-Item (\$p+'\\BSP64\\user\\models\\ships\\japan\\kongo_ultra.mmod')).Length+' '+((Get-Content (\$p+'\\BSP64\\bin\\boot\\bsp_user.ini')) -join ' ') }
Remove-Item -Recurse -Force \$t"
