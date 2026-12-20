"""bsptool pipeline: a small CI/CD for the mod packages (coordinator 08/12).

A session drops a spec into MOD\\pipeline\\inbox\\<name>.json. The watcher, for each spec, in order:
  1. build      the spec's build commands (from the MOD\\native tree, cwd relative to MOD)
  2. offline    the offline tests (pytest, harness, Ubuntu CI ...): every command must exit 0
  3. freeze     the package files are copied into packages\\<pkg>\\files with their MD5 (bspfreeze; a frozen package
                whose build output changed is refused: give the new build a new package name)
  4. machine    a free test machine (laptop or LG, by the spec order): lock taken the auto-test way (bspauto.ps1
                Enter-GameLock, session PIPE-<pkg>; when no machine is free, a GAME_WANT on the first one so the night
                runner yields, and the spec waits for the next pass)
  5. test       bsptool install (unless the scenario installs it itself) -> scenario script (-Target Lap|LG -Session ...,
                $env:BSP_LOCK_HOLD keeps our lock) -> verdict by the spec's criteria -> bsptool uninstall, lock released
  6. main       passed + "main": true + the manifest allows main -> MOD\\pipeline\\main_queue\\<pkg>.json for DX11, who
                alone installs on the main machine (game off). The pipeline never touches the main machine.
One report per spec run: MOD\\pipeline\\reports\\<pkg>_<time>.md (+ summary.json for the dash).

  bsptool pipeline submit <spec.json>          check a spec and copy it into the inbox
  bsptool pipeline run [--once] [--dry-run]    one pass over the inbox (--dry-run: checks + plan, runs nothing)
  bsptool pipeline watch [--interval 60]       run passes until stopped (Ctrl+C)
  bsptool pipeline status                      inbox, waiting specs, main queue, last results

Spec (MOD\\tools\\bsptool\\defs\\example_pipeline.json):
  {"package": "MSL_ASM1", "owner": "native-logic", "main": false, "machines": ["laptop", "lggram"],
   "build":   [{"cmd": "...", "cwd": "native"}],
   "offline": [{"cmd": "py -3 -m pytest -q tests", "cwd": "tools/bsptool"}],
   "scenario": {"script": "analysis/automation/scenarios/msl_shadow.ps1", "args": ["-Parts", "air"],
                "installs_package": true, "timeout_min": 60},
   "pass": {"rc": 0, "must": ["MSLSTEP per class"], "must_not": ["MSLERR", "DLL mismatch"],
            "reports": "analysis/bench/*/report.md"}}
"""
import base64
import datetime
import glob
import json
import os
import re
import shutil
import socket
import subprocess
import time

import bspinstall as I
from bsptext import MOD

PIPE = os.path.join(MOD, 'pipeline')
INBOX = os.path.join(PIPE, 'inbox')
STATE = os.path.join(PIPE, 'state')
REPORTS = os.path.join(PIPE, 'reports')
MAIN_QUEUE = os.path.join(PIPE, 'main_queue')
BSPAUTO = os.path.join(MOD, 'analysis', 'automation', 'bspauto.ps1')
BSPTOOL = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'bsptool.py')
MACHINES = {'laptop': 'Lap', 'lggram': 'LG', 'win4060': 'W4060'}   # bsptool target -> bspauto Set-BspTarget name
# machines that were lent and given back: a spec may still name them, they are dropped silently (09/12 ~03:50:
# win4060 back to its user, no ssh any more; to lend one again add it to MACHINES + bsptargets.JUMP_HOSTS)
RETIRED = set()   # 09/12 04:10 user lent win4060 again until 07:00
AUTO_TARGET = dict(MACHINES, main='Main')              # + the main machine, behind main_allowed()
# lent machines: name -> last moment it may be used (user 09/12: win4060 until 07:00 this morning, D:\test only)
MACHINE_OFF_DIR = os.path.join(MOD, 'pipeline')   # MACHINE_OFF_<name>.txt there = machine out of the pipeline
MACHINE_UNTIL = {'win4060': '2026-12-12T07:00:00'}   # 12/12 user (via coordinator): win4060 for tests until 07:00 today (D:\test only, test runs only); then cleanup + MACHINE_OFF_win4060.txt
# was:   # 10/12 user: lent until 07:15; stop + cleanup 06:55   # 10/12 user via coordinator: lent again until 07:00; auto-test cleanup at 06:40
# 09/12 user via coordinator: LG (hardware errors) only takes light runs; win4060 takes the heavy ones first
LIGHT_ONLY = {'lggram'}
HEAVY_FIRST = ['win4060', 'laptop']
LIGHT_FIRST = ['laptop', 'lggram', 'win4060']
_HEAVY_HINT = re.compile(r'(^|_)(REPLACE|BASE|BASELINE)(_|$)|^REPLACE|^BASE', re.I)


def machine_open(m, now=None):
    """a lent machine past its deadline is out of the pipeline (and of every new run)"""
    if os.path.isfile(os.path.join(MACHINE_OFF_DIR, f'MACHINE_OFF_{m}.txt')):   # any session can take a machine out
        return False
    until = MACHINE_UNTIL.get(m)
    if not until:
        return True
    return (now or datetime.datetime.now()) < datetime.datetime.fromisoformat(until)


def active_machines(now=None):
    return [m for m in MACHINES if machine_open(m, now)]


def spec_weight(s):
    """'light' | 'heavy': spec field "weight", else guessed: REPLACE*/BASE*/render kind or many seeds = heavy"""
    w = (s.get('weight') or '').lower()
    if w in ('light', 'heavy'):
        return w
    name = re.sub(r'_V\d+$', '', s.get('package') or '')
    if _HEAVY_HINT.search(name) or package_kind(s) == 'render':
        return 'heavy'
    seeds = ((s.get('runner') or {}).get('behavior') or {}).get('seeds') if isinstance(s.get('runner'), dict) else None
    args = (s.get('scenario') or {}).get('args') or []
    if (seeds and int(seeds) > 1) or any(str(a).lower() in ('-seeds', '-writebaseline') for a in args):
        return 'heavy'
    return 'light'

# 10/12 user via coordinator: NATIVE64 work is routed in 3 tiers (the flow, not the machines, is the bottleneck):
#   heavy  = long soaks, determinism, multi-mission sweeps, ASan soaks, big builds -> win4060 (+ Ubuntu for offline:
#            "ubuntu": [...] / ubuntu_via pctest)
#   medium = single-feature in-game checks, short sweeps -> laptop
#   light  = quick smoke / screenshot checks -> LG Gram
# A tier's own machine is the only candidate while it is open; the fallback is used only when that machine is closed
# (lent machine past its deadline, MACHINE_OFF_<name>.txt). Spec field "tier" wins; else guessed by spec_tier().
TIERS = ('heavy', 'medium', 'light')
TIER_MACHINES = {'heavy': ['win4060'],   # 10/12: win4060 back (03:30 off = WU reboot); when closed -> TIER_FALLBACK
                 'medium': ['laptop'], 'light': ['lggram']}
TIER_FALLBACK = {'heavy': ['laptop'], 'medium': ['win4060', 'lggram'], 'light': ['laptop']}
TIER_HEAVY_MIN = 20     # declared run length >= this = heavy
TIER_LIGHT_MIN = 6      # declared run length <= this = light
_TIER_HEAVY = re.compile(r'SOAK|DETERM|SWEEP|ASAN|MULTI|NIGHTLY|STRESS|FUZZ|BIGBUILD', re.I)
_TIER_LIGHT = re.compile(r'SMOKE|SHOT|SCREEN|PROBE|PING|QUICK', re.I)
# 10/12 user via coordinator: the hybrid line (REPLACE_ALL bundles = port inside the original exe) is dropped
HYBRID_DROPPED = True
_HYBRID = re.compile(r'^(REPLACE_ALL|REPLACE_|SHADOW_ALL|BIT64M_ALL)', re.I)
MAIN_CLOSED = False     # 10/12 ~15:00 user in the bsptool session: "mở máy chính cho test tới 15:55" (gate file + guard +
                        # main_close_at.ps1 closes it at 15:55)


def is_hybrid(s):
    return (s.get('track') or '').lower() == 'hybrid' or bool(_HYBRID.match(s.get('package') or ''))


def spec_minutes(s):
    """the run length a spec declares (soak.minutes, minutes, runner minutes), None if it declares none"""
    r = s.get('runner') if isinstance(s.get('runner'), dict) else {}
    for v in ((s.get('soak') or {}).get('minutes'), s.get('minutes'), (r.get('soak') or {}).get('minutes'),
              r.get('minutes'), r.get('duration_min'), (s.get('scenario') or {}).get('minutes')):
        try:
            if v is not None:
                return float(v)
        except (TypeError, ValueError):
            pass
    return None


def spec_tier(s):
    """'heavy' | 'medium' | 'light': spec field "tier", else from name/kind/duration"""
    t = (s.get('tier') or '').lower()
    if t in TIERS:
        return t
    name = re.sub(r'_V\d+$', '', s.get('package') or '')
    mins = spec_minutes(s)
    if _TIER_HEAVY.search(name) or (mins is not None and mins >= TIER_HEAVY_MIN) or spec_weight(s) == 'heavy':
        return 'heavy'
    if _TIER_LIGHT.search(name) or (mins is not None and mins <= TIER_LIGHT_MIN):
        return 'light'
    if (s.get('weight') or '').lower() == 'light' and mins is None:
        return 'light'
    return 'medium'


MAIN_IDLE_S = 600


def main_idle_s():
    """09/12 auto-test (user via coordinator: "Ko can canh chay luon di"): MOD\\pipeline\\main_idle_s.txt overrides the
    600 s main idle gate (0 = start at once, no idle check); delete the file to go back to MAIN_IDLE_S"""
    try:
        with open(os.path.join(PIPE, 'main_idle_s.txt'), encoding='utf-8-sig') as f:
            return int(f.read().strip() or MAIN_IDLE_S)
    except (OSError, ValueError, NameError):
        return MAIN_IDLE_S


USER_IDLE_S = 300   # coordinator 12/12: 5 min without console input before any run, on every machine


def main_gate_off(mch):
    """user order 12/12 11:15 (via coordinator: "bo qua input, chay ngay, toi da roi may"): MOD\\pipeline\\
    MAIN_USERGATE_OFF.txt switches the idle gate AND the user guard off on MAIN ONLY; delete it when the user returns."""
    return mch == 'main' and os.path.exists(os.path.join(PIPE, 'MAIN_USERGATE_OFF.txt'))


def user_idle_s(mch):
    """seconds since the last console input on `mch` (bspauto Get-UserIdle); -1 when it cannot be read"""
    try:
        rc, out = ps_auto(mch, '[int](Get-UserIdle)', timeout=90)
        return int(out.strip().split()[-1])
    except Exception:
        return -1


def start_user_guard(mch, folders, log, every=20):
    """coordinator 12/12: during a run re-check console input every `every` s; input (idle < every + 10 s) stops ONLY
    our game under `folders` (kill_under, KILL lines) and, on main, writes MAIN_HALT.txt. -> (stop_event, hits list)"""
    stop, hits = threading.Event(), []
    if main_gate_off(mch):   # user order 12/12 11:15: no guard on main while MAIN_USERGATE_OFF.txt exists
        log(f'user guard off on {mch} (MAIN_USERGATE_OFF.txt, user order 12/12 11:15)')
        return stop, hits

    def loop():
        while not stop.wait(every):
            idle = user_idle_s(mch)
            if 0 <= idle < every + 10:
                hits.append(idle)
                log(f'USER INPUT on {mch} ({idle} s ago): stopping our game')
                for l in kill_under(mch, folders, f'user input on {mch} during the run'):
                    log(l)
                if mch == 'main':
                    with open(os.path.join(PIPE, 'MAIN_HALT.txt'), 'w', encoding='utf-8') as f:
                        f.write(f'{time.strftime("%Y-%m-%d %H:%M:%S")} pipeline user guard: console input on main during a run; '
                                'our game stopped; main closed until reopened\n')
                return
    threading.Thread(target=loop, daemon=True).start()
    return stop, hits


# 09/12: one worker thread per machine, so laptop and LG test at the same time (was one spec at a time)
import hashlib   # noqa: E402
import threading   # noqa: E402
_IO_LOCK = threading.Lock()       # summary.json
_BUILD_LOCK = threading.Lock()    # build/offline/freeze: one at a time (same source trees, same msbuild outputs)
_USE_LOCK = threading.Lock()
_IN_USE = {}                      # machine -> thread of this process testing on it


def _claim(mch):
    with _USE_LOCK:
        t = _IN_USE.get(mch)
        if t is not None and t.is_alive():
            return False
        _IN_USE[mch] = threading.current_thread()   # 11/12: a claim of a dead thread is taken over
        return True


def _drop_my_claims():
    """11/12 (laptop stuck 'busy' 03:44-06:0x after a worker died mid-spec): a worker starting a new spec holds no
    machine, so any claim still under its thread is a leak -> dropped"""
    me = threading.current_thread()
    with _USE_LOCK:
        for m in [m for m, t in _IN_USE.items() if t is me]:
            _IN_USE.pop(m, None)


def _unclaim(mch):
    with _USE_LOCK:
        _IN_USE.pop(mch, None)
ALIASES = {'lggram': 'laptop'}   # manifest targets: LG takes the laptop packages (= bsptargets.TEST_ALIASES; 09/12: win4060 only when listed, install refuses it otherwise)


def _now():
    return datetime.datetime.now()


# ------------------------------------------------------------------ spec
def load_spec(path):
    with open(path, encoding='utf-8-sig') as f:
        s = json.load(f)
    s['_path'] = path
    if isinstance(s.get('machines'), list):   # 11/12: "lg" sat in the queue for hours; aliases -> real names
        s['machines'] = [MACHINE_ALIAS.get(str(x).strip().lower(), str(x).strip().lower()) for x in s['machines']]
    return s


MACHINE_ALIAS = {'lg': 'lggram', 'lg_gram': 'lggram', 'gram': 'lggram', 'lap': 'laptop', 'w4060': 'win4060',
                 '4060': 'win4060', 'pc': 'main', 'main_pc': 'main'}


def check_spec(s):
    """-> list of problems (empty = ok)"""
    p = []
    name = s.get('package')
    m = None
    bad = [x for x in (s.get('machines') or []) if x not in AUTO_TARGET and x not in RETIRED]
    if bad:   # 11/12: an unknown machine name = refused at once (it used to wait forever)
        p.append(f'machines {bad}: unknown; use {sorted(AUTO_TARGET)} (aliases: {", ".join(sorted(MACHINE_ALIAS))})')
    if HYBRID_DROPPED and is_hybrid(s):
        return ['hybrid line dropped (user 10/12): REPLACE_ALL / original-exe port specs are no longer queued']
    if s.get('tier') and str(s['tier']).lower() not in TIERS:
        p.append(f'tier {s["tier"]!r}: one of {list(TIERS)}')
    if s.get('native64') is not None:
        return p + check_native64(s)
    if s.get('game_dir') is not None:
        return p + check_game_dir(s)
    expand_ubuntu(s)
    if s.get('offline_ok'):
        s['offline_only'] = True
    if s.get('ubuntu') and not s.get('_ubuntu_added'):
        p.append(f'"ubuntu": parts must be among {list(UBUNTU_PARTS)}, "ubuntu_via" a plain host alias')
    if s.get('offline_only'):   # sprint items with no game package yet: build + offline compare only, no machine
        if not name:
            p.append('no "package" (for offline_only it is just the label of the report)')
        if not (s.get('build') or s.get('offline')):
            p.append('offline_only needs "build" and/or "offline" commands')
        if s.get('main'):
            p.append('offline_only cannot go to the main queue')
        for k in ('build', 'offline'):
            for c in s.get(k) or []:
                if not isinstance(c, dict) or not c.get('cmd'):
                    p.append(f'{k}: every entry needs "cmd" ({c!r})')
                elif c.get('cwd') and not os.path.isdir(os.path.join(MOD, c['cwd'])):
                    p.append(f'{k}: cwd not found: {c["cwd"]}')
        return p
    if not name:
        p.append('no "package"')
    else:
        try:
            m = I.load_manifest(name)
        except Exception as e:
            p.append(f'package {name}: {e}')
    for k in ('build', 'offline'):
        for c in s.get(k) or []:
            if not isinstance(c, dict) or not c.get('cmd'):
                p.append(f'{k}: every entry needs "cmd" ({c!r})')
            elif c.get('cwd') and not os.path.isdir(os.path.join(MOD, c['cwd'])):
                p.append(f'{k}: cwd not found: {c["cwd"]}')
    sc = s.get('scenario')
    if s.get('runner'):
        r = s['runner']
        if isinstance(r, dict) and set(r) == {'file'} and not os.path.isfile(os.path.join(MOD, r['file'])):
            p.append(f'runner scenario file not found: {r["file"]}')
        elif not isinstance(r, dict):
            p.append('"runner": a scenario object or {"file": "<path from MOD>"}')
    elif not sc or not sc.get('script'):
        p.append('no "runner" (run_scenario.ps1 scenario) and no "scenario.script"')
    elif not os.path.isfile(os.path.join(MOD, sc['script'])):
        p.append(f'scenario script not found: {sc["script"]}')
    if s.get('host_pass') is not None and not isinstance(s.get('host_pass'), dict):
        p.append('"host_pass": {"must": [regex], "must_not": [regex]} (judged on bsp_r4host.log when "host_log": true)')
    if s.get('host_pass') and not s.get('host_log'):
        p.append('"host_pass" without "host_log": true')
    if s.get('notify') is not None and not isinstance(s.get('notify'), str):
        p.append('"notify": a session id/name (string)')
    ms = s.get('machines') or list(MACHINES)
    bad = [x for x in ms if x not in MACHINES and x != 'main' and x not in RETIRED]
    if bad:
        p.append(f'machines: {bad} (allowed: {list(MACHINES)} + "main" as an extra last candidate)')
    elif 'main' in ms and not [x for x in ms if x != 'main'] and not s.get('main_ok'):   # 09/12 DX11: main_ok = main only
        p.append('machines: ["main"] alone: the main machine is only an extra last candidate behind the coordinator\'s '
                 'gate (MOD\\pipeline\\MAIN_ENABLED.txt); list laptop/lggram too, or use "main_ok": true')
    if ('main' in ms or s.get('main_ok')) and s.get('runner'):
        p.append('"main_ok"/"main" with "runner": run_scenario.ps1 has no Main target (script mode only)')
    if m is not None:
        allowed = m.get('targets')
        if allowed and not any(x in allowed or ALIASES.get(x) in allowed for x in ms):
            p.append(f'manifest targets {allowed} allow none of {ms}')
        if s.get('main') and allowed and 'main' not in allowed:
            p.append('"main": true but the manifest targets do not include main')
        if s.get('main') and any(e.get('section', '').lower() == 'speed' and str(e.get('value')) not in ('0', '') and e.get('key', '').lower() == 'enabled'
                                 for e in m.get('ini') or []):
            p.append('"main": true with [speed] enabled in the package: [speed] is never turned on on the main machine')
    for e in s.get('enough') or []:
        if not isinstance(e, dict) or 'regex' not in e:
            p.append(f'enough: {e!r}: each item is {{"regex": "...", "min": N}} (N = count, or the number in group 1)')
        else:
            try:
                re.compile(e['regex'])
            except re.error as x:
                p.append(f'enough regex {e["regex"]!r}: {x}')
    for r in s.get('stop_on') or []:
        try:
            re.compile(r)
        except (re.error, TypeError) as x:
            p.append(f'stop_on regex {r!r}: {x}')
    sp = s.get('speed')
    if sp not in (None, 'auto') and not (isinstance(sp, int) and 1 <= sp <= 4):
        p.append(f'speed {sp!r}: 1..4 or "auto" (=3); applied only where the rules allow')
    for r in (s.get('pass') or {}).get('must', []) + (s.get('pass') or {}).get('must_not', []):
        try:
            re.compile(pattern(r))
        except re.error as e:
            p.append(f'pass regex {r!r}: {e}')
    # 10/12 "Chấm kết quả": an assert is required; a bare common word in must_not hits ordinary lines
    ps = s.get('pass') or {}
    if not (ps.get('must') or ps.get('checks')):
        p.append('pass: no assert - add "checks": ["<feature>.steps>=1", "crash==0"] (BSPCHECK lines) or "must"')
    for c in ps.get('checks') or []:
        if not _CHECK.match(str(c)):
            p.append(f'pass check {c!r}: "key op number", op one of == != >= <= > <')
    for r in ps.get('must_not') or []:
        bare = re.sub(r'\\b', '', str(r)).strip()
        if re.fullmatch(r'(?i)crash(es)?|errors?|fail(ed|ure)?|exceptions?|warn(ing)?s?', bare):
            p.append(f'pass must_not {r!r}: a bare common word hits summary/ordinary lines ("CRASH 0") - use a '
                     f'BSPCHECK check (crash==0) or a full line regex (^FATAL:)')
    return p


def _speed_on(m):
    return any(e.get('section', '').lower() == 'speed' and e.get('key', '').lower() == 'enabled' and str(e.get('value')) not in ('0', '')
               for e in (m or {}).get('ini') or [])


MAIN_PROTECTED = ('HARPOON_FIX_E85F', 'AA_FACING_1012')   # 10/12 user: installed on the Steam copy, never overwritten


def main_protected_overlap(m):
    mine = {(f.get('dst') or '').lower() for f in (m or {}).get('files') or []}
    mine |= {f"ini:{(e.get('section') or '').lower()}.{(e.get('key') or '').lower()}" for e in (m or {}).get('ini') or []}
    out = []
    for p in MAIN_PROTECTED:
        try:
            pm = I.load_manifest(p)
        except Exception:
            continue
        theirs = {(f.get('dst') or '').lower() for f in pm.get('files') or []}
        theirs |= {f"ini:{(e.get('section') or '').lower()}.{(e.get('key') or '').lower()}" for e in pm.get('ini') or []}
        out += [f'{p}:{x}' for x in sorted(mine & theirs) if x]
    return out


def main_allowed(s, m):
    """the main machine as a LAST candidate (08/12, BSP MOD): only while MOD\\pipeline\\MAIN_ENABLED.txt exists (written
    by the coordinator when the user hands the PC over), spec opts in ("main_ok": true or "main" in machines),
    manifest targets main, no [speed], script mode (run_scenario.ps1 knows Lap/LG only). The user-idle check
    (>= MAIN_IDLE_S) and the main GAME_LOCK are checked when taking it. -> (ok, why-not)"""
    if MAIN_CLOSED:
        return False, 'main machine closed (10/12: build + unit tests only, no game runs)'
    if not os.path.isfile(MAIN_GATE):
        return False, f'main gate closed ({MAIN_GATE} absent)'
    if not (s.get('main_ok') or 'main' in (s.get('machines') or [])):
        return False, 'spec does not opt in ("main_ok": true)'
    if s.get('runner'):
        return False, 'runner mode: run_scenario.ps1 has no Main target'
    if m is not None and m.get('targets') and 'main' not in m['targets']:
        return False, 'manifest targets do not include main'
    if _speed_on(m):
        return False, '[speed] enabled in the package'
    if os.path.isfile(MAIN_HALT):
        return False, f'main target halted ({MAIN_HALT}: user input during a test, or last run did not restore the folder)'
    if s.get('native64') is not None:
        return True, ''   # runs from its own folder (C:\BSP\BSP_Source\out\n64run), never touches the Steam copy
    over = main_protected_overlap(m)
    if over:
        return False, f'would overwrite files of a package the user keeps installed on main: {over[:4]}'
    ok_set = main_dll_ok()
    bad = [d for d, h in package_binaries(m).items() if h not in ok_set]
    if bad:
        return False, f'DLL/host {bad} not cleared by DX11 ({MAIN_DLL_OK})'
    return True, ''


PAIR = ('laptop', 'lggram')   # the two own test machines: a spec runs on both unless it says why not


def pinned(s):
    """09/12 13:00 coordinator ("time is money"): only a hardware reason keeps a spec on the machines it names:
    "needs_gpu_vendor": "amd"|"intel"|"nvidia". "machines_reason" is a note, it no longer pins (LUA_B4_SYS4 waited
    for the laptop while LG sat idle)."""
    return bool(s.get('needs_gpu_vendor'))


def spec_machines(s):
    """the machines a spec may use: every test machine (any free one takes it) unless pinned; "main" kept when the
    spec names it, and a main-only spec stays main-only (user 09/12: full suites run on main)"""
    ms = list(s.get('machines') or list(MACHINES))
    if pinned(s) or ms == ['main']:
        return ms
    return ms + [x for x in MACHINES if x not in ms]


UBUNTU_CI = 'tools/ci/run_ubuntu_ci.ps1'
UBUNTU_PARTS = ('mmod', 'ocean', 'msl', 'classdb', 'bsptool', 'harness', 'guns', 'collide', 'luasys', 'clang',
                'native64_soak', 'native64_cmake')   # 10/12: N12 parts (heavy tier offline)


