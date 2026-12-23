# media_win.py - plan P3/P4 (linux_p): builds the Windows side of the media tests on the PC (cl from proto/env64.txt) and makes the goldens.
# These are small offline programs (no game, no device, no window): the mixer with no output device, the film decoder into memory.
#   python -B clean/linux/media/media_win.py au   [OUT]  -> OUT/au_mix_test.exe, OUT/au_golden.f32 (+ au_golden.txt) from the game's banks
#   python -B clean/linux/media/media_win.py film [OUT]  -> OUT/film_hash_test.exe, OUT/film_golden.txt (frame hashes of the intro film)
#   python -B clean/linux/media/media_win.py imp_au | imp_film [OUT]  -> the same through the import entry points (plan L6, see below)
# OUT defaults to E:\bsp_linux_native\media. Banks/films come from GAME (default C:\BSP\BSP_Source\out\game). Run from src/x64.
# au: au_engine.cpp through imports/live_engine.cpp and miniaudio through imports/live_miniaudio.cpp, with the flags of boot.exe's build.py (HOST),
# so the golden is the mix the Windows player makes.
import ctypes, os, shutil, subprocess, sys
if os.name == 'nt': ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002)   # no error box from the test programs it runs
H = os.path.dirname(os.path.abspath(__file__)); X = os.path.abspath(os.path.join(H, '..', '..', '..')); os.chdir(X)
env = dict(l.rstrip('\n').split('=', 1) for l in open(os.environ.get('ENV64', 'proto/env64.txt'), errors='replace') if '=' in l)   # ENV64: another copy of the compiler's environment
P = env[next(k for k in env if k.upper() == 'PATH')].split(';')
def tool(n): return next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n))
HOST = ['-O2', '-GS-', '-EHsc', '-std:c++20', '-W3', '/Brepro']   # build.py HOST without the exe-address include
GAME = os.environ.get('GAME', r'C:\BSP\BSP_Source\out\game')
BANKS = [r'sound\explosions\explosion_big_ship.fsb', r'sound\engines\engine_def_ptboat.fsb', r'sound\engines\small_boat_engine_02_false_start.fsb',
         r'sound\music\JAP_defeat.fsb', r'sound\music\JAP_plane_action.fsb', r'sound\music\oh_the_misery.mp3', r'sound\music\PearlHarbour.fsb']
def cl(args, out):
    r = subprocess.run([tool('cl.exe'), '/nologo', '/Fe' + out, '/Fo' + os.path.dirname(out) + '\\'] + args, env=env, capture_output=True, creationflags=0x40)   # idle priority, one compiler
    t = (r.stdout + r.stderr).decode('mbcs', 'replace')
    if r.returncode: sys.exit('BUILD FAILED\n' + t[-3000:])
def run(cmd, log):
    r = subprocess.run(cmd, capture_output=True, text=True)
    open(log, 'w').write(r.stdout + r.stderr); print(r.stdout[-2000:] + r.stderr[-1000:]); return r.returncode
mode = sys.argv[1] if len(sys.argv) > 1 else 'au'
OUT = sys.argv[2] if len(sys.argv) > 2 else r'E:\bsp_linux_native\media'
os.makedirs(OUT, exist_ok=True)
if mode == 'au':
    bd = os.path.join(OUT, 'banks'); os.makedirs(bd, exist_ok=True)
    for b in BANKS:
        d = os.path.join(bd, os.path.basename(b))
        if not os.path.exists(d) or os.path.getsize(d) != os.path.getsize(os.path.join(GAME, b)): shutil.copyfile(os.path.join(GAME, b), d)
    os.makedirs(OUT + r'\obj_au', exist_ok=True)
    exe = OUT + r'\obj_au\au_mix_test.exe'
    cl(HOST + ['-Iimports', '-Iimports/audio', 'clean/linux/media/au_mix_test.cpp', 'imports/live_engine.cpp', 'imports/live_miniaudio.cpp',
               '/link', 'ole32.lib', 'user32.lib', 'advapi32.lib', 'winmm.lib'], exe)
    shutil.copyfile(exe, OUT + r'\au_mix_test.exe')
    sys.exit(run([OUT + r'\au_mix_test.exe', bd, OUT + r'\au_golden.f32'], OUT + r'\au_golden.txt'))
