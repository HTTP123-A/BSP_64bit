#!/bin/bash
# toolbin.sh (installed as faultsim/toolbin/g++ and gcc of the judge machine, first on PATH: gate/judge_host.py): the compiler that made the judge objects
# (o4fsNN, core_trap.a, fsset: g++ 13.3 with glibc 2.39, a copy in faultsim/tool/usr), run in a mount namespace of its own. The A40's own g++ 11.4 with
# glibc 2.35 cannot link them, and another compiler could give other verdicts than the builds before. No tool/ = the machine's own compiler.
T=$(dirname "$(dirname "$(readlink -f "$0")")")/tool; N=$(basename "$0")
[ -x "$T/usr/bin/x86_64-linux-gnu-g++-13" ] || exec "/usr/bin/$N" "$@"
R=$(readlink -f "$HOME"); TOP=/$(echo "${R#/}" | cut -d/ -f1)   # the disk of the home folder is shown at its own place
exec bwrap --ro-bind "$T/usr" /usr --symlink usr/lib /lib --symlink usr/lib64 /lib64 --symlink usr/bin /bin --dev-bind /dev /dev --proc /proc --bind /tmp /tmp --bind "$TOP" "$TOP" --die-with-parent --chdir "$PWD" "/usr/bin/$N" "$@"
