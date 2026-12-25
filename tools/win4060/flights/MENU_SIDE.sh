#!/bin/bash
# MENU_SIDE.sh PACKAGE_DIR [MACHINE=win4060] - B20.11b dlcmap (23.12): MENU_MOUSE.sh with menu_side_release_steps.txt (every Single Player list row,
# every mission of both side campaign pages selected). B20.11 crashed on opening a side page (listener 5966F0 looked up the icons on the main
# campaign map: read address 0 at icon 31). PASS also needs no "menu: 5966F0 ... no ... icon" line (an icon missing on the page's map).
# One summary line "MENU_SIDE PASS|FAIL ..." (release.py SCRIPTED menu_side). MENU_SIDE_STEPS = another list (menu_side_steps.txt: a briefing per mission, all-unlocked save).
H=$(cd "$(dirname "$0")" && pwd); G=$(cd "$H/../../.." && pwd)
export MENU_STEPS=${MENU_SIDE_STEPS:-$H/menu_side_release_steps.txt} MENU_POLL=${MENU_POLL:-3000} MENU_LIMIT=${MENU_LIMIT:-3300}
out=$(bash "$H/MENU_MOUSE.sh" "$@" 2>&1); echo "$out" | grep -v '^MENU_MOUSE '
line=$(echo "$out" | grep '^MENU_MOUSE ' | tail -1); [ -n "$line" ] || line="MENU_MOUSE FAIL no summary line"
miss=$(grep -c 'menu: 5966F0 page' "$G/out/w4060/MENU_MOUSE/guest64.log" 2>/dev/null); miss=${miss:-0}
if [ "$miss" != 0 ]; then echo "MENU_SIDE FAIL ${line#MENU_MOUSE * } | $miss map icons missing (menu: 5966F0 lines in guest64.log)"; exit 1; fi
echo "MENU_SIDE ${line#MENU_MOUSE }"; case "$line" in "MENU_MOUSE PASS"*) exit 0;; *) exit 1;; esac
