"""adopt_unit.py - move hand-polished, judge-proven generated units (first line "// by hand: ... the judge: proven") out of
generated_*/lanec_* into the folder of their subsystem, each as its own module. The text itself is not changed:
  - the files are renamed with git mv (merges of other lanes follow the rename),
  - includes are fixed for the new depth, the namespace and the rows' module name become the new module name,
  - modules.json gets the new entry under the new key,
  - pins "VA:old_module=N" of replace.ini that belong to a moved row get the new module name (one line per pin: when another
    unit still has a row of the old module at that address, the old pin stays and a new one is added below it).
The units stay switched by their ADDRESS lines, as before: no part line is added (that would switch on rows that were off).

python -B tools/build/adopt_unit.py UNIT_CPP NEW_FOLDER/NEW_NAME MODULE      one unit, names given
python -B tools/build/adopt_unit.py --folder generated_ocean [--dry]         every proven unit of a folder, names from its first row
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = ROOT + '/src/x64/clean/own'
INI = ROOT + '/config/game/replace.ini'
MODULES = ROOT + '/src/x64/clean/modules.json'
FORCE = '--force' in sys.argv                                          # move units with raw addresses too (to name them in place)
SUBSYSTEM = {'camera_and_input': 'camera_input', 'network': 'net', 'mixed': 'shared'}
REGISTERS = re.compile(r'\bfpu\.push\(|\bmemory<[a-z0-9]+>\((e[a-ds][xip]|e[sd]i|esp|ebp|entry)\b|\benter\(c, |\b(eax|ecx|edx|ebx|esi|edi|ebp) = ')
RAW = re.compile(r'\b0x0*(?:[4-9A-Fa-f][0-9A-Fa-f]{5}|1[0-2][0-9A-Fa-f]{5})\b')   # the exe's range, as exe_names counts it (roughly)
TABLE = re.compile(r'^\s*\{\s*0x[0-9A-Fa-f]+u?\s*,\s*["(&]|GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\s*\(')
ROW = re.compile(r'(?:EXE_ROW\(([A-Za-z0-9_:]+)\)|\{s32\((?:game::exe::)?([A-Za-z0-9_:]+)\)|\{0x([0-9A-Fa-f]+)), "([a-z0-9_]+)", "([A-Za-z0-9_]+)"')


def rw(path, change):
    b = open(path, 'rb').read()
    crlf = b'\r\n' in b
    s = change(b.decode('utf-8').replace('\r\n', '\n'))
    open(path, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('utf-8'))


_names = None


def exe_names():
    """fn::area::name -> address, from exe/addresses.h"""
    global _names
    if _names is None:
        _names, stack = {}, []
        for line in open(OWN + '/exe/addresses.h', encoding='utf-8'):
            m = re.match(r'\s*namespace ([A-Za-z0-9_:]+) \{', line)
            if m:
                stack.append(m.group(1))
                continue
            if re.match(r'\s*\}\s*(//.*)?$', line) and stack:
                stack.pop()
                continue
            m = re.match(r'\s*inline constexpr uint32_t ([A-Za-z0-9_]+) = 0x([0-9A-Fa-f]+);', line)
            if m:
                _names['::'.join([n for n in stack if n != 'game::exe'] + [m.group(1)])] = int(m.group(2), 16)
    return _names


def rows_of(text):
    out = []
    for name, name2, va, module, fn in ROW.findall(text):
        address = int(va, 16) if va else exe_names().get(name or name2)
        if address is None:
            print('   CHECK no address for row %s' % (name or name2))
        out.append((address, module, fn))
    return out


_index = None


def row_index():
    """(address, module) -> files that hold such a row"""
    global _index
    if _index is None:
        _index = {}
        for d, _, files in os.walk(OWN):
            for f in files:
                if f.endswith(('.cpp', '.inc')):
                    p = os.path.join(d, f).replace('\\', '/')
                    for address, module, _ in rows_of(open(p, encoding='utf-8', errors='replace').read()):
                        _index.setdefault((address, module), set()).add(p)
    return _index


def snake(name):
    s = re.sub(r'([a-z])([A-Z0-9])', r'\1_\2', name)
    s = re.sub(r'([A-Z]+)([A-Z][a-z])', r'\1_\2', s)
    return re.sub(r'_+', '_', s).lower().strip('_')


def adopt(unit, new, module, dry=False):
    path = OWN + '/' + unit
    text = open(path, encoding='utf-8').read()
    if not re.match(r'// by hand.*proven', text):
        sys.exit('not a hand-polished proven unit: ' + unit)
    base = unit[:-len('_01.cpp')]
    old_ns = os.path.basename(base)
    stem = os.path.basename(new)
    depth = new.count('/')
    rows = rows_of(text)
    if dry:
        print('%s -> %s.cpp (%s), %d rows' % (unit, new, module, len(rows)))
        return
    moves = [(unit, new + '.cpp'), (base + '_calls.h', new + '_calls.h'), (base + '_types.h', new + '_types.h')]
    os.makedirs(os.path.dirname(OWN + '/' + new), exist_ok=True)
    for a, b in moves:
        if os.path.exists(OWN + '/' + a):
            subprocess.run(['git', 'mv', OWN + '/' + a, OWN + '/' + b], check=True, cwd=ROOT)
    for _, b in moves:
        p = OWN + '/' + b
        if not os.path.exists(p):
            continue

        def change(s):
            s = s.replace('"%s_calls.h"' % old_ns, '"%s_calls.h"' % stem).replace('"%s_types.h"' % old_ns, '"%s_types.h"' % stem)
            s = re.sub(r'#include "\.\./', '#include "' + '../' * depth, s)
            s = re.sub(r'\bnamespace game::%s\b' % old_ns, 'namespace game::%s' % module, s)
            s = re.sub(r'"(auto|lanec)_[a-z_]+"(, ")', '"%s"\\2' % module, s)
            return s
        rw(p, change)
    alias = {}
    for _, b in moves:
        if os.path.exists(OWN + '/' + b):
            for line in re.findall(r'^\s*(?:inline )?constexpr u32 (k[A-Za-z0-9_]+ = [^;]*);', open(OWN + '/' + b, encoding='utf-8').read(), flags=re.M):
                parts = [re.match(r'\s*(k[A-Za-z0-9_]+) = ((?:::)?game::exe::[A-Za-z0-9_:]+)\s*$', x) for x in line.split(',')]
                if all(parts):
                    alias.update({m.group(1): m.group(2) for m in parts})
    for _, b in moves:                                                    # address aliases (kText_x = game::exe::var::...) -> the exe.tsv name
        p = OWN + '/' + b
        if alias and os.path.exists(p):
            def inline(s):
                s = re.sub(r'^\s*(?:inline )?constexpr u32 (?:%s) = [^;]*;[^\n]*\n' % '|'.join(alias), '', s, flags=re.M)
                for name, target in alias.items():
                    s = re.sub(r'\b%s\b' % name, target, s)
                return s
            rw(p, inline)
    for _, b in moves:
        p = OWN + '/' + b
        if not os.path.exists(p):
            continue
        for inc in re.findall(r'#include "([^"]+)"', open(p, encoding='utf-8').read()):
            here = os.path.normpath(os.path.join(os.path.dirname(p), inc))
            if not (os.path.exists(here) or os.path.exists(OWN + '/../' + inc) or os.path.exists(ROOT + '/src/x64/' + inc)
                    or os.path.exists(ROOT + '/src/x64/clean/' + inc)):
                print('   CHECK include %s in %s' % (inc, b))
    for d, _, files in os.walk(OWN):                                     # who names the old namespace (K3 lines, calls of other units)
        for f in files:
            q = os.path.join(d, f)
            if f.endswith(('.cpp', '.h', '.inc')) and ('game::%s::' % old_ns) in open(q, encoding='utf-8', errors='replace').read():
                rw(q, lambda s: re.sub(r'\bgame::%s::' % old_ns, 'game::%s::' % module, s))
    rw(MODULES, lambda s: re.sub(r'^ "%s_01": \{"own": "%s"' % (re.escape(old_ns), re.escape(unit)),
                                 ' "%s": {"own": "%s.cpp"' % (module, new), s, flags=re.M))
    index = row_index()
    moved = {(address, old) for address, old, _ in rows if address is not None}

    def pins(s):
        out = []
        for line in s.split('\n'):
            m = re.match(r'^([0-9A-F]{8}):([a-z0-9_]+)=(\d)(.*)$', line)
            if m and (int(m.group(1), 16), m.group(2)) in moved:
                others = index.get((int(m.group(1), 16), m.group(2)), set()) - {path.replace('\\', '/')}
                if others:
                    out.append(line)
                out.append('%s:%s=%s%s' % (m.group(1), module, m.group(3), m.group(4)))
                continue
            out.append(line)
        return '\n'.join(out)
    rw(INI, pins)
    print('moved %s -> %s.cpp, module %s' % (unit, new, module))


def folder(name, dry):
    kind = re.sub(r'^(generated|lanec)_', '', name)
    target = SUBSYSTEM.get(kind, kind)
    ini = open(INI, encoding='utf-8').read()
    taken = set(re.findall(r'^ "([a-z0-9_]+)":', open(MODULES, encoding='utf-8').read(), flags=re.M))
    for f in sorted(os.listdir(OWN + '/' + name)):
        if not f.endswith('_01.cpp'):
            continue
        unit = name + '/' + f
        text = open(OWN + '/' + unit, encoding='utf-8').read()
        if not re.match(r'// by hand.*proven', text) or os.path.exists(OWN + '/' + unit[:-len('_01.cpp')] + '_02.cpp'):
            continue
        rows = rows_of(text)
        base_files = [OWN + '/' + unit[:-len('_01.cpp')] + x for x in ('_01.cpp', '_calls.h', '_types.h')]
        if not FORCE and any(RAW.search(l) and not TABLE.search(l) for p in base_files if os.path.exists(p) for l in open(p, encoding='utf-8')):
            print('   raw game address (no exe.tsv name), kept: ' + unit)
            continue
        if REGISTERS.search(text):
            print('   register-style code, kept for a rewrite: ' + unit)
            continue
        if not rows:
            print('   no rows, kept: ' + unit)
            continue
        off = [r for r in rows if re.search(r'^%08X:%s=0' % (r[0] or 0, r[1]), ini, flags=re.M)]
        if off:
            print('   pinned off (another text wins), kept for removal: %s %s' % (unit, ' '.join('%X' % (r[0] or 0) for r in off)))
            continue
        stem = snake(rows[0][2])[:48].rstrip('_')
        if stem.startswith('function_'):                                  # no name in the generated text: the exe.tsv name, if any
            better = [n.split('::')[-1] for n, va in exe_names().items() if va == rows[0][0] and not re.match(r'(?i)(BSP_)?(fn|function|func|sub)_?[0-9a-f]{6}', n.split('::')[-1])]
            if better:
                stem = snake(re.sub(r'_00[0-9A-F]{6}$', '', re.sub(r'^BSP_', '', better[0])))[:48].rstrip('_')
        if stem.startswith(target + '_'):
            stem = stem[len(target) + 1:]
        new, module, n = target + '/' + stem, target + '_' + stem, 2
        while os.path.exists(OWN + '/' + new + '.cpp') or module in taken:
            new, module, n = '%s/%s_%d' % (target, stem, n), '%s_%s_%d' % (target, stem, n), n + 1
        taken.add(module)
        adopt(unit, new, module, dry)


def undo(new_cpp):
    """put an adopted (not yet committed) unit back where it was: NEW_FOLDER/NEW_NAME.cpp"""
    status = subprocess.run(['git', 'status', '--short'], capture_output=True, text=True, cwd=ROOT).stdout
    stem = new_cpp[:-len('.cpp')]
    pairs = re.findall(r'^R. src/x64/clean/own/(\S+) -> src/x64/clean/own/(%s(?:\.cpp|_calls\.h|_types\.h))$' % re.escape(stem), status, flags=re.M)
    module = re.search(r'"[a-z0-9_]+", "', open(OWN + '/' + new_cpp, encoding='utf-8').read())
    module = re.search(r'"([a-z0-9_]+)"', module.group(0)).group(1) if module else None
    for old, new in pairs:
        subprocess.run(['git', 'mv', OWN + '/' + new, OWN + '/' + old], check=True, cwd=ROOT)
        subprocess.run(['git', 'restore', '--source=HEAD', '--staged', '--worktree', OWN + '/' + old], check=True, cwd=ROOT)
    unit = [old for old, new in pairs if old.endswith('_01.cpp')][0]
    rw(MODULES, lambda s: re.sub(r'^ "[a-z0-9_]+": \{"own": "%s"' % re.escape(new_cpp),
                                 ' "%s_01": {"own": "%s"' % (os.path.basename(unit[:-len('_01.cpp')]), unit), s, flags=re.M))
    if module:
        old_module = rows_of(open(OWN + '/' + unit, encoding='utf-8').read())[0][1]
        lines, out, seen = open(INI, 'rb').read().decode('utf-8').split('\n'), [], set()
        for line in lines:
            m = re.match(r'^([0-9A-F]{8}):%s=' % re.escape(module), line)
            if m:
                back = line.replace(':%s=' % module, ':%s=' % old_module, 1)
                if back.rstrip('\r') in seen:
                    continue
                line = back
            seen.add(line.rstrip('\r'))
            out.append(line)
        open(INI, 'wb').write('\n'.join(out).encode('utf-8'))
    print('put back %s -> %s' % (new_cpp, unit))


if __name__ == '__main__':
    if sys.argv[1] == '--undo':
        for f in sys.argv[2:]:
            undo(f)
    elif sys.argv[1] == '--folder':
        folder(sys.argv[2], '--dry' in sys.argv)
    else:
        adopt(*sys.argv[1:4])
