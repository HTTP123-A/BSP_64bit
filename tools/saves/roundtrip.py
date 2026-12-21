"""Run from the repository root with the backup directory as argument."""
import ctypes as c
c.windll.kernel32.SetErrorMode(3)
import collections
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
import zlib

MASK = bytes.fromhex('c7040f48fe4c')
KINDS = ('quick', 'player', 'game', 'options.txt', 'killcount.json', 'unlocked.json')
LIMIT = 64 << 20


def mask(data):
    return bytes(a ^ b for a, b in zip(data, MASK)) + data[6:]


def pack(text):
    blocks = []
    for start in range(0, len(text), 65536):
        body = zlib.compress(text[start:start+65536])
        blocks.append(mask(struct.pack('<I', len(body)) + body))
    return b''.join(blocks)


def unpack(data):
    out = bytearray()
    pos = 0
    if not data:
        raise ValueError('block.length')
    while pos < len(data):
        head = mask(data[pos:pos+6])
        if len(head) < 6:
            raise ValueError('block.header')
        length = int.from_bytes(head[:4], 'little')
        end = pos + 4 + length
        if length < 8 or end > len(data):
            raise ValueError('block.length')
        body = head[4:] + data[pos+6:end]
        if body[:2] != b'\x78\x9c':
            raise ValueError('block.zlib_header')
        decoder = zlib.decompressobj(-15)
        try:
            chunk = decoder.decompress(body[2:], 65537)
        except zlib.error:
            raise ValueError('block.deflate') from None
        if len(chunk) > 65536 or len(out)+len(chunk) > LIMIT:
            raise ValueError('block.size')
        if not decoder.eof or len(decoder.unused_data) != 4:
            raise ValueError('block.length')
        if zlib.adler32(chunk) != int.from_bytes(decoder.unused_data, 'big'):
            raise ValueError('block.adler32')
        out.extend(chunk)
        pos = end
    return bytes(out)


def lua(text, root):
    # Keep ordered pairs, including duplicate keys. Never execute Lua.
    stream = io.BytesIO(text)
    scalar = rb'(?:"(?:[^"\\\n]|\\.)*"|-?\d+(?:\.\d+)?|true|false)'
    field = re.compile(rb'\[(' + scalar + rb')\] = (' + scalar + rb',|\{)\n')
    if stream.readline() != root + b' = {\n':
        raise ValueError('root')

    def table(depth):
        if depth > 64:
            raise ValueError('depth')
        indent = b'\t' * depth
        rows = []
        while True:
            line = stream.readline()
            if line == indent[1:] + (b'},\n' if depth > 1 else b'}\n'):
                return rows
            m = field.fullmatch(line, depth)
            if not line.startswith(indent) or not m:
                raise ValueError('table.field')
            key, value = m.groups()
            rows.append((key, table(depth+1) if value == b'{' else value[:-1]))

    def write(rows, depth):
        yield b'{\n'
        for key, value in rows:
            yield b'\t'*depth + b'[' + key + b'] = '
            if isinstance(value, list):
                yield from write(value, depth+1)
            else:
                yield value
            yield b',\n'
        yield b'\t'*(depth-1) + b'}'

    tree = table(1)
    if stream.read():
        raise ValueError('root.trailing')
    return root + b' = ' + b''.join(write(tree, 1)) + b'\n'


def compare(data, reference):
    text = unpack(data)
    if text != reference:
        pattern = rb'\["count"\] = (-?\d+),'
        if re.findall(pattern, text) != re.findall(pattern, reference):
            raise ValueError('missionScores.count')
        raise ValueError('payload')


