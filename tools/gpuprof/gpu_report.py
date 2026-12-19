# gpu_report.py - table of a gpuprof CSV (renderer [d3d9] gpu_file=..., 18/12): GPU ms per draw group, mean / p95 / % of the frame, draws.
#   python -B tools/gpuprof/gpu_report.py RUN_DIR_OR_CSV [...]   -> markdown table on stdout, one per run
# CSV rows: frame,pass,gpu_ms,draws,frame_ms,present_ms ; a group missing in a frame counts as 0 ms / 0 draws in that frame; "total" = first to last
# time stamp of the frame (idle gaps inside the frame included). frame_ms = CPU time between two frame ends on the renderer thread, present_ms = CPU
# time Present blocked (queue full: GPU behind, or vsync). The first 30 frames are skipped (shader compiles right after gpu_clock).
import collections, csv, os, sys


def pct(v, q):
    v = sorted(v)
    return v[min(len(v) - 1, int(len(v) * q))] if v else 0.0


def load(path):
    rows = collections.defaultdict(dict); cpu = {}
    with open(path, newline='') as f:
        for r in csv.reader(f):
            if not r or r[0].startswith('#') or r[0] == 'frame': continue
            fr = int(r[0]); rows[fr][r[1]] = (float(r[2]), int(r[3])); cpu[fr] = (float(r[4]), float(r[5]))
    frames = sorted(rows)[30:]
    return frames, rows, cpu


def report(path):
    frames, rows, cpu = load(path)
    if not frames: return '%s: no frames\n' % path
    n = len(frames); groups = sorted({g for fr in frames for g in rows[fr] if g != 'total'})
    fms = [cpu[fr][0] for fr in frames if cpu[fr][0] > 0]; pms = [cpu[fr][1] for fr in frames]
    tot = [rows[fr].get('total', (0, 0))[0] for fr in frames]; draws = [rows[fr].get('total', (0, 0))[1] for fr in frames]
    fm = sum(fms) / len(fms) if fms else 0; tm = sum(tot) / n
    out = ['### %s' % path, '', '%d frames; CPU frame %.2f ms (p95 %.2f, %.1f fps); GPU total %.2f ms (p95 %.2f) = %.0f%% of the frame; Present blocked %.2f ms (p95 %.2f); %.0f draws a frame' % (
        n, fm, pct(fms, .95), 1000 / fm if fm else 0, tm, pct(tot, .95), 100 * tm / fm if fm else 0, sum(pms) / n, pct(pms, .95), sum(draws) / n), '',
        '| pass | GPU mean ms | GPU p95 ms | % of frame | % of GPU | draws / frame |', '|---|---:|---:|---:|---:|---:|']
    stats = []
    for g in groups:
        v = [rows[fr].get(g, (0, 0))[0] for fr in frames]; d = [rows[fr].get(g, (0, 0))[1] for fr in frames]
        stats.append((sum(v) / n, pct(v, .95), sum(d) / n, g))
    for m, p, d, g in sorted(stats, reverse=True):
        if m < 0.005 and d < 0.5: continue
        out.append('| %s | %.2f | %.2f | %.1f | %.1f | %.0f |' % (g, m, p, 100 * m / fm if fm else 0, 100 * m / tm if tm else 0, d))
    out.append('| **total** | **%.2f** | **%.2f** | **%.1f** | 100 | **%.0f** |' % (tm, pct(tot, .95), 100 * tm / fm if fm else 0, sum(draws) / n))
    return '\n'.join(out) + '\n'


if __name__ == '__main__':
    for a in sys.argv[1:]:
        p = a if a.endswith('.csv') else next((os.path.join(d, f) for d, _, fs in os.walk(a) for f in fs if f == 'gpu.csv'), a)
        print(report(p))
