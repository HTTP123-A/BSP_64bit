# why.sh GROUP NAME: where the exe's side faulted, with the names of the translated functions
WHY=1 ./t "$1" "$2" | grep -m3 unusable | while read -r line; do echo "$line"; a=$(echo "$line" | sed 's/.* at \([0-9A-F]*\).*/\1/'); addr2line -f -s -e ./t 0x$a | head -1; done
