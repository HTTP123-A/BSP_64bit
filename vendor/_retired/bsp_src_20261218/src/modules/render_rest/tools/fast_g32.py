"""fast_g32.py - k_lift_entry_cost (12/12/2026): mechanical change of the generated render_rest group TUs
(src/rr_game32_g<k>.cpp) for the fast entry path. Called by make_patch.py; the same rules are in the mkgame32.py patch.
  step c: helper of a LEAF lift -> `if (rr32_leaf_on) return rr32_run_leaf(..., Game32LeafEnv)` before rr32_run_lift.
          Leaf = the lift body has no e.call / e.callx / e.x87crt / e.local (Game32LeafEnv has none: a wrong pick does not
          compile). Frame bound = sum of all esp decrements in the body (`esp -= 4`, `esp = (u32)(esp - K)`, +16 per
          `esp & K`), any other esp assignment except `esp = ebp` / `esp + K` -> not eligible. Eligible when
          bound <= frame + 256 and frame + 256 + copy + 32 <= 2048 (kLeafBlk).
  step d: table rr32_dent_g<k>[] {va, site, pop, st0, frame, nargw, f24, f53} of every lifted site of the group.
  step b: naked stub saves / restores only XMMk with bit k of keep(va) (default 0xFF), frame layout unchanged
          (sub esp, 144 / add esp, 156 / [esp+144..152] eax ecx edx for stub_keep.py).
CHUA THU in game.
"""
import re
from pathlib import Path

KLEAF_BLK = 2048
HELPER = re.compile(r"^u32 __cdecl (rr32_lh_[0-9a-f]+)\(Rr32Regs\* r, Rr32Out\* o\) \{ return rr32_run_lift\((\d+), 0x([0-9a-f]+)u, "
                    r"(\d+)u, (\d+)u, (\d+)u, &(\w+)<PC24, Game32Env>, &\w+<PC53, Game32Env>, r, o\); \}$")
FUNC = re.compile(r"template <int PC, class E> CallRet (\w+)\(E& e, u32 ecx, u32 edx, u32 esp\) \{\n(.*?)\n\}\n", re.S)
SITE = re.compile(r"S_\((\d+), 0x([0-9a-f]+), '(\w)', (\d+), (\d+), ([^,]+),")
NAKED = re.compile(r'^extern "C" __declspec\(naked\) void __stdcall rr32_l_([0-9a-f]+)\(')
MOVUPS = re.compile(r"^\s+movups (?:xmmword ptr \[esp \+ \d+\], xmm(\d)|xmm(\d), xmmword ptr \[esp \+ \d+\])$")


def lift_bodies(src_dir):
    out = {}
    for p in sorted(src_dir.glob("rr_lifted_*.h")):
        if p.name.endswith("_tab.h"):
            continue
        t = p.read_text(encoding="utf-8").replace("\r\n", "\n")
        for m in FUNC.finditer(t):
            out[m.group(1)] = m.group(2)
    return out


def leaf_bound(body):
    """None = not a leaf / unknown esp use; else the bound of the bytes the body moves esp down."""
    if re.search(r"\be\.(call|callx|x87crt|local)\(", body):
        return None
    down = 0
    for m in re.finditer(r"\besp\s*(-=|\+=|=)\s*([^;]*);", body):
        op, rhs = m.group(1), m.group(2).strip()
        if op == "-=":
            down += int(rhs, 0)
        elif op == "+=":
            continue
        elif re.fullmatch(r"\(u32\)\(esp - 0x([0-9a-f]+)u\)", rhs):
            down += int(re.fullmatch(r"\(u32\)\(esp - 0x([0-9a-f]+)u\)", rhs).group(1), 16)
        elif re.fullmatch(r"\(u32\)\(esp \+ 0x[0-9a-f]+u\)", rhs) or rhs == "ebp":
            continue
        elif re.fullmatch(r"\(u32\)\(esp & 0x[0-9a-f]+u\)", rhs):
            down += 16
        else:
            return None
    return down


