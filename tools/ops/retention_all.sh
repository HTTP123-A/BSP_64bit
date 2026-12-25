#!/bin/bash
# retention_all.sh - storage policy 24.12 on every machine from the main PC (git bash). The conductor runs:
#   bash tools/ops/retention_all.sh after-train <train name> [--apply]   after each train's results are written (train_results/<train>/MANIFEST.md)
#   bash tools/ops/retention_all.sh disk                                   from the hourly heartbeat: free space everywhere, LOW lines = act now
#   bash tools/ops/retention_all.sh kit                                    copy this tree's log_retention.py + log_roots.json into every machine's kit/<commit>
# Kits (one per machine, same layout): Windows <root>\kit\<commit> + kit\current (junction): main D:\BSP_test_main, win4060 D:\test, Lenovo C:\BSP_old, LG C:\BSP_hidden
#                                      Linux ~/bsp_kit/kit/<commit> + kit/current (symlink), ~/bsp_kit/builds/{current,previous}, ~/bsp_kit/logs : big, pctest, A40
# Big is the owner's play machine: only `disk` and the light retention pass run there (nice/ionice), never while the game runs.
set -u
R=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd); T=$R/tools/ops; G=${G:-C:/BSP/g2d_wt}
HERE=$G/tools/win4060; . "$HERE/machine.sh"   # machine files (lenovo.env is only in the release tree)
BIG=$(cat "$G/out/big_ssh.txt" 2>/dev/null | cut -d' ' -f1)
BS() { ssh -o BatchMode=yes -o ConnectTimeout=15 -o ServerAliveInterval=30 "$BIG" "$@" 2>&1 | grep -av 'post-quantum\|store now, decrypt\|may need to be upgraded\|openssh.com/pq'; }
V=$(git -C "$R" log -1 --format=%h -- tools/ops/log_retention.py tools/ops/log_roots.json)
declare -A WK=([main]=D:/BSP_test_main [win4060]=D:/test [lenovo]=C:/BSP_old [lg]=C:/BSP_hidden)
# 24.12: the LG has no system python: its kit carries one (C:\BSP_hidden\kit\py, stdlib only, copied from the main PC's Python 3.12); w4060_run.sh runs --light after every flight
declare -A PY=([main]=python [win4060]=python [lenovo]=python [lg]=C:/BSP_hidden/kit/py/python.exe)
# 24.12 (B20.12 privacy): the Linux hosts by role; their ssh aliases (as big reaches them) stand in the untracked <G>/out/log_hosts.json
role() { python -B -c "import json,sys;print(json.load(open(sys.argv[1]))[sys.argv[2]])" "$G/out/log_hosts.json" "$1" 2>/dev/null || { echo "retention_all: no $1 in $G/out/log_hosts.json (untracked: {\"linux_test\": alias, \"linux_build\": alias})" >&2; exit 2; }; }
LX="$(role linux_test) $(role linux_build)"
mode=${1:-}; shift || true

kit() {
  for m in main win4060 lenovo lg; do mload $m || continue; k=${WK[$m]}/kit
    Wr "New-Item -ItemType Directory -Force $k/$V | Out-Null" >/dev/null
    PUT "$T/log_retention.py" "$k/$V/log_retention.py" && PUT "$T/log_roots.json" "$k/$V/log_roots.json" && PUT "$G/out/log_hosts.json" "$k/$V/log_hosts.json" \
    && Wr "if (Test-Path $k/current) { (Get-Item $k/current).Delete() }; New-Item -ItemType Junction -Path $k/current -Target $k/$V | Out-Null; '$m kit $V'"
  done
  tar cf - -C "$T" log_retention.py log_roots.json -C "$G/out" log_hosts.json | BS "cat > /tmp/kit_$V.tar; mkdir -p ~/bsp_kit/kit/$V ~/bsp_kit/builds ~/bsp_kit/logs/qnap_outbox && tar xf /tmp/kit_$V.tar -C ~/bsp_kit/kit/$V && ln -sfn $V ~/bsp_kit/kit/current && echo big kit $V;
    for h in $LX; do ssh -o BatchMode=yes \$h 'mkdir -p ~/bsp_kit/kit/$V ~/bsp_kit/builds ~/bsp_kit/logs/qnap_outbox && tar xf - -C ~/bsp_kit/kit/$V && ln -sfn $V ~/bsp_kit/kit/current && echo \$(hostname) kit $V' < /tmp/kit_$V.tar; done; rm -f /tmp/kit_$V.tar"
}

case "$mode" in
  kit) kit ;;
  disk)
    python -B "$T/log_retention.py" --machine main --disk
    for m in win4060 lenovo lg; do mload $m && Wr "& ${PY[$m]} -B ${WK[$m]}/kit/current/log_retention.py --machine $m --disk"; done
    BS "python3 -B ~/bsp_kit/kit/current/log_retention.py --machine big --disk; for h in $LX; do ssh -o BatchMode=yes \$h 'python3 -B ~/bsp_kit/kit/current/log_retention.py --disk'; done" ;;
  after-train)
    train=${1:?train name}; shift; A=${1:-}   # --apply or nothing (dry run)
    python -B "$T/log_retention.py" --machine main --round-done "$train"
    IX=$G/out/log_index.json; python -B "$T/log_retention.py" --machine main --export-index "$IX"
    python -B "$T/log_retention.py" --machine main $A | grep -v ' KEPT\| WOULD-DEL '
    for m in win4060 lenovo lg; do mload $m || continue
      PUT "$IX" "${WK[$m]}/kit/log_index.json" && Wr "& ${PY[$m]} -B ${WK[$m]}/kit/current/log_retention.py --machine $m --index ${WK[$m]}/kit/log_index.json $A | Select-String 'START|END|QNAP|FAIL|BUSY'"
    done
    gzip -c "$IX" | BS "gunzip > ~/bsp_kit/log_index.json; for h in $LX; do ssh -o BatchMode=yes \$h 'cat > ~/bsp_kit/log_index.json' < ~/bsp_kit/log_index.json; done
      ionice -c3 nice -n19 python3 -B ~/bsp_kit/kit/current/log_retention.py --machine big --index ~/bsp_kit/log_index.json $A | grep -E 'START|END|QNAP|FAIL|BUSY'
      for h in $LX; do ssh -o BatchMode=yes \$h 'nice -n19 python3 -B ~/bsp_kit/kit/current/log_retention.py --index ~/bsp_kit/log_index.json $A | grep -E \"START|END|QNAP|FAIL|BUSY\"'; done
      [ '$A' = --apply ] && python3 -B ~/bsp_kit/kit/current/log_retention.py --machine big --ship --apply | grep -E 'SHIP|PULL|FAIL'"
    [ "$A" = --apply ] && python -B "$T/log_retention.py" --machine main --ship --apply | grep -E 'SHIP|FAIL' ;;
  *) sed -n '2,8p' "$0"; exit 2 ;;
esac
