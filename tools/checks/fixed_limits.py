"""Review counter writes, string copies and generated stack arrays in the player sources."""
import ctypes
if hasattr(ctypes, 'windll'):
    ctypes.windll.kernel32.SetErrorMode(3)

import hashlib
import os
import re
import sys
import struct
import capstone
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CLEAN = ROOT / 'src/x64/clean'
NOTES = Path(__file__).with_suffix('.tsv')
PUSH = re.compile(rb'\b(\w+)\s*\[\s*(?:\+\+[\w.>\-]+|[\w.>\-]+\+\+)\s*\]\s*(?:\.|=(?!=))')
SEPARATE = re.compile(rb'\b(\w+)\s*\[\s*([\w.>\-]+)\s*\]\s*(?:\.\w+\s*)?=(?!=)[^;]{1,200};\s*(?:exe::\w+\([^;]*\);\s*)?(?:\+\+\2|\2\+\+|\2\s*\+=\s*1)\s*;')
CTOR = re.compile(rb'vector_constructor_iterator\s*\(\s*&local[.\w]*,\s*\d+,\s*(\d+),')
ROW = re.compile(rb'(?m)^\s*//\s*([\da-fA-F]{6,8})\s*$')


# A stack vector built with a constant element count and stride.
FRAME = re.compile(rb'\x6a(.)\x6a(.)\x8d[\x44\x4c\x54\x5c\x74\x7c\x84\x8c\x94\x9c\xb4\xbc]\x24(?:.|....)[\x50-\x57]\xe8', re.S)
OFFSET_COPY = re.compile(rb'addressOf\((local\w*)\)\s*-\s*addressOf\(self\)\);[^{}]{0,120}do\s*\{[^}]{0,240}at<u8>\(self,\s*\w+\)\s*=')
STRING_COPY = re.compile(rb'\b(?:strcpy|wcscpy|strcat)\s*\(\s*(\w+)\s*,')
TOKEN_COPY = re.compile(rb'auto\*\s+(\w+)\s*=\s*as<\w+>\(local\.\w+\);\s*do\s*\{[^}]*?\1->\w+\s*=.*?\1\s*=\s*advance\(\1, 1\)', re.S)
LOOP = re.compile(rb'for\s*\(\s*(?:\w+\s+)?(\w+)\s*=\s*0[uU]?\s*;\s*\1\s*<\s*([\w.>\-]+)\s*;[^)]*\)\s*\{?\s*(\w+)\[\1\]\s*=(?!=)')


def stack_vectors(image):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for match in FRAME.finditer(image):
        end = match.end()
        if end + 4 > len(image):
            continue
        target = 0x400000 + end + 4 + struct.unpack_from('<i', image, end)[0]
        if target == 0x403560:
            instructions = list(md.disasm_lite(image[match.start():end + 4], match.start() + 0x400000))
            if [i[2] for i in instructions] == ['push', 'push', 'lea', 'push', 'call']:
                yield instructions[-1][0], match[1][0], match[2][0]


def scan(path):
    return inspect(path, path.read_bytes())


def inspect(path, code):
    if b'[' not in code and b'vector_constructor_iterator' not in code and b'advance(' not in code:
        return []
    hits = []
    if (b'++' in code or b'+=' in code) and b']' in code:
        hits.extend(PUSH.finditer(code))
        hits.extend(SEPARATE.finditer(code))
    if b'strcpy' in code or b'wcscpy' in code or b'strcat' in code:
        for copy in STRING_COPY.finditer(code):
            if re.search(rb'\b' + copy[1] + rb'\s*\[\w+\]\s*(?:\{\}|;)', code[:copy.start()]):
                hits.append(copy)
    if b'advance(' in code and b'(local.' in code:
        hits.extend(TOKEN_COPY.finditer(code))
    if b'addressOf(local' in code:
        hits.extend(OFFSET_COPY.finditer(code))
    if b'for' in code and re.search(rb'\[(?:\d+|k[A-Z]\w*)\]\s*(?:=\s*)?(?:\{\}|;)', code):
        for loop in LOOP.finditer(code):
            if not loop[2].isdigit() and re.search(rb'\b' + loop[3] + rb'\[(?:\d+|k[A-Z]\w*)\]\s*(?:=\s*)?(?:\{\}|;)', code[:loop.start()]):
                hits.append(loop)
    if b'vector_constructor_iterator' in code:
        hits.extend(CTOR.finditer(code))
    if not hits:
        return []
    digest = hashlib.sha256(code.replace(b'\r\n', b'\n')).hexdigest()
    rows = list(ROW.finditer(code))
    results = []
    for hit in hits:
        address = next((m[1].decode().upper() for m in reversed(rows) if m.start() < hit.start()), '-')
        name = hit[3 if hit.re is LOOP else 1].decode()
        line = code.count(b'\n', 0, hit.start()) + 1
        results.append((path.relative_to(CLEAN).as_posix(), address, name, digest, line))
    return results


def sources():
    def failed(error):
        raise error
    for folder, dirs, files in os.walk(CLEAN, onerror=failed):
        dirs[:] = [d for d in dirs if d not in ('tests', 'obj')]
        for name in files:
            if name.endswith(('.cpp', '.h', '.hpp', '.inc', '.c', '.inl')):
                yield Path(folder) / name


def main():
    reviewed = set()
    for line in NOTES.read_text(encoding='utf8').splitlines():
        if line and not line.startswith('#'):
            path, address, name, digest, reason = line.split('\t')
            if reason.strip():
                reviewed.add((path, address, name, digest))
    exe = Path(os.environ.get('BSP_GAME_EXE', ROOT / 'assets/ref/bsp_hybrid.exe'))
    image = exe.read_bytes()
    frames = list(stack_vectors(image))
    if not frames:
        sys.exit('fixed_limits: reference stack vector missing')
    bad = 0
    for pc, count, stride in frames:
        names = ROOT / 'tools/lifter/names/bsp_names.tsv'
        va = max(int(line[:8], 16) for line in names.read_bytes().splitlines() if int(line[:8], 16) <= pc)
        digest = hashlib.sha256(image[va - 0x400000:pc + 5 - 0x400000]).hexdigest()
        if ('exe', '%06X' % va, '%dx%d' % (count, stride), digest) not in reviewed:
            print('unreviewed stack vector at %08X: %d x %d' % (pc, count, stride))
            bad += 1
    # The small headers dominate file open time. Read them in batches.
    paths = list(sources())
    def batch(group):
        return [hit for path in group for hit in scan(path)]
    with ThreadPoolExecutor(12) as pool:
        for hits in pool.map(batch, (paths[i:i+24] for i in range(0, len(paths), 24))):
            for *key, line in hits:
                if tuple(key) not in reviewed:
                    print(*key, line, sep='\t')
                    bad += 1
    print('fixed_limits: %d unreviewed writes' % bad)
    return int(bool(bad))


if __name__ == '__main__':
    sys.exit(main())
