"""kit.py - what web.py, bundle.py and release.py share: configuration, hidden child processes, hashes, state files, text checks.

Paths, hosts and names of this PC stand in local.json.release in the main checkout (not in git; see config.example.json)."""
import contextlib, hashlib, html, json, os, re, shutil, subprocess, sys, time
HERE = os.path.dirname(os.path.abspath(__file__)).replace('\\', '/')
REPO = os.path.dirname(os.path.dirname(HERE))
HIDDEN = 0x08000000 | 0x00004000 if os.name == 'nt' else 0          # CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS: no console window on the owner's PC
EXE = 'Battlestations Pacific x64.exe'
for _s in (sys.stdout, sys.stderr):
    with contextlib.suppress(AttributeError): _s.reconfigure(encoding='utf-8', errors='replace')


class Refused(Exception):
    """a check said no: nothing was changed"""


def refuse(text): raise Refused(text)


def main_checkout():
    r = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=REPO, capture_output=True, text=True, creationflags=HIDDEN)
    return os.path.dirname(r.stdout.strip()) if r.returncode == 0 else REPO


_cfg = None
def cfg(key=None):
    global _cfg
    if _cfg is None:
        f = os.environ.get('BSP_RELEASE_CONFIG') or main_checkout() + '/local.json.release'
        if not os.path.exists(f): refuse('no configuration %s (see tools/release/config.example.json)' % f)
        _cfg = json.load(open(f, encoding='utf-8'))
    if key is None: return _cfg
    if key not in _cfg: refuse('the configuration has no "%s"' % key)
    return _cfg[key]


def build_env():
    """environment of player.py and pack_player.py (23.12): BSP_GAME_EXE, and BSP_DLSS_SDK from the environment, else "dlss_sdk" of
    local.json.release, else "dlss_sdk" of local.json of the main checkout. It was the environment only: a build agent started without it
    made an exe with DLSS code that pack_player.py then refused, after the whole player build."""
    e = {'BSP_GAME_EXE': cfg('game_exe')}
    d = os.environ.get('BSP_DLSS_SDK') or cfg().get('dlss_sdk')
    if not d:
        f = main_checkout() + '/local.json'
        with contextlib.suppress(OSError, ValueError): d = json.load(open(f, encoding='utf-8')).get('dlss_sdk')
    if d: e['BSP_DLSS_SDK'] = d.replace('\\', '/').rstrip('/')
    return e


def dlss_problem(e):
    """'' or why the configured DLSS SDK cannot be used (the files renderer/build.py and pack_player.py read)"""
    d = e.get('BSP_DLSS_SDK')
    if not d: return ''
    miss = [f for f in ('include/nvsdk_ngx.h', 'lib/Windows_x86_64/x64/nvsdk_ngx_s.lib', 'lib/Windows_x86_64/rel/nvngx_dlss.dll') if not os.path.exists(d + '/' + f)]
    return 'the DLSS SDK %s has no %s' % (d, ', '.join(miss)) if miss else ''


def run(cmd, **kw):
    """hidden child, text output; never raises for an exit code"""
    kw.setdefault('stdin', subprocess.DEVNULL)
    e = dict(os.environ, PYTHONIOENCODING='utf-8'); e.update(kw.pop('env', None) or {})
    if 'stdout' not in kw: kw.update(stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return subprocess.run(cmd, env=e, text=True, encoding='utf-8', errors='replace', creationflags=HIDDEN, **kw)


def py(script, *a, **kw): return run([sys.executable, '-B', script, *a], **kw)


def bash():
    """Git's bash, never the one of WSL that System32 holds"""
    g = shutil.which('git')
    for d in (os.path.dirname(os.path.dirname(g or '')), os.path.dirname(os.path.dirname(os.path.dirname(g or '')))):
        if os.path.exists(d + '/bin/bash.exe'): return d + '/bin/bash.exe'
    refuse('no bash of Git for Windows found')


def git(*a, cwd=None, env=None, ok=False):
    r = subprocess.run(['git', *a], cwd=cwd or cfg('tree'), capture_output=True, text=True, encoding='utf-8', errors='replace', stdin=subprocess.DEVNULL,
                       env=dict(os.environ, **(env or {})), creationflags=HIDDEN)
    if r.returncode and not ok: refuse('git %s: %s' % (' '.join(a[:3]), (r.stderr or r.stdout).strip()[-300:]))
    return r if ok else r.stdout.strip()


def digest(path, kind='sha256'):
    h = hashlib.new(kind)
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def files(folder):
    """{relative path with '/': full path}"""
    out = {}
    for d, _, fs in os.walk(folder):
        for f in fs: p = os.path.join(d, f); out[os.path.relpath(p, folder).replace('\\', '/')] = p
    return out


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path + '.new', 'w', encoding='utf-8', newline='\n') as f: f.write(text)
    os.replace(path + '.new', path)


