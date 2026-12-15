# groups.sh GROUP...: runs on the Ubuntu machine: one line per group, then what differs (W = characters per line, L = lines)
for g in "$@"; do timeout 150 ./t $g > $g.txt 2>&1; echo "exit $?" >> $g.txt; done
for g in "$@"; do echo "$g: $(grep -c ^equal $g.txt) equal; $(tail -2 $g.txt | tr '\n' ' ')"; grep "^ONLYEXE" $g.txt; grep -A3 "^DIFF\|^NOCASE" $g.txt | cut -c1-${W:-330} | head -${L:-40}; done