def expand_ubuntu(s):
    """09/12 coordinator: "ubuntu": ["collide", ...] (+ optional "ubuntu_via": "pctest") = one offline step that runs
    those parts of the Ubuntu CI (run_ubuntu_ci.ps1, ssh key, writes only ~/bsp_ci there). The script always exits 0;
    the step passes on "run_ci.sh rc 0". Idempotent (the step is added once)."""
    parts = s.get('ubuntu')
    if not parts or s.get('_ubuntu_added'):
        return
    parts = [p for p in parts if p in UBUNTU_PARTS]
    if not parts:
        return
    via = s.get('ubuntu_via') or ''
    if via and not re.fullmatch(r'[A-Za-z0-9_-]+', via):
        return
    cmd = (f'powershell -NoProfile -ExecutionPolicy Bypass -File {UBUNTU_CI} -Only {",".join(parts)}'
           + (f' -Via {via}' if via else ''))
    s.setdefault('offline', []).append({'cmd': cmd, 'cwd': '.', 'timeout_min': int(s.get('ubuntu_timeout_min') or 30),
                                        'pass': {'must': [r'run_ci\.sh rc 0\b'], 'must_not': [r'khong chep duoc report']}})
    s['_ubuntu_added'] = True


def machines_for(s, m):
    allowed = m.get('targets')
    ms = [x for x in spec_machines(s) if x != 'main']
    ms = [x for x in ms if x in MACHINES]   # retired / lent machines given back
    # a run must END before the deadline: now + its time limit (runner timeout_min default 120, script 60)
    lim = int(s.get('timeout_min') or (s.get('scenario') or {}).get('timeout_min') or (120 if s.get('runner') else 60))
    ms = [x for x in ms if machine_open(x, datetime.datetime.now() + datetime.timedelta(minutes=lim))]
    if s.get('machines'):
        # 11/12 (soak "machines": ["laptop"] + tier heavy ran on LG): explicit machines = those machines only,
        # whatever the tier says
        ms = [x for x in ms if x in s['machines']]
    elif not pinned(s):
        # 10/12 tiers: the tier's own machine only; its fallback only when that machine is closed
        tier = spec_tier(s)
        own = [x for x in TIER_MACHINES[tier] if x in ms]
        # 10/12 12:20 user: no idle laptop/LG. The tier machine comes first; the other open test machines follow, so a
        # free machine takes the next spec of another tier instead of waiting (take_machine skips busy ones)
        ms = own + [x for x in TIER_FALLBACK[tier] + ['laptop', 'lggram'] if x in ms and x not in own]
        ms = list(dict.fromkeys(ms))
    heavy = spec_weight(s) == 'heavy'
    # 09/12 14:00 coordinator (LG idle while heavy laptop specs queued): a heavy spec no longer drops LG, it only
    # tries LG last (HEAVY_FIRST order below); "needs_gpu_vendor" still pins
    order = HEAVY_FIRST if heavy else LIGHT_FIRST
    if s.get('machines') or pinned(s):   # 10/12: tier routing already ordered the list (tier machine first)
        ms.sort(key=lambda x: order.index(x) if x in order else len(order))
    if s.get('prefer') in ms:   # 09/12 coordinator: "prefer": "<machine>" tries that machine first
        ms.remove(s['prefer'])
        ms.insert(0, s['prefer'])
    ms = [x for x in ms if not allowed or x in allowed or ALIASES.get(x) in allowed]
    # 11/12: bspsync works through the jump host, but the first copy (23 GB) must not cross it: specs needing out\game
    # data go to win4060 only once the claude3 setup job has seeded D:\test\hybrid_game + native_game
    # (MOD\pipeline\W4060_DATA_READY.txt)
    if ((s.get('native64') is not None and (s['native64'] or {}).get('game_src', N64_GAME_SRC))
            or s.get('game_dir') is not None) and not os.path.isfile(os.path.join(PIPE, 'W4060_DATA_READY.txt')):
        ms = [x for x in ms if x != 'win4060']
    if main_allowed(s, m)[0]:
        # 09/12 auto-test: "main_first": true puts the main PC before laptop/LG (main open from 05:00, input watcher)
        ms.insert(0, 'main') if s.get('main_first') else ms.append('main')
    return ms


# ------------------------------------------------------------------ state (one json per package, survives a restart)
def _state_path(name):
    return os.path.join(STATE, name.lower() + '.json')


def load_state(name):
    p = _state_path(name)
    if os.path.isfile(p):
        with open(p, encoding='utf-8') as f:
            return json.load(f)
    return None


def save_state(st):
    os.makedirs(STATE, exist_ok=True)
    with open(_state_path(st.get('_key') or st['package']), 'w', encoding='utf-8') as f:
        json.dump(st, f, indent=1, ensure_ascii=False)


# ------------------------------------------------------------------ runners (monkeypatched in the tests)
_EXE_HEAD = re.compile(r'^\s*([A-Za-z]:[\\/][^"\'&|;]*?\.(?:exe|cmd|bat|ps1))(?=\s|$)', re.I)


def ps_command(cmd):
    """spec commands are PowerShell; an unquoted program path with spaces at the start (C:\\BSP\\Battlestation
    Pacifics\\...\\python.exe args) would run 'C:\\BSP\\Battlestation' -> call it with & '<path>'"""
    m = _EXE_HEAD.match(cmd)
    if m and ' ' in m.group(1):
        return "& '" + m.group(1).replace("'", "''") + "'" + cmd[m.end():]
    return cmd


_CSIDL = {'APPDATA': 0x1a, 'LOCALAPPDATA': 0x1c, 'USERPROFILE': 0x28}


def fix_user_env():
    """a process started detached (Win32_Process.Create, service, task) may have no APPDATA/LOCALAPPDATA/USERPROFILE:
    python then loses the user site-packages (unicorn, capstone, pytest) -> fill them from the shell folders
    (found by the user's token, not by env) for this process and every child. -> list of names set"""
    if os.name != 'nt':
        return []
    import ctypes
    set_ = []
    for k, csidl in _CSIDL.items():
        if os.environ.get(k):
            continue
        buf = ctypes.create_unicode_buffer(520)
        if ctypes.windll.shell32.SHGetFolderPathW(None, csidl, None, 0, buf) == 0 and buf.value:
            os.environ[k] = buf.value
            set_.append(k)
    prof = os.environ.get('USERPROFILE')
    if prof and not os.environ.get('HOMEPATH'):
        os.environ['HOMEDRIVE'], os.environ['HOMEPATH'] = os.path.splitdrive(prof)
        set_.append('HOMEPATH')
    for k in ('TEMP', 'TMP'):
        t = os.environ.get(k, '')
        if (not t or 'systemroot' in t.lower() or t.lower().startswith(os.environ.get('SystemRoot', '#').lower())) \
                and os.environ.get('LOCALAPPDATA'):
            os.environ[k] = os.path.join(os.environ['LOCALAPPDATA'], 'Temp')
            set_.append(k)
    if set_:   # this python already started without them: add the user site now too
        import site
        site.ENABLE_USER_SITE, site.USER_BASE, site.USER_SITE = True, None, None
        us = site.getusersitepackages()
        if os.path.isdir(us):
            site.addsitedir(us)
    # 08/12: pip run from a Claude session (MSIX app) writes %APPDATA%\Python into the package's virtualised
    # LocalCache\Roaming; a process started outside the app (Win32_Process.Create, the supervisor) does not see it
    # -> unicorn/capstone/pytest missing. Put those site-packages on PYTHONPATH (children) and sys.path (us).
    import sys
    ver = f'Python{sys.version_info[0]}{sys.version_info[1]}'
    pp = [x for x in os.environ.get('PYTHONPATH', '').split(os.pathsep) if x]
    for d in sorted(glob.glob(os.path.join(os.environ.get('LOCALAPPDATA', ''), 'Packages', '*', 'LocalCache',
                                           'Roaming', 'Python', ver, 'site-packages'))):
        if d not in pp:
            pp.append(d)
            if d not in sys.path:
                import site
                site.addsitedir(d)
            set_.append('PYTHONPATH+' + d.split(os.sep + 'Packages' + os.sep)[-1].split(os.sep)[0])
    if pp:
        os.environ['PYTHONPATH'] = os.pathsep.join(pp)
    return set_


SELFCHECK_MODULES = ('unicorn', 'capstone', 'pytest')


def selfcheck():
    """-> {'ok', 'missing': [...], 'python', 'detail'}: can a spec's 'py -3' import what the offline tests need"""
    code = ('import importlib,sys\nbad=[]\nfor m in %r:\n    try: importlib.import_module(m)\n'
            '    except Exception as e: bad.append(m+": "+repr(e)[:120])\nprint(sys.executable); print("|".join(bad))') \
        % (SELFCHECK_MODULES,)
    try:
        r = subprocess.run(['py', '-3', '-c', code], capture_output=True, text=True, timeout=120)
        out = (r.stdout or '').splitlines()
        bad = [x for x in (out[1] if len(out) > 1 else '').split('|') if x]
        if r.returncode:
            bad = bad or [f'rc {r.returncode}: {(r.stderr or "")[-200:]}']
        return {'ok': not bad, 'missing': bad, 'python': out[0] if out else '?', 'detail': ''}
    except Exception as e:
        return {'ok': False, 'missing': [], 'python': '?', 'detail': repr(e)}


def ps_args(args):
    """spec "args" list -> PowerShell argument text. Values following one -Param are joined into an array:
    ["-Missions", "IJN01", "USN05"] -> -Missions 'IJN01','USN05' (as separate words the 2nd went to the next
    positional parameter, DYNCAP_B7 08/12)."""
    out, after_param = [], False
    for a in args:
        a = str(a)
        if a.startswith('-') and not re.fullmatch(r'-\d[\d.]*', a):
            out.append(a)
            after_param = 0
            continue
        q = "'" + a.replace("'", "''") + "'"
        if after_param is not False and after_param > 0:
            out[-1] += ',' + q
        else:
            out.append(q)
        after_param = False if after_param is False else after_param + 1
    return ' '.join(out)


def sh(cmd, cwd=None, timeout=3600, env=None):
    """a spec command through PowerShell -> (rc, output)"""
    cmd = ps_command(cmd)
    p = subprocess.Popen(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command', cmd],
                         cwd=os.path.join(MOD, cwd) if cwd else MOD, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         stdin=subprocess.DEVNULL, env=env)
    try:
        out, _ = p.communicate(timeout=timeout)
        return p.returncode, out.decode('utf-8', 'replace')
    except subprocess.TimeoutExpired:
        # 09/12: kill the whole tree. subprocess.run only killed powershell; its ssh/game children kept the pipe open
        # and the watcher waited for ever (LOGIC64_D3: limit 30 min, still "running" after 49).
        _kill_tree(p.pid)
        try:
            out, _ = p.communicate(timeout=30)
        except subprocess.TimeoutExpired:
            out = b''
        return 124, (out or b'').decode('utf-8', 'replace') + f'\nTIMEOUT after {timeout} s'


def _kill_tree(pid):
    if os.name == 'nt':
        subprocess.run(['taskkill', '/F', '/T', '/PID', str(pid)], capture_output=True, timeout=60)
    else:
        try:
            os.kill(pid, 9)
        except OSError:
            pass


def overrun_cleanup(mch, name, log):
    """a run past its timeout_min: kill the game, uninstall the package, release the lock (user 09/12 via coordinator)"""
    sess = session_name(name)
    rc, out = ps_auto(mch, 'Quit-Game -Hard -Timeout 60', timeout=180)
    log(f'overrun cleanup on {mch}: game killed rc {rc}')
    try:
        if _live_record(mch, name):
            rc2, _ = bt('uninstall', name, '--target', mch, '--lock-owner', sess)
            log(f'overrun cleanup on {mch}: uninstall rc {rc2}')
    except Exception as e:
        log(f'overrun cleanup on {mch}: uninstall check {e!r}')
    exit_lock(mch, sess, lambda m: log(f'overrun cleanup: {m}'), timeout=120)


def ps_auto(machine, body, timeout=600):
    """bspauto.ps1 call on a machine (lock helpers) -> (rc, output)"""
    q = BSPAUTO.replace("'", "''")
    return sh(f". '{q}'; Set-BspTarget {AUTO_TARGET[machine]} | Out-Null; {body}", timeout=timeout)


