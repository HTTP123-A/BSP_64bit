import ctypes
ctypes.windll.kernel32.SetErrorMode(3)
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(root / 'tools/build'))
sys.path.insert(0, str(root / 'tools/scale_release_stage'))
import toolchain
import shelltrail_layer as layer

out = root / 'out/job/air_tests'
out.mkdir(parents=True, exist_ok=True)
header = (root / 'src/x64/clean/own/planes/air_fx.h').read_text()
rows = layer.air_rows()
parsed = layer.parse_rows(layer.fx_lua(rows))
assert set(parsed) == set(range(1160, 1166))
for n, (name, fields) in parsed.items():
    assert name == rows[n][0] and ('{"' + name + '",') in layer.read(layer.KEPT)
    assert fields['ShowBullet'] == 'false' and int(fields['MaxSegmentNum']) <= 31
assert rows[1161][1]['SegmentLifeTime'] > rows[1160][1]['SegmentLifeTime']
print('six aircraft rows parsed and kept')
for code, (what, old, new) in enumerate([
        ('clean', '', ''), ('altitude', 'altitude > 7500', 'true'),
        ('load', 'g > 4', 'true'), ('cap', '24 : 64', '25 : 65')]):
    if code and header.count(old) != 1:
        raise SystemExit('plant target missing')
    (out / 'air_fx.h').write_text(header.replace(old, new))
    exe = out / 'air_test.exe'
    subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/I' + str(out),
                    '/Fe' + str(exe), str(Path(__file__).with_name('air_fx_test.cpp').resolve())],
                   cwd=out, env=toolchain.env(), creationflags=subprocess.IDLE_PRIORITY_CLASS, check=True)
    result = subprocess.run([exe], cwd=out).returncode
    if result != code:
        raise SystemExit(f'{what}: expected {code}, got {result}')
    print(what, 'caught' if code else 'passed')
