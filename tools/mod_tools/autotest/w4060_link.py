"""14/12: transport patch for win4060 (import it after bsppipeline's folder is on sys.path). In this process only:
every temporary file on win4060 goes to D:\\test\\_xfer (the stock JumpTarget uses the user's home folder there; only D:\\test may be used),
relay files on the jump host go to /tmp/bsp_relay_w4060 and are removed after each copy."""
import base64, os, subprocess, sys, tempfile, time, uuid
sys.path.insert(0, r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool')
import bsptargets as T, bspsync
X = 'D:\\test\\_xfer'; XF = 'D:/test/_xfer'; R = '/tmp/bsp_relay_w4060'
J = T.JumpTarget; _ready = []

def _scp(a, b):
    r = subprocess.run(['scp', '-q', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=10', a, b], capture_output=True, stdin=subprocess.DEVNULL)
    return r.returncode, r.stderr.decode('utf-8', 'replace')

def _mk(self):
    if not _ready:
        rc, out = self._jump(f"mkdir -p {R}; ssh -n -o BatchMode=yes {self.alias} 'powershell -NoProfile -Command \"New-Item -ItemType Directory -Force {X} | Out-Null\"'", 90)
        if rc: raise RuntimeError('win4060: ' + out[-300:])
        _ready.append(1)

def up(self, local, name):
    _mk(self); t = f'{R}/{uuid.uuid4().hex[:10]}'
    rc, err = _scp(local, f'{self.jump}:{t}')
    if rc: return rc, err
    return self._jump(f'scp -q -o BatchMode=yes {t} {self.alias}:{XF}/{name}; rc=$?; rm -f {t}; exit $rc')

def down(self, name, local):
    _mk(self); t = f'{R}/{uuid.uuid4().hex[:10]}'; src = name.replace('\\', '/') if ':' in name else f'{XF}/{name}'
    rc, out = self._jump(f"scp -q -o BatchMode=yes '{self.alias}:{src}' {t}", 1800)
    if rc:
        self._jump(f'rm -f {t}', 60); return rc, out
    r = _scp(f'{self.jump}:{t}', local); self._jump(f'rm -f {t}', 60); return r

def run(self, cmd, timeout):
    cmd = cmd.replace('-File bsptool_cmd_', f'-File {X}\\bsptool_cmd_'); assert "'" not in cmd
    return self._jump(f"ssh -n -o BatchMode=yes {self.alias} '{cmd}'", timeout)[1]

_rem = J._remote
J._scp_up, J._scp_down, J._ssh_run = up, down, run
J._remote = lambda self, body: _rem(self, body.replace('$HOME', f"'{X}'"))

def fetch_dumps(machine, dest, since_ts, out_dir, say=print):
    t = T.make_target(machine); t.call_timeout = 120; d = dest.rstrip('\\') + '\\' + bspsync.DUMP_DIR; got = []
    for l in t._remote(f"$d = {T._q(d)}; if (Test-Path $d) {{ Get-ChildItem $d -File -Filter *.dmp | ? {{ ($_.LastWriteTimeUtc - [DateTime]'1970-01-01').TotalSeconds -ge {int(since_ts) - 5} }} | % {{ 'D|' + $_.Name }} }}\n'@@OK'"):
        if l.startswith('D|'):
            os.makedirs(out_dir, exist_ok=True); p = os.path.join(out_dir, l[2:]); rc, err = t._scp_down(d + '\\' + l[2:], p)
            got.append(p) if rc == 0 else say(f'dump {l[2:]} not copied: {err[-200:]}')
    return got
bspsync.fetch_dumps = fetch_dumps
EXCLUDE = ['profiles', 'unlocked.json', 'killcount.json', '_auto', 'crash_unhandled.txt', 'hook_calls.tsv']
DEST = 'D:\\test\\hybrid_game'; SRC = r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game_srcw'
