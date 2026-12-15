# run.py NAME [key=value ...] - one run of the program from out/bin in its own folder out/run/NAME, without window, sound or input. Log: out/run/NAME/log.txt
#   python -B tools/run.py test mission=IJN11 play=60
#   keys: mission=IJN11,IJN31 play=60 (seconds of game time each) limit=560 (seconds for the whole run) ...: boot/paths.txt of the program, see src/runtime/boot/main.cpp
#   shot_every=N a picture every N frames; dump=... as in boot/paths.txt; window=1 a real window with sound (only when somebody wants to watch)
#   picture=1 the Direct3D 11 renderer draws (hidden) and saves pictures; clean=1 empty folder for saves; switches=FILE which of our functions run; default config/replace.ini = the newest common build
# The game folder is only read: "game" in local.json. "shaders" there: the folder with shaders_sm5 and shaders_bin made from the game's files. Never runs while the owner plays.
import contextlib, ctypes, os, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/tools/build')
from locks import SET, game_slot, playing, screen
def prepare(name, k):
    R = os.path.join(ROOT, 'out', 'run', name); package = k.pop('package', '0') == '1'; B = os.path.join(ROOT, 'out', *(['package', 'BSP64', 'bin'] if package else ['bin'])); picture = k.pop('picture', '0') == '1'; switches = k.pop('switches', B + '/clean/replace.ini' if package else os.path.join(ROOT, 'config', 'replace.ini'))
    if k.pop('clean', '0') == '1': shutil.rmtree(os.path.join(R, 'game'), ignore_errors=True)
    for d in ('boot', 'clean', 'game', 'config/game'): os.makedirs(os.path.join(R, d), exist_ok=True)
    exe = os.path.join(R, 'bsp64_%s.exe' % name); shutil.copy2(B + ('/boot.exe' if package else '/bsp64.exe'), exe); shutil.copy2(B + ('/imports/films/bink64/bink64.dll' if package else '/bink64.dll'), R); shutil.copy2(switches, R + '/clean/replace.ini'); shutil.copy2(ROOT + '/config/game/bsp_ultra.ini', R + '/config/game/')
    every = k.pop('shot_every', ''); window = k.pop('window', '0') == '1'; shots = '' if every else ','.join(map(str, range(600, 40000, 1500)))
    paths = dict(exe=os.path.join(B, 'bsp_guest.exe'), base=SET['game'], overlay=os.path.join(R, 'game'), limit=560, args='skipLogos skipTitle'); paths.update(k)
    write = lambda f, d, head='': open(os.path.join(R, 'boot', f), 'w').write(head + ''.join('%s=%s\n' % x for x in d.items()))
    write('paths.txt', paths); write('live.ini', dict(sound=1, films=1, window=1) if window else dict(sound=2, films=1))
    write('d3d9.ini', dict(renderer=2 if picture else 0, lib=os.path.join(B, 'renderer', 'bsp_r4.dll'), analysis=SET.get('shaders', ''), msaa=4, sync=0, shot_dir=R, shots=shots, **({'shot_every': every} if every else {})), '[d3d9]\n')
    return R, exe, int(paths['limit']) + 120
def ask_end(pid):                                                            # the program looks at this event and leaves in order (src/runtime/quit.h)
    k = ctypes.windll.kernel32; k.OpenEventW.restype = ctypes.c_void_p; h = k.OpenEventW(2, 0, 'Local\\BSP_x64_stop_%d' % pid)
    if h: k.SetEvent(ctypes.c_void_p(h)); k.CloseHandle(ctypes.c_void_p(h))
def main():
    if playing(): sys.exit('the owner plays: no run')
    name, k = sys.argv[1], dict(a.split('=', 1) for a in sys.argv[2:])
    with screen() if k.get('window') == '1' else contextlib.nullcontext(), game_slot():
        R, exe, limit = prepare(name, k); print('running in', R, flush=True)
        with open(R + '/log.txt', 'wb') as log:
            p = subprocess.Popen([exe], stdout=log, stderr=log, cwd=R, creationflags=0x08000000)
            try: code = p.wait(limit)
            except subprocess.TimeoutExpired:
                code = 'asked to end after %d s' % limit; ask_end(p.pid)
                try: p.wait(30)
                except subprocess.TimeoutExpired: code = 'still there: process %d. Not ended by force, that can leave it stuck in the kernel' % p.pid
            except KeyboardInterrupt: ask_end(p.pid); raise
    text = open(R + '/log.txt', 'rb').read().decode('mbcs', 'replace')
    print('\n'.join(l[:300] for l in text.splitlines() if 'MISSION' in l or 'STOP' in l)); print('end:', code); sys.exit(code if isinstance(code, int) else 1)
if __name__ == '__main__': main()
