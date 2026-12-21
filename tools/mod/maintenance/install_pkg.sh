#!/bin/bash
# install_pkg.sh <package folder BSP64> <build name> "<note>"
# Installs a 64-bit package (g6 layout) into the game folder; keeps user\ and boot.ini; backup first.
#
# g6 layout of the package folder (<pkg>\BSP64):
#   Battlestations Pacific x64.exe, README.txt, bin\**, boot.ini, setup\, user\
# A SHA256.txt (sha256sum format, paths relative to BSP64) sits next to BSP64 (or inside it) and is the
# package manifest. What is installed = every file of the package folder except boot.ini, user\ and setup\
# (those are the player's own settings / saves / dev setup and are never touched).
#
# Order is fixed:  1. verify everything (package, manifest, game, backup targets, free space) - NO writes
#                  2. backup into <name>.partial, verify it, only then rename to <name>
#                  3. install, verify every installed file against the package, check saves unchanged
# Any failure in 1 leaves the disk exactly as it was. A failure in 2 removes the partial backup again.
# A failure in 3 restores the game folder from the finished backup.
#
# Locations (defaults = the real ones; the automatic test sets them to temp folders):
#   BSP_GAME (game folder)  BSP_MOD (MOD folder: _backup_game64, install_log.txt, docs/handoff)
#   BSP_SAVES_BACKUP (folder that receives a copy of user\)
set -u
P="${1:-}"; N="${2:-}"; NOTE="${3:-}"
G="${BSP_GAME:-/c/BSP/BSP_Source/out/game}"
M="${BSP_MOD:-/c/BSP/Battlestation Pacifics/MOD}"
SV="${BSP_SAVES_BACKUP:-/d/BSP_backup/saves_x64}"
T=$(date +%Y%m%d_%H%M); H=$(date +%H:%M); D=$(date +%d/%m/%Y)

die() { echo "install_pkg: REFUSED (nothing changed): $*" >&2; exit 1; }
FAILPHASE=pre; BPART=""; SPART=""; TMPD=$(mktemp -d)
cleanup() {
  rc=$?
  if [ "$FAILPHASE" = backup ]; then [ -n "$BPART" ] && rm -rf "$BPART"; [ -n "$SPART" ] && rm -rf "$SPART"; fi
  rm -rf "$TMPD"; exit $rc
}
trap cleanup EXIT

# ---------------------------------------------------------------- 1. verify, no writes
[ -n "$P" ] && [ -n "$N" ] || die "usage: install_pkg.sh <package folder BSP64> <build name> \"<note>\""
[ -d "$P" ] || die "package folder not found: $P"
P=$(cd "$P" && pwd)

# game running? (any process whose exe lives under the game folder)
if command -v powershell >/dev/null 2>&1; then
  GW=$(cygpath -w "$G" 2>/dev/null || echo "$G")
  R=$(GW="$GW" powershell -NoProfile -Command '$g=$env:GW.TrimEnd("\")+"\*"; (Get-CimInstance Win32_Process | ? { $_.ExecutablePath -like $g }).Name' | tr -d '\r')
  [ -z "$R" ] || die "game runs: $R"
fi

# game folder
for f in "Battlestations Pacific x64.exe" bin/build.txt boot.ini; do [ -f "$G/$f" ] || die "game folder lacks $f ($G)"; done
[ -d "$G/user" ] || die "game folder lacks user ($G)"
[ -d "$G/_ultra_tools/docs" ] || die "game folder lacks _ultra_tools/docs ($G)"
[ -d "$M/docs/handoff" ] || die "no $M/docs/handoff"
[ -d "$M/_backup_game64" ] || die "no $M/_backup_game64"
[ -d "$SV" ] || die "no saves backup folder $SV"
for d in "$M" "$M/docs/handoff" "$M/_backup_game64" "$SV" "$G/_ultra_tools/docs" "$G" "$G/bin"; do [ -w "$d" ] || die "not writable: $d"; done

# package contents: required files, then the install list (g6 layout)
for f in "Battlestations Pacific x64.exe" bin/build.txt bin/clean/replace.ini; do [ -s "$P/$f" ] || die "package lacks $f ($P)"; done
PB=$(tr -d '\r\n ' < "$P/bin/build.txt")
[ "$PB" = "$N" ] || die "build name '$N' differs from the package's bin/build.txt '$PB'"
(cd "$P" && find . -type f ! -path './boot.ini' ! -path './user/*' ! -path './setup/*' -print0 | sed -z 's#^\./##' | LC_ALL=C sort -z) > "$TMPD/list"
NF=$(tr -cd '\0' < "$TMPD/list" | wc -c); [ "$NF" -gt 0 ] || die "package has no files to install"
tr '\0' '\n' < "$TMPD/list" | grep -qx 'bin/clean/replace.ini' || die "install list lacks replace.ini"

