#!/bin/bash
# each.sh [ship_module or address]: on the Ubuntu machine, next to ./t: every function in a process of its own with a limit of 40 s, 10 at a time; result in t.txt
grep -E '^\{0x[0-9A-F]+,"' clean/tests/ships/cases_gen.h | grep -E "${1:-.}" | cut -c4-9 | setarch -R xargs -P 10 -I@ bash -c 'r=$(ONLY=@ timeout 100 ./t ships 2>&1 | grep -v " tests, "); [ "${PIPESTATUS[0]}" = 124 ] ; [ -n "$r" ] && echo "$r" || echo "NOEND    00@"' > t.txt
cut -c1-6 t.txt | grep "^[A-Ze]" | sort | uniq -c
