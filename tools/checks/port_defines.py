"""Compare explicit module defines without importing port.py (which stages a tree)."""
import ast
import json
import os
from pathlib import Path
import re
import sys

C = Path(__file__).resolve().parents[2] / 'src/x64/clean'
# Exact differences, including values. Stale exceptions fail too.
WINDOWS = {'_CRT_SECURE_NO_WARNINGS',  # MSVC CRT diagnostics
           'BSP_LIFT_PLAIN_COUNTER=1'}  # ++long is 8 bytes on Linux, keep compat_gcc's 4-byte atomic
LANES = {
    'linux_sim.mk': {'BSP_ORACLE_RUNTIME', 'BSP_CHECK_ADDRESSES'},  # oracle globals and checked memory
    'boot/rows.mk': {'BSP_LINUX_BOOT'},  # boot runtime
}
SAN = {'BSP_CHECK_ADDRESSES', 'BSP_LISTS_MOVE'}  # sanitizer-only memory tests


# Paths relative to the repository. MODE selects shader passes, R4_STATIC the
# Windows in-process API, R4_PREFIX the Linux replay symbols, L4_WITH_R4 its
# replay test. NOMINMAX suppresses SDK macros. BSP_R4_LIB is common to both.
DRIVERS = {
    'tools/build/player.py': [],
    'src/x64/build.py': [],
    'src/x64/renderer/build.py': ['-DMODE=1', '/D_CRT_SECURE_NO_WARNINGS', '/DBSP_R4_LIB', '/DR4_STATIC'],
    'src/x64/clean/linux/boot/lane_build.sh': [],
    'src/x64/clean/linux/boot/m2_build.sh': ['-DBSP_R4_LIB', '-DMODE=1', '-DMODE=2'],
    'src/x64/d3d9/linux/build_l4.sh': ['-DNOMINMAX', '-DBSP_R4_LIB', '-DBSP_R4_LIB', '-DR4_PREFIX=r4x_', '-DMODE=1', '-DMODE=2', '-DL4_WITH_R4'],
    'src/x64/renderer/linux/build_r4linux.sh': ['-DBSP_R4_LIB'],
}


def check_drivers(files):
    for path, expected in DRIVERS.items():
        flags = [flag for line in files[path].splitlines() if not line.lstrip().startswith('#')
                 for flag in re.findall(r'(?<!\w)[/-][DU][A-Za-z_]\w*(?:=[\w.]+)?', line)
                 if flag not in ('/DELAYLOAD', '/DEBUG', '/DYNAMICBASE', '/DLL') and 'DLSS' not in flag]
        if flags != expected:
            raise ValueError(f'{path} changed compiler flags {flags}')


