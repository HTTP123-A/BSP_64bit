"""battle_cpu.py RUNDIR - on the A40, beside one flight: every 10 s the processor time of the game's threads -> RUNDIR/cpu.tsv,
and the load of the server at that moment -> RUNDIR/load.tsv.
Lines: age of the process (s), processor seconds of all threads, then the six busiest threads as tid:name:seconds. battle_compare.py takes the thread that
writes the FRAMES lines. Processor time, not wall time: other users' load on the server moves it far less than the frame time."""
import glob, os, sys, time

R = sys.argv[1].rstrip('/'); T = os.sysconf('SC_CLK_TCK')


def find():
    want = ('BSP_RUN_DIR=%s/run' % R).encode()
    for p in glob.glob('/proc/[0-9]*'):
        try:
            if os.stat(p).st_uid == os.getuid() and 'bsp_native' in open(p + '/comm').read() and want in open(p + '/environ', 'rb').read().split(b'\0'): return p
        except OSError: pass


def stat(p):
    s = open(p + '/stat').read(); a = s.rindex(')'); f = s[a + 2:].split()
    return s[s.index('(') + 1:a], (int(f[11]) + int(f[12])) / T, int(f[19]) / T   # name, utime + stime, start


end = time.time() + 7200; p = None
while p is None and time.time() < end and not os.path.exists(R + '/done'):
    p = find()
    if p is None: time.sleep(3)
while p and time.time() < end:
    try:
        up = float(open('/proc/uptime').read().split()[0]); start = stat(p)[2]; L = []
        for t in os.listdir(p + '/task'):
            try: n, c, _ = stat(p + '/task/' + t); L.append((c, t, n))
            except OSError: pass
        L.sort(reverse=True)
        with open(R + '/load.tsv', 'a') as f: f.write('%.1f\t%s\n' % (up - start, open('/proc/loadavg').read().split()[0]))
        with open(R + '/cpu.tsv', 'a') as f: f.write('%.1f\t%.2f\t%s\n' % (up - start, sum(x[0] for x in L), '\t'.join('%s:%s:%.2f' % (t, n.replace(' ', '_'), c) for c, t, n in L[:6])))
    except (OSError, ValueError): break
    time.sleep(10)
