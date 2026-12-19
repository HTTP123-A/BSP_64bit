# package.py [--to FOLDER] [--compare FOLDER] - the folder for the player: out/package/BSP64. Build first (python -B build.py).
#   Start: "Battlestations Pacific x64.exe" in it, settings: boot.ini, help: README_x64.txt. The saves in user\ are a copy of the newest backup ("saves" in local.json), read only there. A second call keeps user\ and boot.ini.
#   --compare: says which files differ from another package. --to: copies it there; user\ and boot.ini that exist there are kept. Not while somebody plays.
import filecmp, glob, os, re, shutil, subprocess, sys, zipfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); os.chdir(ROOT); sys.path.insert(0, 'tools/build')
import toolchain, assets
from locks import SET, compiler_slot, playing
P = 'out/package/BSP64'; FILMS = 'src/x64/imports/films/bink64/'; opt = lambda n: sys.argv[sys.argv.index(n) + 1] if n in sys.argv else None
def put(a, b): os.makedirs(os.path.dirname(P + '/' + b), exist_ok=True); shutil.copy2(a, P + '/' + b)
def starter():
    cmd = [toolchain.tool('cl.exe'), '/nologo', '/O1', '/EHsc', '/std:c++20', '/utf-8', '/MT', '/Brepro', 'src/start/start.cpp', '/Foout/obj/start.obj', '/Feout/bin/start.exe', '/link', '/Brepro', '/SUBSYSTEM:WINDOWS', 'user32.lib']
    with compiler_slot(): r = subprocess.run(cmd, env=toolchain.env(), capture_output=True, creationflags=0x40)
    if r.returncode: sys.exit(r.stdout.decode('mbcs', 'replace'))
def source_of_films(to):                                                     # LGPL: the source goes with the library. Fixed times, so the same files give the same archive
    os.makedirs(os.path.dirname(to), exist_ok=True)
    with zipfile.ZipFile(to, 'w', zipfile.ZIP_DEFLATED) as z:
        for f in sorted(glob.glob(FILMS + '**/*', recursive=True)):
            if os.path.isfile(f): z.writestr(zipfile.ZipInfo(f[len(FILMS):].replace('\\', '/'), (2026, 1, 1, 0, 0, 0)), open(f, 'rb').read(), zipfile.ZIP_DEFLATED)
def user():
    if os.path.exists(P + '/user'): print('kept: user'); return
    saves = max((d for d in glob.glob(SET['saves'] + '/*') if os.path.isdir(d + '/documents/save')), key=os.path.basename, default=None)
    if saves: shutil.copytree(saves + '/documents', P + '/user/user_folders/csidl_5/Battlestations-Pacific'); print('saves from', saves)
    stub = next((f for f in (SET['game'] + '/xlive_stub.ini', SET['game'] + '/user/xlive_stub.ini') if os.path.exists(f)), None)
    if stub: os.makedirs(P + '/user', exist_ok=True); open(P + '/user/xlive_stub.ini', 'wb').write(re.sub(rb'(?m)^log=\d', b'log=1', open(stub, 'rb').read()))
def make():
    if playing(): sys.exit('somebody plays: no new package')
    subprocess.run([sys.executable, '-B', 'tools/build/assets.py', 'check'], creationflags=0x08000000)   # game data in assets/ and the game are the same files
    starter(); shutil.rmtree(P + '/bin', ignore_errors=True)                  # user\ (saves, options) and boot.ini of an older package stay
    put('out/bin/start.exe', 'Battlestations Pacific x64.exe')
    for n in ('boot.ini', 'README_x64.txt'):
        if n == 'boot.ini' and os.path.exists(P + '/' + n): continue
        open(P + '/' + n, 'wb').write(b'\xef\xbb\xbf' + open('src/start/' + n, encoding='utf-8-sig').read().replace('\r', '').replace('\n', '\r\n').encode())
    for a, b in {'bsp64.exe': 'boot.exe', 'bsp64.pdb': 'boot.pdb', 'bsp_guest.exe': 'bsp_guest.exe', 'renderer/bsp_r4.dll': 'renderer/bsp_r4.dll'}.items(): put('out/bin/' + a, 'bin/' + b)
    open(P + '/bin/build.txt', 'w').write(subprocess.run([toolchain.git(), 'describe', '--always', '--dirty'], capture_output=True, text=True).stdout)
    put('config/replace.ini', 'bin/clean/replace.ini'); put('config/game/bsp_ultra.ini', 'bin/config/game/bsp_ultra.ini'); shutil.copytree(SET['shaders'], P + '/bin/renderer/analysis')
    put('out/bin/bink64.dll', 'bin/imports/films/bink64/bink64.dll')
    for n in ('COPYING.LGPLv2.1', 'README.txt'): put(FILMS + n, 'bin/imports/films/bink64/' + n)
    source_of_films(P + '/bin/imports/films/bink64/source.zip'); user(); print('package: %d files, %.0f MB in %s' % (len(files(P)), sum(os.path.getsize(P + '/' + f) for f in files(P)) / 1e6, P))
def files(d): return sorted(os.path.relpath(os.path.join(a, f), d).replace('\\', '/') for a, _, x in os.walk(d) for f in x)
def compare(other):
    a, b = set(files(P)), set(files(other)); print('only here:', sorted(a - b)[:20], '\nonly there:', sorted(b - a)[:20])
    print('different content:', [f for f in sorted(a & b) if not filecmp.cmp(P + '/' + f, other + '/' + f, shallow=False)][:30], 'of', len(a & b))
def install(to):
    if playing(): sys.exit('somebody plays: not installed')
    shutil.rmtree(to + '/bin', ignore_errors=True); os.makedirs(to, exist_ok=True)
    if os.path.exists(to + '/HUONG_DAN.txt'): os.remove(to + '/HUONG_DAN.txt')   # the help file of older packages, now README_x64.txt
    for n in os.listdir(P):
        if n in ('user', 'boot.ini') and os.path.exists(to + '/' + n): print('kept', n); continue
        (shutil.copytree if os.path.isdir(P + '/' + n) else shutil.copy2)(P + '/' + n, to + '/' + n, **({'copy_function': linked} if n == 'bin' else {}))
    print('installed in', to + (' (%d files of bin\\renderer\\analysis as hard links of assets\\)' % linked.n if linked.n else ''))
def linked(src, dst):                                                        # bin\renderer\analysis of the game = hard links of assets\shaders, as tools/build/assets.py place makes them
    rel = os.path.relpath(src, P).replace('/', '\\'); k = assets.kind(rel) if rel.lower().startswith('bin\\renderer\\analysis\\') else None
    if k and os.path.isfile(os.path.join(assets.A, k)) and filecmp.cmp(src, os.path.join(assets.A, k), shallow=False):   # same bytes only
                                                                             # (copies here would be "broken links" for assets.py check and swapped back by the next place)
        try: os.link(os.path.join(assets.A, k), dst); linked.n += 1; return dst
        except OSError: pass                                                 # another drive than assets\: a copy
    return shutil.copy2(src, dst)
linked.n = 0
if __name__ == '__main__':
    make()
    if opt('--compare'): compare(opt('--compare'))
    if opt('--to'): install(opt('--to'))
