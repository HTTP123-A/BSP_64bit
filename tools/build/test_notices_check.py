# test_notices_check.py - notices_check.py with plants: a program with FSR2 code and the real notice -> ok; notice file missing -> CAUGHT;
# notice without the FSR2 section -> CAUGHT; DLSS code without an NVIDIA section -> CAUGHT; a program without such code needs no notice.
#   python -B tools/build/test_notices_check.py      exit 0 = PASS
import os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import notices_check as nc
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
real = open(REPO + '/src/x64/package/THIRD_PARTY_NOTICES.txt', encoding='utf-8').read()
fails = 0
def case(what, ok):
    global fails; fails += not ok; print('ok  ' if ok else 'FAIL', what)
d = tempfile.mkdtemp()
try:
    exe = os.path.join(d, 'prog.exe'); plain = os.path.join(d, 'plain.exe'); dl = os.path.join(d, 'dlss.exe')
    open(exe, 'wb').write(b'\0MZ' + 'FSR2_PreparedInputColor'.encode('utf-16-le') + b'\0')
    open(plain, 'wb').write(b'\0MZ nothing third-party\0')
    open(dl, 'wb').write(b'\0MZ NVSDK_NGX_D3D11_Init\0' + 'FSR2_PreparedInputColor'.encode('utf-32-le'))
    pkg = os.path.join(d, 'pkg'); os.makedirs(pkg)
    case('program without third-party code: no notice needed', nc.check(pkg, [plain]) == [])
    case('plant: FSR2 code, notice file missing -> CAUGHT', len(nc.check(pkg, [exe])) == 1)
    open(os.path.join(pkg, nc.NOTICE), 'w', encoding='utf-8').write(real)
    case('FSR2 code + the real notice -> ok', nc.check(pkg, [exe]) == [])
    case('real notice names FSR2', nc.components(open(exe, 'rb').read()) == ['FSR2'])
    open(os.path.join(pkg, nc.NOTICE), 'w', encoding='utf-8').write(real.replace('FidelityFX Super Resolution 2', 'FSR'))
    case('plant: notice without the FSR2 section -> CAUGHT', len(nc.check(pkg, [exe])) == 1)
    open(os.path.join(pkg, nc.NOTICE), 'w', encoding='utf-8').write(real)
    need_nv = 'NVIDIA DLSS' not in real
    open(os.path.join(pkg, nc.NOTICE), 'w', encoding='utf-8').write(real.replace('NVIDIA DLSS', 'XX'))
    case('plant: DLSS code, notice without the NVIDIA section -> CAUGHT', len(nc.check(pkg, [dl])) == 1)
    open(os.path.join(pkg, nc.NOTICE), 'w', encoding='utf-8').write(real)
    case('DLSS code (Linux wide strings too) checked against the notice', (len(nc.check(pkg, [dl])) == 1) == need_nv)
finally:
    shutil.rmtree(d, ignore_errors=True)
print('notices_check:', 'FAIL' if fails else 'PASS'); sys.exit(1 if fails else 0)