def bt(*args, timeout=1800):
    """bsptool in a child process (its own output, Blocked -> rc 2)"""
    r = subprocess.run(['py', '-3', BSPTOOL, *args], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, r.stdout.decode('utf-8', 'replace')


# ------------------------------------------------------------------ lock (auto-test's protocol, bspauto.ps1)
def session_name(name):
    return 'PIPE-' + name.upper()


def take_machine(s, cands, say):
    """-> machine whose lock we now hold, or None (a GAME_WANT is left on the first candidate)"""
    sess = session_name(s['package'])
    for mch in cands:
        if not _claim(mch):
            say(f'{mch} busy: another spec of this pass is testing there')
            continue
        # coordinator 12/12 08:45 (user at main got captured): EVERY machine needs >= 5 min without console input
        # before a run (main: main_idle_s.txt, never below USER_IDLE_S); an unreadable idle time counts as busy
        idle = user_idle_s(mch)
        need = max(main_idle_s(), USER_IDLE_S) if mch == 'main' else USER_IDLE_S
        if main_gate_off(mch):
            need = 0
        if idle < need:
            say(f'{mch} skipped: user input {idle} s ago (< {need} s)')
            _unclaim(mch)
            continue
        rc, out = ps_auto(mch, f"Enter-GameLock -Session '{sess}' -Task 'pipeline {s['package']}'")
        if rc != 0 and 'HELD: PIPE-' in out and free_stale_lock(mch, out, say):
            rc, out = ps_auto(mch, f"Enter-GameLock -Session '{sess}' -Task 'pipeline {s['package']}'")
        if rc == 0:
            say(f'lock taken on {mch} ({sess})')
            if mch in ('laptop', 'lggram'):   # 10/12 user: keep the test machine awake while the pipeline uses it
                try:
                    lim = int(s.get('timeout_min') or (s.get('scenario') or {}).get('timeout_min') or 120)
                    q = N64PS.replace("'", "''")
                    arc, aout = ps_auto(mch, f". '{q}'; Set-N64Awake -Minutes {lim + 30}", timeout=120)
                    say(f'{mch}: {" ".join(aout.split())[-80:]}')
                except Exception as e:
                    say(f'{mch}: keep-awake failed: {e!r}')
            # 09/12 14:57: B13 took LG but kept its GAME_WANT on the laptop (14:45) -> laptop blocked for everyone
            for o in cands:
                if o not in (mch, 'main'):
                    try:
                        ps_auto(o, f"Clear-GameWant -Session '{sess}'", timeout=60)
                    except Exception:
                        pass
            return mch   # stays claimed until release()
        _unclaim(mch)
        say(f'{mch} busy: {" ".join(out.split())[-160:]}')
        if 'without a lock' in out and mch != 'main':
            kill_orphans(mch, say)
    first = next((c for c in cands if c != 'main'), None)   # never a want on the main machine (main_first: next one)
    if first and first not in _IN_USE:   # none on our own run
        rc, out = ps_auto(first, f"Request-GameLock -Session '{sess}' -Why 'pipeline {s['package']} (bsptool)'")
        say(f'no machine free; want on {first}: {" ".join(out.split())[-120:]}')
    return None


GAME_PROCS = 'battlestationspacific|bsp_hybrid|bsp_native64'


def on_machine(body):
    """11/12 (auto-test: an orphan game kept running on the laptop): ps_auto runs its body ON THE MAIN MACHINE with the
    bspauto helpers loaded; a plain Get-Process/Stop-Process there acts on main, not on the target. Wrap such bodies:
    Invoke-Bsp runs them on the target (locally when the target is main)."""
    b64 = base64.b64encode(body.encode('utf-8')).decode()
    return f"Invoke-Bsp ([Text.Encoding]::UTF8.GetString([Convert]::FromBase64String('{b64}')))"


def _expect_host(mch):
    """$env:COMPUTERNAME check for a kill body: on main it must be this PC, elsewhere it must NOT be (11/12: a body meant
    for the laptop once ran on main)"""
    me = socket.gethostname().upper().replace("'", '')
    return f"($env:COMPUTERNAME -eq '{me}')" if mch == 'main' else f"($env:COMPUTERNAME -ne '{me}')"


def _kill_log(lines):
    """every KILL line also goes to pipeline\\lane.log (DX11/L 11/12: one rule, one format)"""
    if not lines:
        return
    try:
        with open(os.path.join(PIPE, 'lane.log'), 'a', encoding='utf-8') as f:
            f.writelines(f'{_now():%Y-%m-%d %H:%M:%S} {l}\n' for l in lines)
    except OSError:
        pass


def kill_under(mch, folders, why, dry=False, where=''):
    """11/12 (DX11/L rule): stop ONLY game processes whose ExecutablePath is under one of `folders` on the machine, plus
    the WerFault reporting on each pid; never by name alone; $env:COMPUTERNAME checked first. `where` = extra PowerShell
    condition on $_ (Win32_Process). The user's out/game is refused. Each kill -> 'KILL <machine> pid N <exe> from <path>
    (<reason>)' in the result, the caller's log and lane.log. -> lines"""
    if isinstance(folders, str):
        folders = [folders]
    fs = []
    for folder in folders:
        f = folder.rstrip('\\/') + '\\'
        if re.search(r'[\\/]hybrid[\\/]out[\\/]game\\$', f, re.I):
            return [f'refused: {folder} is the user out/game']
        fs.append(f.replace("'", "''"))
    under = ' -or '.join(f"$_.ExecutablePath.StartsWith('{f}', 'OrdinalIgnoreCase')" for f in fs)
    act = 'MATCH' if dry else 'KILL'
    stop = '' if dry else 'Stop-Process -Id $gp -Force -EA 0; '
    stopw = '' if dry else 'Stop-Process -Id $_.ProcessId -Force -EA 0; '
    why = why.replace("'", '')
    extra = f' -and ({where})' if where else ''
    body = (f"if (-not {_expect_host(mch)}) {{ 'WRONGHOST ' + $env:COMPUTERNAME; return }}; $n = Get-Date; "
            f"Get-CimInstance Win32_Process | Where-Object {{ $_.Name -match '^({GAME_PROCS})\\.exe$' -and $_.ExecutablePath -and "
            f"({under}){extra} }} | ForEach-Object {{ $gp = $_.ProcessId; $gx = $_.ExecutablePath; "
            f"Get-CimInstance Win32_Process -Filter \"Name='WerFault.exe'\" | Where-Object {{ $_.CommandLine -match ('-p ' + $gp + '\\b') }} | "
            f"ForEach-Object {{ {stopw}'{act} ' + $env:COMPUTERNAME + ' pid ' + $_.ProcessId + ' WerFault.exe from ' + $_.ExecutablePath + ' (WerFault of pid ' + $gp + ': {why})' }}; "
            f"{stop}'{act} ' + $env:COMPUTERNAME + ' pid ' + $gp + ' ' + [IO.Path]::GetFileName($gx) + ' from ' + $gx + ' ({why})' }}; 'KILLSCAN done'")
    rc, out = ps_auto(mch, on_machine(body), timeout=120)
    lines = [l.strip() for l in out.splitlines() if l.startswith(('KILL ', 'MATCH ', 'WRONGHOST'))]
    if not dry:
        _kill_log([l for l in lines if l.startswith(('KILL ', 'WRONGHOST'))])
    return lines


def test_folders(mch):
    """the folders a pipeline run starts games from on a test machine: its game folder and the shared dests"""
    import bsptargets as T
    g = T.make_target(mch).game.rstrip('\\')
    parent = g.rsplit('\\', 1)[0]
    return [g, parent + '\\hybrid_game', parent + '\\native_game', parent + '\\n64run']


def kill_orphans(mch, say, min_age=30):
    """10/12 (LG blocked 16:30-19:4x by a bsp_hybrid left by HYBRID_COV_V1): on a test machine, a game started from a
    pipeline folder (test_folders) with no GAME_LOCK, whose parent is dead and that is older than min_age minutes, is
    killed -> KILL line + INFRA line in notify. 11/12: by path only (a game the user started elsewhere is never touched)"""
    if mch == 'main':
        return
    try:
        hits = kill_under(mch, test_folders(mch), f'orphan: no lock, parent dead, > {min_age} min',
                          where=f"-not (Get-Process -Id $_.ParentProcessId -EA 0) -and ($n - $_.CreationDate).TotalMinutes -gt {min_age}")
    except Exception as e:   # noqa: BLE001
        say(f'orphan check on {mch}: {e!r}')
        return
    for h in hits:
        say(f'INFRA {mch}: {h}')
    if hits:
        os.makedirs(NOTIFY, exist_ok=True)
        with open(os.path.join(NOTIFY, 'infra.txt'), 'a', encoding='utf-8') as f:
            f.writelines(f'{_now():%Y-%m-%d %H:%M} INFRA {mch}: {h}\n' for h in hits)


def _infra_note(mch, msg, say):
    say(f'lock problem on {mch} (notify/infra.txt): {msg}')   # not 'INFRA ...': that would reclassify the verdict
    try:
        os.makedirs(NOTIFY, exist_ok=True)
        with open(os.path.join(NOTIFY, 'infra.txt'), 'a', encoding='utf-8') as f:
            f.write(f'{_now():%Y-%m-%d %H:%M} INFRA {mch}: {msg}\n')
    except OSError:
        pass


def exit_lock(mch, sess, say, timeout=600):
    """11/12 (laptop lock leaked 02:13-03:5x): Exit-GameLock can throw in Restore-BspIni before it removes the lock, and
    the old release() logged 'lock released' anyway. Now: require 'lock released'/'lock not ours' in the output, else
    remove our own lock directly (holder line 1 == sess), else an INFRA line. -> True when the lock is no longer ours"""
    rc, out = ps_auto(mch, f"Exit-GameLock -Session '{sess}' -Final; Clear-GameWant -Session '{sess}'", timeout=timeout)
    if 'lock released' in out or 'lock not ours' in out:
        say(f'lock released on {mch}: {" ".join(out.split())[-120:]}')
        return True
    say(f'Exit-GameLock on {mch} did not confirm (rc {rc}): {" ".join(out.split())[-200:]}')
    body = (f"$l = Get-BspLockFile; Invoke-Bsp \"if ((Test-Path '$l') -and ((Get-Content '$l' -TotalCount 1) -eq '{sess}')) "
            f"{{ Remove-Item '$l' -Force; 'lock released' }} else {{ 'lock not ours, left' }}\"")
    try:
        rc2, out2 = ps_auto(mch, body, timeout=120)
    except Exception as e:   # noqa: BLE001
        rc2, out2 = -1, repr(e)
    if 'lock released' in out2 or 'lock not ours' in out2:
        say(f'lock removed directly on {mch}: {" ".join(out2.split())[-80:]}')
        _infra_note(mch, f'Exit-GameLock failed for {sess} (ini restore?), lock removed directly', say)
        return True
    _infra_note(mch, f'lock of {sess} NOT released (rc {rc2}): {" ".join(out2.split())[-160:]}', say)
    return False


STALE_LOCK_MIN = 15


def _pkg_running(pkg):
    """a live pipeline process (watcher or lane heartbeat) says it runs this package"""
    for p in (HEARTBEAT, os.path.join(PIPE, 'heartbeat_lane.json')):
        h = _read_json(p) or {}
        if not _pid_alive(h.get('pid') or 0):
            continue
        alls = list((h.get('running_all') or {}).values()) if isinstance(h.get('running_all'), dict) else (h.get('running_all') or [])
        if h.get('running'):
            alls.append(h['running'])
        if any(str(r.get('package', '')).upper() == pkg.upper() for r in alls if isinstance(r, dict)):
            return True
    return False


def free_stale_lock(mch, held, say):
    """11/12 (coordinator): a PIPE- lock whose package no live pipeline process runs, older than STALE_LOCK_MIN and with
    no game running -> renamed GAME_LOCK.orphan_<HHmm>.txt (kept as a trace) + INFRA line. -> True when freed"""
    m = re.search(r'HELD:\s*(PIPE-\S+)', held)
    if not m or mch == 'main':
        return False
    holder = m.group(1)
    if _pkg_running(holder[5:]):
        return False
    body = (f"$l = Get-BspLockFile; Invoke-Bsp \"if ((Test-Path '$l') -and ((Get-Content '$l' -TotalCount 1) -eq '{holder}') -and "
            f"((Get-Date) - (Get-Item '$l').LastWriteTime).TotalMinutes -gt {STALE_LOCK_MIN} -and "
            f"-not (Get-Process battlestationspacific,bsp_hybrid,bsp_native64 -EA 0)) {{ "
            f"Rename-Item '$l' ('GAME_LOCK.orphan_' + (Get-Date -Format HHmm) + '.txt') -Force; 'STALE freed' }} else {{ 'not stale' }}\"")
    try:
        rc, out = ps_auto(mch, body, timeout=120)
    except Exception as e:   # noqa: BLE001
        say(f'stale-lock check on {mch}: {e!r}')
        return False
    if 'STALE freed' in out:
        _infra_note(mch, f'stale lock of {holder} (> {STALE_LOCK_MIN} min, no game, no live run) renamed GAME_LOCK.orphan_*.txt', say)
        return True
    return False


def release(mch, name, say):
    try:
        exit_lock(mch, session_name(name), say)
    finally:
        _unclaim(mch)


def clear_wants(s, cands):
    sess = session_name(s['package'])
    for mch in cands:
        ps_auto(mch, f"Clear-GameWant -Session '{sess}'")


# ------------------------------------------------------------------ verdict
def judge(crit, rc, text):
    """-> (passed, reasons)"""
    crit = crit or {}
    why = []
    want_rc = crit.get('rc', 0)
    if want_rc is not None and rc != want_rc:
        why.append(f'scenario exit code {rc}, wanted {want_rc}')
    for r in crit.get('must', []):
        if not re.search(pattern(r), text, re.M):
            why.append(f'missing: /{pattern(r)}/')
    for r in crit.get('must_not', []):
        for m in re.finditer(pattern(r), text, re.M):
            e = text.find('\n', m.end())
            line = text[text.rfind('\n', 0, m.start()) + 1:e if e >= 0 else None]
            rest = text[m.end():e if e >= 0 else None]
            if _ZERO_REST.match(rest):   # "MSLERR lines: 0", "CRASH 0": a counter saying none - 10/12: not a fail
                continue
            why.append(f'found: /{pattern(r)}/ in "{line.strip()[:140]}"')
            break
    why += judge_checks(crit.get('checks') or [], text)
    if crit.get('checks'):   # 10/12: structured specs get the standard error list too
        for r in STD_ERRORS:
            m = re.search(r, text, re.M | re.I)
            if m:
                why.append(f'standard error: "{m.group(0).strip()[:140]}"')
    # 09/12 auto-test FAST_MODE_TOLERANCE: behaviour metrics vs baseline are judged on every run, spec or not
    # ("SHADOWALL behavior FAIL" summary + "BEHAVIOR <key>[.<metric>] FAIL" lines; NOBASE/BASELINE are not errors)
    if re.search(r'^SHADOWALL behavior FAIL\b', text, re.M) and not any('behavior' in w for w in why):
        bad = [m.group(0).strip()[:140] for m in re.finditer(r'^BEHAVIOR \S+\.\S+ FAIL\b.*$', text, re.M)][:3]
        why.append('behavior FAIL vs baseline' + (': ' + ' | '.join(bad) if bad else ''))
    return not why, why


# 10/12 "Chấm kết quả" (README): structured results. The exe/DLL/host prints `BSPCHECK key=value key2=value2` lines
# (or a collected result.json {key: number}); the spec asserts on numbers: "pass": {"checks": ["crash==0",
# "arrestor.steps>=1", "frames>=36000"]}. The last value of a key wins.
# 10/12 (MERGE3_MAIN: the last mission's zeros hid TRN3 trap=1): values kept per mission. A BSPCHECK line with
# mission=<name> tags its values and the next lines' until another mission=. Check forms:
#   "trap>=1"        max over all lines (errors: any mission counts; features: some mission did it)
#   "trn3:trap>=1"   that mission only        "sum(trap)>=2" / "min(frames)>=100" / "last(x)==0" aggregates
_CHECK = re.compile(r'^\s*(?:(sum|min|max|last)\(\s*([A-Za-z_][\w.:]*)\s*\)|([A-Za-z_][\w.:]*))\s*'
                    r'(==|!=|>=|<=|>|<)\s*(-?\d+(?:\.\d+)?)\s*$')
_OPS = {'==': lambda a, b: a == b, '!=': lambda a, b: a != b, '>=': lambda a, b: a >= b, '<=': lambda a, b: a <= b,
        '>': lambda a, b: a > b, '<': lambda a, b: a < b}
_AGG = {'sum': sum, 'min': min, 'max': max, 'last': lambda l: l[-1]}


def bspcheck_series(text):
    """key -> [values in order]; '<mission>:key' -> [values] for tagged lines (mission lower case)"""
    ser, mission = {}, None
    for m in re.finditer(r'^.*?\bBSPCHECK\b(.*)$', text, re.M):
        mm = re.search(r'\bmission=([^\s=]+)', m.group(1))
        if mm:
            mission = mm.group(1).lower()
        for k, x in re.findall(r'([A-Za-z_][\w.]*)=(-?\d+(?:\.\d+)?)(?![\w.])', m.group(1)):
            ser.setdefault(k, []).append(float(x))
            if mission:
                ser.setdefault(f'{mission}:{k}', []).append(float(x))
    for m in re.finditer(r'^\s*(\{.*"BSPCHECK".*\})\s*$', text, re.M):   # result.json pasted into the output
        try:
            for k, x in json.loads(m.group(1)).get('BSPCHECK', {}).items():
                ser.setdefault(k, []).append(float(x))
        except (ValueError, TypeError, AttributeError):
            pass
    return ser


def bspcheck_values(text):
    """key -> max over all lines (report line, parity); '<mission>:key' kept too"""
    return {k: max(v) for k, v in bspcheck_series(text).items()}


def judge_checks(checks, text):
    ser, why = bspcheck_series(text), []
    for c in checks:
        m = _CHECK.match(str(c))
        if not m:
            why.append(f'check {c!r}: not "key op number" (or sum/min/max/last(key), mission:key)')
            continue
        agg, key = m.group(1) or 'max', m.group(2) or m.group(3)
        if ':' in key:
            mi, k = key.split(':', 1)
            key = f'{mi.lower()}:{k}'
        if key not in ser:
            why.append(f'check {c}: no BSPCHECK {key}= in the output (feature did not report)')
            continue
        got = _AGG[agg](ser[key])
        if not _OPS[m.group(4)](got, float(m.group(5))):
            why.append(f'check {c}: got {agg}({key})={got:g} over {len(ser[key])} value(s)')
    return why


def executed_checks(checks):
    """checks proving the feature ran: a counter asked to be > 0 / >= 1+ (crash==0 alone proves nothing)"""
    out = []
    for c in checks or []:
        m = _CHECK.match(str(c))
        if m and ((m.group(4) == '>' and float(m.group(5)) >= 0) or (m.group(4) == '>=' and float(m.group(5)) >= 1)):
            out.append(c)
    return out


# INFRA: the run could not test the product (lock, copy, missing trace, runner timeout, ssh). Not a fail; rerun once.
INFRA_RE = re.compile(r'game lock not taken|no machine free|no trace file|N64MISS|copy failed|cannot copy|'
                      r'khong chep duoc|ssh: |Connection (?:reset|refused|timed out)|runner timeout|TimeoutExpired|'
                      r'not found after build|sync (?:failed|verify)|WinError 32|being used by another process|'
                      r'not enough space|No space left', re.I)
# standard product errors, always judged (spec or not)
STD_ERRORS = [r'^.*\bFATAL\b(?!\s*[:=]?\s*0\b)', r'access violation', r'\bWerFault\b', r'WATCHDOG FAIL']


SUSPECT_RE = [
    (re.compile(r'found: .*[:= ]0\b"'), 'must_not hit a line that reports 0'),
    (re.compile(r'scenario exit code 1\b'), 'exit code failed: script or runner, check before a product bug'),
]


def review_day(say, force=False, day=None):
    """10/12: after 21:00, once: today's reports -> notify\\review_<day>.txt with suspect FAILs (likely false) and PASS
    without a check that the feature ran (inconclusive)"""
    now = _now()
    day = day or f'{now:%Y%m%d}'
    out = os.path.join(NOTIFY, f'review_{day}.txt')
    if not force and (now.hour < 21 or os.path.isfile(out)):
        return None
    L = [f'review {day} {now:%H:%M}: FAIL nghi bat nham / PASS khong co bang chung tinh nang chay', '']
    for p in sorted(glob.glob(os.path.join(REPORTS, f'*_{day}_*.md'))):
        try:
            with open(p, encoding='utf-8', errors='replace') as f:
                t = f.read()
        except OSError:
            continue
        head = t.split('\n', 1)[0]
        if 'TRUOT' in head and '(INFRA)' not in head:
            why = re.findall(r'^- (.+)$', t.split('## Ly do', 1)[1].split('\n## ', 1)[0], re.M) if '## Ly do' in t else []
            hits = sorted({lab for w in why for rx, lab in SUSPECT_RE if rx.search(w)}
                          | ({'infra-like reason'} if why and all(INFRA_RE.search(w) for w in why) else set()))
            if hits:
                L.append(f'NGHI {os.path.basename(p)}: {"; ".join(hits)}')
        elif 'DAT' in head and '(PASS)' not in head:
            L.append(f'KHONG BANG CHUNG {os.path.basename(p)}: passed without a BSPCHECK counter > 0')
    os.makedirs(NOTIFY, exist_ok=True)
    with open(out, 'w', encoding='utf-8') as f:
        f.write('\n'.join(L) + '\n')
    say(f'review_day: {len(L) - 2} line(s) -> {out}')
    return out


def classify(ok, why, s):
    if ok:
        return 'PASS' if executed_checks((s.get('pass') or {}).get('checks')) else 'INCONCLUSIVE'
    if why and all(INFRA_RE.search(w) for w in why):
        return 'INFRA'
    return 'FAIL'


_PLAIN = re.compile(r'[\w ]+')
_ZERO_REST = re.compile(r'[\w ]{0,40}?[:=]?\s*0(?![\d.,])')


def pattern(r):
    """must/must_not entry -> regex. A plain word/phrase ("exception", "DLL mismatch") matches whole words only
    (\\bexception\\b does not hit "Fatal exceptions seen: 0"); anything with regex characters is used as written."""
    return rf'\b{r}\b' if _PLAIN.fullmatch(r) else r


_CONN_ERR = re.compile(r'Connection (closed|reset|timed out|refused)|kex_exchange|banner exchange|'
                       r'No route to host|Could not resolve|ssh: connect|scp of the command file failed', re.I)


def _dead(st, k, sec):
    """machine time that is not the game test itself (09/12: dash shows where the time goes)"""
    if sec is not None:
        st.setdefault('dead', {})[k] = int(sec)


def own_reports(reps, out, mch):
    """09/12 (auto-test/native-logic): with machines in parallel, new_reports() also caught the other machines'
    report.md (BASE_BEHAV2 on laptop judged on LG's CRASH lines). Keep a report when its path or folder is printed
    in this run's output; else (script prints no path) when its folder name carries this machine's tag (_Lap/_LG/_W4060)."""
    norm = lambda x: x.replace('/', '\\').lower()   # noqa: E731
    o = norm(out or '')
    named = [p for p in reps if norm(p) in o or norm(os.path.dirname(p)) in o]
    if named:
        return named
    tag = re.compile(r'(^|_)' + re.escape(AUTO_TARGET.get(mch, mch)) + r'($|_)', re.I)
    return [p for p in reps if tag.search(os.path.basename(os.path.dirname(p)))]


def new_reports(pattern, since):
    out = []
    for p in glob.glob(os.path.join(MOD, pattern or os.path.join('analysis', 'bench', '*', 'report.md'))):
        try:
            if os.path.getmtime(p) >= since:
                out.append(p)
        except OSError:
            pass
    return sorted(out)


def record_name(name):
    """the name bsptool records an install under = the manifest's "name" (09/12 REPLACE_ALL_B11L: its manifest said
    REPLACE_ALL_B11, the record was looked up as B11L, not found -> 'scenario removed it', 7 files left on main)"""
    try:
        return I.load_manifest(name).get('name') or name
    except Exception:
        return name


def _live_record(machine, name):
    from bsptargets import make_target
    tgt = make_target(machine)
    for n in dict.fromkeys((record_name(name), name)):
        rec = I._find_record(tgt, n)
        if rec and not rec.get('uninstalled_at'):
            return True
    return False


# ------------------------------------------------------------------ one spec
def new_version(m):
    """packages\\<base>_V<n+1>.json: same manifest, sources back to the build outputs (built_from), not frozen yet"""
    base = re.sub(r'_V\d+$', '', m['name'])
    n = 1 + max([int(x.group(1)) for p in glob.glob(os.path.join(os.path.dirname(m['_path']), '*.json'))
                 for x in [re.match(re.escape(base.lower()) + r'_v(\d+)\.json$', os.path.basename(p).lower())] if x] or [1])
    new = f'{base}_V{n}'
    with open(m['_path'], encoding='utf-8-sig') as f:
        raw = json.load(f)
    raw['name'] = new
    raw['status'] = 'CHUA THU'
    raw.pop('warning', None)
    raw['description'] = f'{raw.get("description", "")} [pipeline: new build of {m["name"]}, {_now():%Y-%m-%d %H:%M}]'
    for f in raw.get('files', []):
        if f.get('built_from'):
            f['src'] = f['built_from']
        for k in ('md5', 'built_from'):
            f.pop(k, None)
    p = os.path.join(os.path.dirname(m['_path']), new.lower() + '.json')
    with open(p, 'w', encoding='utf-8') as f:
        json.dump(raw, f, indent=4, ensure_ascii=False)
    return new


def _freeze(name, say, built=False, auto_version=False):
    """-> the package name to test (a new _V<n> when auto_version and the build changed a frozen package).
    built: the spec just ran its build, so a frozen file whose build output changed is a stale package.
    Without a build the shared output (native\\out) moving on is normal: the frozen copy is what gets tested."""
    import bspfreeze
    m = I.load_manifest(name)
    from bsptext import md5_file, MOD as TMOD
    loose = [f for f in m['files'] if not bspfreeze.is_frozen(m, f)]
    for f in m['files']:
        if built and bspfreeze.is_frozen(m, f) and f.get('built_from'):
            b = f['built_from'].replace('${MOD}', TMOD).replace('\\', '/')
            b = os.path.normpath(b if os.path.isabs(b) else os.path.join(os.path.dirname(m['_path']), b))
            if os.path.isfile(b) and md5_file(b) != f['md5_pinned']:
                if auto_version:
                    new = new_version(m)
                    say(f'freeze: build output {f["built_from"]} changed ({md5_file(b)[:8]} vs frozen {f["md5_pinned"][:8]}): new package {new}')
                    return _freeze(new, say)
                raise I.Blocked(f'{f["dst"]}: the build output {f["built_from"]} changed since {name} was frozen '
                                f'({md5_file(b)[:8]} vs {f["md5_pinned"][:8]}): a new build needs a new package name '
                                f'(or "auto_version": true in the spec)')
    if not loose:
        say(f'freeze: {name} already frozen ({len(m["files"])} file(s))')
        return name
    acts, problems = bspfreeze.plan(m)
    if problems:
        raise I.Blocked('freeze: ' + '; '.join(problems))
    bspfreeze.apply(m, acts, note=f'frozen by bsptool pipeline {_now():%Y-%m-%d %H:%M}')
    say(f'freeze: {len(acts)} file(s) copied into the package with MD5')
    return name


def _pid_alive(pid):
    """True when that process still runs (unknown pid -> True only for this process)"""
    if not pid:
        return False
    if pid == os.getpid():
        return True
    try:
        out = subprocess.run(['tasklist', '/FI', f'PID eq {int(pid)}', '/NH'], capture_output=True, text=True, timeout=20).stdout
        return str(int(pid)) in out
    except Exception:
        return True


def process(s, dry_run=False, say=print):
    """advance one spec as far as it goes. -> 'done' | 'failed' | 'waiting'"""
    name = s['package']
    me = os.path.basename(s['_path'])
    st = load_state(name)
    if st and st.get('spec') and st['spec'].lower() != me.lower():
        # 09/12 L: two specs, one package (base_behav2 + base_ijn01du): the state (and report) of one was used for the
        # other. The state belongs to the spec that made it while that spec is still in the inbox; this one waits.
        if (os.path.isfile(os.path.join(INBOX, st['spec'])) or os.path.isfile(os.path.join(INBOX, '_lane', st['spec']))) \
                and not dry_run:   # _lane: pipeline_lane.py runs it in its own process
            # 09/12 14:00 coordinator: no longer waits (~6 min per bundle): this spec keeps its own state
            # (<package>@<spec>.json) and runs beside the other one on another machine (separate installs)
            key = f'{name}@{os.path.splitext(me)[0]}'
            say(f'[{name}] {me}: {st["spec"]} of the same package is in the inbox too; own state {key}')
            st = load_state(key) or {'package': name, 'stage': 'new', 'log': [], 'spec': me, '_key': key,
                                     'started': _now().isoformat(timespec='seconds')}
        else:
            st = None
    st = st or {'package': name, 'stage': 'new', 'log': [], 'spec': me, 'started': _now().isoformat(timespec='seconds')}

    def log(t):
        say(f'[{name}] {t}')
        st['log'].append(f'{_now():%H:%M:%S} {t}')

    if st.get('stage') == 'test' and not dry_run and st.get('machine') not in _IN_USE and not _pid_alive(st.get('pid')):
        # 15:06: a lane recovered a run the watcher (another process) was still testing -> lock released mid-run
        # 09/12 14:58: the watcher restarted 1 s after REPLACE_ALL_B13's scenario ended on LG: state stayed 'test',
        # nothing resumed it -> package + lock left on LG and a priority hold on every machine. Undo and run again.
        mch = st['machine']
        log(f'run on {mch} was interrupted (watcher restart): uninstall, release, run again')
        try:
            if _live_record(mch, name):
                rc, out = bt('uninstall', name, '--target', mch, '--lock-owner', session_name(name))
                log(f'uninstall on {mch}: rc {rc}')
            release(mch, name, say)
        except Exception as e:
            log(f'recovery on {mch}: {e!r}')
        st['stage'] = 'machine'
        st.pop('machine', None)
        save_state(st)

    expand_ubuntu(s)
    if s.get('offline_ok') and not s.get('offline_only'):
        s['offline_only'] = True
        log('offline_ok: offline lane, no game machine')
    if (s.get('change') or '').lower() == 'offline' and not s.get('offline_only'):
        s['offline_only'] = True   # 09/12 coordinator: pure function / judge script / threshold change: no game run
        log('change=offline: build + offline steps only, no machine')
    problems = check_spec(s)
    if problems:
        log('spec refused: ' + '; '.join(problems))
        return finish(s, st, False, problems, dry_run, say)
    if s.get('native64') is not None:
        return run_native64(s, st, log, say, dry_run)
    if s.get('game_dir') is not None:
        return run_game_dir(s, st, log, say, dry_run)
    if s.get('offline_only'):
        if dry_run:
            say(f'[{name}] offline only: build {len(s.get("build") or [])}, offline {len(s.get("offline") or [])}')
            return 'waiting'
        subst = {}
        if s.get('after'):   # 10/12 native-exe (PARITY compare): wait for the named packages' reports, then run
            subst, missing = after_reports(s, st)
            if missing:
                log(f'after: waiting for {", ".join(missing)}')
                save_state(st)
                return 'waiting'
        for k in ('build', 'offline'):
            for c in s.get(k) or []:
                cmd = c['cmd']
                for a, b in subst.items():
                    cmd = cmd.replace(a, b)
                with _BUILD_LOCK, running(name, k, c.get('timeout_min', 60)):
                    rc, out = sh(cmd, c.get('cwd'), timeout=int(c.get('timeout_min', 60)) * 60)
                if subst:
                    st['bspcheck'] = {**(st.get('bspcheck') or {}), **bspcheck_values(out)}
                st.setdefault('outputs', []).append({'step': k, 'cmd': c['cmd'], 'rc': rc, 'tail': out[-3000:]})
                log(f'{k}: rc {rc}: {c["cmd"]}')
                if rc:
                    return finish(s, st, False, [f'{k} failed (rc {rc}): {c["cmd"]}'], False, say)
                ok, why = judge({'rc': None, **(c.get('pass') or {})}, rc, out)
                if not ok:
                    return finish(s, st, False, [f'{k}: {w}' for w in why], False, say)
        return finish(s, st, True, [], False, say)
    m = I.load_manifest(name)
    cands = machines_for(s, m)
    if dry_run:
        say(f'[{name}] stage {st["stage"]}; would run: build {len(s.get("build") or [])}, offline {len(s.get("offline") or [])}, '
            f'freeze, machine one of {cands}, '
            + (f'run_scenario.ps1 {json.dumps(runner_scenario(s))[:200]}' if is_runner(s) else f'scenario {s["scenario"]["script"]}')
            + f', main queue {"yes" if s.get("main") else "no"}')
        return 'waiting'

    if st['stage'] == 'new':
        for k in ('build', 'offline'):
            for c in s.get(k) or []:
                with _BUILD_LOCK, running(name, k, c.get('timeout_min', 60)):
                    rc, out = sh(c['cmd'], c.get('cwd'), timeout=int(c.get('timeout_min', 60)) * 60)
                st.setdefault('outputs', []).append({'step': k, 'cmd': c['cmd'], 'rc': rc, 'tail': out[-3000:]})
                log(f'{k}: rc {rc}: {c["cmd"]}')
                if rc:
                    return finish(s, st, False, [f'{k} failed (rc {rc}): {c["cmd"]}'], False, say)
        try:
            with _BUILD_LOCK:
                tested = _freeze(name, log, built=bool(s.get('build')), auto_version=bool(s.get('auto_version')))
        except (I.Blocked, ValueError) as e:
            return finish(s, st, False, [f'freeze: {e}'], False, say)
        if tested != name:   # the spec now names the new version (inbox file rewritten, state moves with it)
            if os.path.isfile(_state_path(name)):
                os.remove(_state_path(name))
            with open(s['_path'], encoding='utf-8-sig') as f:
                raw = json.load(f)
            raw['package'], raw['_versioned_from'] = tested, name
            with open(s['_path'], 'w', encoding='utf-8') as f:
                json.dump(raw, f, indent=1, ensure_ascii=False)
            s['package'] = name = st['package'] = tested
        m = I.load_manifest(name)
        st['md5'] = {f['dst']: f.get('md5_pinned') for f in m['files']}
        st['stage'] = 'machine'
        save_state(st)

    if st['stage'] == 'machine' and not dry_run:
        # 09/12 coordinator: PREFLIGHT, offline, seconds - before the spec may take a machine lock
        stamp = os.path.getmtime(s['_path']) if os.path.isfile(s.get('_path') or '') else 0
        if st.get('preflight') != stamp:
            probs = run_preflight(s)
            hold = [p for p in probs if 'not in MAIN_DLL_OK' in p]
            if hold and len(hold) == len(probs):
                # 09/12 13:10 coordinator: main spec whose DLL is not cleared yet (its laptop pass may be seconds
                # away; DX11 clears it) -> stays in the inbox, preflight again next pass
                log('preflight HOLD: ' + '; '.join(hold))
                save_state(st)
                return 'waiting'
            if probs:
                log('PREFLIGHT failed: ' + '; '.join(probs))
                return finish(s, st, False, ['PREFLIGHT (no machine used): ' + p for p in probs], False, say)
            st['preflight'] = stamp
            log('preflight ok')
            save_state(st)

    hold = _MACHINE_HOLD['pri']
    clear = os.path.join(PIPE, 'CLEAR_HOLD.txt')   # control file: drop the hold now (the file is removed)
    if hold is not None and (not os.path.isfile(_MACHINE_HOLD.get('path') or '') or os.path.isfile(clear)
                             or time.time() - (_MACHINE_HOLD.get('at') or 0) > HOLD_MAX_S):
        try:
            os.remove(clear)
        except OSError:
            pass
        # 09/12 14:37: B11R_B17_LAP failed at 14:28, its hold stayed until the pass ended -> every machine idle
        log(f'hold of {_MACHINE_HOLD["who"]} dropped (spec left the inbox or held > {HOLD_MAX_S // 60} min)')
        _MACHINE_HOLD.update(pri=None, who='', machines=set(), path='', at=0)
        hold = None
    if st['stage'] == 'machine' and hold is not None and int(s.get('priority') or 0) < hold:
        # 09/12: only the machines the priority spec can use are held (REPLACE_3 waited for the laptop and held LG too)
        free = [c for c in cands if c not in _MACHINE_HOLD.get('machines', set())]
        if not free:
            log(f'machine held for priority spec {_MACHINE_HOLD["who"]} (priority {hold}); next pass')
            save_state(st)
            return 'waiting'
        cands = free
    if st['stage'] == 'machine' and is_runner(s):
        return run_runner(s, st, cands, log, say)
    if st['stage'] == 'machine':
        mch = take_machine(s, cands, log)
        if not mch:
            save_state(st)
            return 'waiting'
        st['machine'] = mch
        st['stage'] = 'test'
        st['pid'] = os.getpid()   # the process testing it (recovery only when that process is gone)
        _dead(st, 'wait_machine', (datetime.datetime.now() - datetime.datetime.fromisoformat(st['started'])).total_seconds()
              if st.get('started') else None)
        host_log_mark(s, st, mch, log)
        save_state(st)
        try:
            ok, why = run_test(s, st, mch, log)
        finally:
            t1 = time.time()
            release(mch, name, log)
            _dead(st, 'release', time.time() - t1)
            clear_wants(s, cands)
        return finish(s, st, ok, why, False, say)
    return 'waiting'


# ------------------------------------------------------------------ native64 runner (10/12, native-exe)
# spec: {"package": "N64_G4_V1", "owner": "native-exe", "tier": "medium",
#        "build": [...optional, as usual...],
#        "native64": {"exe": "native64/out/bsp_native64_g4.exe",            # path from MOD
#                     "files": ["native64/out/x.dll", "native64/data/**"],    # optional extra files/globs (from MOD);
#                                                   # default extra = *.dll next to the exe (ASan runtime only for *asan*)
#                     "runs": [{"args": "--hud --play 120 --shot g4.png --size 1280x720",
#                               "env": {"N64_ALLOW_WINDOW": "1", "N64_LOG": "g4.log"}, "timeout_s": 600}],
#                     "rc": 0,                                     # exit code every run must give (null = any)
#                     "collect": ["g4.log", "g4.png"]},           # files fetched from the run folder
#        "pass": {"must": [...], "must_not": [...]}}               # regex on exe stdout/stderr + collected text files
# The exe goes to <parent of the game folder>\n64run\<pkg> on the machine (never into the game folder), runs in the
# interactive session with cwd there and --game <game folder>; results land in reports\n64_<pkg>_<stamp>\.
N64PS = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'native64_run.ps1')
_N64_TEXT = ('.log', '.txt', '.json', '.csv', '.md')


