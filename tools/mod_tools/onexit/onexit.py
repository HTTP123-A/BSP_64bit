"""onexit.py (L 11/12, coordinator request): background watcher on the MAIN machine for the user's play loop.

User (verbatim): "dịch ngược nhiều phần trong lúc tôi chơi; khi tôi thắng/thua rồi thoát màn thì vừa phân tích log cũ cho
version trước, vừa install cái mới".

Every POLL seconds it lists bsp_hybrid.exe / bsp_native64*.exe (tasklist) and resolves each pid's image path. Only
processes started from MOD\\hybrid\\out\\game or MOD\\native64\\out\\game count. When the LAST such process of a game
folder exits:
  1. copies that session's logs to MOD\\analysis\\user_sessions\\<yyyymmdd_hhmmss>_<kind>_<dll or exe md5 8>\\
     (bsp_ultra.log / bsp_r4host.log: only the last session, cut at "bsp_ultra loaded" / "---- bsp_r4host start";
     au_inproc*.log, bsp_native64*.log whole; crash dumps written during the session);
  2. writes SUMMARY.md there + one line in MOD\\analysis\\user_sessions\\INDEX.md: missions, duration, crashes, white-rect,
     Lua errors, late writes, ChStop (failed stops), fps p50/p99, last memory line;
  3. installs what waits in MOD\\pending_install\\<hybrid|native>\\<name>\\ (manifest.json, see README.md) if its gate says
     approved, keeping a rollback in MOD\\_attic\\<date>_onexit_<name>\\rollback.ps1, logging to GAME_BUILD.md;
  4. writes MOD\\notify\\user_session.txt (the coordinator reads it).
Nothing is touched while a game process of that folder runs, and an install is re-checked right before each copy.
Single instance: MOD\\tools\\onexit\\onexit.pid. Log: MOD\\tools\\onexit\\onexit.log.
Run:  pythonw onexit.py          (background)      python onexit.py --once-summary <game dir>   (test the analysis)
"""
import ctypes, datetime, hashlib, json, os, re, shutil, subprocess, sys, time
from ctypes import wintypes

MOD = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
GAMES = {'hybrid': os.path.join(MOD, 'hybrid', 'out', 'game'), 'native': os.path.join(MOD, 'native64', 'out', 'game'),
         'source': r'C:\BSP\BSP_Source\out\game'}   # 13/12 the user plays only from here; hybrid stays as the way back
EXES = ('bsp_hybrid.exe', 'bsp_native64')
SESS = os.path.join(MOD, 'analysis', 'user_sessions')
PENDING = os.path.join(MOD, 'pending_install')
NOTIFY = os.path.join(MOD, 'notify', 'user_session.txt')
HERE = os.path.dirname(os.path.abspath(__file__))
LOG = os.path.join(HERE, 'onexit.log')
POLL = 10
NOWIN = 0x08000000  # CREATE_NO_WINDOW


def log(msg):
    line = f'[{datetime.datetime.now():%Y-%m-%d %H:%M:%S}] {msg}'
    with open(LOG, 'a', encoding='utf-8') as f:
        f.write(line + '\n')


def md5_8(p):
    try:
        h = hashlib.md5()
        with open(p, 'rb') as f:
            for b in iter(lambda: f.read(1 << 20), b''):
                h.update(b)
        return h.hexdigest()[:8].upper()
    except OSError:
        return '????????'


# ---------------------------------------------------------------- processes
k32 = ctypes.WinDLL('kernel32', use_last_error=True)
k32.OpenProcess.restype = wintypes.HANDLE
k32.OpenProcess.argtypes = (wintypes.DWORD, wintypes.BOOL, wintypes.DWORD)
k32.QueryFullProcessImageNameW.argtypes = (wintypes.HANDLE, wintypes.DWORD, wintypes.LPWSTR, ctypes.POINTER(wintypes.DWORD))
k32.CloseHandle.argtypes = (wintypes.HANDLE,)


def image_path(pid):
    h = k32.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
    if not h:
        return None
    try:
        buf = ctypes.create_unicode_buffer(1024)
        n = wintypes.DWORD(1024)
        return buf.value if k32.QueryFullProcessImageNameW(h, 0, buf, ctypes.byref(n)) else None
    finally:
        k32.CloseHandle(h)


