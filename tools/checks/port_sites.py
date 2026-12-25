"""Review platform predicates individually, including repeated guards in a file."""
from collections import Counter
from hashlib import sha256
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


def fingerprints(source):
    # Include all arms, even the preceding ones for an inventoried elif.
    lines = source.replace(b'\r\n', b'\n').split(b'\n')
    stack, result = [], {}
    for n, line in enumerate(lines):
        match = re.match(rb'^\s*#\s*(if|ifdef|ifndef|elif|endif)\b', line)
        if not match:
            continue
        op = match[1]
        if op == b'elif':
            stack[-1].append(n)
        elif op == b'endif':
            group = stack.pop()
            digest = sha256(b'\n'.join(lines[group[0]:n + 1])).hexdigest()
            for start in group:
                result[start + 1] = digest
        else:
            stack.append([n])
    if stack:
        raise ValueError(f'unterminated guard at {stack[-1][0] + 1}')
    return result


def inventory(rows):
    result = Counter()
    previous = None
    for path, line, expr in rows:
        if path != previous:
            hashes = fingerprints((ROOT / path).read_bytes())
            previous = path
        result[path, expr, hashes[int(line)]] += 1
    return result


def reviewed():
    result = []
    for row in TABLE.read_text(encoding='utf8').splitlines():
        if row.startswith('#'):
            continue
        p, line, expr, reason, digest = row.split('\t')
        if not reason.strip():
            raise ValueError('missing reason in ' + row)
        result.append((p, expr, digest))
    return Counter(result)


def player_contracts(files):
    for path, required in files.items():
        source = (ROOT / path).read_text(encoding='utf8')
        def check(text):
            code = re.sub(r'//.*|^\s*# .*', '', text, flags=re.M)
            return all(code.count(token) == 1 for token in required)
        if not check(source):
            sys.exit('check controller enable or draw defaults in ' + path)
        if '--selftest' in sys.argv:
            for token in required:
                if check(source.replace(token, '', 1)):
                    sys.exit('missed removal of ' + token)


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
    player_contracts({
        'tools/linux_pkg/bsp.sh': [f'get {k} {v}; put {k} "$G"' for k, v in
                                  [('short_path', 1), ('short_many', 5)]],
        'src/x64/boot/launcher.cpp': ['get("short_path", "1")', 'get("short_many", "5")'],
        'src/x64/imports/imp_input.cpp': ['native::input::padEnable(on);'],
        'src/x64/d3d9/video_pace.cpp': ['if (!in && errno != ENOENT) return false;',
                                       'std::feof(in) && !std::ferror(in)',
                                       'if (std::fclose(in) || !complete) return false;'],
        'src/x64/clean/own/menu/options/perf_overlay_option.cpp': [
            'std::feof(f) && !std::ferror(f) && text.size() < (1u << 20)',
            'if (std::fclose(f) || !complete) return false;', 'else if (errno != ENOENT) return false;'],
        'src/x64/clean/linux/native_player/native_input.cpp': [
            'padEnabled = on;', 'hide = !front || held || !padEnabled;',
            'front && !held && padEnabled)', 'rumble(p.ctl, on ? p.lo : 0, on ? p.hi : 0);'],
    })
    files = {name: (ROOT / 'src/x64' / name).read_text(encoding='utf8') for name in (
        'clean/linux/player_sources.py', 'renderer/linux/build_r4linux.sh',
        'd3d9/linux/build_l4.sh', 'renderer/linux/win_shim.h')}
    contracts(files)
    expected = reviewed()
    actual = inventory(sites())
    if actual != expected:
        sys.exit(f'Unlisted {actual-expected}, stale {expected-actual}')
    if '--selftest' in sys.argv:
        sample = b'#if A\nfirst\n#if X\nnested\n#endif\n#elif B\nsecond\n#else\nlast\n#endif'
        before = fingerprints(sample)
        for arm in (b'first', b'nested', b'second', b'last'):
            after = fingerprints(sample.replace(arm, b'changed'))
            if any(before[n] == after[n] for n in (1, 6)):
                sys.exit('missed edit in ' + arm.decode())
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
