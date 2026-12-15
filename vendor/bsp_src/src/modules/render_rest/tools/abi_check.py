"""abi_check.py - kiem ABI cua thunk x86 (src/rr_game32.cpp) so voi exe (port_effect_1211, claude3 11/12/2026).

usage: python tools/abi_check.py [--obj build/x86/rr_game32.obj] [-v]
Moi site trong rr32_sites[]:
  1. capstone duyet ham trong bsp.exe vanilla: MOI lenh ret / ret N == pop cua site; jmp duoi (tail call) sang ham khac
     -> ret cua ham dich cung phai == pop.
  2. prolog trong bang == byte vanilla; site RR32_HOOKABLE thi cung == byte bsp_hybrid.exe.
  3. pop == lift.json pop == rr_lifted_tab.h pop; port tay: 4*nargs (T/S/F) hoac 0 (C) == pop.
  4. nguon thunk naked: so tham so gia * 4 == `ret N` trong than == pop; helper goi dung ten.
  5. dumpbin /symbols rr_game32.obj: _rr32_<l|h>_<va>@N co mat, N == pop.
  hyb 11/12: site dung lh_<va> (dich tu bsp_hybrid.exe): muc 1 kiem them walk trong bsp_hybrid.exe (theo code cave),
  muc 3 so voi out/lift_hyb.json + rr_lifted_hyb_tab.h. ret N sai CHI trong bsp_hybrid.exe ma site KHONG HOOK
  (ly do ghi trong bang) -> WARN (loi cua exe hybrid, thunk khong duoc cai), khong tinh abi_bad.
Dong cuoi: BSPCHECK abi_bad=<n> abi_sites=<n> [abi_warn=<n>]
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
import fxdis  # noqa: E402

VCVARS = __import__("os").environ.get("BSP_VCVARS32", "vcvars32.bat")

ROW = re.compile(r"S_\((\d+), (0x[0-9a-f]+), '(\w)', (\d+), (\d+), ([^,]+), (\w+), (\w+), \"([^\"]*)\", \"([^\"]*)\", "
                 r"(\d+), ([0-9A-Fx, ]+)\)")
THUNK = re.compile(r'__declspec\(naked\) void __stdcall (rr32_([lh])_([0-9a-f]+))\(([^)]*)\) \{(.*?)\n\}', re.S)


def walk_rets(pe, va):
    seen, _ = fxdis.walk(pe, va)
    rets, tails = set(), set()
    for a, i in seen.items():
        if i.mnemonic in ("ret", "retn"):
            rets.add(i.operands[0].imm if i.operands else 0)
        elif i.mnemonic == "jmp" and i.operands and i.operands[0].type == 2:   # X86_OP_IMM
            t = i.operands[0].imm
            if t not in seen:
                tails.add(t)
    return rets, tails


def dumpbin_symbols(obj):
    bat = ROOT / "build_g32" / "_dumpbin.cmd"
    bat.parent.mkdir(exist_ok=True)
    bat.write_text(f'@echo off\r\ncall "{VCVARS}" >nul\r\ndumpbin /nologo /symbols "{obj}"\r\n', encoding="ascii")
    r = subprocess.run(["cmd", "/c", str(bat)], capture_output=True, text=True, errors="replace")
    syms = {}
    for line in r.stdout.splitlines():
        if "External" not in line or "UNDEF" in line:
            continue
        m = re.search(r"\|\s+(_rr32_([lh])_([0-9a-f]+)@(\d+))\s*$", line)
        if m:
            syms[(m.group(2), int(m.group(3), 16))] = int(m.group(4))
    return syms, r.returncode


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--obj", default=None)
    ap.add_argument("-v", action="store_true")
    o = ap.parse_args()
    # render_rest: bang site o rr_game32.cpp, helper + thunk o rr_game32_g<k>.cpp
    gfiles = sorted((ROOT / "src").glob("rr_game32_g*.cpp"))
    src = "\n".join(f.read_text(encoding="utf-8") for f in [ROOT / "src" / "rr_game32.cpp"] + gfiles)
    rows = [m.groups() for m in ROW.finditer(src)]
    thunks = {(m.group(2), int(m.group(3), 16)): m for m in THUNK.finditer(src)}
    lj = json.loads((ROOT / "out" / "lift.json").read_text(encoding="utf-8"))
    ltab = {int(m.group(1), 16): int(m.group(2)) for m in
            re.finditer(r"X\(0x([0-9a-f]+)u, \w+, (\d+), \d\)",
                        "".join(f.read_text() for f in (ROOT / "src").glob("rr_lifted_g*_tab.h")))}
    htab = {int(m.group(1), 16): (m.group(2), int(m.group(3))) for m in
            re.finditer(r"X\(\d+, 0x([0-9A-Fa-f]+), \w+, \w+, (\w), (\d+), \w\)",
                        (ROOT / "src" / "rr_table.h").read_text())}
    van = fxdis.Pe(fxdis.VANILLA)
    hyb = fxdis.Pe(fxdis.HYBRID)
    hp = ROOT / "out" / "lift_hyb.json"
    lhj = json.loads(hp.read_text(encoding="utf-8")) if hp.exists() else {}
    htp = ROOT / "src" / "rr_lifted_hyb_tab.h"
    lhtab = {int(m.group(1), 16): int(m.group(2)) for m in
             re.finditer(r"X\(0x([0-9a-f]+)u, \w+, (\d+), \d\)", htp.read_text())} if htp.exists() else {}
    uses_lh = {int(m.group(1), 16) for m in re.finditer(r"&lh_([0-9a-f]+)<PC24", src)}
    warn_sites = set()

    odir = Path(o.obj) if o.obj else ROOT / "build" / "x86"    # render_rest: --obj = thu muc chua rr_game32_g*.obj
    syms, rc, obj = {}, -1, odir
    for f in sorted(odir.glob("rr_game32_g*.obj")):
        s, rc = dumpbin_symbols(f)
        syms.update(s)
    if not syms:
        print(f"WARN khong doc duoc ky hieu tu {obj} (rc {rc}): bo qua muc 5 -> tinh la loi")

    bad_sites, nbad_items = set(), 0
    rets_cache = {}

    cur = {"hook": True, "why": ""}

    def bad(i, va, msg):
        nonlocal nbad_items
        if not cur["hook"]:   # render_rest: site KHONG HOOK (thunk khong cai) -> chi canh bao, ly do co trong bang
            warn_sites.add(i)
            print(f"WARN site {i} {va:#x}: {msg} (site KHONG HOOK: {cur['why'][:90]})")
            return
        nbad_items += 1
        bad_sites.add(i)
        print(f"BAD site {i} {va:#x}: {msg}")

    for (i, va, conv, pop, grp, flags, le, he, name, why, n, pb) in rows:
        i, va, pop, n = int(i), int(va, 16), int(pop), int(n)
        prolog = bytes(int(x, 16) for x in pb.replace(" ", "").split(",") if x)
        hookable = "RR32_HOOKABLE" in flags
        cur["hook"], cur["why"] = hookable, why
        # 1. ret N trong exe
        rets, tails = walk_rets(van, va)
        if not rets and not tails:
            bad(i, va, "khong thay ret")
        for r in sorted(rets):
            if r != pop:
                bad(i, va, f"exe ret {r} != pop {pop}")
        for t in sorted(tails):
            if t not in rets_cache:
                rets_cache[t] = walk_rets(van, t)[0]
            tr = rets_cache[t]
            if tr and any(r != pop for r in tr):
                bad(i, va, f"tail jmp {t:#x} ret {sorted(tr)} != pop {pop}")
            elif o.v:
                print(f"  site {i} {va:#x}: tail jmp {t:#x} ret {sorted(tr)}")
        # 2. prolog
        if len(prolog) != n or n < 5:
            bad(i, va, f"prolog n={n} len={len(prolog)}")
        if van.read(va, len(prolog)) != prolog:
            bad(i, va, "prolog != vanilla")
        if hookable and hyb.read(va, len(prolog)) != prolog:
            bad(i, va, "site hookable nhung prolog != bsp_hybrid.exe")
        # 1b. site lh_: ret N trong bsp_hybrid.exe (than ham + cave)
        if va in uses_lh:
            hrets, _ = walk_rets(hyb, va)
            for r in sorted(hrets):
                if r != pop:
                    if not hookable and why:
                        warn_sites.add(i)
                        print(f"WARN site {i} {va:#x}: bsp_hybrid.exe ret {r:#x} != pop {pop} (site KHONG HOOK: {why[:90]})")
                    else:
                        bad(i, va, f"bsp_hybrid.exe ret {r} != pop {pop}")
        # 3. pop theo bang
        j = lj.get(f"{va:x}")
        if va in uses_lh:
            jh = lhj.get(f"{va:x}")
            if jh is None or jh["pop"] != pop or lhtab.get(va) != pop:
                bad(i, va, f"lh_: pop {pop} != lift_hyb.json {jh and jh['pop']} / lifted_hyb_tab {lhtab.get(va)}")
        if le != "nullptr":
            if j is None or j["pop"] != pop or ltab.get(va) != pop:
                bad(i, va, f"pop {pop} != lift.json {j and j['pop']} / lifted_tab {ltab.get(va)}")
        if he != "nullptr":
            hc, hn = htab.get(va, ("?", -1))
            want = 0 if hc == "C" else 4 * hn
            if want != pop:
                bad(i, va, f"port tay conv {hc} nargs {hn} -> {want} != pop {pop}")
        # 4 + 5. thunk
        for kind, ent in (("l", le), ("h", he)):
            if ent == "nullptr":
                continue
            m = thunks.get((kind, va))
            if m is None:
                bad(i, va, f"thieu than thunk {ent}")
                continue
            params = [p for p in m.group(4).split(",") if p.strip() and p.strip() != "void"]
            body = m.group(5)
            rl = re.findall(r"^\s+ret(?: (\d+))?\s*$", body, re.M)
            rn = [int(x or 0) for x in rl]
            if len(params) * 4 != pop or rn != [pop]:
                bad(i, va, f"{ent}: {len(params)} tham so, ret {rn} != pop {pop}")
            if f"call rr32_{kind}h_{va:06x}" not in body or f"[rr32_orig + {4 * i}]" not in body:
                bad(i, va, f"{ent}: helper / rr32_orig sai")
            d = syms.get((kind, va))
            if d is None:
                bad(i, va, f"{ent}: khong co ky hieu _{ent}@N trong obj")
            elif d != pop:
                bad(i, va, f"{ent}: ky hieu @{d} != pop {pop}")
        if o.v:
            print(f"ok site {i} {va:#x} {name} pop {pop} rets {sorted(rets)} {'hook' if hookable else 'KHONG HOOK'}")
    print(f"abi_check: {len(rows)} site, {len(syms)} ky hieu thunk trong {obj}, {nbad_items} loi")
    print(f"BSPCHECK abi_bad={len(bad_sites)} abi_sites={len(rows)}" + (f" abi_warn={len(warn_sites)}" if warn_sites else ""))
    return 1 if bad_sites else 0


if __name__ == "__main__":
    sys.exit(main())