class State(dict):
    """one json file under <tree>/out/release; saved after every step, so a stopped command goes on where it was"""
    def __init__(s, name, dry=False):
        super().__init__(); s.path = cfg('tree') + '/out/release/' + name + '.json'; s.dry = dry
        if os.path.exists(s.path): s.update(json.load(open(s.path, encoding='utf-8')))

    def save(s):
        if not s.dry: write(s.path, json.dumps(s, ensure_ascii=False, indent=1))


def owner_away():
    """True only when playing.py says exactly 1 = no game of the owner runs"""
    r = py(cfg('playing')); return r.returncode == 1, (r.stdout or '').strip()


def need_owner_away():
    ok, t = owner_away()
    if not ok: refuse('the game runs on the main PC, or it cannot be told: nothing is installed. %s' % t[:200])


def installed():
    g = cfg('game'); return open(g + '/bin/build.txt').read().strip(), digest(g + '/' + EXE)


def stamp(): return time.strftime('%d/%m/%Y %H:%M')


def status(text):
    """one line for the other agents; a log that cannot be written never stops the work"""
    with contextlib.suppress(OSError): open(cfg('status'), 'a', encoding='utf-8').write('  [%s] %s\n' % (time.strftime('%H:%M'), text))


# ---------------------------------------------------------------- texts that others can read
GENERAL = [(r'\b\d{1,3}(\.\d{1,3}){3}\b', 'an address'), (r'(?<![A-Za-z])[A-Za-z]:[\\/](?!/)', 'a path of this PC'), (r'(?<!\\)\\\\[A-Za-z0-9]', 'a network path'),
           (r'\bUsers[\\/]', 'a path of this PC'), (r'/home/[a-z]', 'a home folder'), (r'[\w.-]@[\w-]', 'an account or mail address'), (r'(?i)\bprivate\b', 'the word PRIVATE'),
           (r'BEGIN [A-Z ]*KEY', 'a key'), (r'\b(sk-[A-Za-z0-9-]{20}|hf_[A-Za-z0-9]{20}|ghp_[A-Za-z0-9]{20}|tcli_\w{6})', 'a key')]


def private_rules(): return GENERAL + [(x, 'a private name') for x in cfg('private')]


def private_hits(text, rules=None):
    """[(what, where)]; the hit itself is cut short, so a log does not spread it"""
    t = html.unescape(text); out = []
    for rx, what in rules or private_rules():
        for m in re.finditer(rx, t): out.append((what, t[max(0, m.start() - 25):m.end() + 12].replace('\n', ' ')))
    return out


_VN = re.compile('[ăâđêôơưàáảãạằắẳẵặầấẩẫậèéẻẽẹềếểễệìíỉĩịòóỏõọồốổỗộờớởỡợùúủũụừứửữựỳýỷỹỵ]', re.I)


def check_text(text):
    """a text for the page: Vietnamese, whole, nothing private"""
    t = text.strip()
    if not t: refuse('the text is empty')
    if '\ufffd' in t or re.search('á[»º]|Ã[\u00a0-\u00bf]|Ä[\u2018\u0090\u0091]|Æ[°¡]', t): refuse('the text was broken by a wrong code page: ' + t[:80])
    if re.search(r'[^\W\d_]\?[^\W\d_]', t): refuse('a "?" inside a word: Vietnamese letters were lost: ' + t[:80])
    if len(t.split()) >= 4 and not _VN.search(t): refuse('the page is Vietnamese; this text has no Vietnamese letter: ' + t[:80])
    if re.search(r'[;,(:]$', t): refuse('the text ends in "%s": it looks cut: %s' % (t[-1], t[-60:]))
    h = private_hits(t)
    if h: refuse('%s must not be on the page: ...%s' % h[0])
    return t
