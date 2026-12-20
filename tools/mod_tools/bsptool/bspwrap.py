"""bsptool front-ends for tools that stay where they are (their owners keep them):
  mmod <cmd> ...      MOD\\migrate\\mmod\\mmodtool.exe (dump | roundtrip | json | zones | check | copy)
  zones <file.mmod>   = mmod zones
  gltf <in.mmod> <out.gltf|glb> [--lod N] [--no-skin] [--textures DIR]   Codex mmod2gltf.py (4/4 pytest)
  lap status | run "<ps>" | send <local> <remote> [--session S] | sync-log [N]   MOD\\native\\test\\laptop\\lap.ps1
Arguments after the command are passed through unchanged."""
import argparse
import os
import subprocess
import sys

from bsptext import MOD

MMODTOOL = os.path.join(MOD, 'migrate', 'mmod', 'mmodtool.exe')
GLTF = os.path.join(MOD, 'agents', 'codex', 'mmod_gltf', 'mmod2gltf.py')
LAP = os.path.join(MOD, 'native', 'test', 'laptop', 'lap.ps1')


def _need(path):
    if not os.path.isfile(path):
        raise FileNotFoundError(f'not found: {path}')
    return path


def _q(s):
    return "'" + s.replace("'", "''") + "'"


def _lap(body):
    """Dot-source lap.ps1 and run body (local PowerShell)."""
    return subprocess.call(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command',
                            f". {_q(_need(LAP))}; {body}"])


def cmd_mmod(a):
    return subprocess.call([_need(MMODTOOL), *a.args])


def cmd_zones(a):
    return subprocess.call([_need(MMODTOOL), 'zones', *a.args])


def cmd_gltf(a):
    return subprocess.call([sys.executable, _need(GLTF), *a.args])


def cmd_lap(a):
    if a.lcmd == 'status':
        return _lap("Invoke-Lap \"if (Get-Process | ? { `$_.ProcessName -match 'battlestation' }) { 'game: RUNNING' } else { 'game: closed' }; "
                    "if (Test-Path 'D:\\BSP_test\\GAME_LOCK.txt') { 'lock: ' + (Get-Content 'D:\\BSP_test\\GAME_LOCK.txt' -Raw) } else { 'lock: free' }; "
                    "'--- SYNC_LOG (last 5)'; Get-Content 'D:\\BSP_test\\SYNC_LOG.txt' -Tail 5\"")
    if a.lcmd == 'run':
        return _lap(f"Invoke-Lap {_q(a.ps)}")
    if a.lcmd == 'send':
        return _lap(f"Send-LapFile {_q(os.path.abspath(a.local))} {_q(a.remote)} -Session {_q(a.session)}")
    if a.lcmd == 'sync-log':
        return _lap(f"Invoke-Lap \"Get-Content 'D:\\BSP_test\\SYNC_LOG.txt' -Tail {int(a.n)}\"")
    return 2


def register(sub):
    def passthru(name, fn, hlp):
        s = sub.add_parser(name, help=hlp, add_help=False)
        s.add_argument('args', nargs=argparse.REMAINDER)
        s.set_defaults(fn=fn)

    passthru('mmod', cmd_mmod, 'mmodtool.exe (dump/roundtrip/json/zones/check/copy)')
    passthru('zones', cmd_zones, 'mmodtool zones <file.mmod>')
    passthru('gltf', cmd_gltf, 'Codex mmod2gltf.py <in.mmod> <out.gltf|glb> [--lod N] [--no-skin] [--textures DIR]')
    l = sub.add_parser('lap', help='test laptop through lap.ps1')
    ls = l.add_subparsers(dest='lcmd', required=True)
    ls.add_parser('status', help='game running? lock? last SYNC_LOG lines')
    r = ls.add_parser('run', help='run PowerShell on the laptop (Invoke-Lap)'); r.add_argument('ps')
    s = ls.add_parser('send', help='copy ONE file to the laptop + SYNC_LOG line (Send-LapFile)')
    s.add_argument('local'); s.add_argument('remote'); s.add_argument('--session', default='bsptool')
    g = ls.add_parser('sync-log', help='last lines of D:\\BSP_test\\SYNC_LOG.txt'); g.add_argument('n', nargs='?', default=20)
    l.set_defaults(fn=cmd_lap)
