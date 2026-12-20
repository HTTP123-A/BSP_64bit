#!/bin/bash
# Automatic test for install_pkg.sh. Temp dirs only: never touches the real game (out\game), saves or backups.
# Fake game + fake package in the g6 layout of B10.95 (fixtures/pkg_b1095_layout.txt = file list of the real
# package, content synthesized). Run: bash tools/mod/maintenance/test_install_pkg.sh   (exit 0 = all pass)
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
SCRIPT="$HERE/install_pkg.sh"; LAYOUT="$HERE/fixtures/pkg_b1095_layout.txt"
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
FAILS=0
ok()   { echo "  ok   $1"; }
bad()  { echo "  FAIL $1"; FAILS=$((FAILS+1)); }
check() { if eval "$2"; then ok "$1"; else bad "$1"; fi; }

# env: real locations are never used
mkenv() { # $1 = case dir
  C="$1"; rm -rf "$C"; mkdir -p "$C"
  export BSP_GAME="$C/game" BSP_MOD="$C/MOD" BSP_SAVES_BACKUP="$C/saves_backup"
  mkdir -p "$BSP_GAME/bin/clean" "$BSP_GAME/user/user_folders/x" "$BSP_GAME/_ultra_tools/docs" "$BSP_MOD/_backup_game64" "$BSP_MOD/docs/handoff" "$BSP_SAVES_BACKUP"
  echo "old exe" > "$BSP_GAME/Battlestations Pacific x64.exe"; echo "old replace" > "$BSP_GAME/bin/clean/replace.ini"
  printf 'B10.94' > "$BSP_GAME/bin/build.txt"; echo "old pdb" > "$BSP_GAME/bin/boot.pdb"; echo "old readme" > "$BSP_GAME/README.txt"
  echo "game=KEEP_ME" > "$BSP_GAME/boot.ini"; echo "SAVE1" > "$BSP_GAME/user/user_folders/x/save"
  PK="$C/pkg/B10.95/BSP64"; mkdir -p "$PK"
  while IFS= read -r f; do mkdir -p "$PK/$(dirname "$f")"; echo "new content of $f" > "$PK/$f"; done < "$LAYOUT"
  printf 'B10.95' > "$PK/bin/build.txt"; echo "PACKAGE boot.ini must not be installed" > "$PK/boot.ini"
  echo "PACKAGE SAVE must not be installed" > "$PK/user/user_folders/csidl_5/Battlestations-Pacific/save/0/player" 2>/dev/null
  (cd "$PK" && sha256sum "Battlestations Pacific x64.exe" bin/boot.pdb bin/clean/replace.ini | sed 's/ /  /;s/  \(.*\)$/ *\1/' ) > "$C/pkg/B10.95/SHA256.txt"
}
snap() { (cd "$1" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 -r sha256sum; find . -type d | LC_ALL=C sort) | sha256sum | cut -c1-16; }
run() { bash "${SCRIPT_UNDER_TEST:-$SCRIPT}" "$PK" "${BUILD:-B10.95}" "test note" > "$C/out.txt" 2> "$C/err.txt"; echo $? > "$C/rc"; }
rc() { cat "$C/rc"; }
nobackup() { [ -z "$(ls -A "$BSP_MOD/_backup_game64")" ] && [ -z "$(ls -A "$BSP_SAVES_BACKUP")" ]; }

happy_case() { # used for the real script and for the mutated one
  mkenv "$W/happy"; run
  check "happy: exit 0" '[ "$(rc)" = 0 ]'
  check "happy: exe replaced"       'cmp -s "$PK/Battlestations Pacific x64.exe" "$BSP_GAME/Battlestations Pacific x64.exe"'
  check "happy: replace.ini equal"  'cmp -s "$PK/bin/clean/replace.ini" "$BSP_GAME/bin/clean/replace.ini"'
  check "happy: build.txt = B10.95" '[ "$(cat "$BSP_GAME/bin/build.txt")" = B10.95 ]'
  check "happy: every package file (minus boot.ini/user/setup) installed equal" \
    'bad_n=0; while IFS= read -r f; do cmp -s "$PK/$f" "$BSP_GAME/$f" || bad_n=$((bad_n+1)); done < <(cd "$PK" && find . -type f ! -path ./boot.ini ! -path "./user/*" ! -path "./setup/*" | sed "s#^\./##"); [ $bad_n = 0 ]'
  check "happy: boot.ini untouched"  '[ "$(cat "$BSP_GAME/boot.ini")" = "game=KEEP_ME" ]'
  check "happy: saves untouched"     '[ "$(cat "$BSP_GAME/user/user_folders/x/save")" = SAVE1 ] && [ ! -e "$BSP_GAME/user/user_folders/csidl_5" ]'
  check "happy: setup/ not installed" '[ ! -e "$BSP_GAME/setup" ]'
  check "happy: backup holds old files" '[ "$(cat "$BSP_MOD"/_backup_game64/B10.94_*/bin/boot.pdb)" = "old pdb" ] && [ -f "$BSP_MOD"/_backup_game64/B10.94_*/user/user_folders/x/save ]'
  check "happy: saves copy made"     '[ "$(cat "$BSP_SAVES_BACKUP"/*/user/user_folders/x/save)" = SAVE1 ]'
  check "happy: no .partial left"    '[ -z "$(find "$C" -name "*.partial")" ]'
  check "happy: logs written"        'grep -q "B10.95" "$BSP_MOD/install_log.txt" && grep -q "B10.95" "$BSP_GAME/_ultra_tools/docs/install_log.txt" && grep -q "B10.95" "$BSP_MOD/docs/handoff/COORDINATOR.md"'
}