def plants(data, text, rebuild):
    def flip(b, i):
        return b[:i] + bytes([b[i] ^ 1]) + b[i+1:]
    m = re.search(rb'\["count"\] = (\d+),', text)
    if not m:
        return False
    for changed, expected in [(flip(data, 0), 'block.length'),
                              (flip(data, len(data)-1), 'block.adler32'),
                              (pack(flip(text, m.start(1))), 'missionScores.count'),
                              (data[:-1], 'block.length')]:
        dst = c.create_string_buffer(len(changed))
        rc = rebuild(1, changed, len(changed), dst)
        if expected != "missionScores.count" and rc != 1:
            raise ValueError("cpp.plant")
        if expected == "missionScores.count" and not rc and dst.raw == data:
            raise ValueError("cpp.counter")
        try:
            compare(changed, text)
        except ValueError as err:
            if str(err) == expected:
                print('refused', expected)
                continue
        raise ValueError('plant')
    return True


def main(root):
    subprocess.run(['cmd', '/c', r'tools\saves\build.cmd'], check=True,
                   creationflags=subprocess.IDLE_PRIORITY_CLASS)
    rebuild = c.CDLL(str(Path('out/v1/offline.dll').resolve())).rebuild
    rebuild.argtypes = [c.c_uint, c.c_char_p, c.c_size_t, c.c_void_p]
    seen = {}
    counts = collections.Counter()
    planted = False
    folders = [root/'saves', *(p/'saves' for p in root.glob('*_pre_*') if p.is_dir())]
    print('folders', len(folders), 'present', sum(p.is_dir() for p in folders))
    for folder in folders:
        for p in folder.rglob('*'):
            if not p.is_file():
                continue
            if p.stat().st_size > LIMIT:
                counts['failed.size'] += 1
                continue
            data = p.read_bytes()
            digest = hashlib.md5(data).digest()
            name = p.name.lower()
            kind = name if name in KINDS or name == 'valid' else p.suffix
            if digest in seen:
                if seen[digest] != kind:
                    counts['failed.kind'] += 1
                counts['duplicates'] += 1
                continue
            seen[digest] = kind
            try:
                if name == 'valid':
                    if data:
                        raise ValueError('valid.size')
                    counts['valid'] += 1
                    continue
                if name not in KINDS:
                    if p.suffix not in ('.json', '.ini', '.log'):
                        raise ValueError('unknown.file')
                    counts['unknownBytes'+p.suffix] += len(data)
                    if p.suffix == '.json':
                        json.loads(data)
                    # Backup metadata and logs have no game codec.
                    if b''.join(data.splitlines(True)) != data:
                        raise ValueError('sidecar')
                    counts['sidecar'+p.suffix] += 1
                    continue
                k = KINDS.index(name)
                text = unpack(data) if k < 3 else data
                if k < 3:
                    if k == 1 and not planted:
                        planted = plants(data, text, rebuild)
                    result = pack(lua(text, (b'Options', b'PlayerProfile', b'BSP_Chk_Save')[k]))
                elif k == 3:
                    result = b''.join(b' '.join(row.split()) + b'\r\n' for row in text.splitlines())
                else:
                    result = json.dumps(json.loads(text), separators=(',', ':')).encode()
                if result != data:
                    raise ValueError('python.bytes')
                counts[name+'.python'] += 1
                dst = c.create_string_buffer(len(data))
                rc = rebuild(min(k, 4), data, len(data), dst)
                if rc or dst.raw != data:
                    raise ValueError('cpp.bytes.'+str(rc))
                counts[name+'.cpp'] += 1
            except (ValueError, RecursionError) as err:
                reason = str(err) if type(err) is ValueError and re.fullmatch('[A-Za-z0-9_.]+', str(err)) else 'syntax'
                counts['failed.'+reason] += 1
    for row in Path(__file__).with_name('sidecars.tsv').read_text().splitlines()[1:]:
        ext, _, _, _, _, ceiling, _ = row.split('\t')
        if counts['unknownBytes'+ext] > int(ceiling):
            counts['failed.unknownBytes'+ext] += 1
    print(len(seen), dict(counts))
    return int(not planted or not counts['valid'] or not counts['quick.cpp'] or not counts['options.txt.cpp']
               or any(key.startswith('failed') for key in counts))


if __name__ == '__main__':
    sys.exit(main(Path(sys.argv[1])))