def game_procs():
    """{pid: kind} for game processes started from one of GAMES."""
    try:
        out = subprocess.run(['tasklist', '/FO', 'CSV', '/NH'], capture_output=True, text=True, creationflags=NOWIN, timeout=30).stdout
    except Exception as e:  # noqa: BLE001
        log(f'tasklist failed: {e}')
        return None
    res = {}
    for row in out.splitlines():
        parts = [x.strip('"') for x in row.split('","')]
        if len(parts) < 2 or not parts[0].lower().startswith(EXES):
            continue
        pid = int(parts[1])
        p = image_path(pid)
        if not p:
            continue
        d = os.path.normcase(os.path.dirname(p))
        for kind, g in GAMES.items():
            if d == os.path.normcase(g):
                res[pid] = kind
    return res


# ---------------------------------------------------------------- session logs
def last_session(path, marker):
    """Text of the last session in an appended log (from the last marker line), '' if missing."""
    try:
        with open(path, 'rb') as f:
            f.seek(0, 2)
            size = f.tell()
            f.seek(max(0, size - (64 << 20)))
            data = f.read()
    except OSError:
        return ''
    i = data.rfind(marker.encode())
    if i > 0:
        j = data.rfind(b'\n', 0, i)
        data = data[j + 1:]
    return data.decode('utf-8', 'replace')


def collect(kind, started):
    g = GAMES[kind]
    exe_md5 = md5_8(os.path.join(g, 'bsp_ultra.dll' if kind != 'native' else 'bsp_native64.exe'))
    dest = os.path.join(SESS, f'{datetime.datetime.now():%Y%m%d_%H%M%S}_{kind}_{exe_md5}')
    os.makedirs(dest, exist_ok=True)
    texts = {}
    for name, marker in (('bsp_ultra.log', 'bsp_ultra loaded'), ('bsp_r4host.log', '---- bsp_r4host start')):
        t = last_session(os.path.join(g, name), marker)
        if t:
            texts[name] = t
            with open(os.path.join(dest, name), 'w', encoding='utf-8') as f:
                f.write(t)
    for name in sorted(os.listdir(g)):
        low = name.lower()
        if low.endswith('.log') and (low.startswith('au_inproc') or low.startswith('bsp_native64') or low in ('bsp_r4lib.log', 'bsp_debug.log')):
            p = os.path.join(g, name)
            if os.path.getmtime(p) >= started - 60:
                shutil.copy2(p, dest)
                with open(p, 'rb') as f:
                    texts[name] = f.read()[-(16 << 20):].decode('utf-8', 'replace')
    dumps = []
    for dd in (os.path.join(g, '_ultra_tools', 'dumps'), os.path.join(g, 'dumps')):
        if os.path.isdir(dd):
            for name in os.listdir(dd):
                p = os.path.join(dd, name)
                if name.lower().endswith('.dmp') and os.path.getmtime(p) >= started - 60:
                    if os.path.getsize(p) < (512 << 20):
                        shutil.copy2(p, dest)
                        dumps.append(name)
                    else:   # full-memory dump (crash_dump_full / lockit probe): too big to copy, keep the path
                        dumps.append(f'{name} (full, {os.path.getsize(p) >> 20} MB, left at {p})')
    return dest, exe_md5, texts, dumps


TS = re.compile(r'^\[(\d\d):(\d\d):(\d\d)')


