"""thinaa (22/12) offline checks of the thin-detail pass (renderer/src/host_dx11/thin_aa.inl). Windows, Python 3.
  python -B tools/checks/thin_aa.py [shaders_sm5 dir]
1. the wire GS and the PS helpers compile (d3dcompiler_47, gs_5_0 / ps_5_0) - the same text the renderer compiles at start;
2. the shader corpus still has what the host patch looks for: every wire-family VS (ship / gun / airplane / rope, not *sha) one world
   position line "= dot(rN.xyzw, C[15].xyzw);" and no t7 output; every wire-family scene PS one "return OUT;", a PSOUT, no IN.t7;
3. the GS never stays bound into the host's own draws: fsQuad unbinds it, ui_layer sets it null, prepareDraw decides it per draw.
4. (shimmer 25.12) not widened: anything on an MSAA target (the samples smooth it already; widened + masked, a mast flickered twice as much) and alpha-tested
   railings / nets (they came out solid black). But the VS variant is asked for on every scene draw: the hull marks need the place it hands on.
Plants (each must be caught): a GS syntax error, a VS without the world line, fsQuad without the unbind, onDraw binding without a coverage PS,
widening under MSAA, widening railings, no VS variant under MSAA."""
import ctypes as ct, re, sys
from pathlib import Path
ct.windll.kernel32.SetErrorMode(3)

ROOT = Path(__file__).resolve().parents[2]
HOST = ROOT / "src/x64/renderer/src/host_dx11"
INL = (HOST / "thin_aa.inl").read_text(encoding="utf8")
CPP = (HOST / "bsp_r4host.cpp").read_text(encoding="utf8")
UI = (HOST / "ui_layer.inl").read_text(encoding="utf8")
SM5 = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("C:/BSP/BSP_Source/assets/shaders/shaders_sm5")


def cstr(inl, name):
    """the C string constant `static const char* name = "..." "...";` as text"""
    body = inl.split("static const char* %s =" % name)[1].split(";\n")[0]
    return "".join(bytes(m, "utf8").decode("unicode_escape") for m in re.findall(r'^\s*"((?:[^"\\]|\\.)*)"', body, re.M))


def compile_(src, entry, target):
    code, err = ct.c_void_p(), ct.c_void_p(); b = src.encode()
    hr = ct.windll.d3dcompiler_47.D3DCompile(b, ct.c_size_t(len(b)), b"thin", None, None, entry.encode(), target.encode(), 1 << 15, 0, ct.byref(code), ct.byref(err))
    if hr < 0:
        msg = "?"
        if err:
            tbl = ct.cast(err, ct.POINTER(ct.POINTER(ct.c_void_p))).contents
            msg = ct.WINFUNCTYPE(ct.c_char_p, ct.c_void_p)(tbl[3])(err).decode(errors="replace")
        raise ValueError("compile %s %s: %s" % (entry, target, msg.strip()[:300]))


def shaders(inl):
    cb, gs, fn = cstr(inl, "kCb"), cstr(inl, "kGs"), cstr(inl, "kPsFn")
    compile_(cb + gs, "main", "gs_5_0")
    ps = cb + fn + ("Texture2D T0 : register(t0); SamplerState S0 : register(s0);\n"
                    "float4 main(float4 p : SV_Position, float2 uv : TEXCOORD0, float3 n : TEXCOORD1, out uint cov : SV_Coverage) : SV_Target0 {\n"
                    "  cov = thinCoverage(uv.x, p.xy); return float4(thinAlphaMip(T0, S0, uv), thinSpecAA(64.0, n), 0, 1); }\n")
    compile_(ps, "main", "ps_5_0")


def fam_wire(n):
    for p in ("ship", "gun", "airplane", "rope"):
        if n.startswith(p):
            m = re.search(r"\d", n)
            return bool(m) and m.start() >= 3 and n[m.start() - 3:m.start()] != "sha"
    return False


def corpus(files):
    """files: {name: text}; returns the list of problems"""
    bad = []
    for name, s in files.items():
        if not fam_wire(name): continue
        if name.endswith(".vso.hlsl"):
            if len(set(re.findall(r"= dot\((r\d+)\.xyzw, C\[15\]\.xyzw\);", s))) != 1: bad.append(name + ": no single world position line (C[15])")
            if "OUT.t7" in s: bad.append(name + ": writes t7 already")
        elif name.endswith(".pso.hlsl") and re.search(r"0[FT]3\.pso", name):
            if s.count("    return OUT;") != 1 or "struct PSOUT {" not in s or "PSOUT OUT = (PSOUT)0;" not in s: bad.append(name + ": PS shape changed")
            if "IN.t7" in s: bad.append(name + ": reads t7")
    return bad