def check_native64(s):
    p = []
    n = s.get('native64')
    if not isinstance(n, dict):
        return ['"native64": an object {exe, runs, collect, files}']
    if not s.get('package'):
        p.append('no "package" (label of the run and of its report)')
    exe = n.get('exe') or ''
    if not exe.lower().endswith('.exe'):
        p.append('native64.exe: path of the .exe from MOD')
    elif not os.path.isfile(os.path.join(MOD, exe)) and not s.get('build'):
        p.append(f'native64.exe not found: {exe} (and no "build" step to make it)')
    runs = n.get('runs')
    if not isinstance(runs, list) or not runs or not all(isinstance(r, dict) for r in runs):
        p.append('native64.runs: a list of {"args": "...", "env": {...}, "timeout_s": N}')
    for r in runs if isinstance(runs, list) else []:
        if isinstance(r, dict) and r.get('env') is not None and not isinstance(r.get('env'), dict):
            p.append('native64.runs[].env: an object of strings')
    for c in n.get('collect') or []:
        if not isinstance(c, str) or '..' in c or ':' in c or c.startswith(('\\', '/')):
            p.append(f'native64.collect {c!r}: a file name inside the run folder')
    if s.get('main'):
        p.append('native64: "main" (main queue) has no meaning; use "main_ok": true to allow the main PC')
    for k in ('build', 'offline'):
        for c in s.get(k) or []:
            if not isinstance(c, dict) or not c.get('cmd'):
                p.append(f'{k}: every entry needs "cmd" ({c!r})')
    for r in (s.get('pass') or {}).get('must', []) + (s.get('pass') or {}).get('must_not', []):
        try:
            re.compile(pattern(r))
        except re.error as e:
            p.append(f'pass regex {r!r}: {e}')
    return p


def _n64_zip(s, dest):
    """zip of the exe + its files; paths inside the exe's folder keep their relative path, others go flat"""
    import zipfile
    n = s['native64']
    exe = os.path.join(MOD, n['exe'])
    base = os.path.dirname(exe)
    files = [exe]
    inline = n['files'] if isinstance(n.get('files'), dict) else {}   # {"name.ini": "text"}: written into the run folder
    if n.get('files') and not inline:
        for g in n['files']:
            files += [f for f in glob.glob(os.path.join(MOD, g), recursive=True) if os.path.isfile(f)]
    else:
        asan = 'asan' in os.path.basename(exe).lower()
        files += [f for f in glob.glob(os.path.join(base, '*.dll')) if asan or 'asan' not in os.path.basename(f).lower()]
    seen = set()
    with zipfile.ZipFile(dest, 'w', zipfile.ZIP_DEFLATED) as z:
        for f in files:
            rel = os.path.relpath(f, base)
            arc = rel if not rel.startswith('..') else os.path.basename(f)
            if arc.lower() in seen:
                continue
            seen.add(arc.lower())
            z.write(f, arc)
        for k, v in inline.items():
            z.writestr(k.replace('\\', '/'), str(v))
            seen.add(k.lower())
    return sorted(seen)


def after_reports(s, st):
    """spec "after": ["PKG", ...] -> ({'{report:PKG}': md, '{n64:PKG}': out dir, ...}, missing). A report counts when it
    ended after this spec was first seen (st['started']). The data line (gamedata) of the reports is carried over."""
    since = str(st.get('started') or st.setdefault('started', _now().isoformat(timespec='seconds')))
    since_ts = datetime.datetime.fromisoformat(since).timestamp()
    sub, missing = {}, []
    for pkg in s['after']:
        mds = [p for p in glob.glob(os.path.join(REPORTS, f'{pkg}_*.md')) if os.path.getmtime(p) >= since_ts]
        if not mds:
            missing.append(pkg)
            continue
        md = max(mds, key=os.path.getmtime)
        with open(md, encoding='utf-8', errors='replace') as f:
            head = f.readline()
        if '(INFRA)' in head or '(INCONCLUSIVE)' in head:   # 11/12: a run that did not test is no input to compare
            missing.append(f'{pkg} (last report INFRA/INCONCLUSIVE: waiting for a real one)')
            continue
        sub['{report:%s}' % pkg] = md
        dirs = glob.glob(os.path.join(REPORTS, f'n64_{pkg}_*'))
        if dirs:
            sub['{n64:%s}' % pkg] = max(dirs, key=os.path.getmtime)
        with open(md, encoding='utf-8', errors='replace') as f:
            m = re.search(r'^- gamedata: (\S+) manifest_md5=(\w+)', f.read(6000), re.M)
        if m and not st.get('game_id'):
            st['game_src'], st['game_id'] = m.group(1), m.group(2)
    return sub, missing


N64_GAME_SRC = 'native64/out/game'   # 10/12 native-exe: what the user plays (play.cmd); "game_src": null = stock game
N64_GAME_DEST = 'native_game'        # own folder on the test machine (hybrid_game stays the game_dir mirror)
_SYNC_LOCK = threading.Lock()      # two machine threads must not both hash 27 GB at once


def _wait_t(st, t0):
    """seconds from the spec's first pass (state 'created'/'started') to taking a machine"""
    for k in ('created', 'started', 'submitted'):
        try:
            return {'wait': max(0.0, t0 - datetime.datetime.fromisoformat(str(st[k])).timestamp())}
        except (KeyError, ValueError, TypeError):
            pass
    return {}


def run_native64(s, st, log, say, dry_run):
    name = s['package']
    n = s['native64']
    runs = n['runs']
    lim_min = int(sum(int(r.get('timeout_s') or 600) for r in runs) / 60) + 15
    s.setdefault('timeout_min', lim_min)
    cands = machines_for(s, {})
    if dry_run:
        say(f'[{name}] native64 tier {spec_tier(s)}: build {len(s.get("build") or [])}, {len(runs)} run(s) of '
            f'{n["exe"]}, machine one of {cands}')
        return 'waiting'
    if st['stage'] == 'new':
        for k in ('build', 'offline'):
            for c in s.get(k) or []:
                with _BUILD_LOCK, running(name, k, c.get('timeout_min', 60)):
                    rc, out = sh(c['cmd'], c.get('cwd'), timeout=int(c.get('timeout_min', 60)) * 60)
                st.setdefault('outputs', []).append({'step': k, 'cmd': c['cmd'], 'rc': rc, 'tail': out[-3000:]})
                log(f'{k}: rc {rc}: {c["cmd"]}')
                if rc:
                    return finish(s, st, False, [f'{k} failed (rc {rc}): {c["cmd"]}'], False, say)
        if not os.path.isfile(os.path.join(MOD, n['exe'])):
            return finish(s, st, False, [f'native64.exe not found after build: {n["exe"]}'], False, say)
        st['stage'] = 'machine'
        save_state(st)
    if not cands:
        log(f'native64: no open machine for tier {spec_tier(s)}')
        save_state(st)
        return 'waiting'
    mch = take_machine(s, cands, log)
    if not mch:
        save_state(st)
        return 'waiting'
    stamp = f'{_now():%Y%m%d_%H%M%S}'
    out_dir = os.path.join(REPORTS, f'n64_{name}_{stamp}')
    os.makedirs(out_dir, exist_ok=True)
    zp = os.path.join(out_dir, f'{name.lower()}_n64.zip')
    st.update(machine=mch, stage='test', pid=os.getpid(), n64_out=out_dir, tier=spec_tier(s))
    save_state(st)
    t0 = time.time()
    try:
        packed = _n64_zip(s, zp)
        st['n64_files'] = packed
        st['md5'] = {os.path.basename(n['exe']): _md5_file(os.path.join(MOD, n['exe']))}
        log(f'native64 on {mch} (tier {st["tier"]}): {len(packed)} files, {len(runs)} run(s)')
        st['t'] = _wait_t(st, t0) | {'zip': time.time() - t0}
        # 10/12 (native-exe): --game must be the ASSEMBLED out\game the user plays (hybrid layers, shim, smartweapons),
        # not the test machine's stock game. Synced by md5 delta (bspsync, verified after) to <parent>\<game_dest>.
        gsrc = n.get('game_src', N64_GAME_SRC)
        game_arg = ''
        if gsrc:
            t_s = time.time()
            if mch == 'main':
                game_arg = os.path.normpath(os.path.join(MOD, gsrc))
            else:
                import bspsync
                tgt = bspsync.T.make_target(mch)
                # another source -> its own folder by default (no 1.7k-file flip-flop with hybrid_game)
                dflt = N64_GAME_DEST if gsrc.strip('/\\') == N64_GAME_SRC else re.sub(r'\W+', '_', gsrc.strip('/\\'))
                game_arg = tgt.game.rstrip('\\').rsplit('\\', 1)[0] + '\\' + n.get('game_dest', dflt)
                seed = tgt.game.rstrip('\\').rsplit('\\', 1)[0] + '\\' + 'hybrid_game'
                # 11/12: unchanged files are HARD LINKS to the machine's hybrid_game (laptop D: had no room for a
                # 2nd 23 GB copy); bspsync deletes before writing, so hybrid_game is never written through a link
                link = seed if game_arg.lower() != seed.lower() else None
                try:
                    with _SYNC_LOCK:
                        st['game_sync'] = bspsync.sync(os.path.join(MOD, gsrc), mch, game_arg, [], say=log, timeout=240 * 60,
                                                       link_from=link)
                except Exception as e:   # noqa: BLE001 - mismatch / copy error = INFRA (rerun once)
                    raise RuntimeError(f'sync failed: game_src {gsrc} -> {mch}:{game_arg}: {e!r}')
            st['t']['game_sync'] = time.time() - t_s
            import bspsync
            man = bspsync.local_manifest(os.path.join(MOD, gsrc), [])
            st['game_src'] = gsrc.strip('/\\')
            st['game_id'] = hashlib.md5(json.dumps(sorted(man.items())).encode()).hexdigest()[:12]
            log(f'native64 --game {game_arg} (assembled {gsrc}, {len(man)} files, manifest md5 {st["game_id"]})')
        t_run = time.time()
        rb64 = base64.b64encode(json.dumps(runs).encode('utf-8')).decode()
        coll = ','.join("'" + c.replace("'", "''") + "'" for c in (n.get('collect') or [])) or "''"
        q = lambda x: x.replace("'", "''")   # noqa: E731
        body = (f". '{q(N64PS)}'; Invoke-N64Run -Zip '{q(zp)}' -Exe '{q(os.path.basename(n['exe']))}' -Pkg '{q(name)}' "
                f"-RunsB64 '{rb64}' -Collect @({coll}) -Out '{q(out_dir)}'"
                + (f" -Game '{q(game_arg)}'" if game_arg else ''))
        wd_stop, wd_hits = start_watchdog(mch, [os.path.splitext(os.path.basename(n['exe']))[0]], log,
                                          folders=test_folders(mch) if mch != 'main' else [])
        try:
            with running(name, mch, lim_min):
                rc, out = ps_auto(mch, body, timeout=lim_min * 60 + 300)
        finally:
            wd_stop.set()
        st['t']['copy+run'] = time.time() - t_run   # Invoke-N64Run: copy the zip, unpack, the runs, collect
        out += ''.join(f'\nWATCHDOG FAIL: {h}' for h in wd_hits)
    except RuntimeError as e:   # 10/12: game_src sync failed -> "sync failed" (INFRA: rerun once), nothing ran
        rc, out = -1, f'{e}'
        log(f'native64: {e}')
    finally:
        release(mch, name, log)
        st['test_min'] = round((time.time() - t0) / 60, 1)
        try:
            os.remove(zp)
        except OSError:
            pass
    if st.get('game_id'):   # 10/12 native-exe: which data the run tested
        out = f"GAMEDATA src={n.get('game_src', N64_GAME_SRC)} manifest_md5={st['game_id']}\n" + out
    with open(os.path.join(out_dir, 'runner_output.txt'), 'w', encoding='utf-8') as f:
        f.write(out)
    st.setdefault('outputs', []).append({'step': 'native64', 'machine': mch, 'rc': rc, 'tail': out[-3000:]})
    text = out
    for f in sorted(os.listdir(out_dir)):
        if f.lower().endswith(_N64_TEXT) and f != 'runner_output.txt':
            try:
                with open(os.path.join(out_dir, f), encoding='utf-8', errors='replace') as h:
                    text += f'\n===== {f}\n' + h.read()
            except OSError:
                pass
    why = []
    results = re.findall(r'^N64RUN (\d+) rc (-?\d+)[ \t]*([A-Za-z_]*)', out, re.M)
    if len(results) < len(runs):
        why.append(f'native64: {len(results)}/{len(runs)} runs reported (runner rc {rc}): {out.strip()[-300:]}')
    want = n.get('rc', 0)
    for i, r_rc, tag in results:
        if tag:
            why.append(f'run {i}: {tag}' + (' (someone used the machine: run stopped)' if tag == 'input_abort' else ''))
        elif want is not None and int(r_rc) != int(want):
            why.append(f'run {i}: exit code {r_rc}, wanted {want}')
    for miss in re.findall(r'^N64MISS (.+)$', out, re.M):
        why.append(f'not produced: {miss.strip()}')
    ok, w2 = judge({'rc': None, **(s.get('pass') or {})}, None, text)
    why += w2
    st['bspcheck'] = bspcheck_values(text)
    log(f'native64 done on {mch}: {"pass" if not why else "; ".join(why)[:300]} -> {out_dir}')
    return finish(s, st, not why, why, False, say)


# ------------------------------------------------------------------ game_dir runner (10/12, L: all-in-one build folder)
# spec: {"package": "HYBRID_GAME_V1", "owner": "native-logic", "machines": ["laptop"],
#        "game_dir": {"src": "hybrid/out/game",                 # folder from MOD, mirrored to the machine
#                     "dest": "hybrid_game",                     # folder name next to the machine's game folder
#                     "exe": "bsp_hybrid.exe",                   # exe Start-Game launches there
#                     "exclude": ["profiles", "unlocked.json", "killcount.json"],   # kept on the machine, never sent
#                     "script": "analysis/automation/scenarios/shadow_all.ps1", "args": "-Only TRN3",
#                     "timeout_min": 30, "sync_timeout_min": 240},
#        "pass": {"must": ["SHADOWALL done"], "must_not": ["CRASH", "missing file"]}}
# The pipeline holds the machine's normal GAME_LOCK, mirrors src -> <parent of game>\<dest> (bspsync: tar over ssh, only
# changed files, mirror deletes, verified), then runs the script with $env:BSP_GAME_DIR / $env:BSP_GAME_EXE so bspauto
# (auto-test) points at that folder. Never touches the machine's Steam copy.
def game_dest(g):
    """11/12 (laptop D: full: every spec mirrored 24 GB into its own dest): one shared dest per variant, so a new spec
    only sends the files that changed. An explicit "dest" still wins."""
    if g.get('dest') and (g.get('own_dest') or g['dest'] in ('hybrid_game', 'native_game')):
        return g['dest']   # a private 24 GB copy only when the spec asks for it ("own_dest": true)
    return 'native_game' if 'native64' in (g.get('src') or '').replace('\\', '/').lower() else 'hybrid_game'


_NOSPACE = {}   # machine -> time of the last 'not enough space' (game_dir specs skip it for NOSPACE_S)
NOSPACE_S = 1800
# coordinator/L 12/12 (C: of main ran full with 1.5 GB heap dumps): never START a run on a machine whose C: has
# less than this free. Checked at most once a minute per machine (main: local; others: Get-PSDrive C over ssh).
MIN_C_FREE_GB = 15
_CFREE = {}


def c_free_gb(m):
    now = time.time()
    if m in _CFREE and now - _CFREE[m][0] < 60:
        return _CFREE[m][1]
    gb = 1e9
    try:
        if m == 'main':
            import shutil
            gb = shutil.disk_usage('C:\\').free / 2**30
        else:
            import bspsync
            out = [l for l in bspsync.T.make_target(m)._remote("(Get-PSDrive C).Free\n'@@OK'") if l.strip().isdigit()]
            if out:
                gb = int(out[0]) / 2**30
    except Exception:
        pass   # an unreachable machine is handled by take_machine; do not block on the probe
    _CFREE[m] = (now, gb)
    return gb


def check_game_dir(s):
    p = []
    g = s.get('game_dir')
    if not isinstance(g, dict):
        return ['"game_dir": an object {src, dest, exe, exclude, script, args}']
    if not s.get('package'):
        p.append('no "package"')
    if not g.get('src') or not os.path.isdir(os.path.join(MOD, g['src'])):
        p.append(f'game_dir.src not found: {g.get("src")}')
    elif g.get('exe') and not os.path.isfile(os.path.join(MOD, g['src'], g['exe'])):
        p.append(f'game_dir.exe not in src: {g["exe"]}')
    if not re.fullmatch(r'[A-Za-z0-9_.-]+', game_dest(g)):
        p.append('game_dir.dest: a plain folder name (it goes next to the game folder)')
    if not g.get('script') or not os.path.isfile(os.path.join(MOD, g['script'])):
        p.append(f'game_dir.script not found: {g.get("script")}')
    ms = s.get('machines') or []
    # 12/12 auto-test: win4060 allowed once D:\test\hybrid_game is seeded (W4060_DATA_READY.txt): bspsync then sends only the diff
    okm = ('laptop', 'lggram', 'main') + (('win4060',) if os.path.isfile(os.path.join(PIPE, 'W4060_DATA_READY.txt')) else ())
    if not ms or any(x not in okm for x in ms):
        p.append('game_dir: "machines" must name laptop, lggram, main (or win4060 once W4060_DATA_READY.txt exists)')
    if 'main' in ms and re.sub(r'[\\/]+$', '', (g.get('src') or '').replace('\\', '/')).lower() == 'hybrid/out/game':
        p.append('game_dir on main: hybrid/out/game is the user\'s build; use a test copy (e.g. hybrid/out/game_r4test)')
    return p


_WD_BODY = r"""
$since = [datetime]'%SINCE%'
$pop = @(Get-WinEvent -FilterHashtable @{LogName='System'; Id=26; StartTime=$since} -ErrorAction SilentlyContinue |
         Where-Object { $_.Message -match '%RX%' } | Select-Object -First 1)
if (-not %HOSTOK%) { 'WRONGHOST ' + $env:COMPUTERNAME; '@@OK'; return }
# 11/12 (DX11/L): only games started from this run's folders (path), never by name
$g = @(Get-CimInstance Win32_Process -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^(%RX%)\.exe$' -and $_.ExecutablePath -and (%UNDER%) })
$wer = @(Get-CimInstance Win32_Process -Filter "Name='WerFault.exe'" -ErrorAction SilentlyContinue |
         Where-Object { $p = $_.CommandLine; $g | Where-Object { $p -match ('-p ' + $_.ProcessId + '\b') } })
$why = ''
if ($pop.Count) { $why = 'POPUP ' + ($pop[0].Message -replace '\s+', ' ') }
elseif ($wer.Count) { $why = 'WERFAULT crash dialog for ' + (($g | ForEach-Object { $_.Name + ' ' + $_.ProcessId }) -join ',') }
if ($why -and $g.Count) {
    $wer | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue; 'KILL ' + $env:COMPUTERNAME + ' pid ' + $_.ProcessId + ' WerFault.exe from ' + $_.ExecutablePath + ' (watchdog)' }
    $g | ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue; 'KILL ' + $env:COMPUTERNAME + ' pid ' + $_.ProcessId + ' ' + $_.Name + ' from ' + $_.ExecutablePath + ' (watchdog)' }
    'WATCHDOG ' + $why
}
'@@OK'
"""


def start_watchdog(mch, procs, log, every_s=30, folders=()):
    """10/12 (V3 hung on LG 14:39 on a 'XINPUT1_3.dll was not found' dialog): while a run lasts, every 30 s look on the
    machine for an Application Popup (System event 26) naming the game exe or a WerFault for it; if found, kill both
    and remember the text. -> (stop_event, hits list)"""
    import threading
    import bsptargets as T
    stop, hits = threading.Event(), []
    since = (_now() - datetime.timedelta(seconds=5)).isoformat(timespec='seconds')
    rx = '|'.join(re.escape(p) for p in procs)
    fs = [f.rstrip('\\/').replace("'", "''") + '\\' for f in folders]
    under = ' -or '.join(f"$_.ExecutablePath.StartsWith('{f}', 'OrdinalIgnoreCase')" for f in fs) or '$false'   # no folder: kills nothing
    body = (_WD_BODY.replace('%SINCE%', since).replace('%RX%', rx).replace('%UNDER%', under)
            .replace('%HOSTOK%', _expect_host(mch)))

    def lines():
        if mch == 'main':
            r = subprocess.run(['powershell', '-NoProfile', '-Command', body], capture_output=True, timeout=120)
            return r.stdout.decode('utf-8', 'replace').splitlines()
        return T.make_target(mch)._remote(body)

    def loop():
        while not stop.wait(every_s):
            try:
                ls = lines()
                kl = [l.strip() for l in ls if l.startswith(('KILL ', 'WRONGHOST'))]
                for l in kl:
                    log(l)
                _kill_log(kl)
                for l in ls:
                    if l.startswith('WATCHDOG '):
                        hits.append(l[9:])
                        log(f'watchdog on {mch}: {l[9:][:300]} -> game killed')
            except Exception:
                pass
    threading.Thread(target=loop, name=f'wd-{mch}', daemon=True).start()
    return stop, hits


