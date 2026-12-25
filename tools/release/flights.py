"""flights.py - hidden flights on the test machines for bundle.py and release.py. It drives tools/win4060 (w4060_run.sh, w4060_sync.sh, the lock); it does not replace them.

What it adds: the machine's game data are made equal to the main PC before the flight, the lock is held over sync and flight together, and after the flight the machine
is asked what it REALLY ran: package, exe, data folder, data manifest, mission, settings. A flight of something else is never a PASS."""
import hashlib, os, re, shutil, sys, tempfile, threading, time
import kit
sys.path.append(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'win4060')); import pkg_key
from kit import cfg, refuse
OLD = '2001-01-01'


def tools():
    for d in cfg('flight_tools'):
        if os.path.exists(d + '/machines/win4060.env'): return d
    refuse('no flight tools with machines/*.env: ' + ', '.join(cfg('flight_tools')))


def machines(): return sorted((f[:-4] for f in os.listdir(tools() + '/machines') if f.endswith('.env')), key=lambda n: n != 'win4060')


def main_manifest(dry=False):
    """md5 of the list of all data files of the installed game, the number w4060_sync.sh and w4060_run.sh compare"""
    d = cfg('tree') + '/out/lenovo_sync'; out = d + '/main_manifest.tsv'
    if dry:
        out = tempfile.mkdtemp() + '/main_manifest.tsv'
        if os.path.exists(d + '/main_manifest.tsv.cache'): shutil.copy(d + '/main_manifest.tsv.cache', out + '.cache')
    r = kit.py(d + '/manifest.py', cfg('game'), out)
    if r.returncode: refuse('manifest.py failed: ' + r.stdout[-300:])
    return kit.digest(out, 'md5')