def gate(cpp, inl, ui):
    fs = cpp.split("static void fsQuad(")[1].split("ctx->Draw(3, 0);")[0]
    od = inl.split("static ID3D11VertexShader* onDraw(")[1].split("\n}\n")[0]
    return ("thin::unbindGs();" in fs and "GSSetShader(nullptr" in ui and "thin::onDraw(vs, ps, *L, g_b.vp, all)" in cpp
            and re.search(r"\bgs = ps\.thinCov && vs\.thinVsOk == 1 && ", od) and od.count("gs = ") == 2 and "gs != g_gsBound || all" in od)


def not_widened(inl):
    """rule 4: the list of what is broken"""
    od = inl.split("static ID3D11VertexShader* onDraw(")[1].split("\n}\n")[0]; ps = inl.split("static bool patchPs(")[1].split("alpha = ")[0]; bad = []
    if not re.search(r"\bgs = [^;]*\(g_v\.thinMode \|\| g_rtSamples < 2\)", od): bad.append("wires are widened on an MSAA target")
    if 's.name.find("alphatest") == std::string::npos' not in ps: bad.append("alpha-tested railings go through the wire step (solid black)")
    m = re.search(r"if \(([^{]*)\) \{[^\n]*\n\s*if \(ID3D11VertexShader\* t = vsFor\(vs, L\)\)", od)
    if not m or "thinAny" not in m[1] or "g_rtSamples" in m[1] or "thinCov" in m[1]: bad.append("not every scene draw gets the VS variant: hull marks without a place")
    return bad


if __name__ == "__main__":
    shaders(INL); print("GS gs_5_0 + PS helpers ps_5_0 compile")
    files = {p.name: p.read_text(encoding="utf8", errors="replace") for p in SM5.glob("*.hlsl")}
    bad = corpus(files)
    if bad: raise SystemExit("FAIL corpus:\n  " + "\n  ".join(bad[:20]))
    print("corpus: %d wire-family shaders keep the anchors (%s)" % (sum(fam_wire(n) for n in files), SM5))
    if not gate(CPP, INL, UI): raise SystemExit("FAIL: the wire GS can stay bound into the host's own draws")
    print("GS binding: per draw, unbound in fsQuad, null in ui_layer")
    if not_widened(INL): raise SystemExit("FAIL: " + "; ".join(not_widened(INL)))
    print("not widened: MSAA targets, alpha-tested parts; the VS variant on every scene draw")
    def breaks(a, b):
        if INL.count(a) != 1: raise SystemExit("plant does not fit the text any more: " + a)
        if not_widened(INL.replace(a, b)): raise ValueError("caught")
    plants = [("GS syntax", lambda: shaders(INL.replace("float2 m = n *", "float2 m = n **"))),
              ("VS world line", lambda: (_ for _ in ()).throw(ValueError("caught")) if corpus({"ship0T3.vso.hlsl": files.get("ship0T3.vso.hlsl", "").replace("C[15]", "C[16]")}) else None),
              ("fsQuad unbind", lambda: None if gate(CPP.replace("thin::unbindGs(); ", ""), INL, UI) else (_ for _ in ()).throw(ValueError("caught"))),
              ("bind without coverage PS", lambda: None if gate(CPP, INL.replace("gs = ps.thinCov && ", "gs = "), UI) else (_ for _ in ()).throw(ValueError("caught"))),
              ("widening under MSAA", lambda: breaks(" && (g_v.thinMode || g_rtSamples < 2); }", "; }")),
              ("widening railings", lambda: breaks(' && s.name.find("alphatest") == std::string::npos', "")),
              ("no VS variant under MSAA", lambda: breaks("if (ps.thinAny && g_gsOk && ", "if (ps.thinAny && g_gsOk && g_rtSamples < 2 && "))]
    for name, f in plants:
        try: f()
        except ValueError: print("plant caught:", name)
        else: raise SystemExit("MISSED plant: " + name)