if mode == 'film':   # fe_eidos.bik = the first film of every start; us_intro.bik = the US campaign intro, its first 24 MB (whole frames only)
    fd = os.path.join(OUT, 'films'); os.makedirs(fd, exist_ok=True)
    shutil.copyfile(os.path.join(GAME, r'movies\fe_eidos.bik'), os.path.join(fd, 'fe_eidos.bik'))
    with open(os.path.join(GAME, r'movies\us_intro.bik'), 'rb') as f: head = f.read(24 << 20)
    open(os.path.join(fd, 'us_intro_head.bik'), 'wb').write(head)
    r = subprocess.run([sys.executable, '-B', 'imports/films/bink64/build_bink64.py'], capture_output=True, text=True)
    if r.returncode: sys.exit('bink64 BUILD FAILED\n' + (r.stdout + r.stderr)[-3000:])
    shutil.copyfile('imports/films/bink64/bink64.dll', OUT + r'\bink64.dll')
    os.makedirs(OUT + r'\obj_film', exist_ok=True)
    exe = OUT + r'\obj_film\film_hash_test.exe'
    cl(HOST + ['-DNOMINMAX', '-Iimports', 'clean/linux/media/film_hash_test.cpp', 'imports/live_miniaudio.cpp', '/link', 'ole32.lib', 'user32.lib', 'advapi32.lib', 'winmm.lib'], exe)
    shutil.copyfile(exe, OUT + r'\film_hash_test.exe')
    sys.exit(run([OUT + r'\film_hash_test.exe', OUT + r'\bink64.dll', OUT + r'\film_golden.txt', os.path.join(fd, 'fe_eidos.bik'), os.path.join(fd, 'us_intro_head.bik')], OUT + r'\film_golden_run.txt'))
# imp_au / imp_film (plan L6): the same media through the import entry points (imports/imp_fmod.cpp, imp_films.cpp on media_rt.cpp, a test runtime).
#   imp_au   -> OUT/imp_fmod_test.exe, OUT/imp_au_golden.f32 (+ .txt): the call list of imp_fmod_test.cpp, mix of sound=3
#   imp_film -> OUT/imp_film_test.exe, checked against OUT/film_golden.txt (made by mode film: the pictures must be the same through binkw32's calls)
SRC = os.environ.get('MEDIA_GOLD', r'E:\bsp_linux_native\media')   # banks, films, bink64.dll and film_golden.txt of modes au / film (read only)
IMP_SRC = ['clean/linux/media/media_rt.cpp', 'imports/imp_fmod.cpp', 'imports/imp_films.cpp', 'imports/live_engine.cpp', 'imports/live_miniaudio.cpp']
IMP_FL = ['-I.', '-Iruntime'] + HOST
if mode == 'imp_au':
    bd = os.path.join(SRC, 'banks')
    if not os.path.isdir(bd): sys.exit('run mode au first (it copies the banks)')
    os.makedirs(OUT + r'\obj_imp_au', exist_ok=True); exe = OUT + r'\obj_imp_au\imp_fmod_test.exe'
    cl(IMP_FL + ['clean/linux/media/imp_fmod_test.cpp'] + IMP_SRC + ['/link', 'ole32.lib', 'user32.lib', 'advapi32.lib', 'winmm.lib'], exe)
    shutil.copyfile(exe, OUT + r'\imp_fmod_test.exe')
    sys.exit(run([OUT + r'\imp_fmod_test.exe', bd, OUT + r'\imp_au_golden.f32'], OUT + r'\imp_au_golden.txt'))
if mode == 'imp_film':
    fd = os.path.join(SRC, 'films')
    if not os.path.exists(SRC + r'\film_golden.txt') or not os.path.exists(SRC + r'\bink64.dll'): sys.exit('run mode film first (golden list, bink64.dll)')
    os.makedirs(OUT + r'\obj_imp_film', exist_ok=True); exe = OUT + r'\obj_imp_film\imp_film_test.exe'
    cl(IMP_FL + ['clean/linux/media/imp_film_test.cpp'] + IMP_SRC + ['/link', 'ole32.lib', 'user32.lib', 'advapi32.lib', 'winmm.lib'], exe)
    shutil.copyfile(exe, OUT + r'\imp_film_test.exe')
    sys.exit(run([OUT + r'\imp_film_test.exe', SRC + r'\bink64.dll', OUT + r'\imp_film_win.txt', '--golden', SRC + r'\film_golden.txt', os.path.join(fd, 'fe_eidos.bik'), os.path.join(fd, 'us_intro_head.bik')], OUT + r'\imp_film_win_run.txt'))
sys.exit('mode: au | film | imp_au | imp_film')
