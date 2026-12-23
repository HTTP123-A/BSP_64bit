"""Check references to retired network functions before building the player."""
import ctypes
import os
if os.name == 'nt':
    ctypes.windll.kernel32.SetErrorMode(3)

import bisect
import csv
import json
import posixpath
from pathlib import Path
import re
import struct
import sys
import tempfile

import capstone

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = Path(__file__).with_suffix('.tsv')
SITES = Path(__file__).with_name('retired_network_sites.tsv')


def read_sites(path):
    """(return address, target) of the calls a kept caller still has; k2gen.py turns each into a STOP naming the site"""
    with path.open(encoding='utf8') as stream:
        return {(int(row['site'], 16), int(row['target'], 16)) for row in csv.DictReader(stream, delimiter='\t')}


def addresses(path):
    return {int(line.split()[0], 16) for line in path.read_text(encoding='utf8').splitlines()
            if re.match(r'^[\da-fA-F]{6,8}\b', line)}


def sections(image):
    pe = struct.unpack_from('<I', image, 60)[0]
    count = struct.unpack_from('<H', image, pe + 6)[0]
    size = struct.unpack_from('<H', image, pe + 20)[0]
    base = struct.unpack_from('<I', image, pe + 52)[0]
    for i in range(count):
        pos = pe + 24 + size + 40 * i
        va, length, offset = struct.unpack_from('<III', image, pos + 12)
        flags = struct.unpack_from('<I', image, pos + 36)[0]
        yield base + va, image[offset:offset + length], bool(flags & 0x20000000)


def machine(parts, targets, starts):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for base, data, code in parts:
        def edge(i, target, kind):
            site = base + i
            n = bisect.bisect_right(starts, site)
            owner = starts[n - 1] if code and n else None
            return owner, target, f'{kind} at {site:08X}'

        if code:
            for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]', data):
                end = m.end() + 4
                if end > len(data):
                    continue
                target = base + end + struct.unpack_from('<i', data, m.end())[0]
                if target in targets:
                    ins = next(md.disasm(data[m.start():end], base + m.start()), None)
                    if ins and ins.size == end - m.start():
                        yield edge(m.start(), target, ins.mnemonic)
        # Include unaligned immediate operands and packed data tables.
        for m in re.finditer(rb'(?=[\x40-\xff]\x00)', data):
            i = m.start() - 2
            if i >= 0:
                target = struct.unpack_from('<I', data, i)[0]
                if target in targets:
                    kind = 'table word'
                    if code:
                        kind = 'stored VA'
                        for start in range(i - 1, max(-1, i - 12), -1):
                            ins = next(md.disasm(data[start:i + 4], base + start), None)
                            if ins and ins.size == i + 4 - start and ins.mnemonic in ('mov', 'push'):
                                kind = ins.mnemonic
                                break
                    yield edge(i, target, kind)


def image_edges(root, exe, targets, sites=frozenset()):
    lifter = root / 'tools/lifter'
    dead = addresses(root / 'src/x64/k2/dead.txt')
    # The lifter discovers extra starts that are absent from the name lists.
    generated = set()
    for filename in ('g_table.cpp', 'g_900.cpp'):
        path = root / 'out/gen' / filename
        if path.exists():
            generated.update(int(x, 16) for x in re.findall(r'Fn s_([0-9A-F]{8}) =', path.read_text()))
    starts = sorted(generated | dead | set(targets) | addresses(lifter / 'names/bsp_names.tsv') |
                    addresses(lifter / 'names/names_by_subsystem.tsv') |
                    addresses(lifter / 'extra_vas.txt') | addresses(lifter / 'host_vas.txt'))
    for owner, target, site in machine(sections(exe.read_bytes()), targets, starts):
        kind, _, at = site.partition(' at ')
        if kind == 'call' and (int(at, 16) + 5, target) in sites:
            continue   # a listed site: the lifted call there stops by name
        if owner not in dead or owner not in generated:
            yield owner, target, site


