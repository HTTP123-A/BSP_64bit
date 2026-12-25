# Run in an empty scratch directory.
set -eu
[ "$#" = 1 ] && [ -f "$1" ] && [ ! -e bin ] && [ ! -e bsp_ci ] || exit 2
export HOME=$(pwd -P) PLAN=0
export PATH="$HOME/bin:$PATH"
mkdir -p bin bsp_ci/agents/faultsim/zdata
cat > bin/ssh <<'EOF'
#!/bin/bash
case ${!#} in
  *disk_guard.sh*) exit 0;;   # 23.12: shard.sh asks the A40 for room first
  *loadavg*) echo 1;;
  *MemAvailable*) echo 64;;
  *) cd "$HOME" && env -i HOME="$HOME" PATH="$PATH" bash -c "${!#}";;
esac
EOF
cat > bin/rsync <<'EOF'
#!/bin/bash
src=$2; dst=$3
if [[ $src == *:* ]]; then src="$HOME/${src#*:}"; else dst="$HOME/${dst#*:}"; fi
if [ -d "$src" ]; then cp -R "$src/." "$dst"; else cp "$src" "$dst"; fi
EOF
printf '#!/bin/bash\necho statically linked\n' > bin/file
cat > bin/python3 <<'EOF'
#!/bin/bash
[ "$1" = orabatch.py ] || exit 0
bash "$@"
EOF
chmod +x bin/*
[ "$(command -v ssh)" = "$HOME/bin/ssh" ]
cd bsp_ci/agents/faultsim
touch dict.txt bsp_hybrid.exe cases.txt recipes.txt
echo '#!/bin/bash' > judge; chmod +x judge
echo row > list
echo payload > 'input file'
cat > orabatch.py <<'EOF'
set -eu
[[ " $* " == *" --seed 731 "* ]]
[ "$ORA_PRESET" = 'F8791C|=1,1090AA8?=0D001FF0' ]
for k in ORA_TWIN ORA_CASE_SHOW ORA_CALLMATCH ORA_FAST ORA_GIANT ORA_GUARD ORA_TRAP_HOST ORA_EDGE ORA_CMP_EDGE ORA_ABS_EPS ORA_BUDGET ORA_ALARM_MS; do
  [ "${!k}" = "value $k" ]
done
for k in ORA_MOVED ORA_ONLY ORA_SWITCHES ORA_EXE ORA_CASES ORA_CAPTURE; do
  [[ ${!k} == "$PWD/"* ]] && [ "$(cat "${!k}")" = payload ] || exit 1
done
echo verified > res.tsv
EOF
export ORA_PRESET='F8791C|=1,1090AA8?=0D001FF0'
for k in ORA_TWIN ORA_CASE_SHOW ORA_CALLMATCH ORA_FAST ORA_GIANT ORA_GUARD ORA_TRAP_HOST ORA_EDGE ORA_CMP_EDGE ORA_ABS_EPS ORA_BUDGET ORA_ALARM_MS; do export "$k=value $k"; done
for k in ORA_MOVED ORA_ONLY ORA_SWITCHES ORA_EXE ORA_CASES ORA_CAPTURE; do export "$k=input file"; done
for h in local pctest a40; do
  bash "$1" "$h" judge list "$h:1" -- --seed 731 > log
  grep -qx verified "out/$h/res.tsv" || { cat log; exit 1; }
  echo "$h ORA and --seed ok"
done
if bash "$1" play judge list big:14 > log 2>&1; then exit 1; fi
grep 'play machine' log
if ORA_UNKNOWN=1 bash "$1" unknown judge list > log 2>&1; then exit 1; fi
grep ORA_UNKNOWN log
if ORA_MOVED=missing bash "$1" missing judge list > log 2>&1; then exit 1; fi
grep ORA_MOVED log
