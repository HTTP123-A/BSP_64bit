"""Run source checks while the player compiles. Only the main thread writes the log."""
import concurrent.futures as futures
import ctypes
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import time
import traceback


def default_width(reserved):
    cores = os.cpu_count() or 1
    if os.name == 'nt':
        def sample():
            idle, kernel, user = (ctypes.c_ulonglong() for _ in range(3))
            if not ctypes.windll.kernel32.GetSystemTimes(*(ctypes.byref(t) for t in (idle, kernel, user))):
                return 0, 0
            return idle.value, kernel.value + user.value
        i, t = sample()
        time.sleep(.1)
        idle, total = sample()
        if total > t:
            cores = round(cores * (idle - i) / (total - t))
    # Keep two low-priority checks moving when the compiler occupies every core.
    return min(os.cpu_count() or 1, max(2, min(3, cores - reserved)))


def inputs(name, command, root):
    own = root / 'src/x64/clean/own'
    if name in ('host_locals', 'guest_field_addr') and not os.getenv('BSP_WT'):
        return [own, root / ('tools/checks/' + name + '_known.txt')]
    if name == 'abi' and '--strict' in command and not os.getenv('SCAN_COMPILED'):
        return [own, root / 'src/game', root / 'src/shared', Path('C:/BSP/BSP_Source/out/wrap'),
                root / 'tools/faultsim/abi', root / 'src/x64/tests/gunbot/host_layout_scan.py']
    if name == 'owned_fields':
        # Resolve the actual exe, tables and disassembler in the check's import environment.
        probe = subprocess.run([sys.executable, '-B', '-c',
            "import sys,json; sys.path.insert(0,'tools/checks'); import owned_fields; print(json.dumps(owned_fields.inputs()))"],
            cwd=root, capture_output=True)
        if not probe.returncode:
            paths = json.loads(probe.stdout)
            if all(p and os.path.isabs(p) and os.path.isfile(p) for p in paths):
                return list(map(Path, paths))


def key(name, command, root):
    paths = inputs(name, command, root)
    if not paths:
        return None
    digest = hashlib.sha256(json.dumps([sys.executable, '-B', *command, sys.version, str(sys.flags)]).encode())

    def add(path):
        digest.update(os.fsencode(path) + b'\0')
        with path.open('rb') as f:
            digest.update(hashlib.file_digest(f, 'sha256').digest())

    def fail(error):
        raise error

    for path in [Path(__file__), Path(sys.executable), Path(command[0]), *paths]:
        if path.is_dir():
            for folder, dirs, files in os.walk(path, onerror=fail):
                # Both own scans exclude these generated trees.
                if name in ('guest_field_addr', 'host_locals') and Path(folder) == path:
                    dirs[:] = [d for d in dirs if not d.startswith(('generated_', 'lanec_'))]
                dirs.sort()
                for file in sorted(files):
                    if name in ('guest_field_addr', 'host_locals') and not file.endswith(('.cpp', '.h')):
                        continue
                    add(Path(folder, file))
        else:
            try:
                add(path)
            except FileNotFoundError:
                digest.update(os.fsencode(path) + b'\0missing')
    return digest.hexdigest()


WARN_ONLY = set()   # player.py --changed: bookkeeping checks whose failure is logged as WARN and does not stop the build (22.12)


def accepted(name, code, text=''):
    return (code == 0 or name in WARN_ONLY or code == 2 and name in ('msl_rule_drift', 'hud_group_dots', 'binoc_view', 'kept_effects')
            or name == 'mission_scripts' and code == 1 and 'mission_counts:' in text and 'Traceback (' not in text)


class Batch:
    def __init__(self, jobs, width, root, out, log, flags=0, fresh=False):
        self.jobs, self.width, self.log = jobs, width, log
        self.root, self.out = Path(root), Path(out)
        self.flags, self.fresh = flags, fresh
        self.stop = threading.Event()
        self.env = os.environ.copy()

    def checkpoint(self):
        if self.stop.is_set():
            raise SystemExit('player: stopped after check failure')

    def __enter__(self):
        self.pool = futures.ThreadPoolExecutor(self.width)
        # Start long jobs first. Report in declaration order.
        priority = ['native64_unit', 'ocean_ps_check', 'abi', 'retired_ranges', 'names', 'owner_high']
        ordered = sorted(self.jobs, key=lambda j: priority.index(j[0]) if j[0] in priority else len(priority))
        self.pending = {n: self.pool.submit(self.run, n, cmd) for n, cmd in ordered}
        return self

    def run(self, name, command):
        if self.stop.is_set():
            return None
        start = time.monotonic()
        try:
            code, text = self.execute(name, command)
        except BaseException:
            code, text = -1, traceback.format_exc()
        if not accepted(name, code, text):
            self.stop.set()
        return code, text, time.monotonic() - start

    def execute(self, name, command):
        stamp = self.out / ('check-' + name + '.sha256')
        before = key(name, command, self.root)
        if before and not self.fresh and stamp.is_file() and stamp.read_bytes() == before.encode():
            return 0, 'cache hit'
        if before:
            stamp.unlink(missing_ok=True)
        # Give native plants one extra compiler when the pool has a spare slot.
        workers = 2 if self.width == 2 or self.width == 3 and name == 'native64_unit' else 1
        env = dict(self.env, BSP_CHECK_JOBS=str(workers))
        r = subprocess.run([sys.executable, '-B', *command], cwd=self.root, env=env,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=self.flags)
        if before and not r.returncode and before == key(name, command, self.root):
            with tempfile.NamedTemporaryFile(dir=self.out, delete=False) as tmp:
                tmp.write(before.encode())
            os.replace(tmp.name, stamp)
        return r.returncode, r.stdout.decode('mbcs' if os.name == 'nt' else 'utf8', 'replace').rstrip()

    def __exit__(self, kind, error, tb):
        if kind:
            self.stop.set()
        self.pool.shutdown(wait=True)
        failed = []
        for name, _ in self.jobs:
            result = self.pending[name].result()
            if result is None:
                continue
            code, text, elapsed = result
            if not accepted(name, code, text):
                failed.append(name)
            prefix = 'WARN ' if code and accepted(name, code, text) else ''
            self.log('%s%s code %d (%.2f s)\n%s' % (prefix, name, code, elapsed, text))
        if failed:
            message = 'FAILED checks: ' + ', '.join(failed)
            self.log(message)
            raise SystemExit(message)