def sources(root):
    x = root / 'src/x64'
    # Port uses the vendor layout for the selected game modules.
    mapping = {}
    for line in (root / 'src/game/vendor_map.tsv').read_text(encoding='utf8').splitlines():
        if line and not line.startswith('#'):
            key, value = line.split('\t')
            mapping[key] = root / value
    for module in json.loads((x / 'clean/modules.json').read_text()).values():
        visited = set()
        pending = [module.get('src'), *module.get('extra', [])]
        while pending:
            key = pending.pop()
            if key not in mapping or key in visited:
                continue
            visited.add(key)
            path = mapping[key]
            yield path
            text = path.read_text(encoding='utf8', errors='replace')
            for inc in re.findall(r'^\s*#\s*include\s*["<]([^">]+)', text, re.M):
                for folder in [posixpath.dirname(key), '', *module.get('inc', [])]:
                    child = posixpath.normpath(posixpath.join(folder, inc.replace('\\', '/')))
                    if child in mapping:
                        pending.append(child)
                        break
    yield from (root / 'out/k2gen').glob('g_*.cpp')
    for tree in (root / 'out/player').glob('tree*'):
        yield from (tree / 'clean/wrap').glob('*.cpp')
    for folder in ('clean', 'runtime', 'boot', 'eh', 'imports', 'patches', 'd3d9', 'k3', 'renderer',
                   '../runtime', '../../tools/faultsim/judge/starts'):
        for path in (x / folder).resolve().rglob('*'):
            if 'tests' in path.parts or 'changes' in path.parts:
                continue
            if path.suffix.lower() in ('.h', '.hpp', '.inl', '.inc', '.cpp', '.c', '.asm') or (
                    path.name in ('modules.json', 'replace.ini', 'k3_wrap.tsv') or
                    folder in ('k3', 'eh') and path.suffix == '.tsv'):
                yield path
    for name in ('tools/faultsim/gate/iter_baseline.tsv', 'tools/checks/twin_rows.tsv',
                 'tools/lifter/eh/resume.tsv', 'tools/lifter/eh/entries.tsv',
                 'tools/lifter/patches/entries.tsv', 'tools/lifter/host_vas.txt', 'src/x64/k2/k1_hits.txt'):
        yield root / name


def aliases(root, targets):
    names = {name.split('::')[-1]: va for va, name in targets.items()}
    names.update({'BSP_' + name: va for name, va in names.items()})
    for line in (root / 'src/game/exe/exe.tsv').read_text(encoding='utf8').splitlines():
        fields = line.split('\t')
        if fields[0] == 'fn' and (va := int(fields[1], 16)) in targets:
            names[fields[2].split('::')[-1]] = va
    return names


def references(text, names, targets):
    for m in re.finditer(r'[A-Za-z_]\w*|\d\w*', text):
        token = m[0]
        va = names.get(token)
        if va is None:
            number = token.rsplit('_', 1)[-1].rstrip('uUlL')
            if len(number) < 6 or len(number) > 10:
                continue
            try:
                va = int(number, 16)
                if va not in targets and number.isdecimal():
                    va = int(number)
            except ValueError:
                continue
        if va in targets:
            yield va, m.start()


def scan(path, names, targets, needles):
    text = path.read_text(encoding='utf8', errors='replace')
    lower = text.lower()
    if not any(n in lower for n in needles):
        return
    text = re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), text, flags=re.S)
    for va, pos in references(text, names, targets):
        yield va, text.count('\n', 0, pos) + 1


def check(root, targets, edges, paths):
    names = aliases(root, targets)
    needles = [n.lower() for n in names] + [s for v in targets for s in (str(v), f'{v:x}')]
    for path in dict.fromkeys(paths):
        for va, line in scan(path, names, targets, needles):
            yield f'{path.relative_to(root)}:{line} -> {va:08X} {targets[va]}'
    for caller, va, site in edges:
        if caller not in targets:
            origin = f'{caller:08X}' if caller else 'image'
            yield f'{origin} {site} -> {va:08X} {targets[va]}'


