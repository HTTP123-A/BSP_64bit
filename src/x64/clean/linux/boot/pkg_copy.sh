#!/bin/bash
# pkg_copy.sh (lxverify 24.12) - main PC: a Linux package from one machine to another, every file checked on both sides against the id the build host gave.
# pctest has bad RAM: 6 files of its game data were written with flipped bits, and nobody knew for a day.
#   pkg_copy.sh HOST:DIR HOST:DIR [ID]     HOST = a40 | pctest | big; DIR home-relative or absolute, without spaces; ID = start (12 or more) of the sha256 of
#                                          MANIFEST.tsv from m7_pack.sh (out/linux_pkg_id/<lane>.txt); without it: the source's own, only when that is not pctest
#   pkg_copy.sh --check HOST:DIR ID        only checks a package that is there already
# The copy goes to DIR.part and gets its name only when every file is right: a DIR that exists is whole. big (the owner's machine): play_guard.sh decides.
# Last line: PKG COPY OK <id12> <where> | PKG COPY FAILED: ... (exit 1). The checker is this tree's bsppkg.py (sent along), never the package's own copy.
H="$(cd "$(dirname "$0")" && pwd)"; B="$H/../../../../../tools/linux_pkg/bsppkg.py"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"
J=${PKG_JUMP:-$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" 2>/dev/null | cut -d= -f2)}   # the jump host (big); it runs only the ssh client unless it is the target
A40=${A40_ALIAS:-$(cat "$H/../../../../../out/a40_ssh.txt" /c/BSP/g2d_wt/out/a40_ssh.txt 2>/dev/null | awk 'NF > 1 {print $2; exit}')}   # as the jump host names it (out/a40_ssh.txt, not in git)
SSH=${PKG_SSH:-ssh}; bad() { echo "PKG COPY FAILED: $*"; exit 1; }
on() {   # HOST COMMAND (stdin goes along)
  local h=$1; case $h in big) $SSH -o BatchMode=yes "$J" "$2";; a40) $SSH -o BatchMode=yes "$J" "ssh -o BatchMode=yes ${A40:?no A40 address} $(printf %q "$2")";; pctest) $SSH -o BatchMode=yes "$J" "ssh -o BatchMode=yes pctest $(printf %q "$2")";; *) return 97;; esac; }
part() { case $1 in *:?*) ;; *) bad "$1 is not HOST:DIR";; esac; case ${1%%:*} in a40|pctest|big) ;; *) bad "unknown machine ${1%%:*} (a40, pctest, big)";; esac; case ${1#*:} in *[!A-Za-z0-9._/-]*|*..*) bad "folder name ${1#*:}";; esac; }
check() { on "$1" "python3 -B - files $2 --id $3" < "$B" | tail -8; }
CK=; [ "$1" = --check ] && { CK=1; shift; }
part "$1"; SH=${1%%:*}; SD=${1#*:}
if [ -n "$CK" ]; then ID=${2:?id}; DH=$SH; else part "$2"; DH=${2%%:*}; DD=${2#*:}; ID=$3; fi
case "$SH $DH" in *big*) . "$H/play_guard.sh" || exit 75;; esac
if [ -z "$ID" ]; then [ "$SH" != pctest ] || bad "no id: what pctest says of its own files proves nothing (bad RAM); give the build host's"
  ID=$(on "$SH" "sha256sum $SD/MANIFEST.tsv" < /dev/null | cut -c1-64); fi
echo "$ID" | grep -qE '^[0-9a-f]{12,64}$' || bad "no id of $SH:$SD ($ID)"
R=$(check "$SH" "$SD" "$ID"); echo "$SH:$SD: $R"; echo "$R" | tail -1 | grep -q '^FILES PASS' || bad "$SH:$SD is not the package ${ID:0:12}"
[ -n "$CK" ] && { echo "PKG COPY OK ${ID:0:12} $SH:$SD"; exit 0; }
on "$DH" "test ! -e $DD && test ! -e $DD.part && mkdir -p $DD.part" < /dev/null || bad "$DH:$DD or $DD.part exists already (or $DH does not answer): nothing is written over"
set -o pipefail
on "$SH" "tar -C $SD -cf - ." < /dev/null | on "$DH" "tar -C $DD.part -xf -" || bad "the transfer broke off; $DH:$DD.part is left as it is"
[ -n "$PKG_PLANT" ] && on "$DH" "python3 -c 'import sys; f = open(sys.argv[1], \"r+b\"); f.seek(-9, 2); b = f.read(1); f.seek(-9, 2); f.write(bytes([b[0] ^ 2]))' $DD.part/$PKG_PLANT" < /dev/null   # plant: one bit of that file flips in the copy
R=$(check "$DH" "$DD.part" "$ID"); echo "$DH:$DD: $R"; echo "$R" | tail -1 | grep -q '^FILES PASS' || bad "the copy on $DH is damaged; it stays in $DD.part and has no name"
on "$DH" "mv $DD.part $DD" < /dev/null || bad "$DH: $DD.part could not be renamed"
echo "PKG COPY OK ${ID:0:12} $DH:$DD"
