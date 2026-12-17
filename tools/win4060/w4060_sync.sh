# w4060_sync.sh - make win4060's game data (D:\test\w4060\game) equal to the main PC's out\game, changed files only (as out/lenovo_sync/sync.sh does for the Lenovo).
# 1 manifest main (tools/build/.. out/lenovo_sync/manifest.py, md5 cached) + win4060 (same script, low priority)  2 list = main rows whose md5 differs or that win4060 lacks
# 3 win4060: MOVE the old versions to D:\test\w4060\sync_backup_<stamp>\ (never deleted)  4 tar the listed files, copy through the jump host, unpack  5 re-manifest, all must match
# Files only win4060 has are left alone. Writes D:\test\w4060\game\_sync_manifest.txt (md5 of the main manifest), which w4060_run.sh compares. Usage: bash w4060_sync.sh [--check]
set -e; HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; CFG=$G/out/win4060_ssh.txt; read JUMP ALIAS < "$CFG"
L=$G/out/w4060_sync; mkdir -p $L; cd $L; ST=$(date +%Y%m%d_%H%M%S); MF=$G/out/lenovo_sync/manifest.py
J() { ssh -o BatchMode=yes -o ConnectTimeout=15 $JUMP "$@"; }
W() { local e; e=$(printf '%s' "$1" | iconv -f utf-8 -t utf-16le | base64 -w0); J "ssh -o BatchMode=yes $ALIAS \"powershell -NoProfile -EncodedCommand $e\"" 2>&1 | grep -av '^#< CLIXML\|^<Objs'; }
put() { J "mkdir -p w4060_xfer" && scp -q -o BatchMode=yes "$1" $JUMP:w4060_xfer/ && J "scp -q -o BatchMode=yes w4060_xfer/$(basename "$1") $ALIAS:D:/test/w4060/ && rm -f w4060_xfer/$(basename "$1")"; }
get() { J "scp -q -o BatchMode=yes $ALIAS:D:/test/w4060/$1 w4060_xfer/$1" && scp -q -o BatchMode=yes $JUMP:w4060_xfer/$1 ./$1; }
[ -f main_manifest.tsv.cache ] || cp $G/out/lenovo_sync/main_manifest.tsv.cache . 2>/dev/null || true
python -B $MF C:/BSP/BSP_Source/out/game main_manifest.tsv; MH=$(md5sum main_manifest.tsv | cut -c1-32)
RH=$(W "Get-Content D:\\test\\w4060\\game\\_sync_manifest.txt -EA 0" | tr -d '\r' | head -1)
[ "$RH" = "$MH" ] && { echo "SYNC: win4060 already at manifest $MH"; exit 0; }
[ "$1" = "--check" ] && { echo "SYNC: win4060 at '${RH:-none}', main $MH: not in sync"; exit 1; }
remanifest() { put $MF; W "cmd /c start /low /b /wait python -B D:\\test\\w4060\\manifest.py D:\\test\\w4060\\game D:\\test\\w4060\\game_manifest.tsv"; get game_manifest.tsv; }
remanifest
python -B - <<'PY'
m = {l.split('\t')[0]: l.split('\t')[2].strip() for l in open('main_manifest.tsv', encoding='utf-8') if l.strip()}
n = {l.split('\t')[0]: l.split('\t')[2].strip() for l in open('game_manifest.tsv', encoding='utf-8') if l.strip()}
ch = sorted(k for k in m if n.get(k) != m[k] and k.isascii()); old = [k for k in ch if k in n]
open('changed.txt', 'w', encoding='utf-8', newline='\n').write(''.join(k + '\n' for k in ch)); open('replaced.txt', 'w', encoding='utf-8', newline='\n').write(''.join(k + '\n' for k in old))
print('SYNC: %d files differ (%d replaced, %d new)' % (len(ch), len(old), len(ch) - len(old)))
PY
if [ -s replaced.txt ]; then put replaced.txt
  W "\$b='D:\\test\\w4060\\sync_backup_$ST'; Get-Content D:\\test\\w4060\\replaced.txt | ? { \$_ } | % { \$s=Join-Path 'D:\\test\\w4060\\game' \$_; \$d=Join-Path \$b \$_; New-Item -ItemType Directory -Force (Split-Path \$d) | Out-Null; Move-Item -LiteralPath \$s -Destination \$d }; 'moved to ' + \$b"; fi
if [ -s changed.txt ]; then (cd C:/BSP/BSP_Source/out/game && tar --force-local -cf $L/w_sync.tar -T $L/changed.txt); put w_sync.tar
  W "tar -xf D:\\test\\w4060\\w_sync.tar -C D:\\test\\w4060\\game; Remove-Item D:\\test\\w4060\\w_sync.tar; 'unpacked'"; rm -f w_sync.tar; fi
remanifest
python -B -c "
m={l.split('\t')[0]:l.split('\t')[2].strip() for l in open('main_manifest.tsv',encoding='utf-8') if l.strip()}; n={l.split('\t')[0]:l.split('\t')[2].strip() for l in open('game_manifest.tsv',encoding='utf-8') if l.strip()}
bad=[k for k in m if n.get(k)!=m[k]]; odd=[k for k in bad if not k.isascii()]; bad=[k for k in bad if k.isascii()]; print('SYNC VERIFY: %d of %d main files equal on win4060, %d differ %s; %d non-ASCII names not copied (warning)'%(len(m)-len(bad)-len(odd),len(m),len(bad),bad[:5],len(odd))); raise SystemExit(1 if bad else 0)"
W "Set-Content D:\\test\\w4060\\game\\_sync_manifest.txt $MH -Encoding ASCII" >/dev/null; echo "SYNC: done, manifest $MH, backup D:\\test\\w4060\\sync_backup_$ST"
