#!/bin/bash
# a40.sh - a bash script on stdin, run on the A40 (big is only the ssh jump host)
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}"; A=${A%$'\r'}
tr -d '\r' | ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20 "$BIG" "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"
