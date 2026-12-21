"""Run the two historical faults against isolated inputs."""
import ctypes
if hasattr(ctypes, 'windll'):
    ctypes.windll.kernel32.SetErrorMode(3)

import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch
import fixed_limits
import twin_rows


def main():
    source = 'src/x64/clean/own/generated_ai/xmixed864fe0r_01.cpp'
    old = subprocess.check_output(['git', 'show', '6edaa53bb^:' + source], cwd=fixed_limits.ROOT)
    with tempfile.TemporaryDirectory(dir=fixed_limits.ROOT / 'out') as temp:
        folder = Path(temp)
        clean = folder / 'src/x64/clean'
        body = folder / source
        body.parent.mkdir(parents=True)
        body.write_bytes(old)
        with patch.object(fixed_limits, 'CLEAN', clean):
            if not fixed_limits.main() or not any(hit[1:3] == ('864FE0', '80') for hit in fixed_limits.scan(body)):
                raise RuntimeError('old gunnery row escaped')
        for path in twin_rows.TYPES.glob('*.tsv'):
            data = path.read_text(encoding='utf8')
            if path.stem == 'Projectile':
                data = ''.join(line for line in data.splitlines(True) if not line.startswith('row\t74E0F0\t'))
            (folder / path.name).write_text(data, encoding='utf8')
        errors = twin_rows.check(folder, twin_rows.EXE.read_bytes())
        if len(errors) != 1 or '0074E0F0' not in errors[0]:
            raise RuntimeError(errors)
        print(errors[0])
    print('both plants caught')


if __name__ == '__main__':
    main()