def selftest():
    (ROOT / 'out').mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=ROOT / 'out') as tmp:
        root = Path(tmp)
        tsv = root / 'src/game/exe/exe.tsv'
        tsv.parent.mkdir(parents=True)
        target, caller = 0x512340, 0x412340
        targets = {target: 'RetiredExample'}
        tsv.write_text(f'fn\t{target:#x}\tnetwork::RetiredExample\n')
        folder = root / 'src/x64/clean'
        folder.mkdir(parents=True)
        (folder / 'modules.json').write_text('{}')
        for name in ('src/game/vendor_map.tsv', 'tools/lifter/names/bsp_names.tsv',
                     'tools/lifter/names/names_by_subsystem.tsv', 'tools/lifter/extra_vas.txt',
                     'src/x64/k2/dead.txt'):
            file = root / name
            file.parent.mkdir(parents=True, exist_ok=True)
            file.touch()
        for file in sources(root):
            file.parent.mkdir(parents=True, exist_ok=True)
            file.touch()
        if list(check(root, targets, [], sources(root))):
            sys.exit('clean network fixture failed')
        for filename, body in [
                ('caller.cpp', 'call(EXE_ROW(fn::network::RetiredExample));'),
                ('table.inc', f'unsigned table[] = {{ {target:#x}u }};'),
                ('replace.ini', f'{target:08X}=1')]:
            path = folder / filename
            path.write_text(body)
            if not list(check(root, targets, [], sources(root))):
                sys.exit('missed plant in ' + filename)
            path.unlink()
        # A single executable section with a rel32 call in a disposable PE.
        image = root / 'lift.exe'
        header = bytearray(512)
        struct.pack_into('<I', header, 60, 128)
        struct.pack_into('<H', header, 134, 1)
        struct.pack_into('<H', header, 148, 224)
        struct.pack_into('<I', header, 180, caller)
        struct.pack_into('<III', header, 388, 0, 5, len(header))
        struct.pack_into('<I', header, 412, 0x20000000)
        image.write_bytes(header + b'\xe8' + struct.pack('<i', target - caller - 5))
        (root / 'tools/lifter/extra_vas.txt').write_text(f'{caller:08X}\n')
        for retired in (False, True):
            rows = dict(targets)
            if retired:
                rows[caller] = 'RetiredCaller'
            edges = image_edges(root, image, rows)
            if bool(list(check(root, rows, edges, []))) == retired:
                sys.exit('lifted caller plant failed')
        # A listed site excuses its own call only: another site or another target is still a caller.
        if list(check(root, targets, image_edges(root, image, targets, {(caller + 5, target)}), [])):
            sys.exit('listed site still reported')
        for plant in ({(caller + 6, target)}, {(caller + 5, target + 16)}):
            if not list(check(root, targets, image_edges(root, image, targets, plant), [])):
                sys.exit('site plant missed: %r' % plant)
        # The k2gen STOP line names only the site; the retired address itself in the lifted output is a reference.
        lifted = root / 'out/k2gen/g_001.cpp'
        lifted.parent.mkdir(parents=True, exist_ok=True)
        lifted.write_text('void f_00412340(Cpu& c) {\n    ::x32::retired_call(c, 0x00412345u);\n}\n')
        if list(check(root, targets, [], sources(root))):
            sys.exit('site STOP line reported')
        lifted.write_text(f'void f_00412340(Cpu& c) {{\n    CALLF(0x00412345u, s_{target:08X}, 0x{target:08X}u, 0, 0);\n}}\n')
        if not list(check(root, targets, [], sources(root))):
            sys.exit('missed plant: lifted call kept')
    print('retired network: seven independent plants rejected')


def main():
    if '--selftest' in sys.argv:
        selftest()
    with MANIFEST.open(encoding='utf8') as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    targets = {int(row['address'], 16): row['name'] for row in rows}
    if not targets or len(targets) != len(rows):
        sys.exit('empty or duplicate retirement list')
    exe = Path(os.environ.get('BSP_GAME_EXE', ROOT / 'assets/ref/bsp_hybrid.exe'))
    sites = read_sites(SITES)
    if {target for _, target in sites} - set(targets):
        sys.exit('a listed site calls a body that is not retired')
    errors = list(check(ROOT, targets, image_edges(ROOT, exe, targets, sites), sources(ROOT)))
    guest = ROOT / 'out/bsp_guest.exe'
    if guest.exists():
        for owner, va, site in image_edges(ROOT, guest, targets, sites):
            if owner not in targets:
                errors.append(f'guest {owner or 0:08X} {site} -> {va:08X}')
    if errors:
        sys.exit('\n'.join(errors))
    print(f'retired network: {len(targets)} rows closed')


if __name__ == '__main__':
    main()