def site_flags(g32_text):
    st0 = {}
    for m in SITE.finditer(g32_text):
        st0[int(m.group(2), 16)] = 1 if "RR32_ST0" in m.group(6) else 0
    return st0


# belt and braces (XMM_PROOF.md, --no-crt-abi run): masks found when CRT libm wrappers are read as game code
EXTRA_KEEP = {0xB21960: 0xBE, 0xB95750: 0x04}


def load_keep(tsv):
    """{va: mask} from xmm_need_render_rest.tsv (final_mask = need | livein) for PROVEN rows; else not in dict (0xFF)."""
    keep = {}
    if not tsv:
        return keep
    lines = Path(tsv).read_text(encoding="utf-8").splitlines()
    hdr = lines[0].split("\t")
    col = {h: i for i, h in enumerate(hdr)}
    for ln in lines[1:]:
        c = ln.split("\t")
        if len(c) < len(hdr) or not c[col["status"]].startswith("PROVEN"):
            continue
        va = int(c[col["va"]], 16)
        keep[va] = (int(c[col["final_mask"]], 16) | EXTRA_KEEP.get(va, 0)) & 0xFF
    return keep



def checked_xmm(text, keep, switch):
    """Emit the original full register save and restore on the checking path."""
    stub = re.compile(r'(?ms)^extern "C" __declspec\(naked\) void __stdcall \w+_[lh]_([0-9a-f]+)\([^)]*\) \{.*?^\}')
    moves = re.compile(r'(?m)(?:^ +movups (?:xmmword ptr \[esp \+ \d+\], xmm\d|xmm\d, xmmword ptr \[esp \+ \d+\])\n)+')
    def rewrite(match):
        mask = keep.get(int(match[1], 16), 255)
        labels = iter(("saved", "restored", "fallback_restored"))
        def block(group):
            lines = group[0].splitlines(True)
            normal, checked = [], []
            for line in lines:
                register = int(re.search(r"xmm(\d)", line)[1])
                (normal if mask & (1 << register) else checked).append(line)
            if checked:
                label = "xmm_" + next(labels)
                normal += [f"        cmp dword ptr [{switch}], 0\n", f"        je {label}\n", *checked, f"    {label}:\n"]
            return "".join(normal)
        return moves.sub(block, match[0])
    return stub.sub(rewrite, text)