class Machine:
    def __init__(s, name):
        s.name = name; s.tok = None; s.e = {}
        for l in open('%s/machines/%s.env' % (tools(), name), encoding='utf-8'):
            m = re.match(r"(\w+)=('[^']*'|\S+)", l)
            if m: s.e[m[1]] = m[2].strip("'")
        s.root = s.e['M_ROOT']; s.share = s.e.get('M_SHARE') or s.root     # review4: win4060_2 keeps no packages and game data of its own (M_SHARE), its runs lie in its root
        s.env = {'W4060_MACHINE': name, 'G': cfg('tree'), 'W4060_HR_ARGS': ''}     # settings left over in the caller's shell must not reach a flight

    def ps(s, text):
        r = kit.run([kit.bash(), '-c', 'cd "$KIT_TOOLS" && . ./machine.sh && mload && Wr "$KIT_PS"'], env=dict(s.env, KIT_TOOLS=tools(), KIT_PS=text)); return (r.stdout or '').replace('\r', '').strip()

    def put(s, local, name):
        r = kit.run([kit.bash(), '-c', 'cd "$KIT_TOOLS" && . ./machine.sh && mload && PUT "$KIT_L" "$M_RF/$KIT_R"'], env=dict(s.env, KIT_TOOLS=tools(), KIT_L=local, KIT_R=name))
        if r.returncode: refuse('[%s] copy of %s failed: %s' % (s.name, name, r.stdout[-200:]))

    def _lock(s, *a): return kit.run([sys.executable, '-B', tools() + '/win4060_lock.py', *a], env=s.env, stdout=-1, stderr=-1)

    def lock(s, owner, wait=3600):
        r = s._lock('acquire', owner, '--wait', str(wait)); t = (r.stdout or '').strip().split('\n')[-1]
        if r.returncode == 2: refuse('[%s] the lock tool REFUSED (not a busy machine): %s' % (s.name, (r.stderr or r.stdout or '').strip()[-300:]))   # review4 item 13: was read as busy, waited 3600 s
        if r.returncode or not t: return False
        s.tok = t; s.env.update({s.e.get('M_TOKVAR', 'W4060_LOCK_TOKEN'): t, 'W4060_LOCK_TOKEN': t}); return True

    def beat(s): s._lock('refresh', s.tok)

    def unlock(s):
        if s.tok: s._lock('release', s.tok); s.tok = None

    def busy(s): return re.sub(r', token \w+| on \w+', '', s._lock('status').stdout.strip())
    def alive(s):
        """23.12 (B20.8b: the Lenovo was off the network; its thread took the lock and hung 26 min in sync while the other machines waited): one bounded
        round trip before the lock; a machine that does not answer in 45 s gets no flight this time"""
        try: r = kit.run([kit.bash(), '-c', 'cd "$KIT_TOOLS" && . ./machine.sh && mload && Wr "echo alive"'], env=dict(s.env, KIT_TOOLS=tools()), timeout=45)
        except Exception: return False
        return 'alive' in (r.stdout or '')

    def gate(s):
        """23.12 the main PC as a flight machine (machines/main.env M_GATE=1): (go, line). main_gate.py says no while the owner plays or a product build runs;
        a gated machine whose tools lack main_gate.py gets no flight (fail safe). Machines without M_GATE always go."""
        if s.e.get('M_GATE') != '1': return True, ''
        g = tools() + '/main_gate.py'
        if not os.path.exists(g): return False, '[%s] no %s: no flight on a gated machine' % (s.name, g)
        r = kit.run([sys.executable, '-B', g, s.name], env=s.env, stdout=-1, stderr=-1); t = ((r.stdout or '') + (r.stderr or '')).strip()
        return r.returncode == 0, '[%s] %s' % (s.name, t.splitlines()[-1] if t else 'main_gate.py exit %d' % r.returncode)

    def manifest(s): return manifest_of(s.ps("Get-Content '%s\\game\\_sync_manifest.txt' -EA 0" % s.share))

    def sync(s, want, say):
        have = s.manifest()
        if have == want: return
        say('[%s] game data %s, main PC %s: sync' % (s.name, have[:8] or 'none', want[:8]))
        r = kit.run([kit.bash(), tools() + '/w4060_sync.sh'], env=s.env); have = s.manifest()
        if have != want: refuse(   # 22.12: the manifest is written last, after the verify; a non-zero exit of the remote shell with the right manifest (B20.3: 2 false refusals) is not a failed sync
            '[%s] sync failed, data %s, wanted %s: %s' % (s.name, have[:8], want[:8], r.stdout[-300:]))

    def prepare(s, pkg):
        """package on the machine, the files of user\\ marked as read long ago (so that a read shows)"""
        rp = '%s\\pkg_%s' % (s.share, pkg_id(pkg))
        if 'True' not in s.ps("Test-Path '%s\\BSP64\\%s'" % (rp, kit.EXE)):
            t = tempfile.mkdtemp().replace('\\', '/'); n = 'p_%s.tar' % pkg_id(pkg)
            if kit.run([kit.bash(), '-c', 'cd "$1" && tar --force-local -cf "$2" BSP64', 'x', pkg, t + '/' + n]).returncode: refuse('tar failed for ' + pkg)
            s.put(t + '/' + n, n); os.remove(t + '/' + n)
            if 'unpacked' not in s.ps("New-Item -ItemType Directory -Force '%s' | Out-Null; tar -xf '%s\\%s' -C '%s'; Remove-Item '%s\\%s'; 'unpacked'" % (rp, s.root, n, rp, s.root, n)): refuse('[%s] package not unpacked' % s.name)
        r = s.ps("$n=0; Get-ChildItem '%s\\BSP64\\user' -Recurse -File -EA 0 | %% { $_.LastAccessTime = [datetime]'%s'; $n++ }; \"aged $n\"" % (rp, OLD))
        if 'aged' not in r: refuse('[%s] cannot set the access times: %s' % (s.name, r[-200:]))

    def ran(s, run):
        """facts of the run folder on the machine: exe, settings, access time and md5 of the overlay files (the times first: hashing reads the files)"""
        b = '%s\\runs\\%s\\BSP64' % (s.root, run)
        q = ("$b='@B'; $r=(Get-Item \"$b\\user\").FullName.Length+1; $f=@(Get-ChildItem \"$b\\user\" -Recurse -File | ? { $_.FullName.Substring($r) -notmatch '^(user_folders|xlive)' }); $t=@($f | % { $_.LastAccessTime.Year }); "
             "for($i=0;$i -lt $f.Count;$i++){ 'F|'+$f[$i].FullName.Substring($r).Replace('\\','/')+'|'+$t[$i]+'|'+(Get-FileHash -Algorithm MD5 -LiteralPath $f[$i].FullName).Hash.ToLower() }; "
             "'EXE|'+(Get-FileHash -Algorithm SHA256 \"$b\\@E\").Hash.ToLower(); 'BUILD|'+(Get-Content \"$b\\bin\\build.txt\"); "
             "foreach($n in 'boot.ini','bin\\test\\test.ini') { Get-Content \"$b\\$n\" -EA 0 | % { 'I|'+$_ } }; Get-Content \"$b\\..\\d3d9.ini\" -EA 0 | % { 'I|'+$_ }").replace('@B', b).replace('@E', kit.EXE)
        o = {'files': {}, 'ini': set(), 'exe': '', 'build': ''}
        for l in s.ps(q).split('\n'):
            p = l.strip().split('|')
            if p[0] == 'F' and len(p) == 4: o['files'][p[1].lower()] = (int(p[2]) > 2001, p[3])
            elif p[0] == 'EXE': o['exe'] = p[1]
            elif p[0] == 'BUILD': o['build'] = p[1].strip()
            elif p[0] == 'I': o['ini'].add(l.strip()[2:].strip())
        return o


