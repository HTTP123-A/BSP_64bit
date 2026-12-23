# fsbio.py - SFX_1223: read the game's FSB4 banks (Xbox IMA ADPCM, PCM16, MPEG) and write FSB4 PCM16 banks with the same subsounds in the
# same order (planes.fev plays bank + index). Layout as src/x64/imports/fsb.h Parse34: 48 B header "FSB4", n, shdrsize, datasize, version, mode,
# zero[8], hash[16]; 80 B sample headers (size, name[30], frames, csize, loopstart, loopend, mode, freq, vol, pan, pri, channels, mindist, maxdist,
# varfreq, varvol, varpan); data padded to 32 B. Read only on the game folder; writes only where told.
import io, struct
import numpy as np, soundfile as sf

S_3D_ANY = 0x101000   # 3D, HW3D
S_LOOP_OFF, S_LOOP_NORMAL, S_LOOP_BIDI, S_8BITS, S_16BITS, S_MONO, S_STEREO, S_MPEG, S_IMA, S_IMASTEREO = 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x200, 0x400000, 0x20000000
B_BASICHEADERS = 0x2
STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337,
        371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894,
        6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
IDX = [-1, -1, -1, -1, 2, 4, 6, 8]

def parse(data):
    """-> (bank dict, [sample dicts]); every sample keeps its raw 80 B header and raw data"""
    d = data; assert d[:4] == b'FSB4', 'not FSB4'
    n, shs, ds, ver, mode = struct.unpack_from('<5I', d, 4)
    bank = dict(version=ver, mode=mode, head=d[:48]); at = 48; off = 48 + shs; out = []
    assert not (mode & B_BASICHEADERS), 'basic headers not handled'
    for i in range(n):
        size, = struct.unpack_from('<H', d, at); hdr = d[at:at + size]
        name = d[at + 2:at + 32].split(b'\0')[0].decode('latin1')
        frames, csize, ls, le, smode, freq = struct.unpack_from('<6I', d, at + 32)
        vol, pan, pri, ch = struct.unpack_from('<HhHH', d, at + 56)
        out.append(dict(name=name, frames=frames, csize=csize, loop0=ls, loop1=le, mode=smode, freq=freq, ch=max(1, ch), hdr=hdr, data=d[off:off + csize]))
        at += size; off += csize; off = (off + 31) & ~31
    return bank, out

def _ima(data, ch, n):
    out = np.zeros((len(data) // (36 * ch) * 64, ch), np.int16); b = 0; pos = 0
    while pos + 36 * ch <= len(data):
        for c in range(ch):
            p, i = struct.unpack_from('<hB', data, pos + 4 * c); i = min(i, 88); q = pos + 4 * ch; buf = []
            for k in range(8):
                for byte in data[q + (k * ch + c) * 4: q + (k * ch + c) * 4 + 4]:
                    for nib in (byte & 15, byte >> 4):
                        st = STEP[i]; dl = st >> 3
                        if nib & 4: dl += st
                        if nib & 2: dl += st >> 1
                        if nib & 1: dl += st >> 2
                        p = p - dl if nib & 8 else p + dl
                        p = -32768 if p < -32768 else (32767 if p > 32767 else p)
                        i += IDX[nib & 7]; i = 0 if i < 0 else (88 if i > 88 else i)
                        buf.append(p)
            out[b * 64:b * 64 + 64, c] = buf
        pos += 36 * ch; b += 1
    return out[:n]

def decode(s):
    """float64 (frames, ch) at s['freq']"""
    m = s['mode']
    if m & S_IMA: x = _ima(s['data'], s['ch'], s['frames']).astype(np.float64) / 32768.0
    elif m & S_MPEG:
        x, _ = sf.read(io.BytesIO(s['data']), dtype='float64', always_2d=True); x = x[:s['frames']]
    elif m & S_8BITS: raise ValueError('PCM8 not used by the layer')
    else: x = np.frombuffer(s['data'], '<i2').reshape(-1, s['ch'])[:s['frames']].astype(np.float64) / 32768.0
    return x

def pcm16_header(orig, frames, ch, rate):
    """the original 80 B header with the PCM16 fields; name, volume, pan, priority, distances kept"""
    h = bytearray(orig['hdr'][:80].ljust(80, b'\0')); struct.pack_into('<H', h, 0, 80)
    mode = orig['mode'] & ~(S_IMA | S_MPEG | S_IMASTEREO | S_MONO | S_STEREO | S_8BITS | S_LOOP_OFF | S_LOOP_NORMAL | S_LOOP_BIDI)
    mode |= S_16BITS | (S_STEREO if ch == 2 else S_MONO) | (orig['mode'] & (S_LOOP_OFF | S_LOOP_NORMAL | S_LOOP_BIDI))   # loop flags as the original (the game's banks have none: the event loops)
    struct.pack_into('<6I', h, 32, frames, frames * ch * 2, 0, max(0, frames - 1), mode, rate); struct.pack_into('<H', h, 62, ch)
    return bytes(h)

def write(bank, items):
    """items: [(header 80 B, data bytes)] in the original order -> FSB4 bytes"""
    hdrs = b''.join(h for h, _ in items); data = b''; pos = 48 + len(hdrs)   # padding to 32 B of the FILE offset, as the readers count (fsb.h Parse34)
    for _, x in items: pad = (-(pos + len(x))) % 32; data += x + b'\0' * pad; pos += len(x) + pad
    head = bytearray(bank['head']); struct.pack_into('<5I', head, 4, len(items), len(hdrs), len(data), bank['version'], bank['mode'] & ~B_BASICHEADERS)
    head[24:48] = b'\0' * 24
    return bytes(head) + hdrs + data

def to_pcm16(x):
    return np.clip(np.round(x * 32767.0), -32768, 32767).astype('<i2').tobytes()