def run_game_dir(s, st, log, say, dry_run):
    import bspsync
    name = s['package']
    g = s['game_dir']
    lim = int(g.get('timeout_min') or 30) + min(int(g.get('sync_timeout_min') or 90), 120)
    s.setdefault('timeout_min', lim)
    cands = machines_for(s, {})
    if dry_run:
        say(f'[{name}] game_dir {g["src"]} -> <machine>\\{game_dest(g)}, script {g["script"]} {g.get("args", "")}, machine one of {cands}')
        return 'waiting'
    auto = open(BSPAUTO, encoding='utf-8-sig', errors='replace').read()
    if 'BSP_GAME_DIR' not in auto:
        log('waiting: bspauto.ps1 has no $env:BSP_GAME_DIR yet (asked auto-test 10/12); the script would test the normal game folder')
        save_state(st)
        return 'waiting'
    now = time.time()
    skip = [m for m in cands if now - _NOSPACE.get(m, 0) < NOSPACE_S]
    if skip:
        log(f'game_dir: skipping {skip} (not enough disk space < {NOSPACE_S // 60} min ago)')
        cands = [m for m in cands if m not in skip]
    low = [m for m in cands if c_free_gb(m) < MIN_C_FREE_GB]
    for m in low:
        msg = f'INFRA: C: free {c_free_gb(m):.1f} GB < {MIN_C_FREE_GB} on {m}: no run started there (queue held for it)'
        log(msg)
        try:   # coordinator 12/12: auto-test's watcher forwards this file to the coordinator
            with open(os.path.join(PIPE, f'INFRA_DISK_{m}.txt'), 'w', encoding='utf-8') as f:
                f.write(time.strftime('%Y-%m-%d %H:%M:%S ') + msg + '\n')
        except OSError:
            pass
    cands = [m for m in cands if m not in low]
    mch = take_machine(s, cands, log) if cands else None
    if not mch:
        save_state(st)
        return 'waiting'
    t0 = time.time()
    rc, out = -1, ''
    exe = os.path.splitext(g.get('exe') or 'battlestationspacific.exe')[0]   # cleanup needs it even if sync fails
    dest = None
    try:
        st.update(machine=mch, stage='test', pid=os.getpid())   # 11/12: inside the try: claim + lock always go
        save_state(st)
        if mch == 'main':   # 10/12: the test copy runs where it is (no sync); check_game_dir refused the user's out\game
            dest = os.path.normpath(os.path.join(MOD, g['src']))
            info = {'sent': 0, 'note': 'main: runs in place'}
        else:
            tgt = bspsync.T.make_target(mch)
            dest = tgt.game.rstrip('\\').rsplit('\\', 1)[0] + '\\' + game_dest(g)
            with running(name, mch, min(int(g.get('sync_timeout_min') or 90), 120)):
                info = bspsync.sync(os.path.join(MOD, g['src']), mch, dest, g.get('exclude') or [], say=log,
                                    timeout=min(int(g.get('sync_timeout_min') or 90), 120) * 60)
        st['sync'] = info
        st['sync_min'] = round((time.time() - t0) / 60, 1)
        save_state(st)
        q = lambda x: x.replace("'", "''")   # noqa: E731
        body = (f"$env:BSP_GAME_DIR = '{q(dest)}'; $env:BSP_GAME_EXE = '{q(g.get('exe') or 'battlestationspacific.exe')}'; "
                f"& '{q(os.path.join(MOD, g['script']))}' -Target {AUTO_TARGET[mch]} -Session '{session_name(name)}' {g.get('args', '')}")
        # DX11 12/12 (AU64_KILL_LG A_11/B_11 judged a 06:27 crash of an EARLIER run): the copy's bsp_ultra.log
        # accumulates across runs; start each run with an empty one (the previous run's log -> bsp_ultra.prev.log)
        try:
            rrc, rout = ps_auto(mch, f"$l = '{q(dest)}\\bsp_ultra.log'; if (Test-Path $l) {{ Move-Item -Force $l '{q(dest)}\\bsp_ultra.prev.log' }}; 'log rotated'", timeout=120)
            log(f'bsp_ultra.log rotated on {mch} before the run' if 'log rotated' in (rout or '') else f'bsp_ultra.log rotate failed on {mch}: {(rout or "")[-120:]}')
        except Exception as e:
            log(f'bsp_ultra.log rotate failed on {mch}: {e!r}')
        host_log_mark(s, st, mch, log)   # 10/12: game_dir had no mark -> "host log: not found" though the log was there
        t1 = time.time()
        exe = os.path.splitext(g.get('exe') or 'battlestationspacific.exe')[0]
        wd_stop, wd_hits = start_watchdog(mch, [exe, 'battlestationspacific'], log, folders=[dest])
        ug_stop, ug_hits = start_user_guard(mch, [dest], log)
        try:
            with running(name, mch, int(g.get('timeout_min') or 30)):
                rc, out = ps_auto(mch, body, timeout=int(g.get('timeout_min') or 30) * 60 + 300)
        finally:
            wd_stop.set()
            ug_stop.set()
        if ug_hits:
            out = (out or '') + f'\nINFRA: user input on {mch} during the run (guard stopped the game)\n'
        st['test_min'] = round((time.time() - t1) / 60, 1)
        st['t'] = _wait_t(st, t0) | {'sync': t1 - t0, 'run': time.time() - t1}
        if True:   # 11/12: crash minidumps + the game logs of this run -> MOD\pipeline\dumps\<spec>\ (next to the report)
            try:
                ddir = os.path.join(PIPE, 'dumps', name)
                if mch == 'main':   # main runs in place: copy locally (dumps + every bsp_ultra*.log the run left)
                    got = []
                    src_d = os.path.join(dest, '_ultra_tools', 'dumps')
                    for f in (os.listdir(src_d) if os.path.isdir(src_d) else []):
                        pth = os.path.join(src_d, f)
                        if f.lower().endswith('.dmp') and os.path.getmtime(pth) >= t1 - 5:
                            os.makedirs(ddir, exist_ok=True)
                            shutil.copy2(pth, ddir)
                            got.append(os.path.join(ddir, f))
                    for f in ('bsp_ultra.log', 'bsp_r4host.log'):
                        if got and os.path.isfile(os.path.join(dest, f)):
                            shutil.copy2(os.path.join(dest, f), os.path.join(ddir, f'{_now():%H%M%S}_{f}'))
                else:
                    got = bspsync.fetch_dumps(mch, dest, t1, ddir, say=log)
                if got:
                    out += f'\nDUMPS: {len(got)} minidump(s) -> {os.path.dirname(got[0])}'
                    log(f'{len(got)} dump(s) copied from {mch}')
            except Exception as e:   # noqa: BLE001
                log(f'dump fetch on {mch}: {e!r}')
        if wd_hits:
            out += ''.join(f'\nWATCHDOG FAIL: {h}' for h in wd_hits)
            s.setdefault('pass', {}).setdefault('must_not', []).append('WATCHDOG FAIL')
    except Exception as e:
        out += f'\n{e!r}'
        log(f'game_dir on {mch}: {e!r}')
        if re.search(r'not enough space|No space left', repr(e), re.I):
            _NOSPACE[mch] = time.time()
    finally:
        # 10/12: a scenario that throws ("game still running after N s") left bsp_hybrid running with no lock on LG
        # for 3 h: the game of this run is stopped before the lock goes
        try:
            if dest:   # 11/12: only the game started from THIS copy (path), never by name: main also runs the user's out\game
                for l in kill_under(mch, dest, 'game_dir end'):
                    log(l)
        except Exception as e:   # noqa: BLE001
            log(f'game_dir cleanup on {mch}: {e!r}')
        release(mch, name, log)
    st.setdefault('outputs', []).append({'step': 'game_dir', 'machine': mch, 'rc': rc, 'tail': out[-3000:]})
    ok, why = judge({'rc': 0, **(s.get('pass') or {})}, rc, out)
    log(f'game_dir done on {mch}: {"pass" if ok else "; ".join(why)[:300]}')
    return finish(s, st, ok, why, False, say)


# ------------------------------------------------------------------ auto-test's runner (run_scenario.ps1, agreed 08/12)
# powershell -File analysis\automation\run_scenario.ps1 -Target Lap|LG -Scenario <json> -Out <dir> -Session PIPE-<pkg>
#   -WaitMin <n>; exit 0 pass / 1 fail / 2 error / 3 machine not free in WaitMin (want cleared); <Out>\result.json always.
# The runner takes the lock, installs the packages (dry run first), runs, judges, uninstalls, releases.
RUNNER = os.path.join('analysis', 'automation', 'run_scenario.ps1')
RUNNER_TARGET = dict(MACHINES)
VERDICT = {0: 'pass', 1: 'fail', 2: 'error', 3: 'busy'}


def is_runner(s):
    return bool(s.get('runner'))


_RENDER_HINT = re.compile(r'^(R\d|V\d|VM|VT|VH|OCEAN|LOD|.*HOST|.*FSR|.*TRACE|.*RENDER|.*SHOT|.*TONEMAP|.*MSAA)', re.I)


def package_kind(s):
    """"kind" in the spec (shadow | logic | render | other), else guessed from the name"""
    k = (s.get('kind') or '').lower()
    if k:
        return k
    n = re.sub(r'_V\d+$', '', s.get('package') or '').upper()
    if n.startswith('REPLACE_ALL'):   # 09/12 coordinator: full suites are shadow_all runs (3x probe B5: 6.1 vs 12.2 min)
        return 'shadow'
    if _RENDER_HINT.match(n):
        return 'render'
    if 'SHADOW' in n:
        return 'shadow'
    if n.startswith(('LOGIC', 'LUA', 'MSL', 'SUBAI', 'AI', 'FLIGHT', 'GUNS', 'B5', 'COLLIDE', 'DYNCAP', 'SHIP', 'COORD', 'ACTUATOR', 'REMOTE64')):
        return 'logic'
    if n.startswith('BIT64') or re.search(r'64(_|$)', n):   # 15:35 coordinator: BIT64M_ALL, VFS64_LAP, MMOD64_LAP ... = 64-bit logic ports
        return 'logic'
    return 'other'


REGRADES = os.path.join(PIPE, 'regrades.json')   # 09/12: hand re-grades of false fails, counted as passes for speed


def pass_history():
    """summary.json rows + regrades.json rows (each {package, machine, speed, report, why}: passed=True)"""
    rows = list(_read_json(os.path.join(REPORTS, 'summary.json')) or [])
    for r in _read_json(REGRADES) or []:
        if isinstance(r, dict) and r.get('package') and r.get('machine'):
            rows.append(dict(r, passed=True, regraded=True))
    return rows


def passed_before(name):
    """the package (any _V<n>) has passed at least one machine run"""
    base = re.sub(r'_V\d+$', '', name).upper()
    rows = pass_history()
    return any(r.get('passed') and r.get('machine') and re.sub(r'_V\d+$', '', (r.get('package') or '')).upper() == base for r in rows)


SPEED_DEFAULT = 3   # raise to 4 / 8 once SPEEDUP! shows it stable
SPEED_MAX = 8
FIRST_RUN_SPEED = 2
FIRST_RUN_SPEED_MAIN = 3   # 09/12 13:30 coordinator: B9F passed on main -> main default 3x (cap 4 in speed_max.json)
SPEED_MAIN_PKG = 'SPEED_TEST_MAIN'   # [speed] enabled=1 on main (ini only through packages there)


SPEED_MAX_FILE = os.path.join(PIPE, 'speed_max.json')   # {"laptop": 8, "lggram": 4, "main": 4}; auto-test sets it


SPEED_STARVED_FILE = os.path.join(PIPE, 'speed_starved.json')   # {machine: {speed, time, package}}
STARVED_HOURS = 6


def speed_cap(mch):
    try:
        with open(SPEED_MAX_FILE, encoding='utf-8-sig') as f:
            v = json.load(f).get(mch)
        cap = max(1, min(SPEED_MAX, int(v))) if v is not None else SPEED_MAX
    except (OSError, ValueError, TypeError, AttributeError):
        cap = SPEED_MAX
    # 09/12 14:37 coordinator: a run that starved at N on this machine -> later runs there use N-1 (for STARVED_HOURS)
    sv = (_read_json(SPEED_STARVED_FILE) or {}).get(mch)
    try:
        if sv and (_now() - datetime.datetime.fromisoformat(sv['time'])).total_seconds() < STARVED_HOURS * 3600:
            cap = min(cap, max(1, int(sv['speed']) - 1))
    except (KeyError, ValueError, TypeError):
        pass
    return cap


def note_starved(mch, speed, name, text):
    """record a STARVED run (speed_cap then drops that machine one step)"""
    if speed <= 1 or not re.search(SPEED_STARVED, text or ''):
        return False
    d = _read_json(SPEED_STARVED_FILE) or {}
    old = d.get(mch) or {}
    if old.get('speed') and int(old['speed']) <= speed and old.get('time', '') > (_now() - datetime.timedelta(hours=STARVED_HOURS)).isoformat():
        return False
    d[mch] = {'speed': speed, 'time': _now().isoformat(timespec='seconds'), 'package': name}
    with _IO_LOCK, open(SPEED_STARVED_FILE, 'w', encoding='utf-8') as f:
        json.dump(d, f, indent=1)
    return True


SPEED_STARVED = r'SHADOWALL speed .* STARVED'   # shadow_all: game/real < 0.85 N -> the run did not get its speed


def package_line(name):
    """REPLACE_ALL_B7 -> REPLACE_ALL, LOGIC64_DR1J -> LOGIC64 (trailing _<letters><digits>... and _V<n> cut)"""
    b = re.sub(r'_V\d+$', '', (name or '').upper())
    return re.sub(r'_[A-Z]{0,3}\d+[A-Z0-9]*$', '', b)


def scenario_key(s):
    """what makes two runs the same kind of test: scenario script (or runner file) + the mission/run list"""
    sc = s.get('scenario') or {}
    ids = []
    take = False
    for a in sc.get('args') or []:
        a = str(a)
        if a.startswith('-'):
            take = a.lower() in ('-mission', '-missions', '-only', '-segments')
            continue
        if take:
            ids += [x for x in a.split(',') if x]
    r = s.get('runner')
    src = os.path.basename(sc.get('script') or (r.get('file') if isinstance(r, dict) else '') or '').lower()
    return src, tuple(sorted(x.upper() for x in ids))


def line_speed(s):
    """highest speed (>= 3) at which another package of s's line with the same scenario_key passed -> (speed, pkg)"""
    line, key = package_line(s.get('package')), scenario_key(s)
    if not line or line == (s.get('package') or '').upper() or not key[0]:
        return 1, ''
    rows = pass_history()
    best = (1, '')
    for r in rows:
        p = (r.get('package') or '').upper()
        sp = int(r.get('speed') or 1)
        if not (r.get('passed') and r.get('machine') and sp >= 3 and p != s['package'].upper()
                and package_line(p) == line and sp > best[0]):
            continue
        # the spec of THAT run (its scenario, not another spec of the package): report <PKG>[_<specstem>]_<ts>.md
        rb = os.path.basename(r.get('report') or '')
        m = re.match(re.escape(p) + r'_(.+?)_\d{8}_\d{6}', rb, re.I)
        stem = (m.group(1) if m else p).lower()
        for f in glob.glob(os.path.join(INBOX, 'done', f'*_{stem}.json')):
            try:
                with open(f, encoding='utf-8-sig') as fh:
                    d = json.load(fh)
            except (OSError, ValueError):
                continue
            if (d.get('package') or '').upper() == p and scenario_key(d) == key:
                best = (sp, p)
                break
    return best


def speed_plan(s, mch):
    """(speed, why) for this run. 08/12 user via coordinator: [speed] 2-4x only on laptop/LG, only shadow/logic
    packages with >= 1 passed run, never render/image packages, never a package headed to the main PC, never main."""
    # 09/12 coordinator: 3x is the default on laptop/LG (no "speed" = auto); "speed": 1 opts out; main stays 1x;
    # main_ok (may also run on main) no longer blocks speed on laptop/LG, only "main": true (main queue after) does
    # 09/12 user (via coordinator): "máy chính cũng có thể speedup ... Khi nào gần đến lúc 99, 100% full game thì test
    # thường" -> main gets the same default (through the SPEED_TEST_MAIN package, see _run_test); "final": true = 1x
    want = s.get('speed', 'auto')
    if want in (None, 0, 1, '1', False) or s.get('final'):
        return 1, ('final run: 1x' if s.get('final') else '')
    n = SPEED_DEFAULT if want == 'auto' else max(2, min(SPEED_MAX, int(want)))
    if mch not in MACHINES and mch != 'main':
        return 1, f'speed {n} refused: {mch}'
    cap = speed_cap(mch)   # 09/12 auto-test: per-machine ceiling (MOD\pipeline\speed_max.json)
    if n > cap:
        n = cap
        if n <= 1:
            return 1, f'speed refused: {mch} ceiling {cap} (speed_max.json)'
    k = package_kind(s)
    if k not in ('shadow', 'logic'):
        return 1, f'speed {n} refused: kind {k} (only shadow/logic)'
    if not passed_before(s['package']):
        ls, who = line_speed(s)
        if ls >= 3:   # 09/12 coordinator: same line + same scenario set passed at >= 3x -> first run may use it
            n = min(n, ls)
            return n, f'speed {n}x (first run; {who} of the same line/scenarios passed at {ls}x)'
        n = min(n, FIRST_RUN_SPEED_MAIN if mch == 'main' else FIRST_RUN_SPEED)   # 09/12 13:00 coordinator: 3x stable on every package so far -> first runs 2x
        return n, f'speed {n}x (first run of the package)'
    return n, f'speed {n}x (kind {k}, passed before)'


AUTO_ENOUGH_MIN = 3   # samples per must line before the run may stop
_RUNNER_SUMMARY = re.compile(r'^(SHADOWALL|verdict|RESULT|Crash|DLL)', re.I)


def auto_enough(s):
    """09/12 13:30 coordinator: stop a runner step once every log-line 'must' has been seen AUTO_ENOUGH_MIN times
    (spec "enough_min": n changes it, "auto_enough": false turns it off). Runner summary lines (SHADOWALL ..., verdict)
    are not log lines and are left out; when no must is left there is no early stop. A must that never shows in the
    log only means the step runs to its end, as before."""
    n = int(s.get('enough_min') or AUTO_ENOUGH_MIN)
    ms = [m for m in ((s.get('pass') or {}).get('must') or []) if m and not _RUNNER_SUMMARY.match(m)]
    return [{'regex': m, 'min': n} for m in ms]


def runner_scenario(s, mch=None, log=None):
    r = s['runner']
    if isinstance(r, dict) and set(r) == {'file'}:
        with open(os.path.join(MOD, r['file']), encoding='utf-8-sig') as f:
            r = json.load(f)
    r = json.loads(json.dumps(r))
    tg = r.get('targets')
    if tg and not pinned(s):   # same widening as spec_machines: every test machine
        r['targets'] = list(tg) + [v for v in RUNNER_TARGET.values() if v not in tg]
    r.setdefault('name', s['package'].lower())
    pk = r.setdefault('packages', [])
    if s['package'] not in pk:
        pk.append(s['package'])
    # early stop (auto-test's run_scenario reads these; older runner ignores them and runs the full steps)
    for k in ('enough', 'stop_on'):
        if s.get(k):
            r[k] = s[k]
    if not r.get('enough') and s.get('auto_enough') is not False:
        en = auto_enough(s)
        if en:
            r['enough'] = en
    if mch:
        n, why = speed_plan(s, mch)
        for st in r.get('steps') or []:
            if n > 1:
                st['speed'] = n
            elif st.get('speed') not in (None, 0, 1):
                why = (why + '; ' if why else '') + f'step speed {st["speed"]} removed (rules)'
                st.pop('speed')
        if why and log:
            log(why)
        r['_speed'] = n
    return r


# ------------------------------------------------------------------ batches (09/12): several runner specs, one launch
# auto-test run_scenario 09/12: steps[].tag = "<PKG>"; result.json "steps" [{tag, checks, crash, log_from, log_to, ...}],
# "log_skip" (log_lines.txt line i = bsp_ultra.log line log_skip+i); the game stays open between tagged steps.
MAX_BATCH = 4
_BATCH_LOCK = threading.Lock()
_ACTIVE = set()   # inbox paths a worker is processing or a batch has taken


def _runner_rest(s):
    """what must be equal for two runner specs to share one run: everything but name/steps/own package name"""
    r = runner_scenario(s)
    r.pop('name', None)
    r.pop('steps', None)
    r['packages'] = sorted(p for p in r.get('packages') or [] if p != s['package'])
    return json.dumps(r, sort_keys=True)


def _batchable(s):
    return (is_runner(s) and s.get('batch') is not False and not s.get('host_log') and not s.get('host_pass')
            and not s.get('main') and not s.get('offline_only'))


def batch_partners(s):
    """inbox runner specs at stage 'machine' that can share s's run (same batch_key, same scenario fields), taken
    (marked active) so no other worker starts them meanwhile. -> [(spec, state)]; caller must drop_partners()."""
    if not _batchable(s):
        return []
    k = batch_key(s['package'])
    if not k:
        return []
    base = _runner_rest(s)
    out = []
    with _BATCH_LOCK:
        for p in sorted(glob.glob(os.path.join(INBOX, '*.json'))):
            if len(out) >= MAX_BATCH - 1:
                break
            if os.path.abspath(p) == os.path.abspath(s.get('_path') or '') or p in _ACTIVE:
                continue
            try:
                sp = load_spec(p)
            except Exception:
                continue
            if not _batchable(sp) or sp.get('package') == s['package']:
                continue
            st2 = load_state(sp['package'])
            if not st2 or st2.get('stage') != 'machine':
                continue
            try:
                if batch_key(sp['package']) != k or _runner_rest(sp) != base or not ini_fits(s['package'], sp['package']):
                    continue
            except Exception:
                continue
            _ACTIVE.add(p)
            out.append((sp, st2))
    return out


def drop_partners(partners):
    with _BATCH_LOCK:
        for sp, _ in partners:
            _ACTIVE.discard(sp.get('_path'))


def _log_slice(out, res, step):
    """the bsp_ultra.log lines of one step, from <out>\\log_lines.txt"""
    try:
        with open(os.path.join(out, 'log_lines.txt'), encoding='utf-8-sig', errors='replace') as f:
            lines = f.read().splitlines()
    except OSError:
        return ''
    skip = int(res.get('log_skip') or 0)
    a, b = int(step.get('log_from') or skip) - skip, int(step.get('log_to') or skip + len(lines)) - skip
    return '\n'.join(lines[max(0, a):max(0, b)])


def judge_batch(specs, res, out, rc):
    """-> {pkg: (ok, why)} from one tagged run_scenario result"""
    tags = [sp['package'] for sp in specs]
    steps = res.get('steps') or []
    glob_bad = [c for c in res.get('checks') or [] if not c.get('ok')]
    verdict = {}
    for sp in specs:
        tag = sp['package']
        mine = [x for x in steps if str(x.get('tag') or '').upper() == tag.upper()]
        why = []
        if not mine:
            why.append(f'batch: no step of {tag} ran (runner rc {rc}, verdict {res.get("verdict")})')
        for x in mine:
            for c in x.get('checks') or []:
                if not c.get('ok'):
                    why.append(f'step {x.get("step")} seed {x.get("seed")} {c.get("kind")}: {c.get("detail")}')
        for c in glob_bad:   # run-wide failures: to the spec they name, else to every spec of the batch
            d = f'{c.get("kind")} {c.get("detail")}'
            named = [t for t in tags if t.lower() in d.lower()]
            if not named or tag in named:
                why.append(f'{c.get("kind")}: {c.get("detail")}')
        crit = sp.get('log_pass') or {}   # runner specs: must/must_not over this spec's own bsp_ultra.log lines
        if mine and (crit.get('must') or crit.get('must_not')):
            text = '\n'.join(_log_slice(out, res, x) for x in mine)
            ok2, w2 = judge({'rc': None, 'must': crit.get('must') or [], 'must_not': crit.get('must_not') or []}, 0, text)
            if not ok2:
                why += [f'log: {w}' for w in w2]
        verdict[tag] = (not why, why)
    return verdict


def _batch_on(specs, states, mch, log, say):
    """one tagged runner run of several specs on mch -> list of finish() results, or None when the machine was busy"""
    lead = specs[0]
    name = lead['package']
    sc = runner_scenario(lead, mch, log)
    speed = sc.pop('_speed', 1)
    for x in sc.get('steps') or []:
        x['tag'] = name
    for sp in specs[1:]:
        s2 = runner_scenario(sp, mch, log)
        for x in s2.get('steps') or []:
            x['tag'] = sp['package']
            sc['steps'].append(x)
    sc['name'] = 'batch_' + '_'.join(sp['package'].lower() for sp in specs)[:60]
    out = os.path.join(REPORTS, f'BATCH_{name}_{_now():%Y%m%d_%H%M%S}_{mch}')
    os.makedirs(out, exist_ok=True)
    sj = os.path.join(out, 'scenario.json')
    with open(sj, 'w', encoding='utf-8') as f:
        json.dump(sc, f, indent=1, ensure_ascii=False)
    tmo = sum(int(sp.get('timeout_min', 120)) for sp in specs)
    q = lambda x: "'" + str(x).replace("'", "''") + "'"   # noqa: E731
    cmd = (f"& {q(os.path.join(MOD, RUNNER))} -Target {RUNNER_TARGET[mch]} -Scenario {q(sj)} -Out {q(out)} "
           f"-Session {q(session_name(name))} -WaitMin {int(lead.get('wait_min', 2))}; exit $LASTEXITCODE")
    log(f'batch on {mch}: {", ".join(sp["package"] for sp in specs)} (one install, one game)')
    t0 = time.time()
    with running('+'.join(sp['package'] for sp in specs)[:80], mch, tmo):
        rc, text = sh(cmd, timeout=tmo * 60)
    mins = round((time.time() - t0) / 60, 1)
    if rc == 124:
        log(f'OVERRUN past {tmo} min on {mch} (batch)')
        overrun_cleanup(mch, name, log)
    v = VERDICT.get(rc, 'error')
    if v == 'busy':
        shutil.rmtree(out, ignore_errors=True)
        return None
    res = {}
    try:
        with open(os.path.join(out, 'result.json'), encoding='utf-8-sig') as f:
            res = json.load(f)
    except (OSError, ValueError) as e:
        res = {'verdict': 'error', 'checks': [{'kind': 'result.json', 'ok': False, 'detail': str(e)}]}
    vd = judge_batch(specs, res, out, rc)
    results = []
    for sp, st in zip(specs, states):
        ok, why = vd[sp['package']]
        if rc == 124:
            ok, why = False, [f'overrun: batch past {tmo} min; game killed, package removed, lock released'] + why
        mine = [x for x in res.get('steps') or [] if str(x.get('tag') or '').upper() == sp['package'].upper()]
        st.update(machine=mch, speed=speed, test_min=mins, batch=[x['package'] for x in specs], early=res.get('early'))
        st['scenario'] = {'rc': rc, 'tail': text[-4000:], 'reports': [os.path.join(out, 'result.json')]
                          + [x['bench_dir'] for x in mine if x.get('bench_dir')]}
        st.setdefault('log', []).append(f'{_now():%H:%M:%S} batch run on {mch} with '
                                        + ', '.join(x['package'] for x in specs) + f': {"ok" if ok else "FAIL"}')
        results.append(finish(sp, st, ok, why, False, say))
    return results


def run_runner(s, st, cands, log, say):
    name = s['package']
    partners = batch_partners(s)
    if partners:
        try:
            specs, states = [s] + [p for p, _ in partners], [st] + [x for _, x in partners]
            allowed = [m for m in cands if m in RUNNER_TARGET]
            for sp in specs[1:]:
                pm = set(machines_for(sp, I.load_manifest(sp['package'])))
                allowed = [m for m in allowed if m in pm]
            sc = runner_scenario(s)
            allowed = [m for m in allowed if not sc.get('targets') or RUNNER_TARGET[m] in sc['targets']]
            for mch in allowed:
                if not _claim(mch):
                    continue
                try:
                    r = _batch_on(specs, states, mch, log, say)
                finally:
                    _unclaim(mch)
                if r is not None:
                    return r[0]
            log(f'batch with {", ".join(p["package"] for p, _ in partners)}: no common machine free; trying alone')
        finally:
            drop_partners(partners)
    sc = runner_scenario(s)
    allowed = [m for m in cands if m in RUNNER_TARGET and (not sc.get('targets') or RUNNER_TARGET[m] in sc['targets'])]
    if not allowed:
        return finish(s, st, False, [f'scenario targets {sc.get("targets")} vs machines {cands}: none left'], False, say)
    for mch in allowed:
        if not _claim(mch):
            log(f'{mch} busy: another spec of this pass is testing there')
            continue
        try:
            r = _runner_on(s, st, mch, name, log, say)
        finally:
            _unclaim(mch)
        if r is not None:
            return r
    log(f'no machine free ({", ".join(allowed)}); next pass')
    save_state(st)
    return 'waiting'


