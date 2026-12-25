# pack_player.py - the player package from a player.py build (coordinator 16/12: player packages come from player.py, no hand links).
#   python -B tools/build/pack_player.py LABEL [--freeze out/player/freeze] [--out out/package]
# Writes OUT/LABEL/BSP64 (+ SHA256.txt beside it). Installs nothing, starts nothing.
#   layout (G6, docs/proposals/_done/g6_one_exe.md):
#       Battlestations Pacific x64.exe  = boot.exe (the launcher is inside it; bsp_guest is a resource of it)
#       boot.ini, README.txt, THIRD_PARTY_NOTICES.txt, setup\ (tools/setup), user\ (copy of the newest saves backup + xlive_stub.ini, as make_package.py)
#       bin\boot.pdb, bin\build.txt, bin\clean\replace.ini, bin\bsp_ultra.ini, bin\renderer\analysis (local.json "shaders"; the renderer itself is linked into the exe),
#       bin\imports\films\bink64\ (LGPL: bink64.dll + its source: the one file besides the exe)
# The switches of the build: ONE tracked file, config/game/replace.ini (coordinator 16/12: nothing lives only in an out\ folder; edit it there, commit);
# a key repeated inside one [section] keeps its last line
# (autotrain obj/pack.py rule). Player check (autotrain obj/playercheck.py, class 45) on the result.
import glob, hashlib, json, os, re, shutil, subprocess, sys, time, zipfile
import sys as _s, os as _o; _s.path.insert(0, _o.path.join(_o.path.dirname(_o.path.abspath(__file__)), '.')); import nowin   # no console windows (tools/build/nowin.py)
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
X = REPO + '/src/x64'
a = sys.argv[1:]; opt = lambda n, d=None: a[a.index(n) + 1] if n in a else d
if not a or a[0].startswith('--'): sys.exit(open(__file__).read().split('\nimport')[0])
if '--ini' in a: sys.exit('pack_player: --ini is gone; the switches are config/game/replace.ini (tracked). Edit that file.')
INI = REPO + '/config/game/replace.ini'
LABEL = a[0]; LAYOUT = 'g6'; FZ = opt('--freeze', REPO + '/out/player/freeze'); OUT = opt('--out', REPO + '/out/package') + '/' + LABEL
_b = json.load(open(FZ + '/build.json')) if os.path.exists(FZ + '/build.json') else None     # written by player.py link only when no unit FAILED (17/12)
if not _b or _b.get('failed'): sys.exit('pack_player: %s/build.json %s: the build had FAILED units or did not link; no package' % (FZ, 'missing' if not _b else 'lists ' + ' '.join(_b['failed'])))
# 22.12 (flight ATK_B23 flew a stale freeze: modules rebuilt for B20.3, no link, the package came from the B20.1 link): the freeze must
# be the link of the modules as they are now, and of this checkout's commit
_mj = REPO + '/out/player/modules.json'
if FZ == REPO + '/out/player/freeze' and os.path.exists(_mj) and os.path.getmtime(_mj) > _b.get('modules_mtime', os.path.getmtime(FZ + '/build.json')) + 1:
    sys.exit('pack_player: the modules were rebuilt after the last link (%s): link first (player.py link, or a full player.py build); no package' % _b.get('linked'))
_head = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=REPO, capture_output=True, text=True).stdout.strip()
if _b.get('commit') and _b['commit'] != _head:
    sys.exit('pack_player: the freeze was linked at %s, this checkout is at %s: build and link this commit first; no package' % (_b['commit'][:9], _head[:9]))
if _b.get('instruments') and '--instruments' not in a: sys.exit('pack_player: this build holds test instruments (%s): not for a player. For a test flight: --instruments' % ' '.join(_b['instruments']))
_cm = subprocess.run(['git', 'grep', '-nIE', r'^(<<<<<<<|>>>>>>>) ', '--', '.', ':!*.md'], cwd=REPO, capture_output=True, text=True, errors='replace').stdout.strip()
if _cm: sys.exit('pack_player: merge conflict markers in tracked files, no package (17/12 lane B):\n' + _cm[:2000])
P = OUT + '/BSP64'; EXE = 'Battlestations Pacific x64.exe'
SET = json.load(open(REPO + '/local.json')) if os.path.exists(REPO + '/local.json') else json.load(open('C:/BSP/BSP_Source/local.json'))
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()


def put(src, dst): os.makedirs(os.path.dirname(P + '/' + dst), exist_ok=True); shutil.copy2(src, P + '/' + dst)


def ini_text(path):
    L = open(path, encoding='utf-8-sig', errors='replace').read().replace('\r\n', '\n').split('\n'); last = {}; sec = []; cur = ''
    for i, l in enumerate(L):
        if l.strip().startswith('[') and l.strip().endswith(']'): cur = l.strip().lower()
        sec.append(cur)
        if '=' in l and not l.lstrip().startswith(';'): last[(cur, l.split('=', 1)[0].strip())] = i
    keep = [l for i, l in enumerate(L) if not ('=' in l and not l.lstrip().startswith(';')) or last[(sec[i], l.split('=', 1)[0].strip())] == i]
    return '\n'.join(keep).rstrip('\n') + '\n'


