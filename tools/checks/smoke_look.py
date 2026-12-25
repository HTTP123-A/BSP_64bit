"""look_smoke (lookrender 23/12) offline check of the smoke patch (renderer/src/host_dx11/look_smoke_patch.h, used by compileCached). Windows, Python 3.
  python -B tools/checks/smoke_look.py [shaders_sm5 dir] [--dump DIR]   (default C:/BSP/BSP_Source/assets/shaders/shaders_sm5)
  --dump DIR: also write the Low / High blobs as shader cache entries (<key>.dxbc + index.tsv, shader_cache.inl's key) for the Linux
  (DXVK-native, no compiler) package; the stock texts need none (Off reads the shipped cso_v4 blob).
The patch itself is compiled (MSVC cl through vcvars64, idle priority) into a small driver that does what compileCached does:
  text = patchAlphaTest(stock)  (the from / to strings are read from bsp_r4host.cpp)
  level = looksmoke::levelFor(file, true, setting); if level: looksmoke::apply(file, text, level)
then every text is compiled with D3DCompile ps_5_0, OPTIMIZATION_LEVEL3 | ENABLE_STRICTNESS (compileSrc's flags, d3dcompiler_47).
1. setting 0: every target gives the stock text and the stock blob, byte for byte, = the shipped cso_v4 blob (Off = the stock pixels);
2. settings 1 / 2: every target (10 PS) is patched, compiles, levels differ from the stock and from each other; non-targets (the reflect /
   underwater / shadow modes of the same families, the VS, a ship PS) stay the stock text at every setting;
3. instruction counts (D3DDisassemble "instruction slots", texture reads) per level;
Plants (each must be caught): levelFor without its "setting <= 0" gate (the patch leaks into Off), a stock text without the frame blend line
(apply must refuse it and leave the text as it was), a syntax error in the HLSL helpers (must not compile)."""
import ctypes as ct, glob, os, re, shutil, subprocess, sys, tempfile
from pathlib import Path
ct.windll.kernel32.SetErrorMode(3)

ROOT = Path(__file__).resolve().parents[2]
HOST = ROOT / "src/x64/renderer/src/host_dx11"
HDR = HOST / "look_smoke_patch.h"
ARGS = [a for a in sys.argv[1:] if not a.startswith("--")]
DUMP = Path(sys.argv[sys.argv.index("--dump") + 1]) if "--dump" in sys.argv else None
if DUMP: ARGS.remove(str(sys.argv[sys.argv.index("--dump") + 1]))
SM5 = Path(ARGS[0]) if ARGS else Path("C:/BSP/BSP_Source/assets/shaders/shaders_sm5")
TMP = Path(os.environ.get("TEMP", tempfile.gettempdir())) / "smoke_look"
IDLE = 0x40   # IDLE_PRIORITY_CLASS
TARGETS = ["particleaxialsprite_%s%s3.pso.hlsl" % (n, ft) for n in ("n1s10", "n0s18", "n0s19", "n0s08", "n0s09") for ft in "FT"]
OTHERS = ["particleaxialsprite_n1s11T3.pso.hlsl", "particleaxialsprite_n1s13T3.pso.hlsl", "particleaxialsprite_n1s16T3.pso.hlsl", "particleaxialsprite_n1s00T3.pso.hlsl",
          "particleaxialsprite_n0s010T3.pso.hlsl", "particleaxialsprite_n0s111T3.pso.hlsl", "particleaxialsprite_n0s06T3.pso.hlsl", "particleaxialsprite_n1s10T3.vso.hlsl",
          "blendparticles0T3.pso.hlsl", "particlefloating4T3.pso.hlsl"]
DRIVER = r'''#include "look_smoke_patch.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
// driver <setting> <file name> <in> <out>: what compileCached does with the text (after patchAlphaTest); prints the level, exit 2 = apply refused
int main(int argc, char** argv) {
    if (argc != 5) return 3;
    std::ifstream f(argv[3], std::ios::binary); std::stringstream ss; ss << f.rdbuf(); std::string src = ss.str();
    const std::string name = argv[2]; const bool ps = name.find(".pso.") != std::string::npos;
    const int level = looksmoke::levelFor(name, ps, atoi(argv[1]));
    int rc = 0; std::string why;
    if (level && !looksmoke::apply(name, src, level, &why)) { std::cout << "REFUSED " << why << "\n"; rc = 2; }
    std::ofstream(argv[4], std::ios::binary) << src;
    std::cout << "level " << level << "\n";
    return rc;
}
'''


