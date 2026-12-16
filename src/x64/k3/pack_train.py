# pack_train.py N LABEL LINKDIR RENDER_TRAIN : a K3 train (G26 = B10.17 was packed by pack_g26.py; G30 = B10.18: k3/link_b2 + G28's renderer). Freeze = k3/link boot.exe|pdb|map (k3/link_k3.py), G25's bsp_guest.exe, bsp_r4.dll, analysis,
# replace.ini (byte for byte), switches.ini (+ gate.ini = same file, as G17/G20). make_package.py of this tree, + G25's setup\; playercheck/twicecheck. Nothing installed.
#   python -B k3/pack_train.py G30 B10.18 k3/link_b2 G28    (bsp_r4.dll + analysis from RENDER_TRAIN, the rest as G25)
import ctypes, hashlib, os, shutil, subprocess, sys
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); SUB = os.path.dirname(W); AT = SUB + '/autotrain'
G25 = AT + '/obj/trains/G25'; N, LABEL, L, RT = sys.argv[1:5]; L = os.path.join(W, L); RT = AT + '/obj/trains/' + RT; D = AT + '/obj/trains/' + N; F = D + '/freeze'
if os.path.exists(D): sys.exit('exists already: ' + D)
os.makedirs(F)
for n in ('boot.exe', 'boot.pdb', 'boot.map'): shutil.copy2(L + '/' + n, F + '/' + n)
for n in ('bsp_guest.exe', 'replace.ini'): shutil.copy2(G25 + '/freeze/' + n, F + '/' + n)
shutil.copy2(RT + '/freeze/bsp_r4.dll', F + '/bsp_r4.dll')
shutil.copytree(RT + '/freeze/analysis', F + '/analysis')
shutil.copy2(G25 + '/switches.ini', D + '/switches.ini'); shutil.copy2(G25 + '/switches.ini', D + '/gate.ini'); shutil.copy2(L + '/link.rsp', D + '/link.rsp')
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
open(F + '/SHA256.txt', 'w').write(''.join('%s *%s\n' % (sha(F + '/' + n), n) for n in ('boot.exe', 'boot.pdb', 'bsp_guest.exe', 'bsp_r4.dll', 'replace.ini')))
p = subprocess.run([sys.executable, '-B', 'package/make_package.py', '--name', LABEL, '--freeze', F], cwd=W, capture_output=True, text=True, creationflags=0x40)
print(p.returncode, (p.stdout + p.stderr)[-700:])
if p.returncode: sys.exit('make_package failed')
shutil.copytree(W + '/obj/pkg/BSP64', D + '/BSP64'); shutil.copytree(G25 + '/BSP64/setup', D + '/BSP64/setup')
print('replace.ini byte-identical to G25:', open(G25 + '/BSP64/bin/clean/replace.ini', 'rb').read() == open(D + '/BSP64/bin/clean/replace.ini', 'rb').read())
os.chdir(AT)
c = subprocess.run([sys.executable, '-B', 'obj/playercheck.py', N]); print('playercheck rc', c.returncode)
t = subprocess.run([sys.executable, '-B', 'obj/twicecheck.py', F + '/replace.ini']); print('twicecheck rc', t.returncode)
print('PACKAGE', D + '/BSP64', 'boot md5', hashlib.md5(open(D + '/BSP64/bin/boot.exe', 'rb').read()).hexdigest())
