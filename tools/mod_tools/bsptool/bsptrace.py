"""DX11 trace commands (bsptool trace ...) and readers of their results (bsptool traces, bsptool dash).
The scripts belong to the DX11 session (interface agreed 08/12: they may add parameters, not rename them); bsptool only
builds the command line. Replay/benchmark commands use the GPU and start bsp_r4host.exe: refused while the main lock
MOD/analysis/GAME_LOCK.txt is held or the game runs (--force overrides). stats/drawkeys/list are CPU only.
Written by Codex (agents/codex/bsptool_trace), reviewed and integrated 08/12."""
import argparse
import csv
import glob
import os
import re
import subprocess

from bspinstall import Blocked
from bsptext import MOD

R5 = os.path.join(MOD, 'analysis', 'r5trace')
SUITE_TXT = os.path.join(MOD, 'migrate', 'tools', 'bench_suite.txt')


def _txt(p):
    return open(p, 'rb').read().decode('utf-8-sig', 'replace')


def suite_labels():
    out = {}
    if os.path.isfile(SUITE_TXT):
        for ln in _txt(SUITE_TXT).splitlines():
            if ln.strip() and not ln.lstrip().startswith('#') and '|' in ln:
                k, v = ln.split('|', 1)
                out[k.strip()] = v.strip()
    return out


def bench_report(name):
    """latest trace_bench result of one trace -> dict or None"""
    p = os.path.join(R5, 'bench', name, 'report.md')
    if not os.path.isfile(p):
        return None
    t = _txt(p)
    r = {'report': p, 'mtime': os.path.getmtime(p)}
    m = re.search(r'Frames compared: (\d+), match (\d+), differ (\d+)', t)
    if m:
        r['compared'], r['match'], r['differ'] = map(int, m.groups())
    for side in ('d3d9', 'dx11'):
        m = re.search(side + r': \d+ frames, avg ([\d.]+) ms', t)
        if m:
            r[side + '_ms'] = float(m.group(1))
    return r


def traces():
    labels = suite_labels()
    out = []
    for p in sorted(glob.glob(os.path.join(R5, '*.bsptrace'))):
        name = os.path.splitext(os.path.basename(p))[0]
        out.append({'name': name, 'size_mb': round(os.path.getsize(p) / 2 ** 20, 1), 'suite': labels.get(name),
                    'bench': bench_report(name)})
    return out


KNOWN = {'20261207_161545_f19196': 'VTF da biet', '20261207_161637_f22177': 'VTF da biet'}


def _latest_summary(prefix):
    ds = sorted(d for d in glob.glob(os.path.join(R5, 'bench', prefix + '_*')) if os.path.isfile(os.path.join(d, 'summary.csv')))
    if not ds:
        return None
    d = ds[-1]
    with open(os.path.join(d, 'summary.csv'), encoding='utf-8-sig', newline='') as f:
        return {'dir': d, 'name': os.path.basename(d), 'rows': list(csv.DictReader(f))}


def latest_gpu():
    return _latest_summary('gpu')


def latest_suite():
    result = _latest_summary('suite')
    if result is None:
        return None
    rows = result['rows']
    for r in rows:
        r['known'] = KNOWN.get(r.get('trace'))
        try:
            r['pass'] = int(r.get('differ') or 0) == 0 and int(r.get('frames') or 0) > 0
        except ValueError:
            r['pass'] = False
    md = os.path.join(result['dir'], 'summary.md')
    return {**result, 'known': sum(not r['pass'] and bool(r['known']) for r in rows),
            'summary_md': md if os.path.isfile(md) else None,
            'passed': sum(r['pass'] for r in rows), 'total': len(rows)}


def vcmp_runs(n=8):
    ds = [d for d in glob.glob(os.path.join(R5, 'vcmp', '*')) if os.path.isfile(os.path.join(d, 'report.md'))]
    ds.sort(key=lambda d: os.path.getmtime(os.path.join(d, 'report.md')), reverse=True)
    out = []
    for d in ds[:n]:
        t = _txt(os.path.join(d, 'report.md'))
        head = next((l.lstrip('# ').strip() for l in t.splitlines() if l.strip()), '')
        gpu = {}
        for side in ('off', 'on'):
            prefix = '- ' + side + ': '
            gpu[side + '_gpu'] = next((l[len(prefix):].strip() for l in t.splitlines() if l.startswith(prefix)), None)
        out.append({**gpu, 'name': os.path.basename(d), 'head': head[:160], 'report': os.path.join(d, 'report.md'),
                    'mtime': os.path.getmtime(os.path.join(d, 'report.md'))})
    return out


def cmd_traces(a):
    s = latest_suite()
    if s:
        print(f'suite {s["name"]}: {s["passed"]}/{s["total"]} trace pass  ({s["summary_md"] or s["dir"]})')
    for t in traces():
        b = t['bench']
        res = '-' if not b else (f'match {b.get("match")}/{b.get("compared")}  d3d9 {b.get("d3d9_ms", "?")} ms  dx11 {b.get("dx11_ms", "?")} ms')
        print(f'{t["name"]:28s} {t["size_mb"]:8.1f} MB  {res:44s} {t["suite"] or ""}')
    for v in vcmp_runs(a.vcmp):
        print(f'vcmp {v["name"]}: {v["head"]}')
    return 0


def _register_list(t):
    t.add_argument('--vcmp', type=int, default=5, help='how many v_compare runs to list')
    t.set_defaults(fn=cmd_traces)


LOCK_PATH = os.path.join(MOD, 'analysis', 'GAME_LOCK.txt')
PS = ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass']
HOST = os.path.join(MOD, 'migrate', 'r4host')
TOOLS = os.path.join(MOD, 'migrate', 'tools')
BENCH = os.path.join(HOST, 'trace_bench.ps1')
REPLAY = os.path.join(HOST, 'bsp_r4replay.exe')


