# python exitinfo.py SESSION_LOG DLL [DUMP] : read only. Prints the EXIT / CRASH line of a bsp_ultra.log, the symbols of its stack and error texts in the dump
import re, subprocess, sys
log, dll = sys.argv[1:3]
lines = open(log, errors='replace').read().splitlines()
hits = [l for l in lines if 'EXIT code' in l or 'CRASH AV' in l]
x = hits[-1] if hits else ''
print(x[:1800])
offs = re.findall(r'bsp_ultra\.dll\+([0-9A-F]+)', x)[:24]
out = subprocess.run([sys.executable, 'symx.py', dll] + offs, capture_output=True, text=True).stdout
print(out[:4500])
print('exe addresses:', ' '.join('%08X' % (0x400000 + int(a, 16)) for a in re.findall(r'bsp_hybrid\.exe\+([0-9A-F]+)', x)))
if len(sys.argv) > 3:
    data = open(sys.argv[3], 'rb').read()
    found = set()
    for word in (b'rror', b'annot', b'ailed', b'not found', b'issing', b'ssert', b'atal'):
        for m in re.finditer(rb'[ -~]{0,140}' + word + rb'[ -~]{0,180}', data):
            found.add(m.group(0).decode())
    print(len(found), 'texts')
    for s in sorted(found, key=len)[:120]:
        print(' ', s[:220])
