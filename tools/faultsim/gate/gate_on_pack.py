"""gate_on_pack.py LABEL --tree DIR --out PKGDIR [--wait] : the fault-sim gate on EVERY package (18.12 faultsim2, criterion 1).
Started detached by tools/build/pack_player.py after a package is written (no cron, no poller needed). It runs auto_gate.gate() for this tree + HEAD
with the package's own replace.ini, which posts one '[fault-sim gate B10.NN ..]' line to g2_status.txt, appends to faultsim_data/gate/auto_done.txt
(the poller then skips the build) and writes the report faultsim_data/gate/g_<rev>.txt. Next to the package it writes FAULTSIM_GATE.txt:
  'PENDING <time>' at start, then 'PASS|FAIL|INFRA <time> <wall> <report>' (+ the report's first lines). A gate whose parts did not run says 'INFRA NOT RUN n of m parts (this is no pass): Ux Uy: why' (25.12).
Skipped with FAULTSIM_GATE=0 (the package then says SKIPPED, on purpose). One gate runs at a time (gate_run.lock). Nothing runs on the main PC beyond
git archive / scp / ssh: the sim work is on the Ubuntu hosts, nice 19, under ~/bsp_ci."""
import os, sys, subprocess, time, re
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '../../build')); import nowin   # no console windows (tools/build/nowin.py)
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
a = sys.argv[1:]
def opt(n, d=None): return a[a.index(n) + 1] if n in a else d
if not a or a[0].startswith('--') or '-h' in a: sys.exit(__doc__)
LABEL = a[0]; TREE = os.path.abspath(opt('--tree', os.path.dirname(os.path.dirname(os.path.dirname(HERE))))); OUT = opt('--out')
rev = subprocess.run(['git', '-C', TREE, 'rev-parse', '--short=9', 'HEAD'], capture_output=True, text=True).stdout.strip()
def note(t):
    if OUT: os.makedirs(OUT, exist_ok=True); open(os.path.join(OUT, 'FAULTSIM_GATE.txt'), 'w', encoding='utf-8').write(t)
if not rev: note('INFRA NOT RUN: no git revision in %s %s\n' % (TREE, time.strftime('%Y-%m-%d_%H:%M'))); sys.exit(2)
note('PENDING %s %s %s\n' % (time.strftime('%Y-%m-%d_%H:%M'), LABEL, rev))
import auto_gate
t0 = time.time()
try: auto_gate.gate(LABEL, TREE, rev)
except BaseException as e: note('INFRA NOT RUN: the gate tool broke: %r %s\n' % (e, time.strftime('%Y-%m-%d_%H:%M'))); raise
rp = os.path.join(auto_gate.SUB, 'faultsim_data', 'gate', 'g_%s.txt' % rev)
v = [l for l in open(auto_gate.DONE, encoding='utf-8') if l.startswith(LABEL + ' ')][-1:] 
txt = open(rp, encoding='utf-8', errors='replace').read() if os.path.exists(rp) else ''
verdict = v[0].split()[2] if v else 'INFRA'
fresh = os.path.exists(rp) and os.path.getmtime(rp) >= t0 - 60
missing = re.search(r'NOT RUN.*?(?=, wall )', txt.split('\n', 1)[0]) if fresh else re.search('NOT RUN: .*', 'NOT RUN: the gate wrote no new report (see g_%s.err.txt)' % rev)
note('%s%s %s wall %.0f s report faultsim_data/gate/g_%s.txt\n%s' % (verdict, ' ' + missing.group() if missing else '', time.strftime('%Y-%m-%d_%H:%M'), time.time() - t0, rev, '\n'.join(txt.splitlines()[:14])))
sys.exit(0 if verdict == 'PASS' else 1)