def game_running():
    result = subprocess.run(['tasklist', '/FO', 'CSV', '/NH'], capture_output=True)
    if result.returncode:
        raise RuntimeError('could not check running processes')
    return any(row and 'battlestationspacific' in row[0].lower()
               for row in csv.reader(result.stdout.decode(errors='replace').splitlines()))


def _gate(force):
    if force:
        return
    if os.path.isfile(LOCK_PATH) and _txt(LOCK_PATH).strip():
        raise Blocked(f'GPU replay refused: {LOCK_PATH} is held ("{" ".join(_txt(LOCK_PATH).split())[:100]}"); --force to run anyway')
    if game_running():
        raise Blocked('GPU replay refused: the game is running (measurements would be wrong, host exe locked); --force to run anyway')


def _run(argv, stdout=None):
    return subprocess.call(argv, stdout=stdout)


def legacy_trace(args):
    _gate('--force' in args)
    return _run([*PS, '-File', BENCH, *(a for a in args if a != '--force')])


def _trace_path(value):
    path = value
    if not os.path.dirname(value):
        filename = value if value.lower().endswith('.bsptrace') else value + '.bsptrace'
        path = os.path.join(R5, filename)
    if not os.path.isfile(path):
        raise FileNotFoundError(path)
    return path


def _quote(value):
    return "'" + value.replace("'", "''") + "'"


def _integers(value):
    try:
        return [int(item) for item in value.split(',')]
    except ValueError:
        raise argparse.ArgumentTypeError('expected comma-separated integers') from None


def _ps_value(value):
    if isinstance(value, list):
        return ','.join(_ps_value(item) for item in value)
    return _quote(value) if isinstance(value, str) else str(value)


def cmd_trace(a):
    if a.script and not a.print_only:
        _gate(a.force)
    if getattr(a, 'trace', None) is not None:
        a.trace = _trace_path(a.trace)
    if a.script:
        parts = ['&', _quote(a.script)]
        for attr, param in a.params:
            value = getattr(a, attr)
            if value is not None:
                parts.extend(['-' + param, _ps_value(value)])
        argv = [*PS, '-Command', ' '.join(parts)]
    else:
        argv = [REPLAY, '--' + a.action, a.trace]
        if a.action == 'drawkeys':
            argv.append(str(a.frame))
    output = getattr(a, 'output', None)
    if a.print_only:
        line = subprocess.list2cmdline(argv)
        print(line + (' > ' + subprocess.list2cmdline([output]) if output else ''))
        return 0
    if output:
        with open(output, 'wb') as f:
            return _run(argv, stdout=f)
    return _run(argv)


def register(sub):
    _register_list(sub.add_parser('traces', help='DX11 traces and latest results'))
    trace = sub.add_parser('trace', help='DX11 trace replay and benchmarks')
    actions = trace.add_subparsers(dest='action', required=True)
    _register_list(actions.add_parser('list', help='list traces and latest results'))

    def command(name, script=None, params=()):
        parser = actions.add_parser(name)
        parser.set_defaults(fn=cmd_trace, script=script, params=params)
        parser.add_argument('--print', dest='print_only', action='store_true', help='show the command and exit')
        if script:
            parser.add_argument('--force', action='store_true', help='override the GPU lock and game check')
        return parser

    bench = command('bench', BENCH, [('trace', 'Trace'), ('every', 'Every'), ('frames', 'Frames'),
                                     ('msaa', 'Msaa'), ('d3d9_dll', 'D3d9Dll'), ('tol', 'Tol')])
    bench.add_argument('trace')
    bench.add_argument('--every', type=int)
    bench.add_argument('--frames', type=int)
    bench.add_argument('--msaa', type=int)
    bench.add_argument('--d3d9-dll')
    bench.add_argument('--tol', type=float)

    bisect = command('bisect', BENCH, [('trace', 'Trace'), ('frame', 'Bisect')])
    bisect.add_argument('trace')
    bisect.add_argument('frame', type=int)

    suite = command('suite', os.path.join(TOOLS, 'bench_all.ps1'), [('every', 'Every'), ('only', 'Only'), ('suite', 'Suite')])
    suite.add_argument('--every', type=int)
    suite.add_argument('--only')
    suite.add_argument('--suite')

    vcmp = command('vcmp', os.path.join(TOOLS, 'v_compare.ps1'), [('v', 'V'), ('trace', 'Trace'),
                   ('captures', 'Captures'), ('msaa', 'Msaa'), ('frames', 'Frames')])
    vcmp.add_argument('v')
    vcmp.add_argument('--trace')
    vcmp.add_argument('--captures', type=_integers)
    vcmp.add_argument('--msaa', type=int)
    vcmp.add_argument('--frames', type=int)

    gpu = command('gpu', os.path.join(TOOLS, 'gpu_bench.ps1'), [('msaa', 'Msaa'), ('frames', 'Frames'), ('only', 'Only')])
    gpu.add_argument('--msaa', type=_integers)
    gpu.add_argument('--frames', type=int)
    gpu.add_argument('--only')

    grid = command('vgrid', os.path.join(TOOLS, 'v_grid.ps1'), [('name', 'Name'), ('variants', 'Variants'),
                   ('traces', 'Traces'), ('captures', 'Captures')])
    grid.add_argument('--name', required=True)
    grid.add_argument('--variants', required=True, nargs='+')
    grid.add_argument('--traces', required=True, type=lambda s: s.split(','))
    grid.add_argument('--captures', type=_integers)

    command('stats').add_argument('trace')
    draws = command('drawkeys')
    draws.add_argument('trace')
    draws.add_argument('frame', type=int)
    draws.add_argument('-o', dest='output')

