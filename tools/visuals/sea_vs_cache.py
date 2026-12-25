"""sea_vs_cache.py TREE SHADERS OUT - the sea's vertex shaders with the ship wake in them (bsp_r4host_wake.inl patchVs: the game's text + wake_s2.hlsli + wkVsHeight),
compiled on Windows into shader cache entries, for lx_variant.sh: the Linux program looks them up by their text, a changed wake_s2.hlsli needs new ones.
SHADERS = the folder with shaders_sm5 (local.json "shaders"). Appends to OUT/index.tsv. Proof: for the unchanged tree the keys are the package's own."""
import json, re, sys
from pathlib import Path
from sun_cache import compile_ps, fnv
HOST = "src/x64/renderer/src/host_dx11/"
def texts(tree, shaders, wake=None):
    host = (Path(tree) / HOST / "bsp_r4host_wake.inl").read_bytes().decode("utf8").replace("\r\n", "\n"); f = host.split("static bool patchVs(Shader& s) {")[1].split("\n}\n")[0]
    lit = lambda t: json.loads('"' + t + '"')
    str_ = r'"((?:[^"\\]|\\.)*)"'
    fn = "".join(lit(m) for l in f.split("static const char* vsFn =")[1].split('"}\\n";')[0].split("\n") for m in re.findall(r"^\s*" + str_, l)) + "}\n"
    anchor, main_at = lit(re.search(r"anchor = " + str_, f)[1]), lit(re.search(r"mainAt = " + str_, f)[1]); line = lit(re.search(r"src\.insert\(a \+ anchor\.size\(\), " + str_, f)[1])
    wake = wake or (Path(tree) / HOST / "ocean_v5/wake_s2.hlsli").read_text(encoding="utf8")
    wake = "".join(l.rstrip("\r\n") + "\n" for l in wake.splitlines(True))
    for n in ("ocean_vertexsampler0F3.vso", "ocean_vertexsampler0T3.vso"):
        s = (Path(shaders) / "shaders_sm5" / (n + ".hlsl")).read_bytes().decode("utf8"); a, m = s.index(anchor), s.index(main_at)
        s = s[:a + len(anchor)] + line + s[a + len(anchor):]
        yield n + "|wake", (s[:m] + wake + "\n" + fn + s[m:]).encode()
def key(s): return "%016x" % fnv(b"bspsc1\0vs_5_0\0main\0" + b"34816\0\0" + s)
if __name__ == "__main__":
    out = Path(sys.argv[3]); rows = []
    for n, s in texts(sys.argv[1], sys.argv[2]):
        b = compile_ps(s, b"main", 34816, b"vs_5_0"); (out / (key(s) + ".dxbc")).write_bytes(b)
        rows.append("\t".join([key(s), n, "main", "vs_5_0", "34816", str(len(b)), "%016x" % fnv(b), "%016x" % fnv(s), ""]) + "\n")
    with open(out / "index.tsv", "a", newline="\n") as f: f.write("".join(rows))
    print("sea VS with the wake", *[r.split("\t")[0] for r in rows])