refuse_case() { # $1 name; env prepared+broken by caller; asserts refusal and zero change
  local before_game before_mod; before_game=$2; before_mod=$3
  run
  check "$1: refused (exit != 0)" '[ "$(rc)" != 0 ]'
  check "$1: game dir byte-identical" '[ "$(snap "$BSP_GAME")" = "$before_game" ]'
  check "$1: no backup / partial backup / saves copy created" 'nobackup'
  check "$1: MOD dir unchanged (no logs)" '[ "$(snap "$BSP_MOD")" = "$before_mod" ]'
}

echo "== A. static guard: old layout expectations must not be in the installer"
check "no HUONG_DAN in install_pkg.sh" '! grep -n "HUONG_DAN" "$SCRIPT" | grep -v "^[0-9]*:#"'
check "no bin/boot.exe / bsp_guest.exe in install_pkg.sh" '! grep -nE "boot\.exe|bsp_guest" "$SCRIPT" | grep -v "^[0-9]*:#"'

echo "== B. happy path on the g6 layout (no bin/boot.exe, no HUONG_DAN.txt anywhere)"
mkenv "$W/probe"; check "fixture has no bin/boot.exe / HUONG_DAN.txt" '[ ! -e "$PK/bin/boot.exe" ] && [ -z "$(find "$PK" -name HUONG_DAN.txt)" ]'
check "fixture has bin/boot.pdb + replace.ini + exe" '[ -f "$PK/bin/boot.pdb" ] && [ -f "$PK/bin/clean/replace.ini" ] && [ -f "$PK/Battlestations Pacific x64.exe" ]'
happy_case

echo "== C. planted: file missing in package (manifest lists it) -> refuse before any change"
mkenv "$W/c1"; rm "$PK/bin/boot.pdb"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "missing manifest file (boot.pdb)" "$g" "$m"
mkenv "$W/c2"; rm "$PK/bin/clean/replace.ini"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "missing replace.ini" "$g" "$m"
mkenv "$W/c3"; rm "$PK/Battlestations Pacific x64.exe"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "missing exe" "$g" "$m"
mkenv "$W/c4"; echo tampered >> "$PK/bin/boot.pdb"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "hash mismatch" "$g" "$m"
mkenv "$W/c5"; rm "$C/pkg/B10.95/SHA256.txt"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "no manifest" "$g" "$m"
mkenv "$W/c6"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); BUILD=B10.96 refuse_case "build name differs from package" "$g" "$m"
mkenv "$W/c7"; rm "$BSP_GAME/bin/build.txt"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "game dir incomplete" "$g" "$m"
mkenv "$W/c8"; rmdir "$BSP_SAVES_BACKUP"; g=$(snap "$BSP_GAME"); m=$(snap "$BSP_MOD"); refuse_case "saves backup root missing" "$g" "$m"

echo "== D. old layout reintroduced into the installer -> this test must fail"
MUT="$W/mutant_install_pkg.sh"
sed 's#^\[ -n "\$P" \] && \[ -n "\$N" \]#[ -f "$P/bin/boot.exe" ] \&\& [ -f "$P/bin/clean/replace.ini" ] || die "old layout"; &#' "$SCRIPT" > "$MUT"
check "mutant differs from the real script" '! cmp -s "$MUT" "$SCRIPT"'
mkenv "$W/mut"; SCRIPT_UNDER_TEST="$MUT" run
check "mutant (expects bin/boot.exe) is caught: happy path fails on it" '[ "$(rc)" != 0 ]'
mkenv "$W/mut2"; sed 's#^O=\$(tr#[ -f "$G/HUONG_DAN.txt" ] || die "old layout: HUONG_DAN"; &#' "$SCRIPT" > "$MUT"
check "mutant2 differs" '! cmp -s "$MUT" "$SCRIPT"'
SCRIPT_UNDER_TEST="$MUT" run
check "mutant2 (expects HUONG_DAN.txt) is caught" '[ "$(rc)" != 0 ]'

echo
if [ $FAILS = 0 ]; then echo "test_install_pkg: ALL PASS"; else echo "test_install_pkg: $FAILS FAILED"; exit 1; fi
