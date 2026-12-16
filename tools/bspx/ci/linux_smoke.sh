#!/bin/bash
# linux_smoke.sh : CI smoke test of bspx on a Linux host (lane D, 17/12). Runs in a staged folder made by push_linux.sh:
#   ./bspx.pyz   ./src/ (BSP_Source subset: tools/faultsim, tools/build)   ./mod/ (MOD subset: tools/bsptool, agents/codex/classdb)
#   ./fixtures/game/ (scripts/datatables + gamemode.lua, read only)
# Read-only commands must work, Windows-only commands must refuse cleanly (exit 3, nothing changed), --mem-gb must really cap memory.
# Writes only under ./work. Exit 0 = every check passed. No sudo, no pip, plain python3.
cd "$(dirname "$0")" || exit 2
H=$PWD
export BSPX_SOURCE=$H/src BSPX_MOD=$H/mod
PY=${PY:-python3}
W=$H/work; rm -rf "$W"; mkdir -p "$W"
pass=0; fail=0
bx() { "$PY" "$H/bspx.pyz" "$@"; }
check() {  # check NAME WANT_RC CMD... ; WANT_RC "nz" = any nonzero
  local name=$1 want=$2; shift 2
  "$@" > "$W/$name.out" 2>&1; local rc=$?
  if [ "$want" = nz ] && [ $rc -ne 0 ] || [ "$want" = "$rc" ]; then
    echo "PASS $name (rc $rc)"; pass=$((pass+1))
  else
    echo "FAIL $name (rc $rc, want $want)"; sed 's/^/    | /' "$W/$name.out" | tail -8; fail=$((fail+1))
  fi
}
grepcheck() {  # grepcheck NAME PATTERN : the output of an earlier check contains PATTERN
  if grep -q -- "$2" "$W/$1.out"; then echo "PASS $1 has '$2'"; pass=$((pass+1)); else echo "FAIL $1 lacks '$2'"; fail=$((fail+1)); fi
}
echo "bspx smoke on $(uname -sr), $($PY --version 2>&1)"

# --- read only
check version   0 bx --version
check status    0 bx status
grepcheck status 'refused here (Windows only)'
check list      0 bx list
check doctor    0 bx doctor                                   # Windows-only lines are 'note' here
check caps      0 bx farm caps
check lift_help 0 bx lift help

# --- bsptool read-only subcommands
check tool_list 0 bx tool list
check tool_write 3 bx tool install foo                         # write subcommands refused
check classdb_nodir 3 bx classdb check                         # Linux: needs --dir/--game
check classdb   0 bx classdb check --game "$H/fixtures/game" --mode 0 --out "$W/classdb"
grepcheck classdb 'classes; GameMode 0'
mkdir -p "$W/backup/pre_A_20261201/scripts" "$W/backup/pre_B_20261202/scripts"
echo 'x = 1' > "$W/backup/pre_A_20261201/scripts/unitlib.lua"; echo 'x = 1' > "$W/backup/pre_B_20261202/scripts/unitlib.lua"
check backup_noroot 3 bx backup report
check backup    0 bx backup report --root "$W/backup" -o "$W/backup_report.md"
grepcheck backup '2 backups'

# --- package verify on a tiny synthetic package (good, then a broken SHA256)
"$PY" - "$W/pkg" <<'EOF'
import hashlib, os, struct, sys
r = sys.argv[1]; b = os.path.join(r, 'BSP64')
os.makedirs(os.path.join(b, 'bin', 'clean'))
pe = bytearray(512); pe[:2] = b'MZ'; struct.pack_into('<I', pe, 0x3c, 0x80); pe[0x80:0x84] = b'PE\0\0'; struct.pack_into('<H', pe, 0x84, 0x8664)
open(os.path.join(b, 'Battlestations Pacific x64.exe'), 'wb').write(pe)
open(os.path.join(b, 'bin', 'clean', 'replace.ini'), 'w').write('00401000=1\n00402000=0\n')
open(os.path.join(r, 'SHA256.txt'), 'w').write(''.join('%s *%s\n' % (hashlib.sha256(open(os.path.join(b, f), 'rb').read()).hexdigest(), f)
                                                        for f in ('Battlestations Pacific x64.exe', 'bin/clean/replace.ini')))
EOF
check pkg_good  0 bx package verify "$W/pkg/BSP64"
grepcheck pkg_good 'SHA256.txt: 2 file'
echo '00403000=1' >> "$W/pkg/BSP64/bin/clean/replace.ini"
check pkg_bad   1 bx package verify "$W/pkg/BSP64"
grepcheck pkg_bad 'SHA256 differs'
check pkg_none  3 bx package verify "$W/nope"

# --- faultsim helpers
mkdir -p "$W/fs"; printf 'c1\tstop\t12.5\t00401000\tSTOP: smoke\tguest64.log\t\n' > "$W/fs/fs_cases.tsv"
check fs_list   0 bx faultsim list "$W/fs"
grepcheck fs_list 'STOP: smoke'
check fs_ingest 3 bx faultsim ingest "$W/fs"                   # Windows side only

# --- Windows-only commands refuse, nothing changed
check install   3 bx install a b c
check install_dry 3 bx --dry-run install a b c
check ini_on    3 bx ini on 00401000 --note smoke
check saves     3 bx saves list
check snapshot  3 bx snapshot take smoke
check setup     3 bx setup
check assets    3 bx assets place
check model     3 bx model make foo

# --- --mem-gb really caps memory (RLIMIT_AS): 400 MB under a 0.25 GB cap must fail, without the cap it must work
check mem_free  0 bx run -- "$PY" -c 'b = bytearray(400 << 20); print(len(b))'
check mem_cap   nz bx --mem-gb 0.25 run -- "$PY" -c 'b = bytearray(400 << 20); print(len(b))'
grepcheck mem_cap 'MemoryError'
check idle      0 bx --priority idle run -- sh -c 'echo nice=$(nice)'
grepcheck idle 'nice=19'

ls "$BSPX_SOURCE/logs/bspx/"*.log > /dev/null 2>&1 && { echo "PASS logs written"; pass=$((pass+1)); } || { echo "FAIL no bspx logs"; fail=$((fail+1)); }
echo "BSPX_SMOKE pass=$pass fail=$fail"
[ $fail -eq 0 ]
