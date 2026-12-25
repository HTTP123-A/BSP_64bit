#!/usr/bin/env python3
"""host_trust_test.py - host_trust.py while a game runs on the build host: the memory test is left out, both plants still run and are caught (lane_build.sh
stops the lane otherwise). Linux, python3 and g++, some seconds.   python3 -B src/x64/clean/linux/boot/host_trust_test.py"""
import contextlib, io, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import host_trust


def says(*a):
    out = io.StringIO()
    with contextlib.redirect_stdout(out): code = host_trust.main(list(a))
    return code, out.getvalue()


host_trust.game = lambda: True; host_trust.KEPT = '/nonexistent/HOST_RAM_BAD.txt'; bad = []
for a, want in ((('ram',), 'HOST RAM SKIPPED'), (('ram', '--plant'), 'HOST RAM PLANT CAUGHT'), (('objects', '--plant'), 'HOST OBJECTS PLANT CAUGHT')):
    code, out = says(*a)
    if code or want not in out: bad.append('%s: exit %d, %s' % (' '.join(a), code, out.strip()[-300:]))
print('\n'.join(bad)); print('HOST TRUST TEST ' + ('FAILED' if bad else 'PASS')); sys.exit(bool(bad))