def check(files):
    check_drivers(files)
    # These commands bypass the normal module flags and forced header.
    for path, expected in {
        'boot/boot.mk': ['-DBSP_CHECK_ADDRESSES', '-DBOOT_ROWS'],
        'boot/rows.mk': ['-DBSP_LINUX_BOOT', '-DNOMINMAX'],
    }.items():
        commands = re.sub(r'#.*', '', files[path]).replace('\\\n', ' ')
        if path == 'boot/rows.mk':
            commands, = re.findall(r'^o/draw_calls\.o: F=(.*)$', commands, re.M)
        if re.findall(r'-[DU]\s*[^\s)]+', commands) != expected:
            raise ValueError(path + ' unexpected runtime or draw flags')
    # Invoke the real flags function alone with inert include paths.
    tree = ast.parse(files['port.py'])
    tree.body = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == 'flags']
    scope = dict(C='clean', G='clean/gen_src', gen=str, os=os)
    exec(compile(tree, 'port.py', 'exec'), scope)
    flags = scope['flags']({'inc': []})
    if '/FIclean\\pre_x64.h' not in flags:
        raise ValueError('Windows lost forced pre_x64.h')
    win = {f[2:] for f in flags if f.startswith(('/D', '-D'))}
    if any(f.startswith(('/U', '-U')) for f in flags):
        raise ValueError('unexpected Windows undefine')
    if any(m.get('def') for m in json.loads(files['modules.json']).values()):
        raise ValueError('Windows module-specific defines need Linux equivalents')
    pre = files['pre_x64.h']
    branch = pre.split('#if defined(_WIN32)\n', 1)[1].split('#endif', 1)[0]
    windows, linux = branch.split('#else')

    def defines(part):
        return {'='.join(line.split(None, 1)) for line in
                re.findall(r'^\s*#\s*define[ \t]+(.+)$', re.sub('//.*', '', part), re.M)}

    for header in (pre.replace(branch, ''), files['native/compat_gcc.h']):
        if re.search(r'^\s*#\s*(?:define|undef)\s+(X64_PORT|DCALL_ENABLE|BSP_LIFT_PLAIN_COUNTER)\b', header, re.M):
            raise ValueError('port setting outside the platform block')
    if re.search(r'^\s*#\s*undef', branch, re.M):
        raise ValueError('unexpected platform undefine')
    win |= defines(windows)
    if not {'X64_PORT=1', 'DCALL_ENABLE=0'} <= win:
        raise ValueError('missing required Windows port settings')
    for name, allowed in LANES.items():
        mk = re.sub(r'#.*', '', files[name]).replace('\\\n', ' ')
        base, = re.findall(r'^F=(.*)$', mk, re.M)
        if re.search(r'^o/(?!draw_calls\.o:).*: *F *[:]?=', mk, re.M):
            raise ValueError(name + ' replaces module flags')
        if '-include clean/pre_x64.h' not in base or '-U' in base or 'g++ $$(F) -' not in mk:
            raise ValueError(name + ' lost forced header or module flags')
        actual = defines(linux) | set(re.findall(r'-D\s*([\w=.-]+)', base))
        if win - actual != WINDOWS or actual - win != allowed:
            raise ValueError(f'{name} Windows only {sorted(win-actual)}, Linux only {sorted(actual-win)}')
        if name == 'boot/rows.mk' and ('$(CHECKED)' not in base or 'CHECKED=' not in mk):
            raise ValueError('missing sanitizer settings')
        for line in mk.splitlines():
            if line.startswith(('F=', 'o/draw_calls.o: F=')):
                continue
            if line.startswith('CHECKED='):
                if set(re.findall(r'-D([\w=.-]+)', line)) != SAN or '$(strip $(SAN))' not in line:
                    raise ValueError('unexpected sanitizer defines')
            elif re.search(r'-[DU]', line) and 'msl/step_diff.cpp' not in line:
                raise ValueError(name + ' unexpected flags ' + line)
    san = re.search(r'^SAN="(.*)"', files['boot/asan_a40.sh'], re.M)[1]
    if re.findall(r'-D(\S+)', san) != ['BSP_ASAN']:
        raise ValueError('unexpected ASan driver defines')
    if re.search(r'-[DU]', files['player_sources.py']):
        raise ValueError('unexpected per-unit Linux defines')
    wrap = re.sub(r'#.*', '', files['wraps_gen.py'])
    if re.findall(r'-[DU][\w=.-]+', wrap) != ['-DBSP_KEEP_CC'] or '] + F +' not in wrap:
        raise ValueError('wrap discovery must only preserve calling convention tokens')


def main():
    files = {p: (C / p).read_text(encoding='utf8') for p in ('port.py', 'modules.json', 'pre_x64.h')}
    for p in (*LANES, 'boot/boot.mk', 'player_sources.py', 'wraps_gen.py', 'native/compat_gcc.h', 'boot/asan_a40.sh'):
        files[p] = (C / 'linux' / p).read_text(encoding='utf8')
    files.update({p: (C.parents[2] / p).read_text(encoding="utf8") for p in DRIVERS})
    check(files)
    if '--plant' in sys.argv or '--selftest' in sys.argv:
        for path, old, new in [('src/x64/renderer/build.py', '/DR4_STATIC', '/DR4_STATIC /DUNPAIRED'),
                               ('pre_x64.h', '#define X64_PORT 1', ''),
                               ('port.py', '/DDCALL_ENABLE=0', '/DDCALL_ENABLE=1'),
                               ('boot/rows.mk', 'F=-std', 'F=-DUNPAIRED -std'),
                               ('boot/boot.mk', '-DBOOT_ROWS', '-DBOOT_ROWS -DONLY_HERE'),
                               ('boot/rows.mk', '-DNOMINMAX', '-DNOMINMAX -UX64_PORT'),
                               ('linux_sim.mk', '-include clean/pre_x64.h', '')]:
            try:
                check({**files, path: files[path].replace(old, new, 1)})
            except ValueError as error:
                print('caught', path, error)
            else:
                sys.exit('missed plant in ' + path)
    print('PORT DEFINES PASS')


if __name__ == '__main__':
    main()
