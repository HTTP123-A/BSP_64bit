"""mkgame32.py - sinh src/rr_game32.cpp + src/rr_game32_g<k>.cpp (thunk x86 + bang site) cho render_rest
(port_render_rest_1211, claude3 11/12/2026; lay tu tools/mkgame32.py cua port_effect_1211). CHUA THU GAME.
render_rest: ham dich may chia nhom (out/groups.json, src/rr_lifted_g<k>.h); moi nhom 1 TU rr_game32_g<k>.cpp
(helper + thunk), rr_game32.cpp = trang thai chung, RunLift, bang site, cau hinh [render_rest].

usage: python tools/mkgame32.py            -> src/rr_game32.cpp, out/game32_sites.json, bang site trong HOOK_NOTES.md

Nguon:
  src/rr_table.h       19 ham port tay   X(fn, va, func, name, conv, nargs, ret)
  src/rr_lifted_tab.h  263 ham dich may  X(va, l_xxx, pop, st0)
  out/lift.json        frame / args / regs_in cua ham dich may
  src/rr_lifted_hyb_tab.h + out/lift_hyb.json (neu co; fxlift.py --hyb): ham dich tu bsp_hybrid.exe (lh_<va>, theo
                       code cave). Site co ban nay dung lh_<va>; hook duoc khi prolog trong bsp_hybrid.exe = vanilla va
                       moi ret N cua ban hybrid (ca trong cave) = pop.
  out/triage.tsv       295 ham cua cum (ten), out/eh_list.txt (funclet SEH, khong port)
  exe vanilla (tools/fxdis.VANILLA) + bsp_hybrid.exe (fxdis.HYBRID): byte prologue, ret N, byte bi hybrid va
  MOD/hybrid/src + MOD/hybrid/modules/*/src/*game32* + MOD/migrate/*/src/*game32*: site da bi module khac hook
Moi site: thunk naked (quy uoc exe, ret N), helper C++ (PC theo fnstcw cua noi goi), stack rieng cho ham dich may.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
MOD = ROOT.parents[2]          # ...\MOD
sys.path.insert(0, str(HERE))
import capstone  # noqa: E402
import fxdis  # noqa: E402

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
MD.detail = True

REL_GROUPS = {capstone.x86.X86_GRP_JUMP, capstone.x86.X86_GRP_CALL, capstone.x86.X86_GRP_BRANCH_RELATIVE}

_G = json.loads((ROOT / "out" / "groups.json").read_text(encoding="utf-8"))["groups"]
GROUP_NAMES = {d["bit"]: f"{g} [{d['lo']}..{d['hi']}]" for g, d in _G.items()}
GROUP_OF = {int(v, 16): (g, d["bit"]) for g, d in _G.items() for v in d["vas"]}


def group_of(va):
    return GROUP_OF[va][1]


def parse_hand():
    out = []
    for line in (ROOT / "src" / "rr_table.h").read_text(encoding="utf-8").splitlines():
        m = re.search(r"X\((\d+), 0x([0-9A-Fa-f]+), (\w+), (\w+), (\w), (\d+), (\w)\)", line)
        if m:
            out.append(dict(fn=int(m.group(1)), va=int(m.group(2), 16), func=m.group(3), name=m.group(4),
                            conv=m.group(5), nargs=int(m.group(6)), ret=m.group(7)))
    return out


def parse_lift():
    out = []
    lines = []
    for g in _G:     # render_rest: bang theo nhom
        lines += (ROOT / "src" / f"rr_lifted_{g}_tab.h").read_text(encoding="utf-8").splitlines()
    for line in lines:
        m = re.search(r"X\(0x([0-9a-fA-F]+)u, (\w+), (\d+), (\d)\)", line)
        if m:
            out.append(dict(va=int(m.group(1), 16), func=m.group(2), pop=int(m.group(3)), st0=int(m.group(4))))
    return out


def parse_lift_hyb():
    """{va: dict(func, pop, st0)} tu src/rr_lifted_hyb_tab.h (fxlift.py --hyb); rong neu chua co."""
    out = {}
    p = ROOT / "src" / "rr_lifted_hyb_tab.h"
    if not p.exists():
        return out
    for line in p.read_text(encoding="utf-8").splitlines():
        m = re.search(r"X\(0x([0-9a-fA-F]+)u, (\w+), (\d+), (\d)\)", line)
        if m:
            out[int(m.group(1), 16)] = dict(va=int(m.group(1), 16), func=m.group(2), pop=int(m.group(3)),
                                            st0=int(m.group(4)))
    return out


def triage_names():
    nm = {}
    p = ROOT / "out" / "triage.tsv"
    for line in p.read_text(encoding="utf-8").splitlines()[1:]:
        c = line.split("\t")
        if len(c) > 2:
            nm[int(c[0], 16)] = (c[1], float(c[3] or 0))
    return nm


def strip_comment(line):
    i = line.find("//")
    return line if i < 0 else line[:i]


def scan_conflicts(vas):
    """site da duoc DLL hybrid / module khac hook (tham chieu hex ngoai chu thich)."""
    files = [p for p in (MOD / "src" / "dll").rglob("*") if p.suffix.lower() in (".cpp", ".h", ".inc", ".c", ".hpp")]
    files += list((MOD / "src" / "modules").glob("*/src/*game32*.cpp"))
    files += list((MOD / "migrate").glob("*/src/*game32*.cpp"))
    hits = {}
    for p in files:
        if ROOT in p.parents:
            continue
        try:
            lines = p.read_text(encoding="utf-8", errors="replace").splitlines()
        except OSError:
            continue
        for k, line in enumerate(lines):
            code = strip_comment(line)
            for m in re.finditer(r"0x([0-9A-Fa-f]{6,8})", code):
                v = int(m.group(1), 16)
                if v in vas:
                    rel = p.relative_to(MOD).as_posix()
                    hits.setdefault(v, []).append(f"{rel}:{k + 1}")
    return hits


def prolog(pe, va):
    """lenh nguyen dau ham >= 5 byte. tra (bytes, [insn])"""
    code = pe.read(va, 32)
    ins, n = [], 0
    for i in MD.disasm(code, va):
        ins.append(i)
        n += i.size
        if n >= 5:
            break
    return bytes(code[:n]), ins


def is_rel(i):
    if any(g in REL_GROUPS for g in i.groups):
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_IMM:
                return True
    return i.mnemonic in ("loop", "loope", "loopne", "jecxz")


def analyse(van, hyb, va):
    seen, tables = fxdis.walk(van, va)
    addrs = sorted(seen)
    # do dai lien tuc tu va
    end = va
    for a in addrs:
        if a < va:
            continue
        if a > end:
            break
        end = max(end, a + seen[a].size)
    contig = end - va
    rets = set()
    ret_at = {}
    tails = []
    branch_t = set()
    for a in addrs:
        i = seen[a]
        if i.mnemonic in ("ret", "retn"):
            rets.add(i.operands[0].imm if i.operands else 0)
            ret_at.setdefault(i.operands[0].imm if i.operands else 0, a)
        if i.mnemonic.startswith("j") or i.mnemonic.startswith("loop"):
            op = i.operands[0]
            if op.type == capstone.x86.X86_OP_IMM:
                branch_t.add(op.imm)
                if i.mnemonic == "jmp" and op.imm not in seen:
                    tails.append(op.imm)
    for (_, _, tg) in tables:
        branch_t.update(tg)
    pb, pins = prolog(van, va)
    n = len(pb)
    hb = hyb.read(va, n)
    body_diff = []
    for a in addrs:
        i = seen[a]
        if hyb.read(a, i.size) != bytes(i.bytes):
            body_diff.append(a)
    inner_t = sorted(t for t in branch_t if va < t < va + n)
    rel = [f"{i.address:#x} {i.mnemonic} {i.op_str}" for i in pins if is_rel(i)]
    return dict(rets=sorted(rets), tails=tails, contig=contig, prolog=pb, hyb_prolog=hb, body_diff=body_diff,
                inner_t=inner_t, rel=rel, nins=len(addrs), ret_at=ret_at)


def main():
    van = fxdis.Pe(fxdis.VANILLA)
    hyb = fxdis.Pe(fxdis.HYBRID)
    hand = parse_hand()
    lift = parse_lift()
    lj = json.loads((ROOT / "out" / "lift.json").read_text(encoding="utf-8"))
    hyb_by = parse_lift_hyb()
    lhp = ROOT / "out" / "lift_hyb.json"
    lhj = json.loads(lhp.read_text(encoding="utf-8")) if lhp.exists() else {}
    tnames = triage_names()
    eh = (ROOT / "out" / "eh_list.txt").read_text(encoding="utf-8").split()
    eh = [int(x, 16) for x in eh]

    hand_by = {h["va"]: h for h in hand}
    lift_by = {l["va"]: l for l in lift}
    order = [l["va"] for l in lift] + [h["va"] for h in hand if h["va"] not in lift_by]
    conflicts = scan_conflicts(set(order))

    sites = []
    for idx, va in enumerate(order):
        h, l = hand_by.get(va), lift_by.get(va)
        j = lj.get(f"{va:x}", {})
        hy = hyb_by.get(va) if f"{va:x}" in lhj else None
        if hy:      # ban dich tu bsp_hybrid.exe thay ban vanilla cho site nay
            l, j = hy, lhj[f"{va:x}"]
        name = (h and h["name"]) or j.get("name") or tnames.get(va, ("?", 0))[0]
        name = re.sub(r"^BSP_", "", name)
        if l:
            pop, st0 = l["pop"], l["st0"]
        else:
            pop, st0 = (0 if h["conv"] == "C" else 4 * h["nargs"]), int(h["ret"] == "F")
        regs = j.get("regs_in", ["ecx"] if h and h["conv"] in "TF" else [])
        if h:
            conv = h["conv"]
        elif "ebx" in regs or "esi" in regs or "edi" in regs or "eax" in regs:
            conv = "X"
        elif "ecx" in regs and "edx" in regs:
            conv = "F"
        elif "ecx" in regs:
            conv = "T"
        else:
            conv = "S" if pop else "C"
        an = analyse(hyb, hyb, va) if hy else analyse(van, hyb, va)    # hy: than ham + cave theo bsp_hybrid.exe
        why = []
        if an["contig"] < 5:
            why.append(f"ham ngan {an['contig']} byte < 5: native only")
        if hy:
            vp = van.read(va, len(an["prolog"]))
            if vp != an["prolog"]:
                why.append("prologue bsp_hybrid.exe (" + an["prolog"].hex() + ") khac vanilla (" + vp.hex() + ")")
        if an["hyb_prolog"] != an["prolog"]:
            why.append("prologue khac trong bsp_hybrid.exe (" + an["hyb_prolog"].hex() + ")")
        if an["body_diff"]:
            why.append("hybrid exe va giua than ham tai " + ",".join(f"{a:#x}" for a in an["body_diff"])
                       + " (lift tu vanilla se mat ban va: lift lai tu bsp_hybrid.exe)")
        if va in conflicts:
            why.append("da bi hook boi " + "; ".join(conflicts[va][:3]))
        bad_ret = [r for r in an["rets"] if r != pop]
        if bad_ret and hy:
            why.append("bsp_hybrid.exe " + ", ".join(f"ret {r:#x} tai {an['ret_at'][r]:#x}" for r in bad_ret)
                       + f" != pop {pop:#x} (sai trong exe hybrid, lh_ theo dung exe)")
        elif bad_ret:
            why.append(f"exe ret {bad_ret} != pop {pop}")
        if not an["rets"] and not an["tails"]:
            why.append("khong thay ret trong exe")
        tramp_ok = not an["rel"] and not an["inner_t"]
        # so tu stack can chep cho ham dich may: pop/4, chi so doi so doc lon nhat (+4 tu du phong cho cdecl)
        nargw = pop // 4
        if j.get("args"):
            nargw = max(nargw, max(int(k) for k in j["args"]) + 1)
        if pop == 0:
            nargw += 4
        sites.append(dict(idx=idx, va=va, name=name, conv=conv, pop=pop, st0=st0, group=group_of(va),
                          frame=j.get("frame", 0), nargw=nargw, regs_in=regs,
                          hand=(h["func"] if h else None), hand_nargs=(h["nargs"] if h else 0),
                          hand_ret=(h["ret"] if h else None), lift=(l["func"] if l else None),
                          prolog=an["prolog"].hex(), hyb_prolog=an["hyb_prolog"].hex(), rets=an["rets"],
                          tails=[f"{t:#x}" for t in an["tails"]], contig=an["contig"], rel=an["rel"],
                          inner_t=[f"{t:#x}" for t in an["inner_t"]], tramp_ok=tramp_ok,
                          hookable=not why, why="; ".join(why), heat=tnames.get(va, ("", 0))[1],
                          src="hybrid" if hy else "vanilla"))

    # ---------------------------------------------------------- khong port
    lifted = set(order)
    fails = [(va, nm) for va, (nm, _) in tnames.items() if va not in lifted and va not in eh]
    (ROOT / "out" / "game32_sites.json").write_text(json.dumps(dict(
        sites=sites, eh=[f"{v:#x}" for v in eh], lift_fail=[[f"{v:#x}", n] for v, n in fails]), indent=1),
        encoding="utf-8")
    write_cpp(sites, any(s["src"] == "hybrid" for s in sites))
    # k_lift_entry_cost 12/12 (CHUA THU): fast entry on the group TUs - leaf helpers (c), direct tables (d), XMM masks (b).
    # NOTE: write_cpp's rr_game32.cpp (HEAD) carries neither the hand edits of L nor the lean path: re-apply them.
    import fast_g32  # noqa: E402
    print("fast_g32:", fast_g32.run_inplace(ROOT))
    write_notes(sites, eh, fails, tnames)
    write_selftest_bytes(van, sites)
    nh = sum(s["hookable"] for s in sites)
    print(f"mkgame32: {len(sites)} site ({sum(1 for s in sites if s['hand'])} hand, "
          f"{sum(1 for s in sites if s['lift'])} lift), hookable {nh}, khong hook {len(sites) - nh}, "
          f"eh {len(eh)}, lift fail {len(fails)}")


# ---------------------------------------------------------------------------------------------- C++
# render_rest: 3 loai file
#   src/rr_game32_rt.h      khai bao chung (Rr32Regs/Rr32Out, rr32_run_lift, mang trang thai)
#   src/rr_game32.cpp       trang thai, PcScope, RunLift, bang site, cau hinh [render_rest]
#   src/rr_game32_g<k>.cpp  helper + thunk naked cua nhom k (include rr_lifted_g<k>.h)
RT = r'''// rr_game32_rt.h - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211) - khong sua tay.
// Khai bao chung cho rr_game32.cpp va rr_game32_g<k>.cpp (chi x86). CHUA GHEP, CHUA THU GAME.
#pragma once
#if defined(_M_IX86)
#include "rr_lift.h"
namespace rr {
struct Rr32Regs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };   // thu tu push nguoc trong thunk; ngay sau: o tra ve
struct Rr32Out { double st0; u32 fallback; u32 pad; };
static_assert(sizeof(Rr32Regs) == 28, "Rr32Regs");
static_assert(sizeof(Rr32Out) == 16, "Rr32Out");
typedef CallRet (*Rr32LiftFn)(Game32Env&, u32, u32, u32);
typedef CallRet (*Rr32LeafFn)(Game32LeafEnv&, u32, u32, u32);   // k_lift_entry_cost step c
struct Rr32DirectEnt {                                          // k_lift_entry_cost step d: one per lifted site (group TUs)
    u32 va;
    unsigned short site;
    unsigned char pop, st0;
    u32 frame, nargw;
    Rr32LiftFn f24, f53;
};
}  // namespace rr
extern "C" {
extern void* rr32_orig[];
// chay ham dich may tren stack rieng (xem rr_game32.cpp). Tra eax; o->st0, o->fallback.
rr::u32 __cdecl rr32_run_lift(int site, rr::u32 va, rr::u32 pop, rr::u32 frame, rr::u32 nargw, rr::Rr32LiftFn f24,
                              rr::Rr32LiftFn f53, rr::Rr32Regs* r, rr::Rr32Out* o);
// k_lift_entry_cost step c: leaf lift, guest frame in a 2 KB block of this C++ frame (no TLS, no private stack)
extern volatile long rr32_leaf_on, rr32_slow;
rr::u32 __cdecl rr32_run_leaf(int site, rr::u32 va, rr::u32 pop, rr::u32 nargw, rr::Rr32LeafFn f24, rr::Rr32LeafFn f53,
                              rr::Rr32Regs* r, rr::Rr32Out* o);
}
#endif
'''

HEAD = r'''// rr_game32.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest, port_render_rest_1211, claude3 11/12/2026)
// - khong sua tay. CHUA GHEP, CHUA THU GAME.
//
// Thunk x86 cho bsp_ultra.dll / hybrid: moi ham exe cua render_rest co 1 diem vao naked dung quy uoc exe
// (rr_game32_g<k>.cpp, moi nhom 1 TU vi ban dich may lon):
//   - nhan moi thanh ghi luc vao (eax ecx edx ebx esi edi ebp) + ESP luc vao (o dia chi tra ve), giu XMM0-7
//     (LTCG cua exe co the giu gia tri XMM qua loi goi - xem FIX HARPOON trong guns), giu ebx/esi/edi/ebp;
//   - tra eax (hoac ST0 = fld qword cho ham tra float/double), `ret N` = dung `ret N` cua exe;
//   - ten trang tri _rr32_l_<va>@N: N = so byte ret N (tham so gia __stdcall, abi_check.py doc bang dumpbin).
// Helper C++ (extern "C" cdecl rr32_lh_*): doc CW x87 cua noi goi (fnstcw) -> PC24 (bit PC = 0/1) hoac PC53 (bit PC =
//   2/3), chay template <PC> trong PcScope (giong guns::PcScope / scene_lod SLOD_ENTER). Phan cung KHONG doi CW: ham con
//   exe chay o CW cua noi goi nhu ban exe.
// Ham dich may (rr_lifted_g<k>.h, rr_lifted_hyb.h): stack rieng moi luong (VirtualAlloc 256 KB lan dau, con tro dinh di
//   chuyen -> long nhau / de quy qua ham con exe van dung), khung = frame + 256 + doi so; chep o dia chi tra ve + doi so;
//   esp rieng cung so du mod 16 voi esp that. Sau khi chay: kiem e.esp_out == esp_rieng + 4 + pop; sai ->
//   rr32_esp_bad[site]++, goi rr32_fail_hook (neu co), __debugbreak neu rr32_break_on_fail. Het stack rieng -> fallback:
//   nhay ve rr32_orig[site] (trampoline ban exe, native-logic dien; chi khi Rr32Site.flags co RR32_TRAMP_OK), khong co
//   -> ud2.
// Ham goi D3D/thiet bi: giu nguyen loi goi qua vtable nhu exe (e.call -> ham exe / wrapper DX11 cua hybrid).
//
// Cau hinh ([render_rest], xem HOOK_NOTES.md): rr32_set_option("replace"|"groups"|"sites"|"exclude"|"fail_break", v)
//   roi voi moi i < rr32_nsites: if (rr32_want(i)) { memcmp(va, prolog, n) == 0 -> HookJmp(va, rr32_entry(i)) }.
//   replace=0 (mac dinh) -> rr32_want() luon 0, khong cai gi.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include "rr_game32_rt.h"
using namespace rr;

#define RR32_NSITES @NSITES@

enum : unsigned { RR32_HOOKABLE = 1, RR32_TRAMP_OK = 2, RR32_HAS_HAND = 4, RR32_HAS_LIFT = 8, RR32_ST0 = 16 };

extern "C" {
void* rr32_orig[RR32_NSITES] = {};                      // trampoline ban exe (native-logic dien), dung khi fallback
volatile long rr32_replace = 0;                          // [render_rest] replace (0 = khong cai gi)
volatile long rr32_group_mask = @GMASK@;                    // [render_rest] groups: bit k = nhom gk (xem HOOK_NOTES)
volatile unsigned long long rr32_site_on[(RR32_NSITES + 63) / 64];    // [render_rest] sites= (cai them, bat ke groups)
volatile unsigned long long rr32_site_off[(RR32_NSITES + 63) / 64];   // [render_rest] exclude=
volatile long rr32_break_on_fail = 0;                    // [render_rest] fail_break=1 -> __debugbreak khi ESP sai
void(__cdecl* rr32_fail_hook)(int site, u32 va, u32 got, u32 want) = nullptr;   // native-logic gan (log)
extern "C" void (*rr32_pop_hook)(u32 site, u32 lifted, u32 real) = nullptr;   // L 12/12: native-logic gan (RRPOP log)
volatile long rr32_left[RR32_NSITES], rr32_unwound[RR32_NSITES];   // j_lua_error_path 12/12: frame chet bi bo luc vao (ESP) / do EH host unwind
volatile long rr32_calls[RR32_NSITES], rr32_pc53[RR32_NSITES], rr32_esp_bad[RR32_NSITES], rr32_fallback[RR32_NSITES];
// k_lift_entry_cost 12/12 (CHUA THU trong game). Defaults = old behaviour until render_rest_install.cpp sets them:
volatile long rr32_slow = 1;          // 1 = old entry path RunLiftSlow (checks=1 / fpu_watch / prof / fast=0); else the lean one
volatile long rr32_leaf_on = 0;       // step c (install: leaf=1 and not slow)
volatile long rr32_direct_on = 0;     // step d (install: direct=1 and not slow)
volatile long rr32_direct_calls = 0;  // step d: lift -> lift calls run directly (plain add, statistics)
unsigned char rr32_live[RR32_NSITES]; // step d: 1 = install hooked this site (HookJmp ok)

}
static_assert(RR32_NSITES < 4096, "bang dem du co");

namespace {
// ---- PcScope (cung y nghia guns::PcScope): che do PC cua luong trong khi chay ban C++
thread_local int t_pc_mode = PC24;
struct PcScope {
    int old;
    explicit PcScope(int m) : old(t_pc_mode) { t_pc_mode = m; }
    ~PcScope() { t_pc_mode = old; }
};
inline int EnterPc(int site) {
    const unsigned b = pc_bits_now();               // fnstcw cua noi goi (CW chua doi)
    _InterlockedIncrement(&rr32_calls[site]);
    if (b & 2u) { _InterlockedIncrement(&rr32_pc53[site]); return PC53; }
    return PC24;
}

// ---- stack rieng cho ham dich may (moi luong)
const u32 kStk = 256u * 1024u;
__declspec(thread) u8* t_stk = nullptr;
__declspec(thread) u32 t_top = 0;                    // byte da dung tinh tu t_stk

// ---- j_lua_error_path 12/12 (CHUA THU trong game): frame dich may bi bo do giua chung (khong tra ve)
// Loi Lua trong exe = luaD_throw 0xA69330 -> longjmp CRT 0xC03570 -> RtlUnwind (ma 0x80000026 STATUS_LONGJUMP) ve
// luaD_rawrunprotected 0xA68B80; C++ throw (_CxxThrowException 0xBF6885) unwind cung kieu. Ca hai co the roi ham nay tu
// ben trong mot e.call ma khong qua "t_top = old". Moi frame giu 1 ban ghi o day khoi rieng cua no: ESP that luc vao,
// t_top / che do PC (/ do sau) truoc no. Luc vao, moi ban ghi co ESP that <= ESP that cua ta la frame CHET (frame ngoai
// con song luon co ESP CAO hon moi thu no goi) -> bo, lay lai t_top tu ban ghi: khong can chay gi luc roi.
// LiftFrame con go ban ghi khi EH C++ cua host unwind frame nay (truong hop chinh xac, khi handler chay).
__declspec(thread) int t_rr_depth = 0;
__declspec(thread) u32 t_rr_va = 0;
struct LiftRec {
    LiftRec* prev;
    u32 esp;      // ESP that luc vao (o dia chi tra ve) cua frame nay
    u32 top;      // t_top truoc frame nay
    int pc;       // t_pc_mode truoc frame nay
    u32 sbase;    // NT_TIB StackBase luc vao: chi so ESP tren cung mot stack
    int site;
    int depth;    // t_xx_depth truoc frame nay (render_rest / rest_lift), 0 neu khong co
    u32 dva;      // t_xx_va truoc frame nay
};
static_assert(sizeof(LiftRec) == 32, "LiftRec");
__declspec(thread) LiftRec* t_rec = nullptr;

inline void DropDead(u32 entry) {
    if (!t_rec || t_rec->esp > entry) return;
    const u32 sb = (u32)__readfsdword(4), lo = (u32)__readfsdword(0xE0C);   // NT_TIB StackBase, TEB DeallocationStack
    if (!(entry >= lo && entry < sb)) return;                              // khong o stack cua TEB: khong xet
    while (t_rec && t_rec->sbase == sb && t_rec->esp <= entry) {
        LiftRec* d = t_rec;
        _InterlockedIncrement(&rr32_left[d->site]);
        t_top = d->top;
        t_pc_mode = d->pc;
        t_rr_depth = d->depth;
        t_rr_va = d->dva;
        t_rec = d->prev;
    }
}
struct LiftFrame {
    LiftRec* rec;
    explicit LiftFrame(LiftRec* r) : rec(r) {}
    void Pop() { t_top = rec->top; t_rec = rec->prev; rec = nullptr; }
    ~LiftFrame() {
        if (rec) { _InterlockedIncrement(&rr32_unwound[rec->site]); Pop(); }   // host EH unwind (Lua error / throw)
    }
    LiftFrame(const LiftFrame&) = delete;
    LiftFrame& operator=(const LiftFrame&) = delete;
};

// DX11/L 12/12 (GAP_CORE #3, 169 rr functions with elided EH frames): depth of lifted render_rest frames on this thread
// and the innermost one's VA, for the first-chance handler in render_rest_install.cpp (rr_eh_inside)


struct RrDepth {
    u32 prev;
    explicit RrDepth(u32 va) : prev(t_rr_va) { ++t_rr_depth; t_rr_va = va; }
    ~RrDepth() { --t_rr_depth; t_rr_va = prev; }
};

void Fail(int site, u32 va, u32 got, u32 want) {
    _InterlockedIncrement(&rr32_esp_bad[site]);
    if (rr32_fail_hook) rr32_fail_hook(site, va, got, want);
    if (rr32_break_on_fail) __debugbreak();
}
}  // namespace

// L 12/12 (USN21, [render_rest] fpu_watch=1, diagnosis, default 0): x87 TOP + tag word before and after each lifted call; a difference = the
// lift (or an exe callee it calls wrongly) left or took an x87 slot, the _CIlog class of fault. Remove when USN21 is closed.
extern "C" { volatile long rr32_fpu_watch = 0, rr32_fpu_bad = 0; }
extern "C" { void(__cdecl* rr32_fpu_hook)(u32 va, u32 before, u32 after) = nullptr; }
// L 12/12 (USN21 fps, [render_rest] prof=1, default 0): cycles per site without the time of nested render_rest lifts; exe callees ARE included.
extern "C" { volatile long rr32_prof = 0; unsigned long long rr32_cyc[RR32_NSITES]; }   // plain adds: a lost update is fine here
namespace { __declspec(thread) unsigned long long t_child = 0; }
static __declspec(noinline) u32 FpuState() { u32 env[7]; __asm { fnstenv env }
    __asm { fldenv env } return ((env[1] >> 11) & 7u) << 16 | (env[2] & 0xFFFFu); }

extern "C" int rr32_depth(u32* va) { if (va) *va = t_rr_va; return t_rr_depth; }   // DX11/L 12/12

// k_lift_entry_cost: the old entry path, unchanged (used when rr32_slow: checks=1, fpu_watch, prof or fast=0)
static __declspec(noinline) u32 RunLiftSlow(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rr32LiftFn f24, Rr32LiftFn f53, Rr32Regs* r, Rr32Out* o) {
    o->fallback = 0;
    o->st0 = 0.0;
    const bool fw = rr32_fpu_watch != 0;
    const bool pf = rr32_prof != 0;
    unsigned long long pf0 = 0, pfOuter = 0;
    if (pf) { pfOuter = t_child; t_child = 0; pf0 = __rdtsc(); }
    const u32 fpu0 = fw ? FpuState() : 0u;
    DropDead((u32)(uintptr_t)r + (u32)sizeof(Rr32Regs));             // j_lua_error_path 12/12: truoc PcScope (ps.old = gia tri da lay lai)
    const int pc = EnterPc(site);
    PcScope ps(pc);
    if (!t_stk) {
        {   // L 11/12: 64 KB PAGE_NOACCESS guard zone under the private stack: an emulated frame deeper than its metadata
            // frame + 256 faults on the lifted instruction instead of writing into the memory before this region
            u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);   // + 64 KB guard at the top too (DX11)
            DWORD oldProt;
            t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
            if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
        }
        t_top = 0;
        t_rec = nullptr;
    }
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);     // ESP that luc vao (o dia chi tra ve)
    const u32 copy = 4u + 4u * nargw;
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;                                // cung so du mod 16 voi ESP that
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rr32_fallback[site]);
        if (rr32_orig[site]) { o->fallback = 1; return 0; }
        Fail(site, va, 0, 0);
        __ud2();
    }
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    LiftRec* const rec = reinterpret_cast<LiftRec*>(t_stk + old);   // j_lua_error_path 12/12: ban ghi o day khoi (old 16-byte aligned)
    rec->prev = t_rec;
    rec->esp = entry;
    rec->top = old;
    rec->pc = ps.old;
    rec->sbase = (u32)__readfsdword(4);
    rec->site = site;
    rec->depth = t_rr_depth;
    rec->dva = t_rr_va;
    t_rec = rec;
    LiftFrame lf(rec);
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    Game32Env e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    CallRet res;
    {
        RrDepth depth(va);
        res = (pc == PC53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    }
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    if (pf) { const unsigned long long d = __rdtsc() - pf0; rr32_cyc[site] += d - t_child; t_child = pfOuter + d; }
    if (fw) { const u32 fpu1 = FpuState(); if (fpu1 != fpu0) { _InterlockedIncrement(&rr32_fpu_bad); if (rr32_fpu_hook) rr32_fpu_hook(va, fpu0, fpu1); } }
    return res.eax;
}

// ================================================================== k_lift_entry_cost 12/12 (CHUA THU trong game)
// Lean entry path (step a): same guest frame, copy, ESP check and fallback as RunLiftSlow; without: LOCK INC (plain adds,
// statistics only), PcScope (t_pc_mode is never read), RrDepth (only the RREH diagnostic reads it: checks=1), fpu/prof.
// One predictable branch on rr32_slow selects the old path.
namespace {
__declspec(noinline) void StkInit() {   // same allocation as RunLiftSlow (64 KB NOACCESS guard below and above)
    u8* base = (u8*)VirtualAlloc(nullptr, kStk + 0x20000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    DWORD oldProt;
    t_stk = base && VirtualProtect(base, 0x10000u, PAGE_NOACCESS, &oldProt) ? base + 0x10000u : base;
    if (base) VirtualProtect(base + 0x10000u + kStk, 0x10000u, PAGE_NOACCESS, &oldProt);
    t_top = 0;
    t_rec = nullptr;
}
}  // namespace

extern "C" __declspec(noinline) u32 __cdecl rr32_run_lift(int site, u32 va, u32 pop, u32 frame, u32 nargw,
                                                          Rr32LiftFn f24, Rr32LiftFn f53, Rr32Regs* r, Rr32Out* o) {
    if (rr32_slow) return RunLiftSlow(site, va, pop, frame, nargw, f24, f53, r, o);
    o->fallback = 0;
    const bool pc53 = (pc_bits_now() & 2u) != 0;            // fnstcw of the caller (CW unchanged)
    rr32_calls[site] = rr32_calls[site] + 1;                 // plain adds: statistics, a lost update is fine
    if (pc53) rr32_pc53[site] = rr32_pc53[site] + 1;
    if (!t_stk) StkInit();
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);
    const u32 copy = 4u + 4u * nargw;
    DropDead(entry);
    const u32 old = t_top;
    u32 priv = 0;
    if (t_stk) {
        priv = (u32)(uintptr_t)t_stk + old + sizeof(LiftRec) + frame + 256u;
        priv += (entry - priv) & 15u;
        if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) priv = 0;
    }
    if (!priv) {
        _InterlockedIncrement(&rr32_fallback[site]);
        if (rr32_orig[site]) { o->fallback = 1; return 0; }
        Fail(site, va, 0, 0);
        __ud2();
    }
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    LiftRec* const rec = reinterpret_cast<LiftRec*>(t_stk + old);   // j_lua_error_path 12/12: ban ghi o day khoi (old 16-byte aligned)
    rec->prev = t_rec;
    rec->esp = entry;
    rec->top = old;
    rec->pc = t_pc_mode;
    rec->sbase = (u32)__readfsdword(4);
    rec->site = site;
    rec->depth = t_rr_depth;
    rec->dva = t_rr_va;
    t_rec = rec;
    LiftFrame lf(rec);
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    Game32Env e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    const CallRet res = (pc53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    lf.Pop();
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ---- step c: leaf lift (no call: cannot be left by longjmp / throw of a callee; nothing nested on the private stack).
// Guest frame = 2 KB block of this C++ frame; same copy (return slot + nargw dwords), same residue mod 16, same ESP check.
// mkgame32 / fast_g32.py choose a site only when the lift's own esp decrements (all pushes + sub esp + and esp) fit in
// frame + 256 and frame + 256 + copy + 32 <= kLeafBlk.
static const u32 kLeafBlk = 2048u;
extern "C" __declspec(noinline) __declspec(safebuffers) u32 __cdecl rr32_run_leaf(int site, u32 va, u32 pop, u32 nargw,
                                                          Rr32LeafFn f24, Rr32LeafFn f53, Rr32Regs* r, Rr32Out* o) {
    o->fallback = 0;
    const bool pc53 = (pc_bits_now() & 2u) != 0;
    rr32_calls[site] = rr32_calls[site] + 1;
    if (pc53) rr32_pc53[site] = rr32_pc53[site] + 1;
    u8 blk[kLeafBlk];
    const u32 entry = (u32)(uintptr_t)r + (u32)sizeof(Rr32Regs);
    const u32 copy = 4u + 4u * nargw;
    u32 priv = (u32)(uintptr_t)blk + kLeafBlk - copy - 16u;
    priv -= (priv - entry) & 15u;                            // same residue mod 16 as the real ESP
    std::memcpy((void*)(uintptr_t)priv, (const void*)(uintptr_t)entry, copy);
    Game32LeafEnv e;
    e.rin_[0] = r->eax;
    e.rin_[1] = r->ebx;
    e.rin_[2] = r->esi;
    e.rin_[3] = r->edi;
    e.rin_[4] = r->ebp;
    e.esp_out = 0;
    const CallRet res = (pc53 ? f53 : f24)(e, r->ecx, r->edx, priv);
    const u32 want = priv + 4u + pop;
    if (e.esp_out != want) Fail(site, va, e.esp_out, want);
    o->st0 = res.st0;
    return res.eax;
}

// ---- step a2: e.call / e.callx helpers (see rr_env.h). Same register set-up, same callee-pop measurement as the old
// inline asm; ebp holds the Rr32XCall (the old callx also relied on ebp across the exe call), esp restored from c->saved.
extern "C" __declspec(naked) void __cdecl rr32_xcall_impl(Rr32XCall*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebp, [esp + 20]
        mov [ebp + 52], esp           // saved
        mov ecx, [ebp + 32]           // n
        mov edx, [ebp + 28]           // args
    lp:
        test ecx, ecx
        jz go
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp lp
    go:
        mov ecx, [ebp + 4]
        mov edx, [ebp + 8]
        mov eax, [ebp + 0]            // eax = target, as the old `mov eax, target / call eax`
        call eax
        mov [ebp + 40], eax
        mov [ebp + 44], edx
        mov ecx, esp
        sub ecx, [ebp + 52]           // callee pop - 4n (the C++ side adds 4n)
        mov [ebp + 48], ecx
        mov esp, [ebp + 52]
        cmp dword ptr [ebp + 36], 2
        jne nost
        fstp qword ptr [ebp + 56]
    nost:
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
extern "C" __declspec(naked) void __cdecl rr32_xcallx_impl(Rr32XCall*) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov ebp, [esp + 20]
        mov [ebp + 52], esp
        mov ecx, [ebp + 32]
        mov edx, [ebp + 28]
    lpx:
        test ecx, ecx
        jz gox
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp lpx
    gox:
        mov ebx, [ebp + 16]
        mov esi, [ebp + 20]
        mov edi, [ebp + 24]
        mov ecx, [ebp + 4]
        mov edx, [ebp + 8]
        mov eax, [ebp + 12]
        call dword ptr [ebp + 0]
        mov [ebp + 40], eax
        mov [ebp + 44], edx
        mov ecx, esp
        sub ecx, [ebp + 52]
        mov [ebp + 48], ecx
        mov esp, [ebp + 52]
        cmp dword ptr [ebp + 36], 2
        jne nostx
        fstp qword ptr [ebp + 56]
    nostx:
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
static_assert(offsetof(Rr32XCall, args) == 28 && offsetof(Rr32XCall, kind) == 36 && offsetof(Rr32XCall, saved) == 52 &&
              offsetof(Rr32XCall, st0) == 56, "Rr32XCall asm offsets");
extern "C" {
void(__cdecl* volatile rr32_xcall_fn)(Rr32XCall*) = &rr32_xcall_impl;
void(__cdecl* volatile rr32_xcallx_fn)(Rr32XCall*) = &rr32_xcallx_impl;
}

// ---- step d: lift -> hooked lift. Table of the group TUs (generated), hash of the LIVE sites built at install.
extern "C" const Rr32DirectEnt rr32_dent_g0[], rr32_dent_g1[], rr32_dent_g2[], rr32_dent_g3[], rr32_dent_g4[], rr32_dent_g5[];
extern "C" const int rr32_dent_g0_n, rr32_dent_g1_n, rr32_dent_g2_n, rr32_dent_g3_n, rr32_dent_g4_n, rr32_dent_g5_n;
namespace {
const Rr32DirectEnt* g_dent[RR32_NSITES];   // by site
unsigned short g_dhash[1024];               // site + 1, key (va >> 4) & 1023, linear probe
inline int DFind(u32 va) {
    for (u32 h = (va >> 4) & 1023u;; h = (h + 1u) & 1023u) {
        const unsigned v = g_dhash[h];
        if (!v) return -1;
        if (g_dent[v - 1u]->va == va) return (int)v - 1;
    }
}
}  // namespace
// install: after its hook loop (rr32_live[] set). Returns the number of sites reachable directly.
#include "rr_direct_keep.inc"
static unsigned char direct_keep[RR32_NSITES];
extern "C" void* rr32_entry(int);
extern "C" int rr32_direct_build() {
    const Rr32DirectEnt* tabs[] = {rr32_dent_g0, rr32_dent_g1, rr32_dent_g2, rr32_dent_g3, rr32_dent_g4, rr32_dent_g5};
    const int ns[] = {rr32_dent_g0_n, rr32_dent_g1_n, rr32_dent_g2_n, rr32_dent_g3_n, rr32_dent_g4_n, rr32_dent_g5_n};
    for (int t = 0; t < (int)(sizeof(ns) / sizeof(ns[0])); ++t)
        for (int k = 0; k < ns[t]; ++k) g_dent[tabs[t][k].site] = &tabs[t][k];
    std::memset(g_dhash, 0, sizeof(g_dhash));
    int n = 0;
    for (int i = 0; i < RR32_NSITES; ++i) {
        if (!rr32_live[i] || !g_dent[i]) continue;
        const u32 va = g_dent[i]->va;
        const int keep = DirectKeep(va);
        if (keep < 0) continue;
        direct_keep[i] = static_cast<unsigned char>(keep);
        // A keep-register trampoline must run even for an intra-module call.
        const u8* jump = reinterpret_cast<const u8*>(va);
        u32 displacement;
        std::memcpy(&displacement, jump + 1, sizeof displacement);
        if (*jump != 0xE9 || va + 5u + displacement != reinterpret_cast<u32>(rr32_entry(i))) continue;
        if (n >= 900) break;                      // keep the hash sparse
        u32 h = (g_dent[i]->va >> 4) & 1023u;
        while (g_dhash[h]) h = (h + 1u) & 1023u;
        g_dhash[h] = (unsigned short)(i + 1);
        ++n;
    }
    return n;
}
// e.call / e.callx of a lift to `target`: 1 = ran the hooked render_rest lift of target here, *out = its result.
// 0 = not a live site, kind mismatch (ST0 expected from a non-ST0 site or the reverse) or no room -> caller takes the
// normal path (exe address -> HookJmp -> stub -> rr32_run_lift), which also handles the out-of-stack fallback.
extern "C" int __cdecl rr32_call_direct(Game32Env& caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi,
                                        u32 edi, const u32* args, int n, int kind, CallRet* out) {
    const int s = DFind(target);
    if (s < 0 || !t_stk) return 0;
    const Rr32DirectEnt& d = *g_dent[s];
    if ((kind == RET_ST0) != (d.st0 != 0)) return 0;
    if (n < 0 || (u32)n < d.nargw) return 0;
    const u32 copy = 4u + 4u * d.nargw;
    const u32 old = t_top;
    u32 priv = (u32)(uintptr_t)t_stk + old + d.frame + 256u;
    priv = ((priv + 15u) & ~15u) + 12u;                      // ESP = 12 mod 16 (the real one is not known here)
    if (priv + copy + 16u > (u32)(uintptr_t)t_stk + kStk) return 0;
    u32* const g = reinterpret_cast<u32*>((uintptr_t)priv);
    g[0] = caller.last_ret_;                                 // return VA the lift put in its retslot
    for (u32 k = 0; k < d.nargw; ++k) g[1 + k] = args[k];
    t_top = (priv + copy - (u32)(uintptr_t)t_stk + 15u) & ~15u;
    const bool pc53 = (pc_bits_now() & 2u) != 0;
    rr32_calls[s] = rr32_calls[s] + 1;
    if (pc53) rr32_pc53[s] = rr32_pc53[s] + 1;
    Game32Env e;
    e.rin_[0] = eax;
    e.rin_[1] = ebx;
    e.rin_[2] = esi;
    e.rin_[3] = edi;
    e.rin_[4] = 0;
    e.esp_out = 0;
    const CallRet res = (pc53 ? d.f53 : d.f24)(e, ecx, edx, priv);
    t_top = old;
    const u32 want = priv + 4u + d.pop;
    if (e.esp_out != want) Fail(s, d.va, e.esp_out, want);
    caller.last_pop_ = d.pop;                                // the stub's `ret N` pops exactly pop bytes
    rr32_direct_calls = rr32_direct_calls + 1;
    const int keep = direct_keep[s];
    out->eax = (keep & 1) ? eax : res.eax;
    out->edx = (keep & 2) ? edx : res.edx;
    out->st0 = kind == RET_ST0 ? res.st0 : 0.0;
    return 1;
}
'''

GHEAD = r'''// rr_game32_@G@.cpp - SINH TU DONG boi tools\mkgame32.py (render_rest) - khong sua tay. CHUA GHEP, CHUA THU GAME.
// Nhom @G@ [@LO@..@HI@]: helper (rr32_lh_<va>) + thunk naked (rr32_l_<va>) cua ham dich may rr_lifted_@G@.h.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "rr_game32_rt.h"
#include "rr_lifted_@G@.h"
@HYB@using namespace rr;

extern "C" {
'''

TAIL = r'''
// ------------------------------------------------------------------ cau hinh
extern "C" {
// group: bit k = nhom gk (out/groups.json, HOOK_NOTES.md)
const Rr32Site* rr32_site(int i) { return (i >= 0 && i < rr32_nsites) ? &rr32_sites[i] : nullptr; }
int rr32_find(u32 va) {
    for (int i = 0; i < rr32_nsites; ++i)
        if (rr32_sites[i].va == va) return i;
    return -1;
}
// diem jmp cho site i (ban dich may)
void* rr32_entry(int i) {
    const Rr32Site* s = rr32_site(i);
    return s ? s->lift_entry : nullptr;
}
int rr32_want(int i) {
    const Rr32Site* s = rr32_site(i);
    if (!s || !rr32_replace || !(s->flags & RR32_HOOKABLE)) return 0;
    if ((rr32_site_off[i >> 6] >> (i & 63)) & 1ull) return 0;
    if ((rr32_site_on[i >> 6] >> (i & 63)) & 1ull) return 1;
    return (rr32_group_mask & s->group) ? 1 : 0;
}
static void SetBits(volatile unsigned long long* m, const char* v) {
    for (int k = 0; k < (RR32_NSITES + 63) / 64; ++k) m[k] = 0;
    while (v && *v) {
        char* endp = nullptr;
        const unsigned long x = std::strtoul(v, &endp, 16);
        if (endp == v) { ++v; continue; }
        const int i = rr32_find((u32)x);
        if (i >= 0) m[i >> 6] |= 1ull << (i & 63);
        v = endp;
    }
}
// key/val tu INI [render_rest]; tra 1 neu key hop le
int rr32_set_option(const char* key, const char* val) {
    if (!key || !val) return 0;
    if (!std::strcmp(key, "replace")) { rr32_replace = std::atoi(val) ? 1 : 0; return 1; }
    if (!std::strcmp(key, "groups")) { rr32_group_mask = (long)std::strtol(val, nullptr, 0); return 1; }
    if (!std::strcmp(key, "sites")) { SetBits(rr32_site_on, val); return 1; }
    if (!std::strcmp(key, "exclude")) { SetBits(rr32_site_off, val); return 1; }
    if (!std::strcmp(key, "fail_break")) { rr32_break_on_fail = std::atoi(val) ? 1 : 0; return 1; }
    return 0;
}
// bao cao (dong COMP / log): tong so lan vao, lan ESP sai, lan fallback
void rr32_stats(long long* calls, long long* esp_bad, long long* fallback) {
    long long c = 0, b = 0, f = 0;
    for (int i = 0; i < RR32_NSITES; ++i) { c += rr32_calls[i]; b += rr32_esp_bad[i]; f += rr32_fallback[i]; }
    if (calls) *calls = c;
    if (esp_bad) *esp_bad = b;
    if (fallback) *fallback = f;
}
}
#endif
'''


def asm_thunk(name, helper, idx, pop, st0):
    nparam = pop // 4
    params = ", ".join(["u32"] * nparam) if nparam else "void"
    xs = [f"        movups xmmword ptr [esp + {16 + 16 * k}], xmm{k}" for k in range(8)]
    xl = [f"        movups xmm{k}, xmmword ptr [esp + {16 + 16 * k}]" for k in range(8)]
    retl = f"        ret {pop}" if pop else "        ret"
    body = [f'extern "C" __declspec(naked) void __stdcall {name}({params}) {{', "    __asm {",
            "        push ebp", "        push edi", "        push esi", "        push ebx", "        push edx",
            "        push ecx", "        push eax", "        sub esp, 144"] + xs + [
        "        mov eax, esp", "        lea ecx, [esp + 144]", "        push eax", "        push ecx",
        f"        call {helper}", "        add esp, 8", "        cmp dword ptr [esp + 8], 0", "        jne fb"] + xl
    if st0:
        body.append("        fld qword ptr [esp]")
    body += ["        add esp, 156", "        pop ebx", "        pop esi", "        pop edi", "        pop ebp", retl,
             "    fb:"] + xl + ["        add esp, 144", "        pop eax", "        pop ecx", "        pop edx",
                               "        pop ebx", "        pop esi", "        pop edi", "        pop ebp",
                               f"        jmp dword ptr [rr32_orig + {4 * idx}]", "    }", "}"]
    return "\n".join(body)


def thunk_decl(name, pop):
    n = pop // 4
    return f'extern "C" void __stdcall {name}({", ".join(["u32"] * n) if n else "void"});'


def write_cpp(sites, has_hyb=False):
    src_dir = ROOT / "src"
    (src_dir / "rr_game32_rt.h").write_text(RT, encoding="utf-8")
    for old in src_dir.glob("rr_game32_g*.cpp"):
        old.unlink()
    per = {}
    rows, decls = [], []
    for s in sites:
        va, i = s["va"], s["idx"]
        k = f"{va:06x}"
        g = GROUP_OF[va][0]
        h, th = per.setdefault(g, ([], []))
        if s["lift"]:
            h.append(f"// site {i} {va:#x} {s['name']}: lift{' tu bsp_hybrid.exe' if s['src'] == 'hybrid' else ''}"
                     f", pop {s['pop']}, frame {s['frame']}, {s['nargw']} tu doi so")
            h.append(f"u32 __cdecl rr32_lh_{k}(Rr32Regs* r, Rr32Out* o) {{ return rr32_run_lift({i}, {va:#x}u, "
                     f"{s['pop']}u, {s['frame']}u, {s['nargw']}u, &{s['lift']}<PC24, Game32Env>, "
                     f"&{s['lift']}<PC53, Game32Env>, r, o); }}")
            th.append(asm_thunk(f"rr32_l_{k}", f"rr32_lh_{k}", i, s["pop"], s["st0"]))
            decls.append(thunk_decl(f"rr32_l_{k}", s["pop"]))
        flags = []
        if s["hookable"]:
            flags.append("RR32_HOOKABLE")
        if s["tramp_ok"]:
            flags.append("RR32_TRAMP_OK")
        if s["lift"]:
            flags.append("RR32_HAS_LIFT")
        if s["st0"]:
            flags.append("RR32_ST0")
        pb = bytes.fromhex(s["prolog"])
        why = s["why"].replace("\\", "/").replace('"', "'")
        rows.append(f"    S_({i}, {va:#08x}, '{s['conv']}', {s['pop']}, {s['group']}, "
                    f"{' | '.join(flags) or '0'}, {'rr32_l_' + k if s['lift'] else 'nullptr'}, "
                    f"nullptr, \"{s['name']}\", \"{why}\", {len(pb)}, "
                    + ", ".join(f"0x{b:02X}" for b in pb) + ")," + ("" if s["hookable"] else "   // KHONG HOOK"))
    for g, (h, th) in per.items():
        d = _G[g]
        hy = any(GROUP_OF[s["va"]][0] == g and s["src"] == "hybrid" for s in sites)
        src = (GHEAD.replace("@G@", g).replace("@LO@", d["lo"]).replace("@HI@", d["hi"])
               .replace("@HYB@", '#include "rr_lifted_hyb.h"   // lh_<va>: dich tu bsp_hybrid.exe (fxlift.py --hyb)\n'
                        if hy else ""))
        src += "\n".join(h) + "\n}  // extern \"C\"\n\n// ------------------------------------------------------------------ thunk naked\n"
        src += "\n".join(th) + "\n#endif\n"
        (src_dir / f"rr_game32_{g}.cpp").write_text(src, encoding="utf-8")
    gmask = 0
    for d in _G.values():
        gmask |= d["bit"]
    src = HEAD.replace("@NSITES@", str(len(sites) + 7)).replace("@GMASK@", f"{gmask:#x}")
    src += "\n// ------------------------------------------------------------------ thunk (rr_game32_g<k>.cpp)\n"
    src += "\n".join(decls) + "\n"
    src += r'''
// ------------------------------------------------------------------ bang site
// prolog = lenh nguyen dau ham >= 5 byte cua bsp.exe vanilla (out\ref\bsp.exe); RR32_HOOKABLE chi khi
// bsp_hybrid.exe co cung prolog + than ham (site lh_: than ham + code cave dich tu bsp_hybrid.exe, prolog = vanilla),
// ham >= 5 byte, exe ret N == pop, khong module/DLL nao khac hook site nay.
// RR32_TRAMP_OK: prolog khong co toan hang tuong doi va khong co lenh nhay vao giua prolog -> chep lam trampoline duoc.
struct Rr32Site {
    int idx;
    u32 va;
    char conv;          // T thiscall, S stdcall, C cdecl, F fastcall, X rieng (doc ebx/esi/edi/eax luc vao)
    u8 pop;             // ret N cua exe
    u8 group;
    u8 flags;
    void* lift_entry;   // rr32_l_<va> (ham dich may) hoac null
    void* hand_entry;   // (render_rest: khong co ban tay, luon null)
    const char* name;
    const char* why;    // ly do khong hook ("" neu hook duoc)
    u8 n;
    u8 prolog[16];
};
#include "rr_leaf_entries.inc"
#define S_(i, va, conv, pop, grp, fl, le, he, name, why, n, ...) \
    {i, va, conv, pop, grp, (u8)(fl), (void*)(le), (void*)(he), name, why, n, {__VA_ARGS__}}
extern "C" const Rr32Site rr32_sites[] = {
'''
    leaf_rows = [
        ' 0xb17320, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b17320, rr32_leaf_b17320, "Material_GetWord104", "", 6, 0x8B, 0x81, 0x04, 0x01, 0x00, 0x00),',
        ' 0xb17390, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b17390, rr32_leaf_b17390, "Material_GetParameterTable", "", 6, 0x8D, 0x81, 0x80, 0x00, 0x00, 0x00),',
        ' 0xb200b0, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b200b0, rr32_leaf_b200b0, "D3D9Renderer_GetSettingsShaderCeiling", "", 6, 0x8B, 0x81, 0x48, 0x1B, 0x00, 0x00),',
        ' 0xb6dc50, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b6dc50, rr32_leaf_b6dc50, "Node_GetPointLights", "", 6, 0x8D, 0x81, 0x64, 0x01, 0x00, 0x00),',
        ' 0xb75e50, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b75e50, rr32_leaf_b75e50, "Optimized3dNodeAnimator_GetTypeId", "", 5, 0xA1, 0xFC, 0x00, 0x09, 0x01),',
        ' 0x404550, \'T\', 12, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_404550, rr32_leaf_404550, "Dyn_TerrainShape_vslot3", "", 3, 0xC2, 0x0C, 0x00),',
        ' 0xb1fe50, \'T\', 0, 0, RR32_HOOKABLE | RR32_HAS_HAND, rr32_leaf_b1fe50, rr32_leaf_b1fe50, "Renderer_GetSecondaryStreamRegistrationByte", "", 6, 0x8A, 0x81, 0xAC, 0x19, 0x00, 0x00),',
    ]
    start = len(rows)
    rows.extend(f"    S_({start+i},{suffix}" for i, suffix in enumerate(leaf_rows))
    src += "\n".join(rows) + "\n};\n#undef S_\nextern \"C\" const int rr32_nsites = (int)(sizeof(rr32_sites) / sizeof(rr32_sites[0]));\n"
    src += "static_assert(sizeof(rr32_sites) / sizeof(rr32_sites[0]) == RR32_NSITES, \"nsites\");\n"
    src += TAIL
    (src_dir / "rr_game32.cpp").write_text(src, encoding="utf-8")



# ---------------------------------------------------------------------------------------------- selftest
# render_rest: tu chon ham la (khong call/jmp ra ngoai, khong bang nhay, moi toan hang bo nho co base ecx/esp, khong
# index, ecx khong bi ghi, disp < 0x1000) -> chep nguyen byte exe vao bo nho RWX de so voi thunk (test/g32_selftest.cpp).
def selftest_pick(van, sites, nmax=10):
    out = []
    for s in sites:
        if not s["hookable"] or not s["lift"] or s["src"] != "vanilla":
            continue
        seen, tabs = fxdis.walk(van, s["va"])
        if tabs or len(seen) < 3:
            continue
        ok = True
        for a, i in seen.items():
            if i.mnemonic in ("call", "int3") or (i.mnemonic == "jmp" and i.operands[0].type != capstone.x86.X86_OP_IMM):
                ok = False
            if i.mnemonic == "jmp" and i.operands[0].type == capstone.x86.X86_OP_IMM and i.operands[0].imm not in seen:
                ok = False
            if i.mnemonic.startswith("rep") or i.mnemonic in ("fsin", "fcos", "fpatan", "fyl2x", "f2xm1", "fscale"):
                ok = False
            try:
                _, w = i.regs_access()
            except capstone.CsError:
                ok = False
                w = []
            if any(i.reg_name(r) in ("ecx", "cx", "cl", "ch") for r in w):
                ok = False
            for op in i.operands:
                if op.type == capstone.x86.X86_OP_MEM:
                    b = i.reg_name(op.mem.base) if op.mem.base else ""
                    if b not in ("ecx", "esp") or op.mem.index or not (0 <= op.mem.disp < 0x1000) or op.mem.segment:
                        ok = False
            if not ok:
                break
        if ok:
            out.append(s)
    # trai deu theo nhom
    byg = {}
    for s in out:
        byg.setdefault(s["group"], []).append(s)
    pick = []
    while len(pick) < nmax and any(byg.values()):
        for g in sorted(byg):
            if byg[g] and len(pick) < nmax:
                pick.append(byg[g].pop(0))
    return pick


def write_selftest_bytes(van, sites):
    pick = selftest_pick(van, sites)
    out = ["// g32_exe_bytes.h - SINH TU DONG boi tools\\mkgame32.py (render_rest): byte cua ham la trong bsp.exe vanilla",
           "// + bang ca self-test (thunk, pop, st0, so doi so). Khong sua tay.",
           "#pragma once", "struct ExeFn { unsigned va; unsigned n; const unsigned char* b; };"]
    names, tests, decls = [], [], []
    lj = json.loads((ROOT / "out" / "lift.json").read_text(encoding="utf-8"))
    for s in pick:
        va = s["va"]
        seen, _ = fxdis.walk(van, va)
        end = max(a + i.size for a, i in seen.items())
        b = van.read(va, end - va)
        out.append(f"static const unsigned char exe_{va:06x}[] = {{" + ", ".join(f"0x{x:02X}" for x in b) + "};")
        names.append(f"{{0x{va:06X}u, {len(b)}u, exe_{va:06x}}}")
        j = lj.get(f"{va:x}", {})
        nargs = s["pop"] // 4
        if j.get("args"):
            nargs = max(nargs, max(int(k) for k in j["args"]) + 1)
        nargs = min(nargs, 8)
        decls.append(thunk_decl(f"rr32_l_{va:06x}", s["pop"]))
        tests.append(f'    {{"{va:06x} {s["name"][:40]}", 0x{va:06X}u, (void*)rr32_l_{va:06x}, {s["pop"]}u, '
                     f'{"true" if s["st0"] else "false"}, {nargs}u}},')
    out.append("static const ExeFn kExeFns[] = {" + ", ".join(names) + "};")
    out.append("typedef unsigned int u32_;")
    out += [d.replace("u32", "u32_") for d in decls]
    out.append("struct SelfCase { const char* name; unsigned va; void* thunk; unsigned pop; bool st0; unsigned nargs; };")
    out.append("static const SelfCase kSelf[] = {")
    out += tests
    out.append("};")
    (ROOT / "test" / "g32_exe_bytes.h").write_text("\n".join(out) + "\n", encoding="utf-8")
    return pick



# ---------------------------------------------------------------------------------------------- HOOK_NOTES
def write_notes(sites, eh, fails, tnames):
    p = ROOT / "HOOK_NOTES.md"
    lines = ["<!-- SITES BEGIN (sinh boi tools/mkgame32.py, khong sua tay) -->", "",
             f"Tổng {len(sites)} site, hook được {sum(s['hookable'] for s in sites)}. "
             "Cột *thunk*: `rr32_l_<va>` = bản dịch máy (tên trang trí `_<thunk>@<ret N>`). "
             "Nhóm (bit): " + ", ".join(f"{b} = {n}" for b, n in sorted(GROUP_NAMES.items())) + ". TRAMP = chép prolog làm trampoline được.", "",
             "| # | va | tên | conv | ret N | ST0 | nhóm | prolog (vanilla) | thunk | hook | ghi chú |",
             "|---|---|---|---|---|---|---|---|---|---|---|"]
    for s in sites:
        k = f"{s['va']:06x}"
        th = []
        if s["hand"]:
            th.append(f"`rr32_h_{k}`")
        if s["lift"]:
            th.append(f"`rr32_l_{k}`")
        pb = bytes.fromhex(s["prolog"])
        note = s["why"] if not s["hookable"] else ("TRAMP" if s["tramp_ok"] else "không trampoline: "
                                                   + "; ".join(s["rel"] + [f"nhảy vào {t}" for t in s["inner_t"]]))
        if s["tails"]:
            note += f"; tail jmp {','.join(s['tails'])}"
        if s["src"] == "hybrid":
            note += "; dich tu bsp_hybrid.exe (lh_, theo code cave)"
        lines.append(f"| {s['idx']} | `{s['va']:#08x}` | {s['name']} | {s['conv']} | {s['pop']} | "
                     f"{'x' if s['st0'] else ''} | {s['group']} | `{' '.join(f'{b:02X}' for b in pb)}` | "
                     f"{' '.join(th)} | {'có' if s['hookable'] else '**KHÔNG**'} | {note.replace('|', '/')} |")
    lines += ["", "<!-- SITES END -->"]
    block = "\n".join(lines)
    if p.exists():
        t = p.read_text(encoding="utf-8")
        a, b = t.find("<!-- SITES BEGIN"), t.find("<!-- SITES END -->")
        if a >= 0 and b > a:
            t = t[:a] + block + t[b + len("<!-- SITES END -->"):]
        else:
            t = t.rstrip() + "\n\n" + block + "\n"
    else:
        t = "# HOOK_NOTES render_rest\n\n" + block + "\n"
    p.write_text(t, encoding="utf-8")


if __name__ == "__main__":
    main()
