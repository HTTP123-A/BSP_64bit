#!/bin/bash
# stage_key.sh TREE [--plant] - the key of linux_sim.sh's kept host stage (gen.tgz + clean.tgz): one hash over everything the two are made from.
#   src/x64/clean                     clean.tgz (own/, x64/, linux/, tests/writer, port.py) and the rules of the overlay
#   src/game/vendor_map.tsv, column 2 gen.tgz: the overlay copies the files this map names. They lie in src/game, src/shared and src/entry_x64;
#                                     the first form of the key had src/game only: a changed src/shared/ipc header came out of the old gen.tgz
#   tools/build/stage_bsp_src.py      lays them out for port.py
# Tracked files count as they are committed (a change that is not committed: no output, the stage is made anyway), untracked ones with their content.
# --plant: in a small repository of its own, a change of each kind of input must give another key or none, a file that is no input the same one.
key() {   # tree
  local r=$1 p; p=$(awk -F'\t' '!/^#/ && NF > 1 { split($2, a, "/"); print a[1] "/" a[2] }' "$r/src/game/vendor_map.tsv" | LC_ALL=C sort -u) && [ -n "$p" ] || return 0
  p="src/x64/clean src/game tools/build/stage_bsp_src.py $p"
  [ -z "$(git -C "$r" status --porcelain --untracked-files=no -- $p)" ] || return 0
  { for d in $(printf '%s\n' $p | LC_ALL=C sort -u); do echo "$d $(git -C "$r" rev-parse "HEAD:$d")" || return 0; done
    (cd "$r" && git ls-files -z --others --exclude-standard -- $p | LC_ALL=C sort -z | xargs -0 -r sha256sum); } | sha256sum | cut -c1-16
}
plant() {
  unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_COMMON_DIR   # set by a git hook or a build step: they would win over git -C (temp_git_check.py)
  local t k n bad=0; t=$(mktemp -d) || exit 2; trap 'rm -rf "$t"' EXIT
  g() { git -C "$t" -c user.name=plant -c user.email=plant@localhost -c commit.gpgsign=false "$@"; }
  mkdir -p "$t"/{src/x64/clean,src/x64/boot,src/game/a,src/shared/ipc,src/entry_x64/common,tools/build}
  for f in src/x64/clean/port.py src/x64/boot/launcher.cpp src/game/a/a.h src/shared/ipc/i.h src/entry_x64/common/e.h tools/build/stage_bsp_src.py; do echo one > "$t/$f"; done
  printf '# map\na/a.h\tsrc/game/a/a.h\nshared/i.h\tsrc/shared/ipc/i.h\nentry_x64/common/e.h\tsrc/entry_x64/common/e.h\n' > "$t/src/game/vendor_map.tsv"
  g init -q && g add -A && g commit -qm one || exit 2
  k=$(key "$t"); [ -n "$k" ] && [ "$k" = "$(key "$t")" ] || { echo "no key, or not the same twice: '$k'"; bad=1; }
  for f in src/x64/clean/port.py src/game/a/a.h src/shared/ipc/i.h src/entry_x64/common/e.h tools/build/stage_bsp_src.py; do
    echo two > "$t/$f"; [ -z "$(key "$t")" ] || { echo "$f changed, not committed: a key"; bad=1; }
    g commit -qam two; n=$(key "$t"); [ -n "$n" ] && [ "$n" != "$k" ] || { echo "$f changed: the same key"; bad=1; }; k=$n
  done
  echo one > "$t/src/x64/clean/new.cpp"; n=$(key "$t"); [ "$n" != "$k" ] || { echo "a new untracked file: the same key"; bad=1; }
  echo two > "$t/src/x64/clean/new.cpp"; [ "$n" != "$(key "$t")" ] || { echo "an untracked file changed: the same key"; bad=1; }; rm "$t/src/x64/clean/new.cpp"
  echo two > "$t/src/x64/boot/launcher.cpp"; g commit -qam boot; [ "$k" = "$(key "$t")" ] || { echo "a file that is no input: another key"; bad=1; }
  [ $bad = 0 ] && echo "STAGE KEY PLANT CAUGHT (5 inputs, an untracked file)" || echo "STAGE KEY PLANT MISSED"; return $bad
}
if [ "$2" = --plant ]; then plant; else key "$1"; fi