def text_file(src, dst, build):   # UTF-8 with BOM and CRLF, {BUILD} filled in (make_package.py)
    os.makedirs(os.path.dirname(P + '/' + dst) or P, exist_ok=True)
    open(P + '/' + dst, 'wb').write(b'\xef\xbb\xbf' + open(src, encoding='utf-8').read().replace('{BUILD}', build).replace('\r', '').replace('\n', '\r\n').encode())


def player_check():   # autotrain obj/playercheck.py (class 45): no test hooks in a player package
    bad = ['boot.ini: ' + l for l in open(P + '/boot.ini', encoding='utf-8-sig', errors='replace').read().split('\n') if re.match(r'\s*(mission|play|end|limit|dump|fixed|speed)\s*=', l)]
    if os.path.isdir(P + '/bin/test'): bad.append('bin\\test is in the player package')
    for exe in [EXE]:
        b = open(P + '/' + exe, 'rb').read(); bad += ['%s contains %r' % (exe, w) for w in (b'autostart', b'MISSION quit', b'G64_ACT', b'MISSION RESULT', b'mission=') if w in b]
    import notices_check; bad += notices_check.check(P, [P + '/' + EXE])   # third-party code in the exe -> its notice in THIRD_PARTY_NOTICES.txt
    return bad


def gate_on_pack(bad):
    """18.12 faultsim2 (fault-sim criterion 1): every package starts the fault-sim gate, detached, and the verdict lands in OUT/FAULTSIM_GATE.txt (+ g2_status line).
    FAULTSIM_GATE=0 skips it (the package then says SKIPPED); no gate tool in this tree = NO-GATE-TOOL printed, never silent."""
    g = REPO + '/tools/faultsim/gate/gate_on_pack.py'; f = OUT + '/FAULTSIM_GATE.txt'
    if bad: return
    if os.environ.get('FAULTSIM_GATE') == '0': open(f, 'w').write('SKIPPED (FAULTSIM_GATE=0)\n'); print('FAULTSIM_GATE skipped on request'); return
    if not os.path.exists(g): open(f, 'w').write('NO-GATE-TOOL in this tree\n'); print('FAULTSIM_GATE: NO-GATE-TOOL (tools/faultsim/gate/gate_on_pack.py missing)'); return
    if not os.path.exists(os.path.dirname(g) + '/judge_host.py'):   # 25.12 (B20.13b compiled on big while the owner played there): a gate without judge_host.py builds its judge on big. The gate with it judges on the A40 and refuses big
        import bigplay; no = bigplay.refusal('fault-sim gate')     # only a clean 'free' lets it start; no answer = he plays
        if no: open(f, 'w', encoding='utf-8').write('INFRA NOT RUN: this tree has the old gate, which works on big. %s\n' % no); print('FAULTSIM_GATE NOT RUN: ' + no); return
    fl = 0x00000200 | 0x08000000 if os.name == 'nt' else 0      # NEW_PROCESS_GROUP | NO_WINDOW (never DETACHED_PROCESS: it voids NO_WINDOW and every child of the gate then flashes its own console); the gate outlives this script
    subprocess.Popen([sys.executable, '-B', g, LABEL, '--tree', REPO, '--out', OUT], stdin=subprocess.DEVNULL, stdout=open(OUT + '/faultsim_gate.log', 'w'), stderr=subprocess.STDOUT, creationflags=fl, close_fds=True)
    print('FAULTSIM_GATE started (detached); verdict -> %s' % f)


