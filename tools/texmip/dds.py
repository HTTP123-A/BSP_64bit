r"""dds.py - read / write the DDS files of the game (DXT1/3/5 and 32-bit RGB) level by level, and make a full mip chain.
Decoding of a level: Pillow (a one-level DDS header in front of that level's bytes). Encoding: Pillow's DXT1/DXT3/DXT5 writer (DXT1 keeps 1-bit alpha).
Mip chain (make_chain): every level is filtered from level 0 directly (not from the level above), in linear light (sRGB 2.2 -> linear ->
Lanczos-3 area filter -> sRGB), so thin bright / dark lines (deck planks, gratings, rails) fade to their average instead of flickering.
Alpha: alpha-tested pictures (alpha of level 0 two-valued: >= 95 % of pixels <= 8 or >= 247, some <= 127) keep their alpha coverage at the 0.5 test in every level (Castano 2010: the level's alpha
is scaled until the share of pixels >= 0.5 equals level 0's), so gratings neither vanish nor fill in at a distance."""
import io, math, struct
import numpy as np
from PIL import Image

DDSD_MIPMAPCOUNT, DDPF_FOURCC, DDPF_RGB, DDPF_ALPHA = 0x20000, 0x4, 0x40, 0x1
BLOCK = {b'DXT1': 8, b'DXT2': 16, b'DXT3': 16, b'DXT4': 16, b'DXT5': 16, b'ATI1': 8, b'ATI2': 16, b'BC4U': 8, b'BC5U': 16}


