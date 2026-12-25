"""sun_cache.py TREE OUT - the two sun pass shaders of TREE compiled on Windows into shader cache entries (key and index row of shader_cache.inl), for lx_variant.sh."""
import ctypes as ct, sys
from pathlib import Path
ct.windll.kernel32.SetErrorMode(3)
def fnv(b, h=1469598103934665603):
    for x in b: h = ((h ^ x) * 0x100000001b3) & (2**64 - 1)
    return h
def compile_ps(src, entry, flags=1 << 15, target=b"ps_5_0"):
    code, err = ct.c_void_p(), ct.c_void_p()
    hr = ct.windll.d3dcompiler_47.D3DCompile(src, ct.c_size_t(len(src)), b"sun", None, None, entry, target, flags, 0, ct.byref(code), ct.byref(err))
    def blob(p):
        t = ct.cast(p, ct.POINTER(ct.POINTER(ct.c_void_p))).contents
        return ct.string_at(ct.WINFUNCTYPE(ct.c_void_p, ct.c_void_p)(t[3])(p), ct.WINFUNCTYPE(ct.c_size_t, ct.c_void_p)(t[4])(p))
    if hr < 0: raise SystemExit("sun_cache: " + (blob(err).decode() if err else hex(hr)))
    return blob(code)
def source(tree):
    t = (Path(tree) / "src/x64/renderer/src/host_dx11/bsp_r4host_post.inl").read_bytes().decode("utf8").replace("\r\n", "\n")
    return t.split("namespace sunpost {")[1].split('R"(')[1].split(')"')[0].encode()
if __name__ == "__main__":
    s, out = source(sys.argv[1]), Path(sys.argv[2]); rows = []
    for e in ("mask", "shafts"):
        b = compile_ps(s, e.encode()); k = "%016x" % fnv(b"bspsc1\0ps_5_0\0" + e.encode() + b"\0" + b"32768\0" + b"\0" + s)
        (out / (k + ".dxbc")).write_bytes(b); rows.append("\t".join([k, "sun", e, "ps_5_0", "32768", str(len(b)), "%016x" % fnv(b), "%016x" % fnv(s), ""]) + "\n")
    (out / "index.tsv").write_text("".join(rows), newline="\n"); print("sun shaders", *[r.split("\t")[0] for r in rows])
