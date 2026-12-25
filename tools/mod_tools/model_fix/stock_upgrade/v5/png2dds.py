"""PNG -> DDS DXT1 with full mips: python png2dds.py in.png out.dds"""
import sys, io, struct
from PIL import Image
def dxt1(im): b = io.BytesIO(); im.convert("RGBA").save(b, "DDS", pixel_format="DXT1"); return b.getvalue()[128:]
im = Image.open(sys.argv[1]).convert("RGB"); w, h = im.size; lv, data = 0, []
while True:
    lw, lh = max(w >> lv, 1), max(h >> lv, 1); l = im if lv == 0 else im.resize((lw, lh), Image.LANCZOS)
    data.append(dxt1(l.resize((max(lw, 4), max(lh, 4))) if lw < 4 or lh < 4 else l)); lv += 1
    if lw == 1 and lh == 1: break
hdr = bytearray(128); hdr[0:4] = b"DDS "
struct.pack_into("<7I", hdr, 4, 124, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000 | 0x80000, h, w, len(data[0]), 0, lv)
struct.pack_into("<2I4s", hdr, 76, 32, 0x4, b"DXT1"); struct.pack_into("<I", hdr, 108, 0x1000 | 0x8 | 0x400000)
open(sys.argv[2], "wb").write(bytes(hdr) + b"".join(data)); Image.open(sys.argv[2]).load(); print(sys.argv[2], w, h, lv)