class Dds:
    """header fields + the bytes of every level (2D textures; cube / volume: kind != 'tex', levels not split)"""
    def __init__(self, data, header_only=False):
        if len(data) < 128 or data[:4] != b'DDS ': raise ValueError('no DDS')
        self.data = data
        self.flags, self.h, self.w, self.pitch, self.depth, mips = struct.unpack_from('<6I', data, 8)
        self.mips_said = mips if self.flags & DDSD_MIPMAPCOUNT else 1
        self.pf_flags, = struct.unpack_from('<I', data, 80); self.fourcc = bytes(data[84:88]); self.bits, = struct.unpack_from('<I', data, 88)
        self.masks = struct.unpack_from('<4I', data, 92); self.caps, self.caps2 = struct.unpack_from('<2I', data, 108)
        self.kind = 'cube' if self.caps2 & 0x200 else 'vol' if self.caps2 & 0x200000 else 'tex'
        self.bc = BLOCK.get(self.fourcc) if self.pf_flags & DDPF_FOURCC else None
        self.levels = []
        self.readable = not (self.kind != 'tex' or (self.pf_flags & DDPF_FOURCC and not self.bc) or self.fourcc == b'DX10' or
                             (not self.pf_flags & DDPF_FOURCC and self.bits not in (8, 16, 24, 32)))
        if not self.readable or header_only: return
        at = 128
        for l in range(max(1, self.mips_said)):
            n = self.level_bytes(l)
            if at + n > len(data): break                                    # a file that ends early: the levels it has (as the game's loader)
            self.levels.append(data[at:at + n]); at += n

    def size(self, l): return max(1, self.w >> l), max(1, self.h >> l)
    def level_bytes(self, l):
        w, h = self.size(l)
        return ((w + 3) // 4) * ((h + 3) // 4) * self.bc if self.bc else w * h * (self.bits // 8)
    @property
    def full(self): return int(math.log2(max(self.w, self.h, 1))) + 1
    @property
    def fmt(self): return self.fourcc.decode('latin1') if self.bc else 'RGB%d%s' % (self.bits, 'A' if self.pf_flags & DDPF_ALPHA else '')

    def decode(self, l=0):
        """level l as an RGBA uint8 array (h, w, 4)"""
        w, h = self.size(l); hdr = bytearray(self.data[:128])
        struct.pack_into('<3I', hdr, 8, (self.flags & ~DDSD_MIPMAPCOUNT) | 0x1007, h, w); struct.pack_into('<I', hdr, 28, 1)
        if self.bc:
            struct.pack_into('<I', hdr, 20, len(self.levels[l]))
            return np.asarray(Image.open(io.BytesIO(bytes(hdr) + self.levels[l])).convert('RGBA'))
        a = np.frombuffer(self.levels[l], np.uint8).reshape(h, w, self.bits // 8).astype(np.uint32)
        v = np.zeros((h, w), np.uint32)
        for i in range(self.bits // 8): v |= a[..., i] << (8 * i)
        out = np.full((h, w, 4), 255, np.uint8)
        for c, m in enumerate(self.masks):
            if c == 3 and not self.pf_flags & DDPF_ALPHA: continue
            if not m: continue
            sh = (m & -m).bit_length() - 1; mx = m >> sh
            out[..., c] = ((v & m) >> sh) * 255 // mx
        return out


# ---- filtering -----------------------------------------------------------------------------------------------------------------------------
_TO_LIN = ((np.arange(256) / 255.0) ** 2.2).astype(np.float32)


def _resize_lin(lin, w, h):
    """float32 (H, W, C) linear -> (h, w, C): Pillow Lanczos-3 (its support grows with the reduction: a true area filter)"""
    return np.stack([np.asarray(Image.fromarray(np.ascontiguousarray(lin[..., c]), 'F').resize((w, h), Image.LANCZOS)) for c in range(lin.shape[2])], -1)


def _to_srgb(lin): return np.clip(np.round(np.clip(lin, 0, 1) ** (1 / 2.2) * 255), 0, 255).astype(np.uint8)


def _cover(a, ref=0.5): return float((a >= ref).mean())


def _keep_coverage(alpha, want, ref=0.5):
    """scale alpha (0..1 float) so that the share >= ref is `want` (binary search on the scale, as Castano 2010 / NVTT)"""
    lo, hi = 0.0, 8.0
    for _ in range(24):
        mid = (lo + hi) / 2
        if _cover(np.clip(alpha * mid, 0, 1), ref) < want: lo = mid
        else: hi = mid
    return np.clip(alpha * hi, 0, 1)


def is_normal_map(rgba0):
    """a picture of directions (names do not tell: _Bump, _n, _n_n ..): nearly every texel x 2 - 1 has length 1, and on the whole they point out of the plate"""
    v = rgba0[::4, ::4, :3].astype(np.float32) / 127.5 - 1
    return float(np.abs(np.sqrt((v ** 2).sum(-1)) - 1).mean()) < 0.08 and float(v[..., 2].mean()) > 0.7


def _directions(v, lw, lh):
    """directions -> the smaller level: the mean direction, again of length 1 (light-linear filtering would bend them, a plain mean would shorten them)"""
    m = _resize_lin(v, lw, lh); return m / np.maximum(np.sqrt((m ** 2).sum(-1, keepdims=True)), 1e-6)


def make_chain(rgba0):
    """level 0 RGBA uint8 -> list of RGBA uint8 levels down to 1x1"""
    h, w = rgba0.shape[:2]; lin = _TO_LIN[rgba0[..., :3]]; bump = rgba0[..., :3].astype(np.float32) / 127.5 - 1 if is_normal_map(rgba0) else None; a0 = rgba0[..., 3].astype(np.float32) / 255
    al8 = rgba0[..., 3]; tested = bool((al8 <= 127).any()) and float(((al8 <= 8) | (al8 >= 247)).mean()) >= 0.95   # alpha-tested = (nearly) two-valued alpha
    cov = _cover(a0) if tested else None
    out, l = [rgba0], 1
    while max(w >> (l - 1), h >> (l - 1)) > 1:
        lw, lh = max(1, w >> l), max(1, h >> l)
        rgb = _to_srgb(_resize_lin(lin, lw, lh)) if bump is None else np.clip(np.round((_directions(bump, lw, lh) + 1) * 127.5), 0, 255).astype(np.uint8)
        al = np.asarray(Image.fromarray(a0, 'F').resize((lw, lh), Image.LANCZOS)).clip(0, 1)
        if tested: al = _keep_coverage(al, cov)
        out.append(np.dstack([rgb, np.round(al * 255).astype(np.uint8)])); l += 1
    return out


# ---- writing -------------------------------------------------------------------------------------------------------------------------------
def _enc(rgba, fourcc):
    h, w = rgba.shape[:2]
    if w < 4 or h < 4:                                                      # a block is 4x4: repeat the pixels (the sampler reads only w x h)
        rgba = np.pad(rgba, ((0, max(0, 4 - h)), (0, max(0, 4 - w)), (0, 0)), mode='edge')
    b = io.BytesIO(); Image.fromarray(rgba, 'RGBA').save(b, 'DDS', pixel_format=fourcc.decode()); return b.getvalue()[128:]


def write(src, levels, path=None, keep0=False):
    """a DDS with the header of src (same format) and these RGBA levels; DXT2/4 are written as DXT3/5, 32-bit stays 32-bit A8R8G8B8 / X8R8G8B8"""
    w, h = levels[0].shape[1], levels[0].shape[0]; hdr = bytearray(src.data[:128])
    if src.bc:
        four = {b'DXT2': b'DXT3', b'DXT4': b'DXT5'}.get(src.fourcc, src.fourcc)
        if four not in (b'DXT1', b'DXT3', b'DXT5'): raise ValueError('cannot write ' + four.decode('latin1'))
        body = [src.levels[0] if (keep0 and four == src.fourcc) else _enc(levels[0], four)] + [_enc(l, four) for l in levels[1:]]; hdr[84:88] = four
        struct.pack_into('<I', hdr, 20, len(body[0])); flags = (src.flags | 0x1007 | DDSD_MIPMAPCOUNT | 0x80000) & ~0x8
    else:
        if src.bits == 24 and tuple(src.masks[:3]) == (0xFF0000, 0xFF00, 0xFF):   # 24-bit B8G8R8 (skies, prop masks): stays 24-bit
            body = [src.levels[0] if keep0 else np.dstack([levels[0][..., 2], levels[0][..., 1], levels[0][..., 0]]).tobytes()] + \
                   [np.dstack([l[..., 2], l[..., 1], l[..., 0]]).tobytes() for l in levels[1:]]
            struct.pack_into('<I', hdr, 20, w * 3); flags = (src.flags | 0x1007 | DDSD_MIPMAPCOUNT | 0x8) & ~0x80000
            struct.pack_into('<3I', hdr, 8, flags, h, w); struct.pack_into('<I', hdr, 28, len(levels)); struct.pack_into('<I', hdr, 108, src.caps | 0x1000 | 0x8 | 0x400000)
            data = bytes(hdr) + b''.join(body)
            if path: open(path, 'wb').write(data)
            return data
        if src.bits != 32: raise ValueError('only 32-bit RGB and 24-bit B8G8R8 are written')
        has_a = bool(src.pf_flags & DDPF_ALPHA); struct.pack_into('<5I', hdr, 88, 32, 0xFF0000, 0xFF00, 0xFF, 0xFF000000 if has_a else 0)
        body = [np.dstack([l[..., 2], l[..., 1], l[..., 0], l[..., 3] if has_a else np.full(l.shape[:2], 255, np.uint8)]).tobytes() for l in levels]
        struct.pack_into('<I', hdr, 20, w * 4); flags = (src.flags | 0x1007 | DDSD_MIPMAPCOUNT | 0x8) & ~0x80000
    struct.pack_into('<3I', hdr, 8, flags, h, w); struct.pack_into('<I', hdr, 28, len(levels))
    struct.pack_into('<I', hdr, 108, src.caps | 0x1000 | 0x8 | 0x400000)
    data = bytes(hdr) + b''.join(body)
    if path: open(path, 'wb').write(data)
    return data


def remip(data):
    """bytes of a DDS -> bytes with a full chain made from its level 0 (make_chain); level 0 keeps its bytes (block formats: not re-encoded)"""
    d = Dds(data); return write(d, make_chain(d.decode(0)), keep0=True)