def summarize(kind, dest, exe_md5, texts, dumps, started, ended, index=True):
    u = texts.get('bsp_ultra.log', '') + '\n' + ''.join(v for k, v in texts.items() if k.startswith('bsp_native64'))
    h = texts.get('bsp_r4host.log', '')
    au = ''.join(v for k, v in texts.items() if k.startswith('au_inproc'))
    missions = []
    for m in re.findall(r'missions[/\\][A-Za-z0-9_]+[/\\][A-Za-z0-9_]+(?:[/\\][A-Za-z0-9_]+)?', u):
        m = m.replace('\\', '/')
        if not missions or missions[-1] != m:
            missions.append(m)
    crashes = [l for l in u.splitlines() if 'CRASH AV' in l or 'CRASH dump' in l or 'EXIT code' in l]   # EXIT code = the game ended itself (Lua error), not 'ok'
    small = len(re.findall(r'SMALL white block event', h))
    bad = max([int(x) for x in re.findall(r'COMP r7\.whiterect .*?bad=(\d+)', h)] or [0])
    lua = [l for l in u.splitlines() if re.search(r'attempt to |\.lua:\d+:|lua error|LUA ERROR', l)]
    late = re.findall(r'BSPCHECK r4_late_write=(\d+)', u)
    stops = re.findall(r'ChStop r=(-?\d+)', au)
    stops_bad = sum(1 for s in stops if s != '0')
    ms = sorted(float(x) for x in re.findall(r'last \d+ frames: ([\d.]+) ms/frame', u))
    def pct(p):
        return ms[min(len(ms) - 1, int(p * len(ms)))] if ms else None
    p50, p99 = pct(0.5), pct(0.99)
    mem = (re.findall(r'r4null mem: .*', u) or [''])[-1]
    dur = (ended - started) / 60
    flag = 'CRASH' if crashes or dumps else ('WHITE' if bad else 'ok')
    fps = f'{1000 / p50:.0f} fps p50 ({p50:.1f} ms), p99 frame window {p99:.1f} ms' if p50 else 'n/a'
    lines = [f'# User session {os.path.basename(dest)}', '',
             f'- game: {kind}, build {exe_md5}, {datetime.datetime.fromtimestamp(started):%H:%M} - {datetime.datetime.fromtimestamp(ended):%H:%M} ({dur:.0f} min) -> **{flag}**',
             f'- missions: {", ".join(missions) or "none seen (menu only?)"}',
             f'- crashes: {len(crashes)} log lines, {len(dumps)} dumps {", ".join(dumps)}',
             f'- white-rect: bad {bad}, SMALL events {small}',
             f'- Lua errors: {len(lua)}',
             f'- late writes (r4_late_write, last): {late[-1] if late else "n/a"}',
             f'- ChStop: {len(stops)} logged, {stops_bad} failed (r != 0)',
             f'- frame time: {fps}',
             f'- memory (last): {mem[11:] if mem else "n/a"}', '']
    try:   # auto-test 13/12: hitches by cause (hitches.py next to this file); never blocks the summary
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import hitches
        lines += hitches.lines(h) + ['']
    except Exception as e:
        lines += [f'- hitches: not read ({e})', '']
    if crashes:
        lines += ['## Crash lines', ''] + [f'    {l[:300]}' for l in crashes[:6]] + ['']
    if lua:
        lines += ['## Lua errors (first 10)', ''] + [f'    {l[:300]}' for l in lua[:10]] + ['']
    with open(os.path.join(dest, 'SUMMARY.md'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines))
    one = (f'{datetime.datetime.fromtimestamp(ended):%Y-%m-%d %H:%M} | {kind} {exe_md5} | {dur:.0f} min | {flag} | '
           f'{" > ".join(m.split("/")[-1] for m in missions) or "-"} | crash {len(crashes)} white {bad}/{small} lua {len(lua)} '
           f'stopfail {stops_bad} | {os.path.relpath(dest, SESS)}')
    if not index:
        return one
    idx = os.path.join(SESS, 'INDEX.md')
    new = not os.path.exists(idx)
    with open(idx, 'a', encoding='utf-8') as f:
        if new:
            f.write('# User sessions (onexit.py)\n\nend | game build | length | result | missions | counts | folder\n\n')
        f.write(one + '\n')
    return one


# ---------------------------------------------------------------- pending installs
def running(kind):
    p = game_procs()
    return p is None or kind in p.values()


