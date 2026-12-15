"""bspx farm on Linux: runs the unchanged MOD/tools/farm/farm.py with plain OpenSSH (`ssh`, `scp` from PATH).

farm.py was written for Windows: it calls %SystemRoot%\\System32\\OpenSSH\\ssh.exe and passes creationflags. This shim runs
it in a child python (bspx starts it through core.run, so --mem-gb, --priority and the log apply) with three changes:
  * ...\\ssh.exe / scp.exe -> ssh / scp from PATH, creationflags dropped;
  * on the queue host itself (big: ~/bsp_ci/farm has ctl.py and farmd.py) "ssh big CMD" becomes a local `bash -c CMD` in
    the home folder, so no ssh to itself is needed. farm.py and the farm programs are then taken from ~/bsp_ci/farm through
    links, so farm.py's update() sees the same programs and never restarts farmd;
  * farm.py's update() replaces the farm programs on big and restarts farmd when this copy differs. From Linux that is
    refused (exit 3) unless BSPX_FARM_PUSH=1: a stale copy on some Ubuntu host must not replace the live queue.
Nothing here reads or prints a host address; they stay in farm.json / ~/.ssh/config.
"""
import json
import os
import runpy
import shutil
import subprocess
import sys
import tempfile

PARTS = ('agent.py', 'farmd.py', 'ctl.py', 'hosts.json', 'shares.json')
LOCAL_ALIAS = 'bspx-local-queue'


def queue_dir():
    d = os.path.expanduser('~/bsp_ci/farm')
    return d if os.path.isfile(os.path.join(d, 'ctl.py')) and os.path.isfile(os.path.join(d, 'farmd.py')) else None


def find_farm(mod_farm):
    """-> (folder with farm.py to run, local) ; local = this host runs the queue"""
    env = os.environ.get('BSPX_FARM_DIR')
    cands = [env] if env else []
    cands += [mod_farm, os.path.expanduser('~/bsp_mod/tools/farm'), os.path.expanduser('~/bsp_ci/farm')]
    farm_py = next((os.path.join(c, 'farm.py') for c in cands if c and os.path.isfile(os.path.join(c, 'farm.py'))), None)
    q = queue_dir()
    if os.environ.get('BSPX_FARM_REMOTE') != '1' and q:
        return farm_py, True
    return farm_py, False


def make_local(farm_py):
    """a folder with farm.py (copied) + the live farm programs of ~/bsp_ci/farm (linked) + farm.json naming the local queue"""
    q = queue_dir()
    t = tempfile.mkdtemp(prefix='bspx_farm_')
    shutil.copy2(farm_py, os.path.join(t, 'farm.py'))
    for p in PARTS:
        os.symlink(os.path.join(q, p), os.path.join(t, p))
    with open(os.path.join(t, 'farm.json'), 'w') as h:
        json.dump({'big': LOCAL_ALIAS}, h)
    memo = os.path.join(os.path.dirname(os.path.abspath(farm_py)), 'memo')     # the --memo cache lives beside the real farm.py
    os.makedirs(memo, exist_ok=True)
    os.symlink(memo, os.path.join(t, 'memo'))
    return t


def _patch():
    real_run, real_popen = subprocess.run, subprocess.Popen
    push = os.environ.get('BSPX_FARM_PUSH') == '1'

    def fix(args, kw):
        kw.pop('creationflags', None)
        if isinstance(args, (list, tuple)) and args:
            args = list(args)
            b = os.path.basename(str(args[0]).replace('\\', '/')).lower()
            if b in ('ssh.exe', 'scp.exe'):
                args[0] = b[:-4]
            if args[0] == 'ssh':
                remote = args[-1] if len(args) > 1 else ''
                if 'pkill' in remote and 'farmd.py' in remote and not push:
                    sys.stderr.write('bspx farm: the farm programs of this copy differ from those on the queue host; refusing to\n'
                                     'replace them and restart farmd from Linux (set BSPX_FARM_PUSH=1 if that is really wanted)\n')
                    raise SystemExit(3)
                if LOCAL_ALIAS in args:
                    args = ['bash', '-c', 'cd ~ && ' + remote]
            elif args[0] == 'scp' and any(str(x).startswith(LOCAL_ALIAS + ':') for x in args):
                dst = os.path.expanduser('~/' + str(args[-1]).split(':', 1)[1])
                srcs = [x for x in args[1:-1] if not str(x).startswith('-') and x not in ('BatchMode=yes',)]
                args = ['cp', '-p', *srcs, dst]
        return args, kw

    def run(args, *a, **kw):
        args, kw = fix(args, kw)
        return real_run(args, *a, **kw)

    class Popen(real_popen):
        def __init__(self, args, *a, **kw):
            args, kw = fix(args, kw)
            super().__init__(args, *a, **kw)

    subprocess.run = run
    subprocess.Popen = Popen
    os.environ.setdefault('SystemRoot', '/')


def shim(argv):
    """child entry: argv = [farm.py, local(0/1), farm args...]"""
    farm_py, local, rest = argv[0], argv[1] == '1', argv[2:]
    tmp = None
    if local:
        tmp = make_local(farm_py)
        farm_py = os.path.join(tmp, 'farm.py')
    _patch()
    sys.argv = [farm_py] + rest
    try:
        runpy.run_path(farm_py, run_name='__main__')
        return 0
    except SystemExit as e:
        return e.code if isinstance(e.code, int) else (0 if e.code is None else (print(e.code, file=sys.stderr) or 1))
    finally:
        if tmp:
            shutil.rmtree(tmp, ignore_errors=True)       # only the temporary links and the copied farm.py