def _runner_on(s, st, mch, name, log, say):
    """one runner attempt on mch -> finish(...) result, or None when the machine was busy"""
    if True:
        sc = runner_scenario(s, mch, log)
        st['speed'] = sc.pop('_speed', 1)
        out = os.path.join(REPORTS, f'{name}_{_now():%Y%m%d_%H%M%S}_{mch}')
        os.makedirs(out, exist_ok=True)
        sj = os.path.join(out, 'scenario.json')
        with open(sj, 'w', encoding='utf-8') as f:
            json.dump(sc, f, indent=1, ensure_ascii=False)
        q = lambda x: "'" + str(x).replace("'", "''") + "'"   # noqa: E731
        cmd = (f"& {q(os.path.join(MOD, RUNNER))} -Target {RUNNER_TARGET[mch]} -Scenario {q(sj)} -Out {q(out)} "
               f"-Session {q(session_name(name))} -WaitMin {int(s.get('wait_min', 2))}; exit $LASTEXITCODE")
        host_log_mark(s, st, mch, log)
        try:   # 15:50: runner specs got no COMP table (LUA_B4_SYS64): mark bsp_ultra.log as the script path does
            ulog = ultra_log_mark(mch, log)
        except Exception:
            ulog = None
        t0 = time.time()
        with running(name, mch, s.get('timeout_min', 120)):
            rc, text = sh(cmd, timeout=int(s.get('timeout_min', 120)) * 60)
        st['test_min'] = round((time.time() - t0) / 60, 1)
        if rc == 124:   # the runner was killed past timeout_min: it could not uninstall nor release
            log(f'OVERRUN past {s.get("timeout_min", 120)} min on {mch}')
            overrun_cleanup(mch, name, log)
            st['machine'] = mch
            st['scenario'] = {'rc': rc, 'tail': text[-4000:], 'reports': []}
            return finish(s, st, False, [f'overrun: past timeout_min {s.get("timeout_min", 120)}; '
                                         'game killed, package removed, lock released'], False, say)
        v = VERDICT.get(rc, 'error')
        log(f'runner on {mch}: rc {rc} ({v})')
        if v == 'busy':
            shutil.rmtree(out, ignore_errors=True)
            return None
        res = {}
        try:
            with open(os.path.join(out, 'result.json'), encoding='utf-8-sig') as f:
                res = json.load(f)
        except (OSError, ValueError) as e:
            v = 'error'
            res = {'verdict': 'error', 'checks': [{'kind': 'result.json', 'ok': False, 'detail': str(e)}]}
        st['machine'] = mch
        st['early'] = res.get('early')   # run_scenario 08/12: null | "enough" | "stop_on"
        if res.get('seconds'):
            log(f'step seconds: {res["seconds"]}' + (f'; early stop: {res["early"]}' if res.get('early') else ''))
        st['scenario'] = {'rc': rc, 'tail': text[-4000:], 'reports': [os.path.join(out, 'result.json')] + list(res.get('bench_dirs') or [])}
        why = [f'{c.get("kind")}: {c.get("detail")}' for c in res.get('checks') or [] if not c.get('ok')]
        if res.get('verdict') and res['verdict'] != v:
            why.append(f'exit code says {v}, result.json says {res["verdict"]}')
        # the bytes tested must be the frozen ones
        mine = next((p for p in res.get('packages') or [] if p.get('name') == name), None)
        if v == 'pass' and st.get('md5') and mine is not None:
            got = {k.replace('/', '\\').lower(): (x or '').upper() for k, x in (mine.get('md5s') or {}).items()}
            for d, x in st['md5'].items():
                g = got.get(d.replace('/', '\\').lower())
                if g and x and g != x.upper():
                    why.append(f'{d}: tested {g[:8]}, frozen {x[:8]}')
        if s.get('comp_check') is not False and ulog:
            try:
                utext = ultra_log_text(ulog, mch, log)
                why += comp_judge(s, utext, st, log)
                st['comp_seen'] = comp_extract(utext)
            except Exception as e:
                log(f'COMP check: {e!r}')
        lp = s.get('log_pass') or {}
        logbad = []
        if lp.get('must') or lp.get('must_not'):   # 09/12: must/must_not over this run's bsp_ultra.log lines
            ok2, w2 = judge({'rc': None, 'must': lp.get('must') or [], 'must_not': lp.get('must_not') or []}, 0,
                            _log_slice(out, res, {}))
            logbad = [f'log: {w}' for w in w2]
            why += logbad
        ok = v == 'pass' and not logbad and not [w for w in why if 'tested' in w or 'says' in w or w.startswith('COMP ')]
        if v != 'pass' and not why:
            why.append(f'runner verdict {v} (rc {rc})')
        return finish(s, st, ok, why, False, say)


MAIN_BIN_EXT = ('.dll', '.exe')


def _md5_file(p):
    import hashlib
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest().upper()


def main_dll_ok():
    """MD5s DX11 cleared for the main machine (MOD\\pipeline\\MAIN_DLL_OK.txt). Format 'MD5  kind  path  | note':
    only the FIRST column counts; '#' lines are comments (09/12 DX11: a withdrawn MD5 named in a comment or a note
    still counted as cleared)."""
    try:
        with open(MAIN_DLL_OK, encoding='utf-8-sig') as f:
            lines = f.read().splitlines()
    except OSError:
        return set()
    out = set()
    for line in lines:
        t = line.strip()
        if not t or t.startswith('#'):
            continue
        m = re.match(r'([0-9a-fA-F]{32})(?:\s|$)', t)
        if m:
            out.add(m.group(1).upper())
    return out


def package_binaries(m):
    """-> {dst: md5} of the package's DLL/host files (what only DX11 may clear for the main machine)"""
    out = {}
    for f in (m or {}).get('files') or []:
        if os.path.splitext(f.get('dst', ''))[1].lower() in MAIN_BIN_EXT:
            md5 = f.get('md5_pinned') or (f.get('md5') or '').upper()
            if not md5 and f.get('src_abs') and os.path.isfile(f['src_abs']):
                md5 = _md5_file(f['src_abs'])
            out[f['dst']] = md5 or '?'
    return out


def main_snapshot(m, game=None):
    """md5 of the main game folder's top-level *.dll/*.exe/*.ini + every file the package writes (None = absent)"""
    game = game or MAIN_GAME_DIR
    names = set()
    for pat in ('*.dll', '*.exe', 'bsp*.ini'):   # not ReShade.ini/First.ini: the game/ReShade write those themselves
        names.update(os.path.basename(p) for p in glob.glob(os.path.join(game, pat)))
    names.update(f['dst'] for f in (m or {}).get('files') or [])
    names.update(e['file'] for e in (m or {}).get('ini') or [])
    snap = {}
    for n in sorted(names):
        p = os.path.join(game, n)
        snap[n] = _md5_file(p) if os.path.isfile(p) else None
    return snap


def run_test(s, st, mch, log):
    if mch != 'main':
        return _run_test(s, st, mch, log)
    m = I.load_manifest(s['package'])
    ok_set, bins = main_dll_ok(), package_binaries(m)
    bad = {d: h for d, h in bins.items() if h not in ok_set}
    if bad or os.path.isfile(MAIN_HALT):
        return False, [f'main machine refused at install time: ' +
                       (f'{bad} not in {MAIN_DLL_OK}' if bad else f'{MAIN_HALT} present')]
    before = main_snapshot(m)
    st['main_before'] = before
    ok, why = _run_test(s, st, mch, log)
    after = main_snapshot(m)
    diff = {n: (before.get(n), after.get(n)) for n in set(before) | set(after) if before.get(n) != after.get(n)}
    if diff:
        # 09/12 B11L: whatever the scenario said, the pipeline restores what is left over itself, then checks again
        log(f'restore check: {len(diff)} file(s) differ from before the run: ' + ', '.join(sorted(diff))[:300])
        try:
            if _live_record('main', s['package']):
                rc3, out3 = bt('uninstall', s['package'], '--target', 'main')
                log(f'restore: uninstall {record_name(s["package"])} on main: rc {rc3}')
                st.setdefault('outputs', []).append({'step': 'restore uninstall', 'rc': rc3, 'tail': out3[-3000:]})
            else:
                log('restore: no live install record of the package on main')
        except Exception as e:
            log(f'restore: {e!r}')
        after = main_snapshot(m)
        diff = {n: (before.get(n), after.get(n)) for n in set(before) | set(after) if before.get(n) != after.get(n)}
        if not diff:
            log('main restored by the pipeline after the run (files the scenario left behind)')
            st.setdefault('warnings', []).append('package files left on main after the scenario; pipeline restored them')
    if diff:
        txt = (f'{_now().isoformat(timespec="seconds")} pipeline {s["package"]}: the main game folder is NOT back to '
               f'what was installed before the run. Main machine target halted until this file is removed '
               f'(after DX11/the coordinator restored the set).\n' +
               ''.join(f'  {n}: before {b or "absent"} -> after {a or "absent"}\n' for n, (b, a) in sorted(diff.items())))
        with open(MAIN_HALT, 'w', encoding='utf-8') as f:
            f.write(txt)
        log(f'MAIN HALT: {len(diff)} file(s) differ after the run -> {MAIN_HALT}')
        why.append(f'main machine not restored ({len(diff)} file(s) differ, see {MAIN_HALT}); main target halted')
        ok = False
    else:
        log(f'main restored: {len(before)} file(s) same md5 as before the run')
    return ok, why


def script_params(path):
    """lower-case names in the script's top param(...) block ({} if unreadable)"""
    try:
        txt = open(path, encoding='utf-8-sig', errors='replace').read()
    except OSError:
        return set()
    m = re.search(r'(?is)^\s*(?:#[^\n]*\n|\s)*(?:\[CmdletBinding[^\]]*\]\s*)?param\s*\(', txt)
    if not m:
        return set()
    i, depth = m.end(), 1
    while i < len(txt) and depth:
        depth += {'(': 1, ')': -1}.get(txt[i], 0)
        i += 1
    return {x.lower() for x in re.findall(r'\$(\w+)', txt[m.end():i])}


def _strip_param(args, name):
    """drop -Name and its value(s) from a spec args list"""
    out, skip = [], False
    for a in args:
        a = str(a)
        if a.lower() == name.lower():
            skip = True
            continue
        if skip and not (a.startswith('-') and not re.fullmatch(r'-\d[\d.]*', a)):
            continue
        skip = False
        out.append(a)
    return out


AUTORUN_MAIN = 'AUTORUN_MAIN'   # [autostart]/[status] enabled=1 with rollback (nightly.ps1 does the same on main)


def _run_test(s, st, mch, log):
    """09/12 auto-test: on main every ini change goes through a bsptool package: AUTORUN_MAIN (dry run first) is
    installed before the run and removed after it, and the script gets BSP_INI_BY_PACKAGE=1 so bspauto's Start-Game
    does not write [status]/[autostart] itself. No -Speed on main (speed_plan refuses it anyway)."""
    if mch != 'main':
        return _run_test_body(s, st, mch, log)
    sess = session_name(s['package'])
    pkgs = [AUTORUN_MAIN]
    st['_main_speed'] = False
    if speed_plan(s, 'main')[0] > 1:   # 09/12 user: main may speed up too; [speed] on through its package
        pkgs.append(SPEED_MAIN_PKG)
    done = []
    try:
        for p in pkgs:
            for dry in (True, False):
                rc, out = bt('install', p, '--target', 'main', '--lock-owner', sess, *(['--dry-run'] if dry else []))
                st.setdefault('outputs', []).append({'step': f'install {p}{" (dry run)" if dry else ""}', 'rc': rc,
                                                     'tail': out[-2000:]})
                log(f'{p} install{" dry run" if dry else ""} on main: rc {rc}')
                if rc:
                    break
            if rc and p == SPEED_MAIN_PKG:   # speed is optional: run at 1x
                st.setdefault('warnings', []).append(f'{p} install on main failed (rc {rc}): run at 1x')
                continue
            if rc:
                return False, [f'{p} install on main failed (rc {rc})']
            done.append(p)
        st['_main_speed'] = SPEED_MAIN_PKG in done
        return _run_test_body(s, st, mch, log, {'BSP_INI_BY_PACKAGE': '1'})
    finally:
        for p in reversed(done):
            rc, out = bt('uninstall', p, '--target', 'main', '--lock-owner', sess)
            st.setdefault('outputs', []).append({'step': f'uninstall {p}', 'rc': rc, 'tail': out[-2000:]})
            log(f'{p} uninstall on main: rc {rc}')
            if rc:
                st.setdefault('warnings', []).append(f'{p} uninstall on main failed (rc {rc}): its ini lines may be left on')
        st.pop('_main_speed', None)


def _run_test_body(s, st, mch, log, env_extra=None):
    name, sc = s['package'], s['scenario']
    sess = session_name(name)
    self_inst = bool(sc.get('installs_package'))
    if not self_inst:
        t1 = time.time()
        rc, out = bt('install', name, '--target', mch, '--lock-owner', sess)
        _dead(st, 'install', time.time() - t1)
        log(f'install on {mch}: rc {rc}')
        st.setdefault('outputs', []).append({'step': 'install', 'rc': rc, 'tail': out[-3000:]})
        if rc:
            return False, [f'install on {mch} failed (rc {rc})']
    t0 = time.time()
    script = os.path.join(MOD, sc['script'])
    n, why = speed_plan(s, mch)
    if mch == 'main' and n > 1 and not st.get('_main_speed'):   # no [speed] package on main: 1x
        n, why = 1, (why + '; ' if why else '') + f'{SPEED_MAIN_PKG} not installed: 1x'
    if why:
        log(why)
    st['speed'] = n
    sargs = [a for a in sc.get('args', []) if not (mch == 'main' and str(a).lower() == '-ignoreidle')]
    sargs = _strip_param(sargs, '-Speed')   # speed only through the rules
    params = script_params(script)
    extra = []
    if n > 1 and 'speed' in params:
        extra += ['-Speed', str(n)]
    if s.get('min_calls') and 'mincalls' in params and '-MinCalls' not in sargs:
        extra += ['-MinCalls', str(int(s['min_calls']))]
    if s.get('fast') and 'fast' in params and '-Fast' not in sargs:
        extra += ['-Fast']
    if s.get('need') and 'need' in params and '-Need' not in sargs:   # items that must reach min_calls (others may stay NOCALLS)
        extra += ['-Need'] + [str(x) for x in (s['need'] if isinstance(s['need'], list) else str(s['need']).split(','))]
    if extra:
        log('scenario options: ' + ' '.join(extra))
    args = ps_args(sargs + extra)
    pkg_arg = f" -Package '{name}'" if self_inst and '-Package' not in (sc.get('args') or []) else ''
    cmd = (f"$env:BSP_LOCK_HOLD = '{sess}'; & '{script.replace(chr(39), chr(39) * 2)}' -Target {AUTO_TARGET[mch]} -Session '{sess}'"
           f"{pkg_arg} {args}; exit $LASTEXITCODE")
    env = dict(os.environ, BSP_SPEED=str(n), **(env_extra or {}))   # scripts that support early stop / speed read these
    for k in ('enough', 'stop_on'):
        if s.get(k):
            env['BSP_' + k.upper()] = json.dumps(s[k])
    ulog = ultra_log_mark(mch, log)
    with running(name, mch, sc.get('timeout_min', 60)):
        rc, out = sh(cmd, timeout=int(sc.get('timeout_min', 60)) * 60, env=env)
    st['test_min'] = round((time.time() - t0) / 60, 1)
    if rc == 124:   # past timeout_min: the game is still up; kill it so the uninstall below can run
        rcq, _ = ps_auto(mch, 'Quit-Game -Hard -Timeout 60', timeout=180)
        log(f'OVERRUN past {sc.get("timeout_min", 60)} min: game killed rc {rcq}')
    m = re.search(r'early-stop:\s*(.+)', out)
    st['early'] = m.group(1).strip()[:120] if m else None
    log(f'scenario rc {rc} ({int(time.time() - t0)} s)' + (f'; early stop: {st["early"]}' if st['early'] else ''))
    reps = own_reports(new_reports((s.get('pass') or {}).get('reports'), t0), out, mch)
    text = out + ''.join('\n' + open(p, encoding='utf-8', errors='replace').read() for p in reps)
    st['scenario'] = {'rc': rc, 'tail': out[-4000:], 'reports': reps}
    crit = dict(s.get('pass') or {})
    if n > 1:   # 09/12 auto-test: a sped-up run that could not keep its speed fails
        crit['must_not'] = list(crit.get('must_not') or []) + [SPEED_STARVED]
    ok, why = judge(crit, rc, text)
    if n > 1 and note_starved(mch, n, name, text):
        log(f'speed: STARVED at {n}x on {mch} -> next runs there at most {max(1, n - 1)}x for {STARVED_HOURS} h')
    if any(w.startswith('missing: /') for w in why):
        ok, why = ultra_log_rejudge(ulog, mch, why, st, log)
    if s.get('comp_check') is not False:
        try:
            utext = ultra_log_text(ulog, mch, log)
            bad_c = comp_judge(s, utext, st, log)
            st['comp_seen'] = comp_extract(utext)
        except Exception as e:
            bad_c = []
            log(f'COMP check: {e!r}')
        if bad_c:
            ok, why = False, list(why) + bad_c
    try:
        for k in range(3):   # 09/12: a dropped ssh/relay must not fail the run: retry, then only warn
            try:
                live = _live_record(mch, name)
                break
            except Exception as e:
                if not _CONN_ERR.search(str(e)) or k == 2:
                    raise
                time.sleep(5 + 5 * k)
        if live:
            t1 = time.time()
            rc2, out2 = bt('uninstall', name, '--target', mch, '--lock-owner', sess)
            _dead(st, 'uninstall', time.time() - t1)
            log(f'uninstall on {mch}: rc {rc2}')
            st.setdefault('outputs', []).append({'step': 'uninstall', 'rc': rc2, 'tail': out2[-3000:]})
            if rc2:
                why.append(f'uninstall on {mch} failed (rc {rc2}): package left installed, see the report')
                ok = False
        else:
            log(f'not installed on {mch} after the run (scenario removed it)')
    except Exception as e:
        if _CONN_ERR.search(str(e)):
            log(f'WARNING uninstall check: machine not reachable after 3 tries ({str(e)[-160:]}); verdict from the run '
                f'output only, check the machine (bsptool status {name} --target {mch}) when it is back')
            st.setdefault('warnings', []).append(f'uninstall not verified on {mch} (connection)')
        else:
            why.append(f'uninstall check: {e}')
            ok = False
    return ok, why


# ------------------------------------------------------------------ host log + notify (coordinator 09/12)
HOST_LOG_MAX = 4 << 20        # bytes kept from the new part of bsp_r4host.log
NOTIFY = os.path.join(PIPE, 'notify')


def _host_exe(tgt, name):
    """[r4] host= of the run: the package's own ini value when it sets one, else the machine's bsp_ultra.ini"""
    try:
        for e in I.load_manifest(name).get('ini') or []:
            if (e.get('section') or '').lower() == 'r4' and (e.get('key') or '').lower() == 'host' and e.get('value'):
                return e['value']
    except Exception:
        pass
    raw = tgt.fetch('bsp_ultra.ini') or b''
    sec = None
    for line in raw.decode('latin-1', 'replace').splitlines():
        t = line.strip()
        if t.startswith('['):
            sec = t.strip('[]').strip().lower()
        elif sec == 'r4' and t.lower().startswith('host') and '=' in t:
            return t.split('=', 1)[1].strip()
    return None


def run_preflight(s):
    """bsppreflight.preflight with what the pipeline knows: manifest, r4 host of the package, host log, MAIN_DLL_OK"""
    import bsppreflight
    try:
        m = I.load_manifest(s['package'])
    except Exception as e:
        return [f'manifest: {e}']
    host = None
    for e in m.get('ini') or []:
        if (e.get('section') or '').lower() == 'r4' and (e.get('key') or '').lower() == 'host' and e.get('value'):
            host = e['value']
    if host and not re.match(r'^[A-Za-z]:[\\/]', host):
        host = None   # relative to a game folder: only the machine knows
    hlog = None
    if host and (s.get('host_log') or s.get('host_pass')):
        class _T:
            game = ''
        hlog = _host_log_path(_T(), s['package'])
    main = wants_main(s) and not [x for x in spec_machines(s) if x != 'main']
    return bsppreflight.preflight(s, m, host_exe=host, host_log=hlog, main_ok_set=main_dll_ok() if main else None,
                                  wants_main=main)


def _host_log_path(tgt, name):
    exe = _host_exe(tgt, name)
    if not exe:
        return None
    if not re.match(r'^[A-Za-z]:[\\/]|^\\\\', exe):
        exe = tgt.game.rstrip('\\') + '\\' + exe
    d = exe.replace('/', '\\').rsplit('\\', 1)[0]
    # 09/12 DX11: a host in ...\releases\<stamp>\ writes its log two levels up (bsp_r4host.cpp: parent named "releases")
    parts = d.rstrip('\\').split('\\')
    if len(parts) >= 3 and parts[-2].lower() == 'releases':
        d = '\\'.join(parts[:-2])
    return d + '\\bsp_r4host.log'


def host_log_read(tgt, path, offset=0):
    """-> (size, bytes from offset (from 0 when the file is now smaller), at most HOST_LOG_MAX from the end), size -1 = no file"""
    if not hasattr(tgt, '_remote'):   # main machine: local file
        if not os.path.isfile(path):
            return -1, b''
        size = os.path.getsize(path)
        start = offset if 0 <= offset <= size else 0
        start = max(start, size - HOST_LOG_MAX)
        with open(path, 'rb') as f:
            f.seek(start)
            return size, f.read()
    q = path.replace("'", "''")
    out = tgt._remote(f"$p = '{q}'\nif (-not (Test-Path -LiteralPath $p)) {{ 'SIZE|-1' }} else {{\n"
                      f"$f = [IO.File]::Open($p, 'Open', 'Read', 'ReadWrite'); $n = $f.Length; 'SIZE|' + $n\n"
                      f"$s = [int64]{int(offset)}; if ($s -gt $n -or $s -lt 0) {{ $s = 0 }}; if ($n - $s -gt {HOST_LOG_MAX}) {{ $s = $n - {HOST_LOG_MAX} }}\n"
                      "$f.Seek($s, 'Begin') | Out-Null; $b = New-Object byte[] ($n - $s); [void]$f.Read($b, 0, $b.Length); $f.Close()\n"
                      "'DATA|' + [Convert]::ToBase64String($b) }\n'@@OK'")
    size = int(next((l[5:] for l in out if l.startswith('SIZE|')), '-1'))
    data = next((l[5:] for l in out if l.startswith('DATA|')), '')
    return size, (base64.b64decode(data) if data else b'')


def ultra_log_mark(mch, log):
    """before a script-mode run: bsp_ultra.log of the machine and its size (-> {path, before} or None)"""
    try:
        from bsptargets import make_target
        tgt = make_target(mch)
        path = tgt.game.rstrip('\\') + '\\bsp_ultra.log'
        return {'path': path, 'before': host_log_read(tgt, path, 1 << 62)[0]}
    except Exception as e:
        log(f'bsp_ultra.log: mark failed {e!r}')
        return None


def ultra_log_text(ulog, mch, log):
    """this run's part of bsp_ultra.log on the test machine ('' when unknown)"""
    if not ulog:
        return ''
    try:
        from bsptargets import make_target
        size, data = host_log_read(make_target(mch), ulog['path'], max(0, ulog.get('before') or 0))
    except Exception as e:
        log(f'bsp_ultra.log: read failed {e!r}')
        return ''
    return data.decode('utf-8', 'replace') if size >= 0 and data else ''


# ------------------------------------------------------------------ COMP lines (L 09/12, MOD/native/COMP_LINE.md)
COMP_RX = re.compile(r'COMP (\S+) mode=(\w+) calls=(\d+) fallback=(\d+) bad=(\d+)')
COMP_FALLBACK_PCT = 1.0
COMP_FALLBACK_LIMIT = {'r7.groups': 3.0}   # L 09/12: S_SKIPW draws on the logic worker go to D3D9 by design
_ON_KEYS = ('enabled', 'replace', 'shadow', 'fast', 'capture', 'guide')