def run(src_root, out_root, groups, xmm_tsv=None, leaf_tsv=None):
    rel = Path("modules/render_rest/src")
    src_dir = Path(src_root) / rel
    hyb_src = Path(src_root).parents[0] / "hybrid" / rel if not (src_dir / "rr_lifted_g0.h").exists() else src_dir
    if not (hyb_src / "rr_lifted_g0.h").exists():   # orig/ snapshot has no lifted headers: read them from HYB
        hyb_src = Path(__file__).resolve().parents[4] / "src" / rel
    bodies = lift_bodies(hyb_src)
    st0 = site_flags((src_dir / "rr_game32.cpp").read_text(encoding="utf-8"))
    keep = load_keep(xmm_tsv)
    stats = dict(helpers=0, leaf=0, leaf_rejected_frame=0, dent=0, stubs=0, xmm_lines_dropped=0, stubs_reduced=0)
    leaf_list = []
    for g in groups:
        t = (src_dir / f"rr_game32_{g}.cpp").read_text(encoding="utf-8").replace("\r\n", "\n")
        if f"rr32_dent_{g}[]" in t:
            raise SystemExit(f"fast_g32: rr_game32_{g}.cpp is already transformed (run it once, on mkgame32 output)")
        lines = t.split("\n")
        out, dent = [], []
        cur_keep = 0xFF
        for ln in lines:
            m = HELPER.match(ln)
            if m:
                stats["helpers"] += 1
                name, site, va, pop, frame, nargw, fn = m.groups()
                site, pop, frame, nargw = int(site), int(pop), int(frame), int(nargw)
                vai = int(va, 16)
                dent.append(f"    {{0x{va}u, {site}, {pop}, {st0.get(vai, 0)}, {frame}u, {nargw}u, &{fn}<PC24, Game32Env>, &{fn}<PC53, Game32Env>}},")
                b = leaf_bound(bodies.get(fn, "e.call("))
                copy = 4 + 4 * nargw
                if b is not None:
                    if b <= frame + 256 and frame + 256 + copy + 32 <= KLEAF_BLK:
                        stats["leaf"] += 1
                        leaf_list.append((vai, fn, b, frame))
                        call = ln[ln.index("return rr32_run_lift"):-2]
                        ln = (f"u32 __cdecl {name}(Rr32Regs* r, Rr32Out* o) {{ if (rr32_leaf_on) return rr32_run_leaf({site}, 0x{va}u, "
                              f"{pop}u, {nargw}u, &{fn}<PC24, Game32LeafEnv>, &{fn}<PC53, Game32LeafEnv>, r, o); {call} }}"
                              f"   // k_lift_entry_cost: leaf, esp down <= {b} of {frame} + 256")
                    else:
                        stats["leaf_rejected_frame"] += 1
                out.append(ln)
                continue
            m = NAKED.match(ln)
            if m:
                stats["stubs"] += 1
                cur_keep = keep.get(int(m.group(1), 16), 0xFF)
                if cur_keep != 0xFF:
                    stats["stubs_reduced"] += 1
                    out.append(f"// k_lift_entry_cost step b: saves XMM mask 0x{cur_keep:02X} (xmm_need_render_rest.tsv, PROVEN)")
            mx = MOVUPS.match(ln)
            if mx:
                k = int(mx.group(1) or mx.group(2))
                if not (cur_keep >> k) & 1:
                    stats["xmm_lines_dropped"] += 1
            out.append(ln)
        t = checked_xmm("\n".join(out), keep, "rr32_slow")
        tab = (f"// k_lift_entry_cost step d: direct lift -> lift table (rr32_direct_build)\n"
               f"extern \"C\" const Rr32DirectEnt rr32_dent_{g}[] = {{\n" + "\n".join(dent) + "\n};\n"
               f"extern \"C\" const int rr32_dent_{g}_n = (int)(sizeof(rr32_dent_{g}) / sizeof(rr32_dent_{g}[0]));\n")
        stats["dent"] += len(dent)
        i = t.rfind("#endif")
        t = t[:i] + tab + t[i:]
        p = Path(out_root) / rel / f"rr_game32_{g}.cpp"
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(t.replace("\n", "\r\n").encode("utf-8"))
    lp = Path(leaf_tsv) if leaf_tsv else Path(__file__).resolve().parents[1] / "analysis" / "leaf_sites_render_rest.tsv"
    lp.parent.mkdir(parents=True, exist_ok=True)
    lp.write_text("va\tlift\tesp_down_bound\tframe\n" + "".join(f"0x{v:x}\t{f}\t{b}\t{fr}\n" for v, f, b, fr in sorted(leaf_list)),
                  encoding="utf-8")
    return stats


def run_inplace(module_root):
    """mkgame32.py (render_rest/tools) after write_cpp: transform src/rr_game32_g*.cpp in place.
    XMM table: out/xmm_need_render_rest.tsv (k_lift_entry_cost tools/xmm_need.py); missing -> all 8 XMM kept."""
    module_root = Path(module_root)
    hyb = module_root.parents[1]
    groups = sorted(p.stem.split("_")[-1] for p in (module_root / "src").glob("rr_game32_g*.cpp"))
    xmm = module_root / "out" / "xmm_need_render_rest.tsv"
    return run(hyb, hyb, groups, xmm if xmm.exists() else None, module_root / "out" / "leaf_sites.tsv")