def install_pending(kind):
    base = os.path.join(PENDING, kind)
    if not os.path.isdir(base):
        return []
    done = []
    for name in sorted(os.listdir(base)):
        d = os.path.join(base, name)
        mf = os.path.join(d, 'manifest.json')
        if name in ('done', 'refused', 'parked') or not os.path.isfile(mf):
            continue
        try:
            m = json.load(open(mf, encoding='utf-8-sig'))
        except Exception as e:  # noqa: BLE001
            log(f'pending {kind}/{name}: bad manifest: {e}')
            continue
        # auto-test 12/12 (coordinator): an assemble/mods_json package rebuilds out\game\bsp_ultra.ini from mods.json and
        # wiped the hand-promoted ini (AFC417C9 -> 8EC39FED at 01:34). Such packages are PARKED, never installed here.
        if (m.get('assemble') or m.get('mods_json')) and kind == 'hybrid':
            os.makedirs(os.path.join(base, 'parked'), exist_ok=True)
            shutil.move(d, os.path.join(base, 'parked', name))
            log(f'pending {kind}/{name}: PARKED, assemble/mods_json would rebuild out\\game ini/dll (install by hand)')
            try:
                os.makedirs(os.path.dirname(NOTIFY), exist_ok=True)
                with open(NOTIFY, 'a', encoding='utf-8') as f:
                    f.write(f'{datetime.datetime.now():%d/%m %H:%M} onexit PARKED {kind}/{name}: assemble package, install by hand\n')
            except OSError:
                pass
            continue
        gate = m.get('gate', {})
        if not gate.get('approved_by') or not gate.get('startupraw'):
            log(f'pending {kind}/{name}: waiting, gate needs approved_by + startupraw (have {gate})')
            continue
        bad = [f for f, exp in m.get('md5', {}).items() if md5_8(os.path.join(d, f)) != exp.upper()[:8]]
        if bad:
            log(f'pending {kind}/{name}: REFUSED, md5 differs for {bad}')
            os.makedirs(os.path.join(base, 'refused'), exist_ok=True)
            shutil.move(d, os.path.join(base, 'refused', name))
            continue
        if running(kind):
            log(f'pending {kind}/{name}: game started again, install postponed')
            return done
        g = GAMES[kind]
        att = os.path.join(MOD, '_attic', f'{datetime.datetime.now():%Y%m%d_%H%M}_onexit_{name}')
        os.makedirs(att, exist_ok=True)
        files = m.get('files', {})  # {"source in this folder": "path in the game folder"}
        before = {}
        for core in ('bsp_ultra.ini', 'bsp_ultra.dll'):
            cp = os.path.join(g, core)
            if os.path.isfile(cp):
                before[core] = md5_8(cp); shutil.copy2(cp, os.path.join(att, '_core_' + core))
        rb = ['# rollback.ps1 (onexit.py): back to the files before pending install ' + name,
              "if (Get-Process bsp_hybrid, bsp_native64 -ErrorAction SilentlyContinue) { Write-Host 'Close the game first.'; exit 1 }"]
        for src, rel in files.items():
            tgt = os.path.join(g, rel)
            if os.path.exists(tgt):
                keep = os.path.join(att, rel.replace('\\', '__').replace('/', '__'))
                shutil.copy2(tgt, keep)
                rb.append(f"Remove-Item -LiteralPath '{tgt}' -Force; Copy-Item -LiteralPath '{keep}' -Destination '{tgt}'")
            else:
                rb.append(f"Remove-Item -LiteralPath '{tgt}' -Force -ErrorAction SilentlyContinue")
        mods = m.get('mods_json')  # optional: whole mods.json to use (hybrid), then assemble
        if mods and kind == 'hybrid':
            mj = os.path.join(MOD, 'hybrid', 'mods.json')
            shutil.copy2(mj, os.path.join(att, 'mods.json'))
            rb.append(f"Copy-Item -LiteralPath '{os.path.join(att, 'mods.json')}' -Destination '{mj}' -Force; python -I '{os.path.join(MOD, 'hybrid', 'tools', 'assemble_game.py')}'")
        rb.append("Write-Host 'Rolled back.'")
        with open(os.path.join(att, 'rollback.ps1'), 'w', encoding='utf-8') as f:
            f.write('\n'.join(rb) + '\n')
        if running(kind):
            log(f'pending {kind}/{name}: game started again, install postponed')
            return done
        for src, rel in files.items():
            tgt = os.path.join(g, rel)
            os.makedirs(os.path.dirname(tgt), exist_ok=True)
            if os.path.exists(tgt):
                os.remove(tgt)
            shutil.copy2(os.path.join(d, src), tgt)
        asm = ''
        if mods and kind == 'hybrid':
            shutil.copy2(os.path.join(d, mods), os.path.join(MOD, 'hybrid', 'mods.json'))
        if m.get('assemble') and kind == 'hybrid':
            r = subprocess.run([sys.executable.replace('pythonw', 'python'), '-I', os.path.join(MOD, 'hybrid', 'tools', 'assemble_game.py')],
                               capture_output=True, text=True, creationflags=NOWIN, timeout=1800)
            asm = (r.stdout.strip().splitlines() or [''])[-1]
        for core in ('bsp_ultra.ini', 'bsp_ultra.dll'):   # 12/12: never let a package change these unless it ships them
            if core not in [r.replace('/', '\\').lower() for r in files.values()] and before.get(core) and md5_8(os.path.join(g, core)) != before[core]:
                shutil.copy2(os.path.join(att, '_core_' + core), os.path.join(g, core))
                log(f'pending {kind}/{name}: {core} changed by the install, RESTORED to {before[core]}')
        got = {rel: md5_8(os.path.join(g, rel)) for rel in files.values()}
        note = f"{m.get('note', '')} | files {got} | gate {gate} | assemble {asm or '-'} | rollback: & '{os.path.join(att, 'rollback.ps1')}'"
        gb = os.path.join(MOD, 'hybrid' if kind == 'hybrid' else 'native64', 'GAME_BUILD.md')
        with open(gb, 'a', encoding='utf-8') as f:
            f.write(f'\n## {datetime.datetime.now():%d/%m %H:%M} onexit.py installed pending {kind}/{name}\n- {note}\n')
        os.makedirs(os.path.join(base, 'done'), exist_ok=True)
        shutil.move(d, os.path.join(base, 'done', f'{datetime.datetime.now():%Y%m%d_%H%M}_{name}'))
        log(f'installed {kind}/{name}: {note}')
        done.append(f'{name} ({", ".join(f"{k} {v}" for k, v in got.items())})')
    return done