def vcvars():
    c = sorted(glob.glob("C:/Program Files*/Microsoft Visual Studio/*/*/VC/Auxiliary/Build/vcvars64.bat"))
    if not c: raise SystemExit("smoke_look: no MSVC vcvars64.bat (Visual Studio Build Tools)")
    return c[-1]


def build_driver(header_text, tag):
    d = TMP / tag; d.mkdir(parents=True, exist_ok=True)
    (d / "look_smoke_patch.h").write_text(header_text, encoding="utf8", newline="\n")
    (d / "driver.cpp").write_text(DRIVER, encoding="utf8", newline="\n")
    bat = d / "b.bat"
    bat.write_text('@set "PATH=%%PATH%%;C:\\Program Files (x86)\\Microsoft Visual Studio\\Installer"\r\n@call "%s" >nul\r\ncl /nologo /std:c++17 /EHsc /O1 /W4 /WX /I. driver.cpp /Fe:driver.exe >build.log 2>&1\r\n' % vcvars(), encoding="mbcs")
    r = subprocess.run(["cmd", "/c", str(bat)], cwd=d, creationflags=IDLE)
    if r.returncode or not (d / "driver.exe").exists():
        raise SystemExit("smoke_look: driver %s did not build:\n%s" % (tag, (d / "build.log").read_text(errors="replace")[-2000:]))
    return d / "driver.exe"


def run_driver(exe, setting, name, text):
    d = exe.parent; i, o = d / "in.hlsl", d / "out.hlsl"
    i.write_bytes(text); o.unlink(missing_ok=True)
    r = subprocess.run([str(exe), str(setting), name, str(i), str(o)], capture_output=True, text=True, creationflags=IDLE)
    m = re.search(r"level (\d)", r.stdout)
    return r.returncode, (int(m[1]) if m else -1), o.read_bytes() if o.exists() else b"", r.stdout.strip()


def patch_alpha_test(src):
    """compileCached's patchAlphaTest, its two strings read from bsp_r4host.cpp"""
    cpp = (HOST / "bsp_r4host.cpp").read_text(encoding="utf8")
    m = re.search(r'static const std::string from = "((?:[^"\\]|\\.)*)", to = "((?:[^"\\]|\\.)*)";', cpp)
    if not m: raise SystemExit("smoke_look: patchAlphaTest strings not found in bsp_r4host.cpp")
    fr, to = (bytes(x, "utf8").decode("unicode_escape").encode() for x in (m[1], m[2]))
    at = src.find(fr)
    return src[:at] + to + src[at + len(fr):] if at >= 0 and b"oC0.w" in src else src


def blob_bytes(blob):
    tbl = ct.cast(blob, ct.POINTER(ct.POINTER(ct.c_void_p))).contents
    ptr = ct.WINFUNCTYPE(ct.c_void_p, ct.c_void_p)(tbl[3])(blob); n = ct.WINFUNCTYPE(ct.c_size_t, ct.c_void_p)(tbl[4])(blob)
    return ct.string_at(ptr, n)


def compile_ps(src, name, target):
    code, err = ct.c_void_p(), ct.c_void_p()
    hr = ct.windll.d3dcompiler_47.D3DCompile(src, ct.c_size_t(len(src)), name.encode(), None, None, b"main", target.encode(), (1 << 15) | (1 << 11), 0, ct.byref(code), ct.byref(err))
    if hr < 0:
        raise ValueError("compile %s: %s" % (name, blob_bytes(err).decode(errors="replace").strip()[:600] if err else "?"))
    return blob_bytes(code)