def manifest_of(text):
    """the md5 of the machine's data manifest in the remote shell's answer. 22.12 (B20.51 menu_mouse refused on equal data): PowerShell's progress
    stream through ssh glued '#< CLIXML' onto the end of the hash line, so the line never equalled the main PC's md5"""
    m = re.search(r'(?<![0-9a-fA-F])[0-9a-fA-F]{32}(?![0-9a-fA-F])', text or '')
    return m[0].lower() if m else ''


def pkg_id(pkg):
    """as w4060_run.sh names the package on the machine (tools/win4060/pkg_key.py, one rule for both)"""
    try: return pkg_key.key(pkg)
    except OSError as e: refuse('no package key for %s: %s' % (pkg, e))


def make_package(base, overlays, label):
    """<tree>/out/package_test/LABEL_<content>: package BASE with the overlay folders in user\\; made once for each content, never written over"""
    F = {}
    for o in overlays:
        for rel, p in kit.files(o).items():
            if rel.lower() in F and kit.digest(F[rel.lower()][1]) != kit.digest(p):
                # a flight's test script may extend the data version: it must start with that version's bytes (so it is built on the current data)
                if not open(p, 'rb').read().startswith(open(F[rel.lower()][1], 'rb').read().rstrip()): refuse('two overlays hold different versions of ' + rel)
            F[rel.lower()] = (rel, p)
    text = open(base + '/SHA256.txt').read().rstrip('\n') + '\n' + ''.join('%s *user/%s\n' % (kit.digest(p), rel) for _, (rel, p) in sorted(F.items()))
    d = '%s/out/package_test/%s_%s' % (cfg('tree'), label, hashlib.sha256(text.encode()).hexdigest()[:8])
    if os.path.exists(d + '/SHA256.txt'): verify_package(d); return d
    if os.path.exists(d): os.replace(d, d + '.part_' + time.strftime('%H%M%S'))
    shutil.copytree(base + '/BSP64', d + '/BSP64')
    for rel, p in F.values(): q = d + '/BSP64/user/' + rel; os.makedirs(os.path.dirname(q), exist_ok=True); shutil.copy2(p, q)
    with open(d + '/SHA256.txt.new', 'w', encoding='utf-8', newline='\n') as f: f.write(text)
    os.replace(d + '/SHA256.txt.new', d + '/SHA256.txt'); verify_package(d); return d


