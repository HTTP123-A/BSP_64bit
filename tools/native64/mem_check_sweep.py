"""mem_check_sweep.py - memguard: the 146 missions hidden on the Windows test machines with the checked-memory build (player.py --checked).
   python -B tools/native64/mem_check_sweep.py queue PKG_DIR [--play 600] [--tag MC1224] [--on any|win4060|lg] [--missions FILE]
       one fly_queue.sh line per mission (tools/win4060/fly_queue.sh: the runner takes them on the free machine, each with its own lock, hidden)
   python -B tools/native64/mem_check_sweep.py collect --tag MC1224 --map out/pchecked/freeze/boot.map [--out D:/BSP_work/ops/sweeps/<date>]
       per mission: verdict, first MEMCHECK line with names (boot.map), first STOP / guest fault line -> <out>/win_checked.tsv
The flights' logs are out/w4060/<tag>_<mission>/ of the queue's tree (G, default C:/BSP/g2d_wt). MEMCHECK lines reach guest64.log through
runtime/mem.cpp's hook (watch/mem_check.cpp also writes memcheck.log beside the program)."""
import glob, os, re, subprocess, sys, time
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mem_check
G = os.environ.get('G', 'C:/BSP/g2d_wt')


def arg(name, default=None):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def missions(path=None):
    return [l.split()[0] for l in open(path or ROOT + '/tools/native64/sweep_missions.txt') if l.strip() and not l.startswith('#')]


def queue():
    pkg, tag, play, on = sys.argv[2], arg('--tag', 'MC' + time.strftime('%m%d')), arg('--play', '600'), arg('--on', 'any')
    if not os.path.isfile(os.path.join(pkg, 'BSP64', 'Battlestations Pacific x64.exe')): sys.exit('queue: %s has no BSP64 (pack_player.py ... --freeze out/pchecked/freeze --instruments)' % pkg)
    n = 0
    for m in missions(arg('--missions')):
        r = subprocess.run(['bash', G + '/tools/win4060/fly_queue.sh', 'add', 'memguard', '%s_%s' % (tag, m), pkg, m, play, '', '--on', on], capture_output=True, text=True)
        n += r.returncode == 0
    print('queued %d flights %s_* on %s (runner: bash %s/tools/win4060/fly_queue.sh run)' % (n, tag, on, G))


LINE = re.compile(r'MEMCHECK .*')


def collect():
    tag = arg('--tag'); mp = arg('--map'); out = arg('--out', 'D:/BSP_work/ops/sweeps/' + time.strftime('%Y%m%d'))
    table = mem_check.load_map(mp) if mp else None
    os.makedirs(out, exist_ok=True); rows = ['mission\tverdict\tmemcheck_lines\tfirst_memcheck\tfirst_stop_or_fault']
    for d in sorted(glob.glob('%s/out/w4060/%s_*/' % (G, tag))):
        m = os.path.basename(d[:-1])[len(tag) + 1:]
        g = open(d + 'guest64.log', encoding='latin-1').read() if os.path.exists(d + 'guest64.log') else ''
        v = open(d + 'VERDICT.txt', encoding='latin-1').read().split('\n')[0] if os.path.exists(d + 'VERDICT.txt') else 'RUNNING'
        mc = LINE.findall(g)
        first = mc[0] if mc else ''
        if first and table:
            k = mem_check.LINE.search(first)
            if k:
                names = [mem_check.name(table[0], table[1], x) for x in (k[5], k[6], k[7])]
                first = '%s %s %s bytes at %s in %s <- %s <- %s guest %s' % (k[1], k[2], k[3], k[4], names[0], names[1], names[2], k[8])
        s = re.search(r'(STOP: .*|guest fault .*)', g)
        rows.append('\t'.join((m, 'MEMCHECK ' + v if mc else v, str(len(mc)), first[:300], s[1][:200] if s else '')))
    open(out + '/win_checked.tsv', 'w', encoding='utf-8').write('\n'.join(rows) + '\n')
    print('%d missions -> %s/win_checked.tsv; %d with MEMCHECK lines' % (len(rows) - 1, out, sum(1 for r in rows[1:] if r.split('\t')[2] != '0')))


if __name__ == '__main__':
    {'queue': queue, 'collect': collect}.get(sys.argv[1] if len(sys.argv) > 1 else '', lambda: print(__doc__))()
