#!/bin/bash
# pc_prep.sh [PACKAGE] - once per package, pctest: makes the flight copy of a Linux package that is ON pctest (hard links, [air_fx] contrails=0 vapour=0) and runs its
# self-test (nm3_fly.sh GATE). PACKAGE: folder there, e.g. '~/bsp_release_test/L20.11b'; none = the copy that is there (pkg, L20.10) or ~/bsp_kit/builds/current.
# Nothing goes through big any more (24.12): a new package comes to pctest by its build lane. Then: NM3_PKG=PACKAGE lx_fly.sh ...
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); PC="python -B $HERE/../../linuxfly/pctest.py"
K=$($PC kit newmis_fly "$HERE/nm3_fly.sh") || exit 2
$PC run "${1:+NM3_PKG=$(printf %q "$1")} bash $K/nm3_fly.sh GATE /tmp" < /dev/null