def verify_package(pkg):
    n = 0
    for l in open(pkg + '/SHA256.txt', encoding='utf-8').read().split('\n'):
        if not l.strip(): continue
        h, f = l[:64], l[64:].strip().lstrip('*'); n += 1; p = pkg + '/BSP64/' + f
        if not os.path.exists(p): refuse('package %s lacks %s' % (pkg, f))
        if kit.digest(p) != h: refuse('package %s is damaged or was changed: %s' % (pkg, f))
    if not n: refuse('empty SHA256.txt in ' + pkg)


def check_steps(steps):
    """an argument cut by the shell at ';' loses its tail without a word"""
    if steps and not re.search(r'(?:^|;)(?:until:MISSION RESULT:\d+|end)$', steps.strip()):
        refuse('--steps must end with "until:MISSION RESULT:SECONDS" or "end"; this one ends in "%s". It was probably cut at a ";": put the whole text in quotes' % steps[-40:])


def settings(pairs, what):
    """['a=1', 'b=2']: one setting each time; joined here, so no ';' passes through the shell"""
    for p in pairs or []:
        if not re.fullmatch(r"[\w.]+=[^';]+", p): refuse('%s takes one name=value each time (give it again for the next one), no ";" and no quotes: "%s"' % (what, p))
    return ';'.join(pairs or [])


def judge(want, got):
    """(verdict, reasons). want: pkg exe build data mission play ini overlay{rel: md5}; got: verdict and hidden_run text, ran(), the manifests before and after. Pure: the tests feed it."""
    bad = []; m = re.search(r'run \S+ pkg (\S+) data (\S+) mission (\S+) play (\S+)', got['hidden'])
    if not m: return 'INCONCLUSIVE', ['no hidden_run.txt: the flight did not run']
    if not m[1].endswith('pkg_' + want['pkg']): bad.append('WRONG PACKAGE flown: %s, wanted pkg_%s' % (m[1].split('\\')[-1], want['pkg']))
    if got['exe'] != want['exe']: bad.append('WRONG EXE flown: %s (%s), wanted %s (%s)' % (got['exe'][:12] or 'unknown', got['build'], want['exe'][:12], want['build']))
    if m[2].split('\\')[-1] != 'game': bad.append('data folder %s is not the synced one' % m[2])
    if (m[3], m[4]) != (want['mission'], str(want['play'])): bad.append('mission %s play %s, wanted %s %s' % (m[3], m[4], want['mission'], want['play']))
    for k in ('before', 'after'):
        if got[k] != want['data']: bad.append('WRONG DATA %s the flight: manifest %s, main PC %s' % (k, got[k][:8] or 'none', want['data'][:8]))
    lost = [x for x in want.get('ini', []) if x not in got['ini']]
    if lost: bad.append('settings did not arrive (cut argument?): ' + ', '.join(lost))
    for rel, h in want.get('overlay', {}).items():
        g = got['files'].get(rel.lower())
        if not g: bad.append('overlay file was not in the flight: ' + rel)
        elif g[1] != h: bad.append('overlay file flown is another version: ' + rel)
    if bad: return 'INCONCLUSIVE', bad
    v = got['verdict'].lstrip('\ufeff').split(' ', 1)[0]
    return (v if v in ('PASS', 'FAIL') else 'INCONCLUSIVE'), []


