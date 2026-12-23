"""m6_check.py - linux_m5 (plan M6): verdict of m6_saveload.sh.  python3 m6_check.py A_BOOT B_BOOT SAVES_DIR
A (save run): the checkpoint saved ("CKPT saved true") and read back equal ("same as saved true"), mission ran, no fault.
B (a new process on A's profile, resume=1): the profile has the checkpoint (probe > 0), the script loaded it ("CKPT load done true"), units listed
after the load, no fault. SAVES_DIR: every save file of A's profile that is a game save (masked zlib blocks, as tools/saves/roundtrip.py reads
them) decodes = the Windows file format; sha256 and size printed. Exit 0 PASS, 1 FAIL."""
import hashlib
import os
import re
import struct
import sys
import zlib

MASK = bytes.fromhex('c7040f48fe4c')
BAD = re.compile(r'guest fault|unhandled|STOP:|import without shim|gstop')


def mask(d):
    return bytes(a ^ b for a, b in zip(d, MASK)) + d[6:]


def unpack(data):   # tools/saves/roundtrip.py unpack (the Windows save block format)
    out, pos = bytearray(), 0
    if not data:
        raise ValueError('empty')
    while pos < len(data):
        head = mask(data[pos:pos + 6])
        if len(head) < 6:
            raise ValueError('block.header')
        n = int.from_bytes(head[:4], 'little'); end = pos + 4 + n
        if n < 8 or end > len(data):
            raise ValueError('block.length')
        body = head[4:] + data[pos + 6:end]
        if body[:2] != b'\x78\x9c':
            raise ValueError('block.zlib_header')
        dec = zlib.decompressobj(-15); chunk = dec.decompress(body[2:], 65537)
        if not dec.eof or len(dec.unused_data) != 4 or zlib.adler32(chunk) != int.from_bytes(dec.unused_data, 'big'):
            raise ValueError('block.adler32')
        out += chunk; pos = end
    return bytes(out)


def main(a_boot, b_boot, saves):
    A = open(a_boot, encoding='utf-8', errors='replace').read(); B = open(b_boot, encoding='utf-8', errors='replace').read(); why = []
    if not re.search(r'lua: CKPT saved true', A): why.append('A: no "CKPT saved true"')
    if not re.search(r'lua: CKPT read back .*same as saved true', A): why.append('A: no read-back "same as saved true"')
    if 'MISSION loaded: id' not in A: why.append('A: mission not loaded')
    m = re.search(r'checkpoint probe \S+: profile has a checkpoint (\d+)', B)
    if not m or m.group(1) == '0': why.append('B: the profile has no checkpoint (probe %s)' % (m.group(1) if m else 'missing'))
    if not re.search(r'lua: CKPT load done true', B): why.append('B: no "CKPT load done true"')
    pa = re.search(r'lua: CKPT before save t (\S+) planes (\d+)', A); pb = re.search(r'lua: CKPT after load \+10s t (\S+) planes (\d+)', B)
    if not pb: why.append('B: no unit list after the load')
    for tag, t in (('A', A), ('B', B)):
        bad = [l for l in t.splitlines() if BAD.search(l)]
        if bad: why.append(f'{tag}: {len(bad)} fault lines, first: {bad[0].strip()[:100]}')
    files = []
    for root, _, names in os.walk(saves):
        for n in sorted(names):
            p = os.path.join(root, n); d = open(p, 'rb').read()
            try:
                text = unpack(d); files.append(f'{os.path.relpath(p, saves)} {len(d)} B sha256 {hashlib.sha256(d).hexdigest()[:16]} decodes {len(text)} B')
            except ValueError as e:
                files.append(f'{os.path.relpath(p, saves)} {len(d)} B (no save blocks: {e})')
    for f in files: print('  save file: ' + f)
    if not any('decodes' in f for f in files): why.append('no save file of the Windows block format in A\'s profile')
    facts = 'saved at %s s with %s planes; loaded in a new process, %s planes 10 s after the load' % (pa.group(1) if pa else '?', pa.group(2) if pa else '?', pb.group(2) if pb else '?')
    print(('M6 PASS ' if not why else 'M6 FAIL ') + facts + ('' if not why else ' | ' + '; '.join(why)))
    return 0 if not why else 1


if __name__ == '__main__':
    sys.exit(main(*sys.argv[1:4]))
