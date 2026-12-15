# gate.py [MISSION ...] [play=60,300] [switches=FILE] [package=1] - does this build play? Rounds: every mission 60 s game time, then every mission 300 s, double speed, hidden, the renderer draws,
# an empty folder for saves, at most three at once. A round that is not clean ends the gate.
# PASS = the mission was played to the end, no STOP, the game left through its own exit with code 0, and nothing changed in the folders of the installed game ("guard" in local.json).
import concurrent.futures as F, hashlib, os, re, subprocess, sys, threading, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/tools/build')
from locks import SET, held_by_us, playing
keys = dict(a.split('=', 1) for a in sys.argv[1:] if '=' in a); MISSIONS = [a for a in sys.argv[1:] if '=' not in a] or ['IJN01', 'IJN15', 'IJN30', 'USN15', 'USN20']
def changed(since):                                                          # files and folders in the installed game that were made or written since then
    top = SET['game'].replace('\\', '/'); out, todo = [], list(SET.get('guard', [SET['game']]))
    while todo:
        d = todo.pop()
        try: E = list(os.scandir(d))
        except OSError: continue
        for e in E:
            if d == top and e.name.lower() in ('user', 'logs', 'bin', 'boot.ini'): continue   # what the installed game writes while somebody plays
            try: s = e.stat(); is_dir = e.is_dir(follow_symlinks=False)
            except OSError: continue
            if is_dir: todo.append(e.path)
            if (s.st_ctime if is_dir else max(s.st_ctime, s.st_mtime)) > since: out.append(e.path)
    return out
def once(mission, play):
    name = 'gate_' + mission; log = ROOT + '/out/run/%s/log.txt' % name
    if os.path.exists(log): os.remove(log)
    cmd = [sys.executable, '-B', ROOT + '/tools/run.py', name, 'mission=' + mission, 'play=' + play, 'speed=2', 'clean=1', 'picture=1', 'end=2', 'limit=1800']
    r = subprocess.run(cmd + [n + '=' + keys[n] for n in ('switches', 'package') if n in keys], capture_output=True, creationflags=0x08000000)
    t = open(log, errors='replace').read() if os.path.exists(log) else ''
    result = re.search(r'MISSION RESULT.*', t); stop = re.search(r'STOP:.*', t); ok = bool(result) and not stop and 'MISSION real exit' in t and r.returncode == 0
    return ok, '%s %s %ss | %s%s' % ('PASS' if ok else 'FAIL', mission, play, result[0][:260] if result else 'no result; ' + (r.stdout + r.stderr).decode('mbcs', 'replace')[-200:], ' | ' + stop[0][:200] if stop else '')
def main():
    if playing(): sys.exit('somebody plays: no gate')
    since = time.time(); good = True; print('program', hashlib.sha256(open(ROOT + ('/out/package/BSP64/bin/boot.exe' if keys.get('package') == '1' else '/out/bin/bsp64.exe'), 'rb').read()).hexdigest()[:12], flush=True)
    with held_by_us('few'), F.ThreadPoolExecutor(3) as p:
        for play in keys.get('play', '60,300').split(','):
            for ok, line in p.map(lambda m: once(m, play), MISSIONS): print(line, flush=True); good &= ok
            if not good: break
    c = changed(since)
    if c: good = False; print('CHANGED in the installed game:', *c[:20], sep='\n   ')
    print('GATE PASS' if good else 'GATE FAIL'); sys.exit(not good)
if __name__ == '__main__': main()
