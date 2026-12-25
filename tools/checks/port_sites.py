"""Review platform predicates individually, including repeated guards in a file."""
from collections import Counter
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
TABLE = Path(__file__).with_suffix('.tsv')
PATTERN = r'^[[:space:]]*#[[:space:]]*(if|elif).*(WIN32|WIN64|linux|MSC_VER|GNUC|X64_PORT|DCALL_ENABLE|__unix|BSP_LINUX|BSP_LIFT_PLAIN|BSP_WIN_SHIM|_M_X64|__x86_64__|BOOT_ROWS|BSP_ORACLE_RUNTIME|BSP_CHECK_ADDRESSES)'


def sites():
    paths = ['src/' + d + '/*.' + ext for d in ('game', 'shared', 'runtime', 'entry_x64', 'x64')
             for ext in ('cpp', 'h', 'hpp', 'cc', 'c', 'inl', 'inc', 'S')]
    paths += [':(exclude,icase)*' + p + '*' for p in (
        'dlss', '/gen_', '/asm', '/tests/', '/test/', '/proto/', '/ffmpeg/', '/fsr2/',
        '/miniaudio', '/verblib', '/harness/', '/lifter/', '/k2/', '/k3/', '/tools/',
        '/autotrain/', '/watch/', '/renderer/replay/')]
    data = subprocess.check_output(['git', 'grep', '--threads=2', '--untracked', '-nE',
                                    PATTERN, '--', *paths], cwd=ROOT)
    for row in data.decode('latin1').splitlines():
        path, line, expr = row.split(':', 2)
        yield path, line, ' '.join(expr.split('//')[0].split())


def inventory(rows):
    return Counter((p, expr) for p, line, expr in rows)


def reviewed():
    result = []
    for row in TABLE.read_text(encoding='utf8').splitlines():
        if row.startswith('#'):
            continue
        p, line, expr, reason = row.split('\t')
        if not reason.strip():
            raise ValueError('missing reason in ' + row)
        result.append((p, line, expr))
    return inventory(result)


def contracts(files):
    for name, source in files.items():
        if name.endswith('win_shim.h'):
            body = source.split('inline bool iniGet(', 1)[-1].split('inline UINT GetPrivateProfileIntA', 1)[0]
            required = """out = trim(line.substr(eq + 1));
            if (out.size() >= 2 && (out.front() == '"' || out.front() == '\\'') && out.back() == out.front())
                out = out.substr(1, out.size() - 2);
            return true;"""
            if ' '.join(required.split()) not in ' '.join(re.sub('//.*', '', body).split()):
                raise ValueError('profile quote handling changed')
        else:
            lines = [line for line in source.splitlines() if '-mavx2' in line]
            if len(lines) != (2 if name.endswith('.py') else 1) or any(
                    '-mavx2 -mno-fma -ffp-contract=off' not in line or '-mfma' in line for line in lines):
                raise ValueError(name + ': preserve separate rounding in AVX2 kernels')


def main():
    files = {name: (ROOT / 'src/x64' / name).read_text(encoding='utf8') for name in (
        'clean/linux/player_sources.py', 'renderer/linux/build_r4linux.sh',
        'd3d9/linux/build_l4.sh', 'renderer/linux/win_shim.h')}
    contracts(files)
    expected = reviewed()
    actual = inventory(sites())
    if actual != expected:
        sys.exit(f'Unlisted {actual-expected}, stale {expected-actual}')
    if '--selftest' in sys.argv:
        for name, source in files.items():
            plants = ['out.front() == ' + q for q in ("""'"'""", r"'\''")] if name.endswith('.h') else ['-mno-fma', '-ffp-contract=off']
            for old in plants:
                try:
                    contracts({name: source.replace(old, 'false' if name.endswith('.h') else '-mfma', 1)})
                except ValueError:
                    continue
                sys.exit('missed ' + old + ' in ' + name)
        changed = actual.copy()
        changed[('new.cpp', '#ifdef _MSC_VER')] += 1
        if changed == expected:
            sys.exit('missed new guard')
        changed.subtract([next(iter(actual))])
        if changed == expected:
            sys.exit('missed replaced guard')
    print('PORT SITES PASS', actual.total())


if __name__ == '__main__':
    main()
