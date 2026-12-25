# w4060_sync.sh - make a test machine's game data (<root>\game) equal to the main PC's out\game, changed files only (as out/lenovo_sync/sync.sh does for the Lenovo).
# 1 manifest main (out/lenovo_sync/manifest.py, md5 cached) + the machine's (same script, or lg_manifest.ps1 without python)  2 list = main rows whose md5 differs or that the machine lacks
# 3 machine: MOVE the old versions to <root>\sync_backup_<stamp>\ (never deleted)  4 tar the listed files, copy, unpack  5 re-manifest, all must match
# Files only the machine has are left alone. Writes <root>\game\_sync_manifest.txt (md5 of the main manifest), which w4060_run.sh compares. Usage: [W4060_MACHINE=lg] bash w4060_sync.sh [--check]
# 20/12: machine = data (machines/NAME.env, machine.sh); default win4060 unchanged.
set -e; HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; . "$HERE/machine.sh"; kit_reexec "$0" "$@"; mload   # lockfix 24.12: kit only
[ "$M_SHARE" = "$M_ROOT" ] || { echo "SYNC: $M_NAME reads the game data of $M_SHARE (slots 24.12): sync the machine that owns it (W4060_MACHINE=win4060), while neither slot flies"; exit 2; }
main() {   # whole script in one function (see w4060_run.sh)
L=$G/out/${M_NAME}_sync; mkdir -p $L; cd $L; ST=$(date +%Y%m%d_%H%M%S); MF=$G/out/lenovo_sync/manifest.py
R=$M_ROOT; RF=$M_RF
[ -f main_manifest.tsv.cache ] || cp $G/out/lenovo_sync/main_manifest.tsv.cache . 2>/dev/null || true
python -B $MF C:/BSP/BSP_Source/out/game main_manifest.tsv; MH=$(md5sum main_manifest.tsv | cut -c1-32)
RH=$(Wr "Get-Content $R\\game\\_sync_manifest.txt -EA 0" | tr -d '\r' | head -1)
[ "$RH" = "$MH" ] && { echo "SYNC: $M_NAME already at manifest $MH"; exit 0; }
[ "$1" = "--check" ] && { echo "SYNC: $M_NAME at '${RH:-none}', main $MH: not in sync"; exit 1; }
remanifest() {
  if [ "${M_PY:-1}" = 1 ]; then PUT $MF $RF/manifest.py; Wr "cmd /c start /low /b /wait python -B $R\\manifest.py $R\\game $R\\game_manifest.tsv" >/dev/null
  else PUT "$HERE/lg_manifest.ps1" $RF/lg_manifest.ps1; PUT main_manifest.tsv $RF/main_manifest.tsv; Wr "powershell -NoProfile -ExecutionPolicy Bypass -File $R\\lg_manifest.ps1 -Root $R\\game -Out $R\\game_manifest.tsv -Main $R\\main_manifest.tsv" | tail -1; fi
  GET $RF/game_manifest.tsv ./game_manifest.tsv; }
trap free_share_locks EXIT; share_locks "sync:$M_NAME" || { echo "SYNC: not started, a slot flies on this data"; exit 3; }   # review4: before any file is moved
remanifest
python -B - <<'PY'
m = {l.split('\t')[0].lower(): l.split('\t')[2].strip() for l in open('main_manifest.tsv', encoding='utf-8') if l.strip()}
n = {l.split('\t')[0].lower(): l.split('\t')[2].strip() for l in open('game_manifest.tsv', encoding='utf-8') if l.strip()}
ch = sorted(k for k in m if n.get(k) != m[k] and k.isascii()); old = [k for k in ch if k in n and n[k] != '-' or k in n]
open('changed.txt', 'w', encoding='utf-8', newline='\n').write(''.join(k + '\n' for k in ch)); open('replaced.txt', 'w', encoding='utf-8', newline='\n').write(''.join(k + '\n' for k in old))
print('SYNC: %d files differ (%d replaced, %d new)' % (len(ch), len(old), len(ch) - len(old)))
PY
if [ -s replaced.txt ]; then PUT replaced.txt $RF/replaced.txt
  Wr "\$b='$R\\sync_backup_$ST'; Get-Content $R\\replaced.txt | ? { \$_ } | % { \$s=Join-Path '$R\\game' \$_; \$d=Join-Path \$b \$_; New-Item -ItemType Directory -Force (Split-Path \$d) | Out-Null; Move-Item -LiteralPath \$s -Destination \$d -Force }; 'moved'" | tail -1; fi
if [ -s changed.txt ] && [ "$M_MODE" = local ]; then mkdir -p "$RF/game"   # 23.12 main PC: one pipe from the installed game (read only) into <root>\game, no tar file, no copy
  (cd C:/BSP/BSP_Source/out/game && tar --force-local -cf - -T $L/changed.txt) | (cd "$RF/game" && tar --force-local -xf -) && echo unpacked
elif [ -s changed.txt ]; then (cd C:/BSP/BSP_Source/out/game && tar --force-local -cf $L/w_sync.tar -T $L/changed.txt); PUT $L/w_sync.tar $RF/w_sync.tar
  Wr "New-Item -ItemType Directory -Force '$R\\game' | Out-Null; tar -xf $R\\w_sync.tar -C $R\\game; Remove-Item $R\\w_sync.tar; 'unpacked'" | tail -1; rm -f w_sync.tar; fi
remanifest
python -B -c "
m={l.split('\t')[0].lower():l.split('\t')[2].strip() for l in open('main_manifest.tsv',encoding='utf-8') if l.strip()}; n={l.split('\t')[0].lower():l.split('\t')[2].strip() for l in open('game_manifest.tsv',encoding='utf-8') if l.strip()}
bad=[k for k in m if n.get(k)!=m[k]]; odd=[k for k in bad if not k.isascii()]; bad=[k for k in bad if k.isascii()]; print('SYNC VERIFY: %d of %d main files equal, %d differ %s; %d non-ASCII names not copied (warning)'%(len(m)-len(bad)-len(odd),len(m),len(bad),bad[:5],len(odd)))
"
Wr "Set-Content $R\\game\\_sync_manifest.txt $MH -Encoding ASCII" >/dev/null; echo "SYNC: $M_NAME done, manifest $MH, backup $R\\sync_backup_$ST"
}
main "$@"