def fnv(b):
    h = 1469598103934665603
    for x in b: h = ((h ^ x) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h


def dump_entry(src, name, target, blob):
    """shader_cache.inl key(): "bspsc1" \0 target \0 entry \0 flags \0 (no defines) \0 source"""
    flags = (1 << 15) | (1 << 11)
    k = "%016x" % fnv(b"bspsc1\0" + target.encode() + b"\0main\0" + str(flags).encode() + b"\0\0" + src)
    DUMP.mkdir(parents=True, exist_ok=True)
    if not (DUMP / (k + ".dxbc")).exists():
        (DUMP / (k + ".dxbc")).write_bytes(blob)
        with open(DUMP / "index.tsv", "a", newline="\n") as f: f.write("%s\t%s\tmain\t%s\t%d\t%d\n" % (k, name, target, flags, len(blob)))


def disasm_counts(blob):
    out = ct.c_void_p()
    if ct.windll.d3dcompiler_47.D3DDisassemble(blob, ct.c_size_t(len(blob)), 0, None, ct.byref(out)) < 0: return (-1, -1)
    t = blob_bytes(out).decode(errors="replace")
    m = re.search(r"Approximately (\d+) instruction slots used", t)
    return int(m[1]) if m else -1, len(re.findall(r"^\s*sample\w*", t, re.M))


def check(exe, report=True):
    """list of failures; prints the counts table when report"""
    bad, rows = [], []
    for name in TARGETS + OTHERS:
        stock = patch_alpha_test((SM5 / name).read_bytes()) if name.endswith(".pso.hlsl") else (SM5 / name).read_bytes()
        target = "ps_5_0" if ".pso." in name else "vs_5_0"
        ref = compile_ps(stock, name, target)
        shipped = SM5 / ("cso_v4" if target == "ps_5_0" else "cso") / (name + ".cso")   # what compileCached reads at Off (the shipped stock blob)
        if name in TARGETS and shipped.exists() and shipped.read_bytes() != ref: bad.append("%s: the stock compile differs from the shipped %s" % (name, shipped))
        blobs = {}
        for setting in (0, 1, 2):
            rc, level, text, out = run_driver(exe, setting, name, stock)
            want = 0 if (setting == 0 or name not in TARGETS) else setting
            if rc or level != want: bad.append("%s setting %d: level %d (want %d), driver %d %s" % (name, setting, level, want, rc, out)); continue
            if want == 0:
                if text != stock: bad.append("%s setting %d: text differs from the stock text" % (name, setting)); continue
                b = compile_ps(text, name, target)
                if b != ref: bad.append("%s setting %d: blob differs from the stock blob" % (name, setting))
                blobs[setting] = b
            else:
                if text == stock or b"look_smoke" not in text: bad.append("%s setting %d: not patched" % (name, setting)); continue
                try: blobs[setting] = compile_ps(text, name, target)
                except ValueError as e: bad.append(str(e)); continue
                if blobs[setting] == ref: bad.append("%s setting %d: same blob as the stock" % (name, setting))
                if DUMP and report: dump_entry(text, name, target, blobs[setting])
        if name in TARGETS and 1 in blobs and 2 in blobs and blobs[1] == blobs[2]: bad.append("%s: Low and High give the same blob" % name)
        if name in TARGETS: rows.append((name, [disasm_counts(blobs.get(s, ref)) for s in (0, 1, 2)]))
    if report:
        print("instruction slots / texture reads (stock = Off, Low, High):")
        for name, c in rows: print("  %-40s %s" % (name, "   ".join("%3d / %d" % x for x in c)))
    return bad


def main():
    if not SM5.is_dir(): raise SystemExit("smoke_look: no shaders_sm5 at %s" % SM5)
    hdr = HDR.read_text(encoding="utf8")
    exe = build_driver(hdr, "real")
    bad = check(exe)
    # plants
    gate = "if (setting <= 0 || !pixelShader || family(file) < 0) return 0;"
    if gate not in hdr: bad.append("plant: the level 0 gate text is not in look_smoke_patch.h (update the plant)")
    else:
        leak = check(build_driver(hdr.replace(gate, "if (!pixelShader || family(file) < 0) return 0;"), "plant_leak"), report=False)
        if not any("setting 0" in b for b in leak): bad.append("plant: a patch leaking into level 0 was NOT caught")
        else: print("plant leak into Off: caught (%d findings)" % len(leak))
    name = TARGETS[0]; stock = patch_alpha_test((SM5 / name).read_bytes())
    broken = re.sub(rb"(r\d+)\.xyzw = lerp\((r\d+)\.xyzw, (r\d+)\.xyzw, v2\.xxxx\);", rb"\1.xyzw = \2.xyzw + (\3.xyzw - \2.xyzw) * v2.xxxx;", stock, count=1)
    rc, level, text, out = run_driver(exe, 1, name, broken)
    if rc != 2 or text != broken: bad.append("plant: a text without the frame blend was not refused (driver %d, %s)" % (rc, out))
    else: print("plant missing anchor: refused (%s)" % out.splitlines()[0])
    syn = build_driver(hdr.replace("const float k = lerp(1.0, 0.8, dens)", "const float k = lerp(1.0, 0.8, dens"), "plant_syntax")
    rc, level, text, out = run_driver(syn, 1, name, stock)
    try: compile_ps(text, name, "ps_5_0"); bad.append("plant: a syntax error in the helpers compiled")
    except ValueError: print("plant syntax error: caught")
    if bad:
        print("smoke_look: FAIL"); [print("  " + b) for b in bad]; sys.exit(1)
    print("smoke_look: OK (%d targets, %d others; Off = stock text and blob)" % (len(TARGETS), len(OTHERS)))


if __name__ == "__main__":
    main()
