#!/bin/bash
# place_test.sh [PKG] - on the A40: four flights place the same package at the same moment (a40_remote.sh place); every one must get a whole copy, equal to the source. The plant (no lock) must fail.
H=$(cd "$(dirname "$0")" && pwd); D=/dev/shm/place_test.$$; P=$1; trap 'rm -rf "${D:?}"' EXIT; mkdir -p $D
[ -n "$P" ] || { P=$D/src; mkdir -p $P/bin; for i in $(seq 1500); do head -c 40000 /dev/urandom > $P/bin/$i; done; printf '#!/bin/bash\n' > $P/bsp.sh; chmod +x $P/bsp.sh; echo m > $P/MANIFEST.tsv; }
round() {   # NAME: 0 = all four fine
  local n=$1 i bad=0; mkdir $D/$n
  for i in 1 2 3 4; do ( k=$(bash $H/a40_remote.sh place $P $D/$n 2>/dev/null) && diff -rq $P "$k" > /dev/null 2>&1 && [ "$(ls -d $D/$n/pkg_* | wc -l)" = 1 ] && echo ok > $D/$n.$i ) & done; wait
  for i in 1 2 3 4; do [ -s $D/$n.$i ] || bad=$((bad + 1)); done; echo "$n: $bad of 4 without a whole copy"; [ $bad = 0 ]; }
round lock && ! NOLOCK=1 round plant && echo "PLACE TEST PASS" || { echo "PLACE TEST FAIL"; exit 1; }