def main():
    for n in ('boot.exe', 'boot.pdb', 'bink64.dll'):
        if not os.path.exists(FZ + '/' + n): sys.exit('missing %s/%s: run tools/build/player.py first' % (FZ, n))
    if 'BSP_GUEST'.encode('utf-16-le') not in open(FZ + '/boot.exe', 'rb').read():
        sys.exit('layout g6: boot.exe has no BSP_GUEST resource (G6.1); build with player.py from a tree that has boot/guest.rc')
    if os.path.isdir(P): shutil.move(P, P + '.old_' + time.strftime('%H%M%S'))   # never deleted here: moved aside
    os.makedirs(P); build = LABEL + time.strftime(', %d/%m/%Y %H:%M')
    put(FZ + '/boot.exe', EXE); put(FZ + '/boot.pdb', 'bin/boot.pdb')
    text_file(X + '/package/boot.ini', 'boot.ini', build); text_file(X + '/package/README.txt', 'README.txt', build)
    text_file(X + '/package/THIRD_PARTY_NOTICES.txt', 'THIRD_PARTY_NOTICES.txt', build)   # taa 22/12: FSR2 (MIT), FSR1 / CAS, later NVIDIA DLSS; notices_check below
    open(P + '/bin/build.txt', 'w').write(LABEL + '\n')
    os.makedirs(P + '/bin/clean', exist_ok=True); open(P + '/bin/clean/replace.ini', 'w', encoding='utf-8', newline='\r\n' if b'\r\n' in open(INI, 'rb').read() else '\n').write(ini_text(INI))   # line ends kept (make_package.py copies the file)
    put(REPO + '/config/game/bsp_ultra.ini', 'bin/bsp_ultra.ini')         # 16/12: the settings of this source tree; boot.exe reads them when neither user\ nor the game folder has a bsp_ultra.ini
    shutil.copytree(SET['shaders'], P + '/bin/renderer/analysis', ignore=shutil.ignore_patterns('cso', 'cso_*', '*.__pre_sync*'))   # the texts; their blobs are made below
    for f in sorted(glob.glob(REPO + '/src/x64/renderer/shaders/*/*.hlsl')):   # our shaders over the stock ones (ship_gloss, 16/12)
        d = P + '/bin/renderer/analysis/shaders_sm5/' + os.path.basename(f); assert os.path.exists(d), d; shutil.copyfile(f, d)
    sys.path.insert(0, REPO + '/tools/shader_cache'); import package_blobs   # 24.12: every text's finished blob, named by that text (no file dates: a copied package drew the old palms)
    print('shader blobs: %d made, %d kept, %d taken out' % package_blobs.stage(P + '/bin/renderer/analysis'))
    put(FZ + '/bink64.dll', 'bin/imports/films/bink64/bink64.dll')      # built by player.py films (bink64.dll is not in git)
    for n in ('COPYING.LGPLv2.1', 'README.txt'): put(X + '/imports/films/bink64/' + n, 'bin/imports/films/bink64/' + n)
    with zipfile.ZipFile(P + '/bin/imports/films/bink64/source.zip', 'w', zipfile.ZIP_DEFLATED) as z:   # LGPL: the source goes with the library
        base = X + '/imports/films/bink64/'
        for f in sorted(glob.glob(base + '**/*', recursive=True)):
            if os.path.isfile(f): z.writestr(zipfile.ZipInfo(f[len(base):].replace('\\', '/'), (2026, 1, 1, 0, 0, 0)), open(f, 'rb').read(), zipfile.ZIP_DEFLATED)
    for n in ('README.md', 'bsp64.vsconfig', 'requirements.txt', 'setup.cmd', 'setup.ps1', 'tools.json'): put(REPO + '/tools/setup/' + n, 'setup/' + n)
    import test_save   # 22.12: the one backup may be on D: or E:; --test-save all_unlocked for menu / mission-list flights; none = PLAYERCHECK FAIL
    has_save, saves = test_save.copy(P + '/user/user_folders/csidl_5/Battlestations-Pacific', opt('--test-save'))
    stub = next((f for f in (SET['game'] + '/xlive_stub.ini', SET['game'] + '/user/xlive_stub.ini') if os.path.exists(f)), None)
    if stub: os.makedirs(P + '/user', exist_ok=True); open(P + '/user/xlive_stub.ini', 'wb').write(re.sub(rb'(?m)^log=\d', b'log=1', open(stub, 'rb').read()))
    import notices_check   # taa 22/12: a DLSS build carries the NVIDIA runtime beside the program (NGX looks there); the SDK stays outside git
    if 'DLSS' in notices_check.components(open(P + '/' + EXE, 'rb').read()):
        dl = os.environ.get('BSP_DLSS_SDK', '') + '/lib/Windows_x86_64/rel/nvngx_dlss.dll'
        if not os.path.exists(dl): sys.exit('pack_player: the exe has DLSS code but BSP_DLSS_SDK has no %s; no package' % dl)
        put(dl, 'nvngx_dlss.dll')
    bad = player_check() + ([] if has_save else [saves])   # 'no test save: ...': flights would stall at PRESS ENTER
    bad += ['shader blobs: ' + b for b in package_blobs.check(P + '/bin/renderer/analysis')]   # as the package is now, after every step
    files = [EXE, 'bin/boot.pdb', 'bin/clean/replace.ini']
    open(OUT + '/SHA256.txt', 'w').write(''.join('%s *%s\n' % (sha(P + '/' + f), f) for f in files))
    size = sum(os.path.getsize(os.path.join(d, f)) for d, _, x in os.walk(P) for f in x)
    print('package %s (%s layout) %.0f MB, saves from %s' % (P, LAYOUT, size / 1e6, saves)); print(open(OUT + '/SHA256.txt').read().strip())
    print('PLAYERCHECK', 'ok' if not bad else 'FAIL', *bad, sep='\n  ')
    gate_on_pack(bad)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