def fly(mc, f, say):
    """one flight under mc's lock. f: name pkg mission play steps limit extra d3d9 testini overlay grade data. Returns the record for the state file."""
    hr = ''.join(" -%s '%s'" % (n, f[k]) for k, n in (('extra', 'Extra'), ('d3d9', 'D3d9Extra'), ('testini', 'TestIni')) if f.get(k))
    mc.beat(); before = mc.manifest(); verify_package(f['pkg']); mc.prepare(f['pkg'])
    exe = kit.digest(f['pkg'] + '/BSP64/' + kit.EXE); build = open(f['pkg'] + '/BSP64/bin/build.txt').read().strip()
    o = '%s/out/w4060/%s' % (cfg('tree'), f['name'])
    if os.path.exists(o): os.replace(o, o + '.old_' + time.strftime('%d%H%M%S'))                     # an old result must not stand in for a flight that did not run
    kit.run([kit.bash(), tools() + '/w4060_run.sh', f['name'], f['pkg'], f['mission'], str(f['play']), f.get('steps', ''), str(f.get('limit', 900))], env=dict(mc.env, W4060_HR_ARGS=hr.strip()))
    rd = lambda n: open(o + '/' + n, encoding='utf-8-sig', errors='replace').read() if os.path.exists(o + '/' + n) else ''
    got = dict(mc.ran(f['name']), verdict=rd('VERDICT.txt'), hidden=rd('hidden_run.txt'), before=before, after=mc.manifest())
    want = {'pkg': pkg_id(f['pkg']), 'exe': exe, 'build': build, 'data': f['data'], 'mission': f['mission'], 'play': f['play'], 'overlay': f.get('overlay', {}),
            'ini': [x for k in ('extra', 'd3d9', 'testini') for x in f.get(k, '').split(';') if x]}
    v, why = judge(want, got); g = ''
    if v == 'PASS' and f.get('grade'): v, g = f['grade'](o)
    elif not why and v != 'PASS': why = [got['verdict'].strip()[:200] or 'no verdict, see ssh_out.txt']
    line = '%s [%s] %s | build %s exe %s | data %s | %s' % (v, mc.name, f['name'], build, exe[:12], f['data'][:8], '; '.join(why[:4]) or g or 'mission played')
    say(line); kit.status(line)
    return {'verdict': v, 'machine': mc.name, 'name': f['name'], 'build': build, 'exe': exe, 'data': f['data'], 'line': line, 'time': kit.stamp(),
            'used': sorted(k for k, (u, _) in got['files'].items() if u), 'seen': {k: h for k, (_, h) in got['files'].items()}}


def fly_all(flights, data, owner, done, only=None, wait=3600):
    """the flights shared over the machines: each machine takes the next one; an INCONCLUSIVE flight gets one more try. done(flight, record) after each."""
    queue, lk, out, err = list(flights), threading.Lock(), [], []
    say = lambda t: print('%s %s' % (time.strftime('%H:%M:%S'), t), flush=True)

    def work(name):
        mc = Machine(name)
        go, why = mc.gate()                # 23.12 main PC: before the lock (owner playing / product build = no flight on it this time)
        if not go: say(why + ': no flight on it this time'); return
        if not mc.alive(): say('[%s] does not answer: no flight on it this time' % name); return
        try:
            t0 = time.time()
            while not mc.lock(owner, 300):   # 22/12 sshd flood: was 30 s (a new lock call + new waiter every 30 s); polls inside back off to 2 min
                if not queue: return
                if time.time() - t0 > wait: err.append('[%s] busy for %d s' % (name, wait)); return
            if not queue: return
            mc.sync(data, say)
            while True:
                go, why = mc.gate()        # and before every flight: the flights left stay for the other machines
                if not go: say(why + ': it stops taking flights'); return
                with lk:
                    if not queue: return
                    f = queue.pop(0)
                say('[%s] flies %s' % (name, f['name']))
                try: r = fly(mc, dict(f, data=data), say)
                except Exception: queue.append(f); raise
                with lk:
                    if r['verdict'] == 'INCONCLUSIVE' and not f.get('again'): queue.append(dict(f, again=1)); continue
                    out.append(r); done(f, r)
        except Exception as e: err.append('[%s] %s: %s' % (name, type(e).__name__, e)); say(err[-1])
        finally: mc.unlock()
    T = [threading.Thread(target=work, args=(n,)) for n in ([only] if only else machines())]
    for t in T: t.start()
    for t in T: t.join()
    if queue: refuse('%d flights were not flown (%s): %s' % (len(queue), ', '.join(f['name'] for f in queue), '; '.join(err)))
    return out