def comp_expected(name):
    """{section: expected mode or None} for the sections the package ini turns on"""
    out = {}
    try:
        ini = I.load_manifest(name).get('ini') or []
    except Exception:
        return out
    by = {}
    for e in ini:
        if (e.get('file') or '').lower() != 'bsp_ultra.ini' or not e.get('section'):
            continue
        by.setdefault(e['section'].lower(), {})[(e.get('key') or '').lower()] = str(e.get('value') or '').strip().lower()
    for sec, kv in by.items():
        on = (any(kv.get(k) not in (None, '', '0', 'off', 'false') for k in _ON_KEYS + ('guns', 'bal', 'remote'))
              or kv.get('mode') not in (None, '', 'off', '0'))
        if not on or kv.get('enabled') in ('0', 'off', 'false'):
            continue
        mode = ('replace' if kv.get('replace') == '1' or kv.get('mode') == 'replace' else
                'fast' if kv.get('fast') == '1' else None)
        # L 09/12 (COMP_LINE.md) ini exceptions
        if sec == 'guns':
            mode = 'fast' if kv.get('fast') == '1' else 'replace' if kv.get('replace_mask') not in (None, '', '0', '0x0') else mode
        elif sec == 'luabindhot':
            mode = {'native': 'replace', 'time': 'time'}.get(kv.get('mode'), mode)
        elif sec == 'flight' and kv.get('remote') not in (None, '', '0'):
            mode = 'remote64'
        elif sec == 'remote64':
            for part in ('guns', 'bal'):
                if kv.get(part) not in (None, '', '0'):
                    out[f'remote64.{part}'] = 'remote64'
            continue
        out[sec] = mode
    return out


SESSION_RX = re.compile(r'^.*bsp_ultra loaded.*$', re.M)


def comp_sessions(text):
    """the run's log split per game start ("bsp_ultra loaded"): a main run starts the game 3 seeds x N scenarios"""
    cuts = [m.start() for m in SESSION_RX.finditer(text or '')]
    if not cuts:
        return [text or '']
    parts = [text[a:b] for a, b in zip([0] + cuts, cuts + [len(text)])]
    return [x for x in parts if x.strip()]


def comp_last(text):
    """{id: (mode, calls, fallback, bad)} summed over game sessions. Counters are cumulative per game, so the lines
    of one id are read in order and a DROP of any counter means a new game: the value before the drop is that game's
    total. 15:12: B13 main started a game without a "bsp_ultra loaded" line after "COMP final", its calls=0 lines
    replaced dmgq 3596 (the per-session split alone missed it)."""
    tot, cur = {}, {}
    for m in COMP_RX.finditer(text or ''):
        k = m.group(1).lower()
        v = (m.group(2).lower(), int(m.group(3)), int(m.group(4)), int(m.group(5)))
        p = cur.get(k)
        if p and (v[1] < p[1] or v[2] < p[2] or v[3] < p[3]):
            o = tot.get(k, (p[0], 0, 0, 0))
            tot[k] = (p[0], o[1] + p[1], o[2] + p[2], o[3] + p[3])
        cur[k] = v
    out = {}
    for k, v in cur.items():
        o = tot.get(k, (v[0], 0, 0, 0))
        out[k] = (v[0], o[1] + v[1], o[2] + v[2], o[3] + v[3])
    return out


COMP_LEGACY = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'comp_legacy.json')


def comp_extract(text):
    """{id: {mode, calls, fallback, bad, src}}: last real COMP line per id, else the legacy status lines of
    comp_legacy.json (09/12: progress credit from what the log proves, not from package names)"""
    out = {k: dict(zip(('mode', 'calls', 'fallback', 'bad'), v), src='COMP') for k, v in comp_last(text).items()}
    try:
        with open(COMP_LEGACY, encoding='utf-8') as f:
            leg = json.load(f)
    except (OSError, ValueError):
        leg = {}
    for cid, rules in leg.items():
        if cid.startswith('_') or cid in out:
            continue
        for r in rules:
            ms = list(re.finditer(r['rx'], text or ''))
            if not ms:
                continue
            if r.get('agg') == 'sum':
                use = ms
            else:   # cumulative counters: the line before each drop (= a new game) and the last line, summed
                use = [a for a, b in zip(ms, ms[1:])
                       if int(b.groupdict().get('calls') or 0) < int(a.groupdict().get('calls') or 0)] + ms[-1:]
            v = {'calls': 0, 'fallback': 0, 'bad': 0}
            for m in use:
                g = {k: int(x) for k, x in m.groupdict().items() if x is not None}
                v['calls'] += g.get('calls', 0)
                v['fallback'] += g.get('fallback', 0) + sum(x for k, x in g.items() if k.startswith('fb') and k != 'fallback')
                v['bad'] += sum(x for k, x in g.items() if k.startswith('bad'))
            out[cid] = dict(v, mode=r.get('mode') or '?', src='legacy')
            break
    return out


def comp_judge(s, text, st, log):
    """09/12 coordinator + L: checks derived from the package ini. Only when this run's log has COMP lines at all
    (old DLLs: nothing changes; the spec's must regexes still apply). Per section the ini turns on, with a COMP line:
    bad>0 / mode off|error / mode not 'replace' for replace=1 -> FAIL; calls 0 -> NOCALLS warning; fallback above
    COMP_FALLBACK_PCT % -> warning. A section with no COMP line yet is a warning while owners add theirs
    ("comp_strict": true in the spec makes it a FAIL). -> list of fail reasons"""
    last = comp_last(text)
    if not last:
        return []
    exp = comp_expected(s['package'])
    fails, warns, rows = [], [], []
    strict = bool(s.get('comp_strict'))
    for sec, want in sorted(exp.items()):
        got = {k: v for k, v in last.items() if k == sec or k.startswith(sec + '.')}
        if not got:
            (fails if strict else warns).append(f'COMP {sec}: no COMP line')
            continue
        for cid, (mode, calls, fb, bad) in sorted(got.items()):
            rows.append(f'{cid} {mode} calls={calls} fb={fb} bad={bad}')
            if bad:
                fails.append(f'COMP {cid}: bad={bad}')
            if mode in ('off', 'error'):
                fails.append(f'COMP {cid}: mode={mode}')
            elif want in ('replace', 'remote64', 'fast') and mode != want and not (want == 'replace' and mode == 'remote64'):
                fails.append(f'COMP {cid}: mode={mode}, the ini asks {want}')
            if calls == 0:
                warns.append(f'COMP {cid}: NOCALLS')
            elif fb * 100.0 > COMP_FALLBACK_LIMIT.get(cid, COMP_FALLBACK_PCT) * calls and not cid.startswith('remote64.'):   # L 09/12: info only there
                warns.append(f'COMP {cid}: fallback {fb}/{calls} above {COMP_FALLBACK_PCT}%')
    st['comp'] = {k: dict(zip(('mode', 'calls', 'fallback', 'bad'), v)) for k, v in last.items()}
    if warns:
        st.setdefault('warnings', []).extend(warns)
    log(f'COMP: {len(last)} line id(s), {len(exp)} ini section(s) on; ' + ('; '.join(rows)[:400] or '-')
        + (f'; FAIL {fails}' if fails else ''))
    return fails


def ultra_log_rejudge(ulog, mch, why, st, log):
    """09/12 coordinator (REPLACE_ALL_B6 11:08 false fail: /HydroHook, mode replace/ is written by the DLL to
    bsp_ultra.log, not by the scenario script): a 'must' missing from the scenario output passes when this run's
    part of bsp_ultra.log has it (warning says so). must_not stays on the scenario output. -> (ok, why)"""
    if not ulog:
        return not why, why
    try:
        from bsptargets import make_target
        size, data = host_log_read(make_target(mch), ulog['path'], max(0, ulog.get('before') or 0))
    except Exception as e:
        log(f'bsp_ultra.log: read failed {e!r}')
        return not why, why
    if size < 0 or not data:
        return not why, why
    text = data.decode('utf-8', 'replace')
    left, found = [], []
    for w in why:
        m = re.match(r'missing: /(.*)/$', w, re.S)
        if m and re.search(m.group(1), text, re.M):
            found.append(m.group(1))
        else:
            left.append(w)
    if found:
        st.setdefault('warnings', []).append('found in bsp_ultra.log, not in the scenario output: '
                                             + ', '.join(f'/{x}/' for x in found))
        log(f'{len(found)} must line(s) found in bsp_ultra.log ({len(data)} bytes of this run)')
    return not left, left


def host_log_mark(s, st, mch, log):
    """before the run: where the host log is and how long it is now"""
    if not s.get('host_log'):
        return
    try:
        from bsptargets import make_target
        tgt = make_target(mch)
        g = s.get('game_dir') or {}
        if g:   # 10/12 (L/DX11): a test copy's ini has a relative host=: its log is next to the copy's exe
            d = (os.path.normpath(os.path.join(MOD, g['src'])) if mch == 'main'
                 else tgt.game.rstrip('\\').rsplit('\\', 1)[0] + '\\' + game_dest(g))
            path = d + '\\bsp_r4host.log'
        else:
            path = _host_log_path(tgt, s['package'])
        size = host_log_read(tgt, path, 1 << 62)[0] if path else -1
        st['host_log'] = {'path': path, 'before': size}
        log(f'host log: {path or "no [r4] host"} ({size} bytes before the run)')
    except Exception as e:
        st['host_log'] = {'error': repr(e)}
        log(f'host log: mark failed {e!r}')


def host_log_judge(s, st, say=print):
    """after the run: pull the new part of bsp_r4host.log next to the report, judge it with "host_pass" {must, must_not}"""
    hl = st.get('host_log') or {}
    mch = st.get('machine')
    if not s.get('host_log') or not mch:
        return []
    crit = dict(s.get('host_pass') or {}, rc=None)
    if not hl.get('path'):
        return ['host log: not found (no [r4] host= on the machine)'] if crit.get('must') else []
    try:
        from bsptargets import make_target
        size, data = host_log_read(make_target(mch), hl['path'], max(0, hl.get('before', 0)))
    except Exception as e:
        return [f'host log: read failed {e!r}']
    if size < 0:
        return ['host log: bsp_r4host.log missing after the run'] if crit.get('must') else []
    os.makedirs(REPORTS, exist_ok=True)
    dst = os.path.join(REPORTS, f'{st["package"]}_{_now():%Y%m%d_%H%M%S}_{mch}_r4host.log')
    with open(dst, 'wb') as f:
        f.write(data)
    hl.update(saved=dst, bytes=len(data), after=size)
    htext = data.decode('utf-8', 'replace')
    ok, why = judge(crit, None, htext)
    # DX11 09/12 16:35 (coordinator: default check): COMP lines of the host log; r7.whiterect bad = white-rect guard
    # events (a solid exact-white box on the shown frame, bsp_r4host_wrg.inl) -> FAIL unless the spec says
    # "whiterect_check": false. The other host COMP ids are kept in the status (info).
    try:
        hc = comp_last(htext)
        if hc:
            st['comp_host'] = {k: dict(zip(('mode', 'calls', 'fallback', 'bad'), v)) for k, v in hc.items()}
        w = hc.get('r7.whiterect')
        if w and w[3] and s.get('whiterect_check') is not False:
            why.append(f'COMP r7.whiterect: bad={w[3]} (white rectangle on screen, dump in MOD\\analysis\\whiterect)')
    except Exception as e:
        say(f'host COMP check: {e!r}')
    return [f'host log: {w}' for w in why]


def notify(s, st):
    """spec "notify": "<session id or name>" -> one line in MOD\\pipeline\\notify\\<it>.txt per finished run"""
    who = re.sub(r'[^A-Za-z0-9_.-]', '_', str(s.get('notify') or ''))[:80]
    if not who:
        return
    os.makedirs(NOTIFY, exist_ok=True)
    line = (f'{st.get("ended")} {st.get("package")}: {"DAT" if st.get("passed") else "TRUOT"} tren {st.get("machine") or "-"}\n'
            f'  ly do: {"; ".join(st.get("why") or [])[:400] or "-"}'
            + (f' | canh bao: {"; ".join(st["warnings"])[:200]}' if st.get('warnings') else '') + '\n'
            f'  report: {st.get("report")}')
    with _IO_LOCK:
        with open(os.path.join(NOTIFY, who + '.txt'), 'a', encoding='utf-8') as f:
            f.write(line + '\n')


def finish(s, st, ok, why, dry_run, say):
    if dry_run:
        say(f'[{s.get("package")}] would fail: {"; ".join(why)}')
        return 'failed'
    name = s.get('package') or os.path.splitext(os.path.basename(s['_path']))[0]
    st['package'] = name
    hw = host_log_judge(s, st, say)
    if hw:
        ok, why = False, list(why) + hw
    verdict = classify(ok, why, s)
    if verdict == 'INFRA' and not st.get('infra_retry'):   # 10/12: the run did not test the product: once more
        st.update(infra_retry=1, stage='machine', infra_why=why)
        st.pop('outputs', None)
        save_state(st)
        say(f'[{name}] INFRA (not a fail), runs once more: {"; ".join(why)[:300]}')
        return 'waiting'
    if verdict == 'INCONCLUSIVE':
        ok = False
        why = list(why) + ['INCONCLUSIVE: no check proves the feature ran (add e.g. "checks": ["<feature>.steps>=1"])']
    st.update({'package': name, 'stage': 'done', 'passed': ok, 'verdict': verdict, 'why': why,
               'ended': _now().isoformat(timespec='seconds')})
    queued = None
    if ok and s.get('main'):
        os.makedirs(MAIN_QUEUE, exist_ok=True)
        queued = os.path.join(MAIN_QUEUE, name.lower() + '.json')
        with open(queued, 'w', encoding='utf-8') as f:
            json.dump({'package': name, 'md5': st.get('md5'), 'passed_on': st.get('machine'), 'time': st['ended'],
                       'owner': s.get('owner'), 'install': f'bsptool install {name}  (DX11 only, game off)'}, f, indent=1)
    rep = write_report(s, st, queued)
    st['report'] = rep
    # spec out of the inbox, state kept with the result
    dest = os.path.join(INBOX, {'PASS': 'done', 'INFRA': 'infra', 'INCONCLUSIVE': 'inconclusive'}.get(verdict, 'failed'))
    os.makedirs(dest, exist_ok=True)
    if os.path.isfile(s['_path']) and os.path.dirname(os.path.abspath(s['_path'])) == os.path.abspath(INBOX):
        shutil.move(s['_path'], os.path.join(dest, f'{_now():%Y%m%d_%H%M}_' + os.path.basename(s['_path'])))
    if os.path.isfile(_state_path(st.get('_key') or name)):
        os.remove(_state_path(st.get('_key') or name))
    add_summary(st)
    try:
        notify(s, st)
    except OSError as e:
        say(f'[{name}] notify failed: {e!r}')
    say(f'[{name}] {"PASSED" if ok else "FAILED"}' + (f': {"; ".join(why)}' if why else '') + f' -> {rep}'
        + (f'; queued for DX11: {queued}' if queued else ''))
    return 'done' if ok else 'failed'


def comp_row(cid, v):
    return f'COMP {cid} mode={v.get("mode")} calls={v.get("calls", 0)} fallback={v.get("fallback", 0)} bad={v.get("bad", 0)} src={v.get("src", "?")}'


def write_report(s, st, queued):
    os.makedirs(REPORTS, exist_ok=True)
    name = st['package']
    st['spec'] = os.path.basename(s.get('_path') or '') or st.get('spec')   # the spec file that actually ran
    stem = os.path.splitext(st['spec'] or '')[0]
    sfx = f'_{stem}' if stem and stem.lower() != name.lower() else ''   # several specs of one package: tell them apart
    p = os.path.join(REPORTS, f'{name}{sfx}_{_now():%Y%m%d_%H%M%S}.md')
    L = [f'# pipeline {name}: {"DAT" if st["passed"] else "TRUOT"} ({st.get("verdict") or ("PASS" if st["passed"] else "FAIL")})', '',
         f'- spec: `{st.get("spec")}` (owner {s.get("owner") or "?"}), start {st.get("started")}, end {st.get("ended")}',
         f'- time: machine test {st.get("test_min", "-")} min at speed {st.get("speed", 1)}x'
         + (f', early stop: {st["early"]}' if st.get('early') else '')
         + (f' (early stop asked: enough {len(s.get("enough") or [])}, stop_on {len(s.get("stop_on") or [])})' if s.get('enough') or s.get('stop_on') else ''),
         f'- machine: {st.get("machine") or "-"}; main queue: {queued or ("no (spec main=false)" if not s.get("main") else "no (not passed)")}']
    if st.get('game_id'):   # 10/12: which data was tested (bspprogress parity reads it)
        L.append(f'- gamedata: {st.get("game_src")} manifest_md5={st["game_id"]}')
    if st.get('bspcheck'):
        L.append('- BSPCHECK: ' + ' '.join(f'{k}={v:g}' for k, v in sorted(st['bspcheck'].items())))
    if st.get('t'):   # 10/12: where the time went (wait for a machine, sync, start, run), seconds
        L.append('- thoi gian (s): ' + ', '.join(f'{k} {v:.0f}' for k, v in st['t'].items()))
    if st.get('md5'):
        L.append('- frozen files: ' + ', '.join(f'`{d}` {(m or "?")[:8]}' for d, m in st['md5'].items()) if st['md5'] else '- frozen files: (ini only)')
    if st['why']:
        L += ['', '## Ly do', ''] + [f'- {w}' for w in st['why']]
    if st.get('warnings'):
        L += ['', '## Canh bao', ''] + [f'- {w}' for w in st['warnings']]
    if st.get('dead'):
        L += ['', '- thoi gian may (s): ' + ', '.join(f'{k} {v}' for k, v in st['dead'].items())]
    if st.get('comp_seen'):   # 09/12: bspprogress credits replace / 64-bit from these lines (passed runs only)
        L += ['', '## COMP', ''] + [comp_row(k, v) for k, v in sorted(st['comp_seen'].items())]
    L += ['', '## Nhat ky', ''] + [f'- {x}' for x in st['log']]
    for o in st.get('outputs', []):
        L += ['', f'### {o["step"]} rc {o["rc"]}' + (f': `{o["cmd"]}`' if o.get('cmd') else ''), '', '```', o['tail'].strip()[-3000:], '```']
    hl = st.get('host_log')
    if hl:
        L += ['', f'- host log: {hl.get("saved") or hl.get("path") or hl.get("error")} ({hl.get("bytes", 0)} new bytes)']
    sc = st.get('scenario')
    if sc:
        L += ['', f'## Scenario rc {sc["rc"]}', ''] + [f'- report: {r}' for r in sc['reports']] + ['', '```', sc['tail'].strip()[-4000:], '```']
    with open(p, 'w', encoding='utf-8', newline='\r\n') as f:
        f.write('\n'.join(L) + '\n')
    return p


def add_summary(st, keep=50):
    with _IO_LOCK:   # two machine threads may finish at once
        _add_summary(st, keep)


def _add_summary(st, keep):
    p = os.path.join(REPORTS, 'summary.json')
    rows = []
    if os.path.isfile(p):
        try:
            with open(p, encoding='utf-8') as f:
                rows = json.load(f)
        except ValueError:
            rows = []
    row = {k: st.get(k) for k in ('package', 'passed', 'why', 'machine', 'ended', 'report', 'test_min', 'speed', 'early', 'dead')}
    try:
        row['total_min'] = round((datetime.datetime.fromisoformat(st['ended'])
                                  - datetime.datetime.fromisoformat(st['started'])).total_seconds() / 60, 1)
    except (KeyError, TypeError, ValueError):
        row['total_min'] = None
    rows.append(row)
    os.makedirs(REPORTS, exist_ok=True)
    with open(p, 'w', encoding='utf-8') as f:
        json.dump(rows[-keep:], f, indent=1, ensure_ascii=False)


MAIN_DLL_OK = os.path.join(PIPE, 'MAIN_DLL_OK.txt')   # DX11 lists the DLL/host MD5s cleared for the main PC
MAIN_HALT = os.path.join(PIPE, 'MAIN_HALT.txt')       # written when a main run did not restore the folder
from bsptargets import MAIN_GAME as MAIN_GAME_DIR   # noqa: E402
MAIN_GATE = os.path.join(PIPE, 'MAIN_ENABLED.txt')   # the coordinator writes it when the user hands the main PC over
HEARTBEAT = os.path.join(PIPE, 'heartbeat.json')   # not in STATE: STATE/*.json = packages waiting for a machine
SELFCHECK = os.path.join(PIPE, 'selfcheck.json')
HEARTBEAT_STALE = 600  # s; a pass may sit in a game test, say() also beats


_BEAT = {'phase': '', 'progress': None, 'running': None, 'running_all': {}}
_BEAT_LOCK = __import__('threading').Lock()


def _write_beat():
    with _BEAT_LOCK:
        h = {'pid': os.getpid(), 'time': _now().isoformat(timespec='seconds'), 'phase': _BEAT['phase'][:200],
             'progress': _BEAT['progress'], 'running': _BEAT['running'], 'running_all': list(_BEAT['running_all'].values())}
        try:
            with open(HEARTBEAT + '.tmp', 'w', encoding='utf-8') as f:
                json.dump(h, f)
            os.replace(HEARTBEAT + '.tmp', HEARTBEAT)
        except OSError:
            pass


def beat(phase=''):
    """a log line / loop step: progress made"""
    _BEAT['phase'] = phase
    _BEAT['progress'] = _now().isoformat(timespec='seconds')
    _write_beat()


def start_beat_thread(every=60):
    """the watcher's process beats every <every> s even while a pass sits in a 90-minute scenario
    (08/12: dash/supervisor saw DEAD/STUCK during long runs). Progress (last log line) is kept apart."""
    import threading

    def loop():
        while True:
            time.sleep(every)
            _write_beat()
            try:
                idle_hints()
            except Exception:
                pass
            try:
                keep_awake_all()
            except Exception:
                pass
    threading.Thread(target=loop, name='beat', daemon=True).start()


_AWAKE_AT = {}


def keep_awake_all(every_s=600, minutes=40):
    """10/12 13:10 (laptop went to Modern Standby 12:34-13:09 between two specs): while the watcher runs, every open
    test machine gets its BSPAWAKE pushed forward every 10 min (40 min ahead), busy or idle. Ends ~40 min after the
    watcher stops."""
    now = time.time()
    for m in ('laptop', 'lggram'):
        if not machine_open(m) or now - _AWAKE_AT.get(m, 0) < every_s:
            continue
        _AWAKE_AT[m] = now
        q = N64PS.replace("'", "''")
        ps_auto(m, f". '{q}'; Set-N64Awake -Minutes {minutes}", timeout=120)


HINTS = os.path.join(PIPE, 'HINTS.txt')
IDLE_HINT_MIN = 3        # 09/12 13:00 coordinator: was 15
IDLE_REPEAT_S = 900      # one IDLE line per machine per 15 min
IDLE_NOTIFY = 'coordinator'   # MOD\pipeline\notify\coordinator.txt
_LAST_USED = {}      # machine -> end of its last run (watcher start counts as last use)
_HINTED = {}         # (spec, machine) -> time of last hint; one hint per hour


def idle_hints(now=None):
    """09/12: LG sat idle while 4 laptop-only specs queued. A test machine idle > IDLE_HINT_MIN while an inbox spec
    names other test machines but not it -> one line in HINTS.txt (+ return) for the spec's owner session to read.
    Advice only: the pipeline never widens a spec's machines itself."""
    now = now or _now()
    with _BEAT_LOCK:
        busy = {r['machine'] for r in _BEAT['running_all'].values()}
    out = []

    def hint(line):
        out.append(line)
        try:
            with open(HINTS, 'a', encoding='utf-8') as f:
                f.write(line + '\n')
        except OSError:
            pass
    for p in sorted(glob.glob(os.path.join(INBOX, '*.json'))):   # user 09/12: full suites run on main
        k = (os.path.basename(p), 'full')
        if k in _HINTED:
            continue
        try:
            with open(p, encoding='utf-8-sig') as f:
                s = json.load(f)
        except (OSError, ValueError):
            continue
        if is_full_suite(s) and not wants_main(s):
            _HINTED[k] = now
            hint(f'{now:%Y-%m-%d %H:%M} [{s.get("owner") or "?"}] {os.path.basename(p)} ({s.get("package")}): full '
                 f'suite on laptop/LG only - user rule 09/12: REPLACE_ALL bundles run on main (machines ["main"], '
                 f'main_ok); laptop/LG are for short component tests. It runs last there.')
    for m in MACHINES:
        if m in RETIRED or m in busy or not machine_open(m, now):
            continue
        last = _LAST_USED.setdefault(m, now)
        idle = (now - last).total_seconds() / 60
        if idle < IDLE_HINT_MIN:
            continue
        waiting = [os.path.basename(p) for p in sorted(glob.glob(os.path.join(INBOX, '*.json')))]
        km = ('_idle', m)
        if waiting and (km not in _HINTED or (now - _HINTED[km]).total_seconds() >= IDLE_REPEAT_S):
            # 09/12 13:00 coordinator ("time is money"): a test machine idle > 3 min while specs wait -> HINTS.txt and
            # the coordinator's notify file
            _HINTED[km] = now
            line = (f'{now:%Y-%m-%d %H:%M} IDLE {m} {idle:.0f} min while {len(waiting)} spec(s) wait: '
                    f'{", ".join(waiting[:6])}{" ..." if len(waiting) > 6 else ""}')
            hint(line)
            try:
                os.makedirs(NOTIFY, exist_ok=True)
                with _IO_LOCK, open(os.path.join(NOTIFY, IDLE_NOTIFY + '.txt'), 'a', encoding='utf-8') as f:
                    f.write(line + '\n')
            except OSError:
                pass
        for p in sorted(glob.glob(os.path.join(INBOX, '*.json'))):
            try:
                with open(p, encoding='utf-8-sig') as f:
                    s = json.load(f)
            except (OSError, ValueError):
                continue
            ms = [x for x in spec_machines(s) if x != 'main'] if s.get('machines') else []
            if not ms or m in ms or pinned(s):   # a reason given: no hint
                continue
            k = (os.path.basename(p), m)
            if k in _HINTED and (now - _HINTED[k]).total_seconds() < 3600:
                continue
            _HINTED[k] = now
            line = (f'{now:%Y-%m-%d %H:%M} [{s.get("owner") or "?"}] {os.path.basename(p)} ({s.get("package")}): '
                    f'{m} idle {idle:.0f} min, spec allows only {ms}. If its DLL/setup runs on {m}, add "{m}" to '
                    f'"machines" (and to the package targets).')
            out.append(line)
            try:
                with open(HINTS, 'a', encoding='utf-8') as f:
                    f.write(line + '\n')
            except OSError:
                pass
    return out


