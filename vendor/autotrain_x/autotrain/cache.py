# cache.py - compiler runs whose result is kept by content: source, flags and every header that was read (asked from the compiler itself).
# The same text compiled the same way is never compiled again, whatever git did to the file dates. System headers count through the folder of the compiler version.
import hashlib, json, os, re, shutil, subprocess, threading, time
from common import CACHE, HIDDEN, IDLE, run_lock

SLOWEST = 1800                                                              # seconds for one file, on a full PC at idle priority
LIMIT = 6 << 30                                                             # bytes; the oldest results go first
os.makedirs(CACHE + '/note', exist_ok=True)
os.makedirs(CACHE + '/file', exist_ok=True)
_hashes, _lock = {}, threading.Lock()
STATS = {'reused': 0, 'compiled': 0, 'failed': 0, 'seconds': 0.0, 'waited': 0.0}                # waited = for a compiler slot, all workers together
TIMES = []                                                                  # (seconds, name) of what was really compiled


class Result:
    def __init__(self, code, out=b'', err=b''):
        self.returncode, self.stdout, self.stderr = code, out, err


def digest(path):
    """content hash, remembered while size and date stay"""
    try:
        s = os.stat(path)
    except OSError:
        return None
    key = os.path.normcase(os.path.abspath(path))
    old = _hashes.get(key)
    if old and old[0] == (s.st_size, s.st_mtime_ns):
        return old[1]
    with open(path, 'rb') as f:
        h = hashlib.sha1(f.read()).hexdigest()
    _hashes[key] = ((s.st_size, s.st_mtime_ns), h)
    return h


def forget():
    _hashes.clear()


def _system(path):
    return '\\program files' in path.lower()


def _look(key):
    """the kept result whose headers are all still the same"""
    try:
        with open(CACHE + '/note/' + key + '.json') as f:
            notes = json.load(f)
    except (OSError, ValueError):
        return None
    for n in notes:
        if all(digest(p) == h for p, h in n['reads'].items()) and os.path.exists(CACHE + '/file/' + n['file']):
            os.utime(CACHE + '/file/' + n['file'])
            return n
    return None


def _keep(key, reads, data):
    name = hashlib.sha1(data).hexdigest()
    target = CACHE + '/file/' + name
    if not os.path.exists(target):
        tmp = '%s.%d' % (target, threading.get_ident())
        with open(tmp, 'wb') as f:
            f.write(data)
        os.replace(tmp, target)
    with _lock:
        path = CACHE + '/note/' + key + '.json'
        try:
            with open(path) as f:
                notes = json.load(f)
        except (OSError, ValueError):
            notes = []
        notes = [{'reads': reads, 'file': name}] + [n for n in notes if n['reads'] != reads][:7]
        with open(path + '.tmp', 'w') as f:
            json.dump(notes, f)
        os.replace(path + '.tmp', path)


def deliver(data, target):
    """written only when the content differs, so that programs that look at dates do nothing for nothing"""
    try:
        with open(target, 'rb') as f:
            if f.read() == data:
                return
    except OSError:
        pass
    os.makedirs(os.path.dirname(os.path.abspath(target)), exist_ok=True)
    with open(target + '.new', 'wb') as f:
        f.write(data)
    os.replace(target + '.new', target)


def compile(command, cwd, env, extra_reads=()):
    """command as for cl.exe / ml64.exe with /Fo, or cl.exe /E (then the text is the result). Returns Result"""
    text_only = '/E' in command
    out = next((c[3:] for c in command if c[:3] == '/Fo'), None)
    source = next(c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/')
    at = lambda p: p if os.path.isabs(p) else os.path.join(cwd, p)
    key = hashlib.sha1('\0'.join([c for c in command if c[:3] not in ('/Fo', '/Fp')] + [digest(at(source)) or '-'] + [digest(p) or '-' for p in extra_reads]).encode()).hexdigest()
    hit = _look(key)
    if hit:
        STATS['reused'] += 1
        with open(CACHE + '/file/' + hit['file'], 'rb') as f:
            data = f.read()
        if text_only:
            return Result(0, data)
        deliver(data, at(out))
        return Result(0)
    cl = command[0].lower().endswith('cl.exe')
    note = CACHE + '/note/%s.%d.reads' % (key, threading.get_ident())
    real = command[:1] + (['/sourceDependencies', note] if cl and not text_only else []) + command[1:]
    asked = time.time()
    with run_lock.cl():
        t = time.time()
        with _lock:
            STATS['waited'] += t - asked
        try:
            r = subprocess.run(real, cwd=cwd, env=env, stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN | IDLE, timeout=SLOWEST)
        except subprocess.TimeoutExpired:                                    # our own compiler, ended by subprocess: one file kept cl busy for 97 minutes once
            r = Result(1, b'error: the compiler needed more than %d s' % SLOWEST)
        t = time.time() - t
    with _lock:
        STATS['seconds'] += t
        STATS['failed' if r.returncode else 'compiled'] += 1
        TIMES.append((round(t, 1), os.path.basename(source) + (' /E' if text_only else '')))
    if r.returncode:
        return Result(r.returncode, r.stdout, r.stderr)
    if text_only:
        names = {m.replace('\\\\', '\\') for m in re.findall(r'^#line \d+ "([^"]+)"', r.stdout.decode('latin1'), re.M)}
        data = r.stdout
    else:
        names = set()
        if cl:
            with open(note, encoding='utf-8') as f:
                names = set(json.load(f)['Data']['Includes'])
            os.remove(note)
        with open(at(out), 'rb') as f:
            data = f.read()
    reads = {os.path.abspath(at(n)): None for n in names if not _system(n)}
    _keep(key, {p: digest(p) for p in reads}, data)
    return Result(0, r.stdout, r.stderr)


def trim():
    files = sorted((os.stat(CACHE + '/file/' + n).st_mtime, os.path.getsize(CACHE + '/file/' + n), n) for n in os.listdir(CACHE + '/file'))
    size = sum(f[1] for f in files)
    while files and size > LIMIT:
        _, n, name = files.pop(0)
        os.remove(CACHE + '/file/' + name)
        size -= n


def copy_if_changed(source, target):
    if digest(source) != digest(target):
        os.makedirs(os.path.dirname(target), exist_ok=True)
        shutil.copy2(source, target + '.new')
        os.replace(target + '.new', target)