# manifest: every listed file must exist in the package and hash equal; every manifest line is checked
MF=""; for c in "$P/SHA256.txt" "$P/../SHA256.txt"; do [ -f "$c" ] && { MF="$c"; break; }; done
[ -n "$MF" ] || die "package has no SHA256.txt manifest"
NM=0
while IFS= read -r line; do
  line=${line%$'\r'}; [ -n "$line" ] || continue
  h=${line%% *}; f=${line#* }; f=${f#[ *]}; f=${f#\*}
  [[ "$h" =~ ^[0-9a-fA-F]{64}$ ]] || die "bad manifest line: $line"
  [ -f "$P/$f" ] || die "manifest lists $f, missing in package"
  a=$(sha256sum "$P/$f" | cut -d' ' -f1); [ "$a" = "${h,,}" ] || die "hash mismatch for $f (package damaged)"
  NM=$((NM+1))
done < "$MF"
[ "$NM" -gt 0 ] || die "manifest $MF is empty"
# the exe must be in the manifest (it is the package id)
grep -qi 'Battlestations Pacific x64\.exe' "$MF" || die "manifest does not list the exe"
# every install-list file must be readable
while IFS= read -r -d '' f; do [ -r "$P/$f" ] || die "unreadable package file $f"; done < "$TMPD/list"

# targets for the backup must not exist yet
O=$(tr -d '\r\n ' < "$G/bin/build.txt"); [ -n "$O" ] || die "game bin/build.txt is empty"
B="$M/_backup_game64/${O}_$T"; SB="$SV/$T"
[ ! -e "$B" ] && [ ! -e "$B.partial" ] || die "backup target exists: $B"
[ ! -e "$SB" ] && [ ! -e "$SB.partial" ] || die "saves backup target exists: $SB"

# free space: backup of what is replaced + saves, with 20% slack
need=0
need=$(cd "$G" && xargs -0 -r stat -c %s < "$TMPD/list" 2>/dev/null | awk '{s+=$1} END{printf "%.0f", s}'); need=${need:-0}   # one process for all files (one each took 10 minutes)
need=$((need + $(du -sb "$G/user" | cut -f1) * 2 + 1048576)); need=$((need + need / 5))
for d in "$M/_backup_game64" "$SV"; do
  free=$(df -Pk "$d" | awk 'NR==2{print $4*1024}'); [ "$free" -ge "$need" ] || die "not enough free space on $d (need $need, free $free)"
done
(cd "$G/user" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 -r sha256sum) > "$TMPD/saves_before"

# ---------------------------------------------------------------- 2. backup (staged, verified, then renamed)
FAILPHASE=backup; BPART="$B.partial"; SPART="$SB.partial"
mkdir -p "$BPART" "$SPART" || die "cannot create backup folders"
# files of the game that the install will replace, plus exe/boot.ini/user
(tr '\0' '\n' < "$TMPD/list"; echo "boot.ini") | while IFS= read -r f; do [ -f "$G/$f" ] && printf '%s\0' "$f"; done > "$TMPD/blist"
(cd "$G" && xargs -0 -r cp -p --parents -t "$BPART" < "$TMPD/blist") || { echo "install_pkg: backup copy failed, partial backup removed, game untouched" >&2; exit 1; }
cp -rp "$G/user" "$BPART/user" && cp -rp "$G/user" "$SPART/" || { echo "install_pkg: saves backup failed, partial backup removed, game untouched" >&2; exit 1; }
(cd "$G" && xargs -0 -r sha256sum < "$TMPD/blist") > "$TMPD/b_game"
(cd "$BPART" && xargs -0 -r sha256sum < "$TMPD/blist") | diff -q - "$TMPD/b_game" >/dev/null || { echo "install_pkg: backup verify failed, partial backup removed, game untouched" >&2; exit 1; }
diff -rq "$G/user" "$BPART/user" >/dev/null && diff -rq "$G/user" "$SPART/user" >/dev/null || { echo "install_pkg: saves backup verify failed, partial backup removed, game untouched" >&2; exit 1; }
mv "$SPART" "$SB" && mv "$BPART" "$B" || { echo "install_pkg: backup rename failed" >&2; exit 1; }
FAILPHASE=install; BPART=""; SPART=""
# files that do not exist in the game yet (to remove again on rollback)
while IFS= read -r -d '' f; do [ -e "$G/$f" ] || printf '%s\0' "$f"; done < "$TMPD/list" > "$TMPD/newfiles"

rollback() {
  echo "install_pkg: FAILED during install, restoring $B" >&2
  (cd "$B" && xargs -0 -r cp -p --parents -t "$G" < "$TMPD/blist"); xargs -0 -r -I{} rm -f "$G/{}" < "$TMPD/newfiles"
  echo "install_pkg: game folder restored from backup (backup kept: $B)" >&2; exit 1
}

# ---------------------------------------------------------------- 3. install + verify
(cd "$P" && xargs -0 -r cp -p --parents -t "$G" < "$TMPD/list") || rollback
(cd "$P" && xargs -0 -r sha256sum < "$TMPD/list") > "$TMPD/p_hash"
(cd "$G" && xargs -0 -r sha256sum < "$TMPD/list") | diff -q - "$TMPD/p_hash" >/dev/null || rollback
(cd "$G/user" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 -r sha256sum) | diff -q - "$TMPD/saves_before" >/dev/null && echo SAVES_UNCHANGED || rollback
cmp -s "$B/boot.ini" "$G/boot.ini" || rollback
printf "%s" "$N" > "$G/bin/build.txt"
S=$(sha256sum "$G/Battlestations Pacific x64.exe" | cut -c1-12)
for f in "$M/install_log.txt" "$G/_ultra_tools/docs/install_log.txt"; do echo "$D $H $N (exe $S) -> out\\game. $NOTE Lùi: _backup_game64\\${O}_$T." >> "$f"; done
echo "- $H CÀI $N (exe $S). $NOTE Lùi: ${O}_$T." >> "$M/docs/handoff/COORDINATOR.md"
echo "installed $N $S ($NF files), backup $B"
grep less_draws "$G/boot.ini"
FAILPHASE=done