class running:
    """with running(pkg, machine, limit_min): heartbeat says what runs where since when, and its time limit"""
    def __init__(self, package, machine, limit_min):
        self.r = {'package': package, 'machine': machine, 'since': _now().isoformat(timespec='seconds'),
                  'limit_min': int(limit_min)}

    def __enter__(self):
        with _BEAT_LOCK:
            self.k = id(self)
            _BEAT['running_all'][self.k] = self.r
            _BEAT['running'] = self.r
        _write_beat()
        return self

    def __exit__(self, *a):
        with _BEAT_LOCK:
            _LAST_USED[self.r['machine']] = _now()
            _BEAT['running_all'].pop(self.k, None)
            left = list(_BEAT['running_all'].values())
            _BEAT['running'] = left[0] if left else None   # 'running' = one of them (older readers); running_all = every machine
        _write_beat()


def _read_json(p):
    try:
        with open(p, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


def heartbeat():
    """-> {'pid', 'time', 'age', 'alive', 'stale'} or None"""
    try:
        with open(HEARTBEAT, encoding='utf-8') as f:
            h = json.load(f)
        h['age'] = int((_now() - datetime.datetime.fromisoformat(h['time'])).total_seconds())
    except (OSError, ValueError, KeyError):
        return None
    h['alive'] = _pid_alive(h.get('pid') or 0)
    now = _now()
    try:
        h['progress_age'] = int((now - datetime.datetime.fromisoformat(h['progress'])).total_seconds()) if h.get('progress') else h['age']
    except ValueError:
        h['progress_age'] = h['age']
    h['overrun'] = False
    alls = h.get('running_all') or ([h['running']] if h.get('running') else [])
    for r in alls:
        try:
            r['minutes'] = int((now - datetime.datetime.fromisoformat(r['since'])).total_seconds() // 60)
            h['overrun'] = h['overrun'] or r['minutes'] > int(r.get('limit_min') or 120) + 30   # sh() kills at the limit; +30 = stuck
        except (ValueError, KeyError, TypeError):
            pass
    h['running_all'] = alls
    h['running'] = alls[0] if alls else None
    h['running_text'] = '; '.join(f'{r.get("package")} on {r.get("machine")}, {r.get("minutes", "?")} min (limit {r.get("limit_min")})'
                                  for r in alls)
    h['stale'] = (not h['alive']) or h['age'] > HEARTBEAT_STALE or h['overrun']
    return h


def write_json_error(dst, e):
    r"""failed\<spec>.txt next to the moved spec: what is wrong and where, for the session that sent it"""
    lines = [f'{os.path.basename(dst)}: NOT JSON, nothing was run.', f'error: {e}']
    ln = getattr(e, 'lineno', None)
    if ln:
        try:
            src = open(dst, encoding='utf-8-sig', errors='replace').read().splitlines()
            lines.append(f'line {ln}: {src[ln - 1]}')
            lines.append(' ' * (len(f'line {ln}: ') + max(0, (getattr(e, 'colno', 1) or 1) - 1)) + '^')
        except (OSError, IndexError):
            pass
    if 'escape' in str(e).lower():
        lines.append(r'hint: every backslash in a JSON string must be doubled: regex "PROF \\d+ steps", path "C:\\BSP\\x" '
                     r'(or forward slashes "C:/BSP/x").')
    lines.append(r'fix the spec and submit it again: py -3 MOD\tools\bsptool\bsptool.py pipeline submit <spec> (it checks the JSON first)')
    with open(os.path.splitext(dst)[0] + '.txt', 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines) + '\n')


def summary():
    """for the dash: {'inbox': n, 'waiting': [...], 'queue': [...], 'last': [...]}"""
    inbox = sorted(glob.glob(os.path.join(INBOX, '*.json')))
    waiting = [os.path.splitext(os.path.basename(x))[0] for x in glob.glob(os.path.join(STATE, '*.json'))]
    queue = [os.path.splitext(os.path.basename(x))[0] for x in glob.glob(os.path.join(MAIN_QUEUE, '*.json'))]
    last = []
    p = os.path.join(REPORTS, 'summary.json')
    if os.path.isfile(p):
        try:
            with open(p, encoding='utf-8') as f:
                last = json.load(f)[-8:][::-1]
        except ValueError:
            pass
    return {'inbox': len(inbox), 'waiting': waiting, 'queue': queue, 'last': last, 'heartbeat': heartbeat(), 'selfcheck': _read_json(SELFCHECK),
            'main': {'enabled': os.path.isfile(MAIN_GATE), 'halt': open(MAIN_HALT, encoding='utf-8').read() if os.path.isfile(MAIN_HALT) else None,
                     'dll_ok': len(main_dll_ok())}}


# ------------------------------------------------------------------ CLI
def _pid_alive(pid):
    try:
        r = subprocess.run(['tasklist', '/FI', f'PID eq {pid}', '/NH'], capture_output=True, text=True, timeout=20) \
            if os.name == 'nt' else None
        return (str(pid) in r.stdout) if r else os.path.exists(f'/proc/{pid}')
    except Exception:
        return True


def _take_runlock(say):
    """one pass at a time (watch + a manual run, two sessions ...): state\\run.lock with the pid"""
    os.makedirs(STATE, exist_ok=True)
    lk = os.path.join(STATE, 'run.lock')
    for _ in range(2):
        try:
            fd = os.open(lk, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, f'{os.getpid()} {_now().isoformat(timespec="seconds")}'.encode())
            os.close(fd)
            return lk
        except FileExistsError:
            try:
                pid = int(open(lk).read().split()[0])
            except (OSError, ValueError, IndexError):
                pid = 0
            if pid and _pid_alive(pid):
                say(f'another pipeline pass is running (pid {pid}, {lk}); skipped')
                return None
            os.remove(lk)   # stale (pass killed)
    return None


_HERE = os.path.dirname(os.path.abspath(__file__))


def _code_mtime():
    return max((os.path.getmtime(f) for f in glob.glob(os.path.join(_HERE, '*.py'))), default=0)


_CODE_AT_START = _code_mtime()


def _code_changed():
    return _code_mtime() > _CODE_AT_START


UBUNTU_AUTO = os.path.join(PIPE, 'ubuntu_auto.json')   # packages already given an Ubuntu lane spec
# package name / description words -> run_ci.sh parts that have golden tests (tools/ci/run_ubuntu_ci.ps1 -Only)
UBUNTU_MAP = (('guns', r'\bguns?\b|flak|turret'), ('collide', r'collid'), ('mmod', r'\bmmod|lodgen|cooked|meshopt'),
              ('ocean', r'ocean'), ('msl', r'\bmsl\b|smartweapon'), ('luasys', r'luasys|\blua_b4'),
              ('harness', r'shipphys|hydro|harness'), ('classdb', r'classdb'))


def ubuntu_parts_for(s):
    """run_ci.sh parts whose sources a package touches (from its name + manifest description); [] = none known"""
    txt = str(s.get('package') or '')
    try:
        txt += ' ' + str(I.load_manifest(s['package']).get('description') or '')
    except Exception:
        pass
    return [p for p, rx in UBUNTU_MAP if re.search(rx, txt, re.I)]


def auto_ubuntu_specs(say=print):
    """09/12 13:30 coordinator: every new package whose sources have a golden test gets an offline Ubuntu lane spec
    (<pkg>_ubuntu.json, offline_ok) once. Specs already offline / with "ubuntu" / "auto_ubuntu": false are skipped."""
    first = not os.path.exists(UBUNTU_AUTO)   # first run: only note what is queued now (new packages = from here on)
    done = _read_json(UBUNTU_AUTO) or {}
    made = []
    for p in sorted(glob.glob(os.path.join(INBOX, '*.json'))):
        try:
            with open(p, encoding='utf-8-sig') as f:
                s = json.load(f)
        except (OSError, ValueError):
            continue
        pkg = s.get('package')
        if (not pkg or pkg in done or s.get('offline_ok') or s.get('ubuntu') or s.get('auto_ubuntu') is False
                or str(s.get('owner') or '').startswith('bsptool-auto')):
            continue
        parts = ubuntu_parts_for(s)
        done[pkg] = parts
        if not parts or first:
            continue
        out = os.path.join(INBOX, f'{pkg.lower()}_ubuntu.json')
        if not os.path.exists(out):
            with open(out, 'w', encoding='utf-8') as f:
                json.dump({'package': pkg, 'owner': 'bsptool-auto', 'offline_ok': True, 'ubuntu': parts,
                           'ubuntu_via': 'pctest', 'priority': 1,
                           '_note': f'auto 09/12: golden tests of {", ".join(parts)} for {pkg} (from {os.path.basename(p)})'},
                          f, indent=1)
            made.append(os.path.basename(out))
    if made or not os.path.exists(UBUNTU_AUTO):
        with open(UBUNTU_AUTO, 'w', encoding='utf-8') as f:
            json.dump(done, f, indent=1)
    if made:
        say('ubuntu lane: ' + ', '.join(made))
    return made


def run_pass(dry_run=False, say=print):
    lk = None if dry_run else _take_runlock(say)
    if not dry_run and not lk:
        return {}
    try:
        if not dry_run:
            try:
                auto_ubuntu_specs(say)
            except Exception as e:
                say(f'ubuntu lane: {e!r}')
        return _run_pass(dry_run, say)
    finally:
        if lk and os.path.exists(lk):
            os.remove(lk)


def spec_priority(p):
    """"priority": n in the spec (default 0; higher first). Unreadable -> 0 (the pass reports the JSON error)."""
    try:
        with open(p, encoding='utf-8-sig') as f:
            return int(json.load(f).get('priority') or 0)
    except (OSError, ValueError, TypeError, AttributeError):
        return 0


def is_full_suite(s):
    """a full REPLACE_ALL / SHADOW_ALL bundle (user 09/12: these run on main, the typical-use machine). 09/12 14:25
    coordinator: a component package that only borrows the shadow_all.ps1 script (COMP_B10, B11R_B17_LAP,
    LUA_B4_BIS_SW) and a behaviour baseline run (-WriteBaseline / base_*.json) are not full suites."""
    pk = str(s.get('package') or '').upper()
    args = [str(a).lower() for a in (s.get('scenario') or {}).get('args') or []]
    base = '-writebaseline' in args or os.path.basename(s.get('_path') or '').lower().startswith('base_')
    return pk.startswith(('REPLACE_ALL', 'SHADOW_ALL')) and not base and not s.get('component')


def wants_main(s):
    return 'main' in (s.get('machines') or []) or bool(s.get('main_ok'))


def spec_group(s, gate_open):
    """order inside one priority (user 09/12): main open -> full suites for main first; laptop/LG take component
    specs before full suites; a full suite meant for laptop/LG only comes last"""
    full = is_full_suite(s)
    if full and not wants_main(s):
        return 2
    if full:
        return 0 if gate_open else 1
    return 1 if gate_open else 0


def spec_rank(p, gate_open):
    try:
        with open(p, encoding='utf-8-sig') as f:
            s = json.load(f)
        pri, grp = int(s.get('priority') or 0), spec_group(s, gate_open)
        if re.search(r'PARITY|SOAK', str(s.get('package') or ''), re.I):   # 10/12 coordinator: progress runs first
            pri += 5
        mins = spec_minutes(s)
        short = 0 if mins is not None and mins <= 5 else 1   # 10/12 fast lane (11/12: None no longer TypeError -> priority lost): a <=5 min spec goes before long ones of equal priority
    except (OSError, ValueError, TypeError, AttributeError):
        pri, grp, short = 0, 1, 1
    return -pri, short, grp, os.path.getmtime(p)


def _next_spec(tried):
    """highest priority first, then spec_group, then oldest; rescanned before every spec so a priority spec submitted
    mid-pass is next"""
    left = [p for p in glob.glob(os.path.join(INBOX, '*.json')) if p not in tried]
    if not left:
        return None
    gate = os.path.isfile(MAIN_GATE)
    return min(left, key=lambda p: spec_rank(p, gate))


# priority of the highest spec still waiting for a machine in this pass: lower ones do not take laptop/LG meanwhile
_MACHINE_HOLD = {'pri': None, 'who': '', 'machines': set(), 'path': '', 'at': 0}
HOLD_MAX_S = 900   # a hold older than this drops (the priority spec had its chance)
RESCAN_S = 60   # a free worker rescans the inbox this often while another one is testing


def _run_pass(dry_run, say):
    if not glob.glob(os.path.join(INBOX, '*.json')):
        say(f'inbox empty ({INBOX})')
    res = {}
    _MACHINE_HOLD.update(pri=None, who='', machines=set())
    tried = set()
    pick = threading.Lock()
    stop = []

    def one(p):
        try:
            s = load_spec(p)
        except ValueError as e:
            say(f'{os.path.basename(p)}: bad json: {e}')
            os.makedirs(os.path.join(INBOX, 'failed'), exist_ok=True)
            dst = os.path.join(INBOX, 'failed', f'{_now():%Y%m%d_%H%M}_' + os.path.basename(p))
            shutil.move(p, dst)
            write_json_error(dst, e)
            res[p] = 'failed'
            return
        try:
            res[p] = process(s, dry_run, say)
            pri = int(s.get('priority') or 0)
            if res[p] == 'waiting' and pri > 0 and (_MACHINE_HOLD['pri'] is None or pri > _MACHINE_HOLD['pri']):
                try:
                    held = set(machines_for(s, I.load_manifest(s['package'])))
                except Exception:
                    held = set(MACHINES)
                # 09/12: a main-only spec holds nothing (empty set used to mean "hold all" -> 2 h stall)
                held.discard('main')
                if held:
                    _MACHINE_HOLD.update(pri=pri, who=s.get('package'), machines=held, path=p, at=time.time())
        except Exception as e:   # one bad spec must not stop the others, nor be retried (rebuilt) every pass
            say(f'{os.path.basename(p)}: error: {e!r}')
            if dry_run:
                res[p] = 'error'
                return
            st = load_state(s.get('package') or 'x') or {'package': s.get('package'), 'log': [], 'spec': os.path.basename(p)}
            st.setdefault('log', []).append(f'{_now():%H:%M:%S} error: {e!r}')
            try:
                res[p] = finish(s, st, False, [f'pipeline error: {e!r}'], False, say)
            except Exception as e2:
                say(f'{os.path.basename(p)}: could not close it: {e2!r}')
                res[p] = 'error'

    busy = [0]

    def worker():
        while not stop:
            _drop_my_claims()
            with pick:
                # code changed: stop only when no other worker is mid-spec, else this machine would sit idle until the
                # longest run ends (09/12: LG idle while laptop ran 80 min); the watch loop exits at the end of the pass
                if _code_changed() and busy[0] == 0:
                    say('bsptool code changed: pass stopped between specs, watcher exits for the supervisor to restart it')
                    stop.append(1)
                    return
                with _BATCH_LOCK:
                    p = _next_spec(tried | _ACTIVE)   # 09/12: specs taken into another worker's batch are skipped
                    if p:
                        _ACTIVE.add(p)
                if p:
                    tried.add(p)
                    busy[0] += 1
                else:
                    # 09/12 coordinator: main idle 10:36-11:10 - B5 main had been tried ("waiting") early in the pass
                    # and the free workers had ended. While another worker still runs a test, a free one rescans
                    # every RESCAN_S: new specs, and 'waiting' ones again (a gate / an idle time may have opened)
                    if dry_run or busy[0] == 0:
                        return
            if not p:
                end = time.time() + RESCAN_S
                while time.time() < end and not stop and busy[0]:
                    time.sleep(0.2)
                if busy[0] and not stop:   # others still testing after the full wait: retry; else the pass ends
                    with pick:
                        tried.difference_update({q for q in tried if res.get(q) == 'waiting'})
                continue
            try:
                if os.path.exists(p):   # else taken out of the inbox during the pass
                    one(p)
            finally:
                with _BATCH_LOCK:
                    _ACTIVE.discard(p)
                with pick:
                    busy[0] -= 1

    # +1 = offline lane (09/12): a worker in a build / offline / Ubuntu step no longer leaves a game machine unused
    # 12/12 auto-test (coordinator): one worker per KNOWN machine + main + offline, not per machine open at pass start:
    # LG/laptop released mid-pass (MACHINE_OFF removed 01:32) got no worker until the next pass (laptop idle 01:32-01:55)
    n = 1 if dry_run else len(MACHINES) + 2
    ts = [threading.Thread(target=worker, name=f'spec{i}', daemon=True) for i in range(n)]
    for t in ts:
        t.start()
    for t in ts:
        t.join()
    return res


def cmd_submit(a):
    s = load_spec(a.spec)
    problems = check_spec(s)
    if problems:
        print('refused:\n  ' + '\n  '.join(problems))
        return 1
    os.makedirs(INBOX, exist_ok=True)
    dst = os.path.join(INBOX, s['package'].lower() + '.json')
    if os.path.exists(dst) and os.path.samefile(a.spec, dst):   # spec edited in place in the inbox
        print(f'already in the inbox (checked, left as is): {dst}')
        return 0
    if os.path.exists(dst) and not a.replace:
        print(f'already in the inbox: {dst} (--replace)')
        return 1
    if os.path.samefile(os.path.dirname(os.path.abspath(a.spec)), INBOX):   # other name in the inbox: rename, no duplicate
        os.replace(a.spec, dst)
        print(f'queued (renamed in the inbox): {dst}')
        return 0
    shutil.copyfile(a.spec, dst)
    print(f'queued: {dst}')
    return 0


def cmd_run(a):
    fix_user_env()
    res = run_pass(a.dry_run)
    return 1 if any(v in ('failed', 'error') for v in res.values()) and not a.dry_run else 0


def cmd_watch(a):
    print(f'pipeline watch: inbox {INBOX}, every {a.interval} s (Ctrl+C stops)')
    os.makedirs(REPORTS, exist_ok=True)
    logp = os.path.join(REPORTS, f'watch_{_now():%Y%m%d}.log')

    def say(t):
        line = f'{_now():%H:%M:%S} {t}'
        beat(t)
        print(line, flush=True)
        with open(logp, 'a', encoding='utf-8') as f:
            f.write(line + '\n')
    start_beat_thread(60)
    fixed = fix_user_env()
    if fixed:
        say(f'environment was missing {", ".join(fixed)} (detached start); filled from the user shell folders')
    quiet = False
    chk, chk_at = None, 0.0
    try:
        while True:
            beat('idle')
            if _code_changed():
                say('bsptool code changed: watcher exits (rc 3) so the supervisor restarts it with the new code')
                return 3
            if not chk or not chk['ok'] and time.time() - chk_at > 600 or time.time() - chk_at > 3600:
                chk, chk_at = selfcheck(), time.time()
                chk['time'] = _now().isoformat(timespec='seconds')
                with open(SELFCHECK, 'w', encoding='utf-8') as f:
                    json.dump(chk, f, indent=1)
                if not chk['ok']:
                    say(f'SELFCHECK FAILED ({chk["python"]}): {"; ".join(chk["missing"]) or chk["detail"]} '
                        f'-> inbox NOT processed (offline tests would fail falsely); retry in 10 min')
            try:
                review_day(say)   # 10/12: once a day after 21:00
            except Exception as e:   # noqa: BLE001 - a review must never stop the watcher
                say(f'review_day: {e!r}')
            if not chk['ok']:
                pass
            elif glob.glob(os.path.join(INBOX, '*.json')):
                run_pass(False, say)
                quiet = False
                if _code_changed():   # 09/12 14:20: exit now, not after the interval sleep (2.5 min idle per deploy)
                    continue
            elif not quiet:
                say('inbox empty, waiting')
                quiet = True
            time.sleep(a.interval)
    except KeyboardInterrupt:
        return 0


def batch_key(name):
    """09/12 (minimal step of "one game launch for several specs"): specs whose packages put the same binaries
    (DLL, host, worker exe: md5) and the same ini lines on the machine could share one launch. -> key or None"""
    try:
        m = I.load_manifest(name)
    except Exception:
        return None
    bins = sorted((f['dst'].lower(), (f.get('md5_pinned') or f.get('md5') or '').upper()[:8]) for f in m.get('files') or []
                  if f['dst'].lower().endswith(('.dll', '.exe')))
    ini = sorted((e.get('section', '').lower(), e.get('key', '').lower(), str(e.get('value'))) for e in m.get('ini') or [])
    other = [f for f in m.get('files') or [] if not f['dst'].lower().endswith(('.dll', '.exe', '.pdb'))]
    if other:   # scripts/models change the game itself: no sharing
        return None
    # 09/12 coordinator: key = binaries only; the ini lines are compared in ini_fits() (a partner whose ini lines
    # are all in the lead's package rides on the lead's install)
    return json.dumps([bins])


def batch_ini(name):
    try:
        m = I.load_manifest(name)
    except Exception:
        return None
    return {(e.get('file', '').lower(), e.get('section', '').lower(), e.get('key', '').lower()): str(e.get('value'))
            for e in m.get('ini') or []}


def ini_fits(lead, partner):
    """partner can share lead's install: every ini line of partner is in lead's package with the same value
    (lead installs, partner's checks see its own settings; a conflicting or missing line = own run)"""
    a, b = batch_ini(lead), batch_ini(partner)
    return a is not None and b is not None and all(a.get(k) == v for k, v in b.items())


def batch_groups():
    """inbox specs waiting for a machine that could share one launch: [[pkg, ...], ...] (2+ each)"""
    g = {}
    for p in glob.glob(os.path.join(INBOX, '*.json')):
        try:
            sp = load_spec(p)
        except Exception:
            continue
        if sp.get('offline_only') or (sp.get('change') or '').lower() == 'offline':
            continue
        k = batch_key(sp.get('package') or '')
        if k:
            g.setdefault(k, []).append(sp['package'])
    return [sorted(v) for v in g.values() if len(v) > 1]


def cmd_status(a):
    s = summary()
    hb = s['heartbeat']
    print('watcher: ' + ('no heartbeat' if not hb else
                         f'{"DEAD/STUCK" if hb["stale"] else "alive"} pid {hb.get("pid")}, beat {hb["age"]} s ago; '
                         + (f'running {hb["running_text"]}{" OVERRUN" if hb.get("overrun") else ""}'
                            if hb.get('running') else f'last: {hb.get("phase", "")[:80]} ({hb.get("progress_age")} s ago)')))
    for grp in batch_groups():
        print('could share one game launch (same DLL/host/ini): ' + ', '.join(grp))
    mn = s.get('main') or {}
    print('main machine target: ' + (f'HALTED: {mn["halt"].splitlines()[0]}' if mn.get('halt') else
                                     f'{"open" if mn.get("enabled") else "closed"}, {mn.get("dll_ok", 0)} DLL MD5(s) cleared by DX11'))
    sc = s.get('selfcheck')
    if sc:
        print(f'selfcheck {sc.get("time")}: ' + ('OK' if sc.get('ok') else 'FAILED (inbox paused): '
                                                + '; '.join(sc.get('missing') or []) + (sc.get('detail') or '')))
    print(f'inbox: {s["inbox"]} spec(s); waiting for a machine: {", ".join(s["waiting"]) or "-"}; '
          f'main queue (DX11): {", ".join(s["queue"]) or "-"}')
    for r in s['last']:
        print(f'  {r.get("ended")}  {r.get("package"):20s} {"PASSED" if r.get("passed") else "FAILED"}  {r.get("machine") or "-"}  '
              f'{"; ".join(r.get("why") or [])[:120]}')
    return 0


def register(sub):
    p = sub.add_parser('pipeline', help='CI/CD: inbox spec -> build -> offline tests -> freeze -> laptop/LG test -> main queue')
    ps = p.add_subparsers(dest='pcmd', required=True)
    s = ps.add_parser('submit', help='check a spec and copy it into MOD\\pipeline\\inbox')
    s.add_argument('spec')
    s.add_argument('--replace', action='store_true')
    s.set_defaults(fn=cmd_submit)
    r = ps.add_parser('run', help='one pass over the inbox')
    r.add_argument('--once', action='store_true', help='default; kept for clarity')
    r.add_argument('--dry-run', action='store_true', help='check the specs and print the plan, run nothing')
    r.set_defaults(fn=cmd_run)
    w = ps.add_parser('watch', help='run passes until stopped')
    w.add_argument('--interval', type=int, default=15)   # 10/12: 60 -> 15 s, a new spec starts sooner
    w.set_defaults(fn=cmd_watch)
    ps.add_parser('status', help='inbox, waiting specs, main queue, last results').set_defaults(fn=cmd_status)