# ---------------------------------------------------------------- main loop
def on_exit(kind, started):
    ended = time.time()
    time.sleep(5)  # let the host / audio processes flush and exit
    dest, exe_md5, texts, dumps = collect(kind, started)
    one = summarize(kind, dest, exe_md5, texts, dumps, started, ended)
    log('session: ' + one)
    inst = install_pending(kind)
    os.makedirs(os.path.dirname(NOTIFY), exist_ok=True)
    with open(NOTIFY, 'a', encoding='utf-8') as f:
        f.write(one + (f' | INSTALLED: {"; ".join(inst)}' if inst else '') + f' | summary {os.path.join(dest, "SUMMARY.md")}\n')


def single_instance():
    pidf = os.path.join(HERE, 'onexit.pid')
    try:
        old = int(open(pidf).read().strip())
        p = image_path(old)
        if p and 'python' in os.path.basename(p).lower():
            print(f'already running (pid {old})')
            return False
    except (OSError, ValueError):
        pass
    with open(pidf, 'w') as f:
        f.write(str(os.getpid()))
    return True


def main():
    if len(sys.argv) > 2 and sys.argv[1] == '--once-summary':
        kind = 'native' if 'native64' in sys.argv[2] else 'hybrid'
        dest, exe_md5, texts, dumps = collect(kind, time.time() - 6 * 3600)
        print(summarize(kind, dest, exe_md5, texts, dumps, time.time() - 3600, time.time(), index=False))
        print('test folder (delete when read):', dest)
        return
    if not single_instance():
        return
    log(f'onexit.py started (pid {os.getpid()}), watching {GAMES}')
    alive = {}   # kind -> start time of the first process seen
    while True:
        procs = game_procs()
        if procs is not None:
            kinds = set(procs.values())
            for k in kinds - alive.keys():
                alive[k] = time.time()
                log(f'{k} game running (pids {[p for p, x in procs.items() if x == k]})')
            for k in list(alive.keys() - kinds):
                started = alive.pop(k)
                log(f'{k} game exited after {(time.time() - started) / 60:.0f} min')
                try:
                    on_exit(k, started)
                except Exception as e:  # noqa: BLE001
                    log(f'on_exit {k} failed: {e!r}')
        time.sleep(POLL)


if __name__ == '__main__':
    main()
