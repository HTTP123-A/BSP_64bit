// dmgq.cpp - damage of one hit on a unit (0x8777D0): our dmg_core in place of the game's function, the same calls into the game in the same order: hull pass, then the parts.
// A record or pointer that cannot be read: the game's own function runs. [dmgq] replace=1.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#define DMG_NO_CAPI
#include "ultra.h"
#include "../damage/dmg_core.cpp"
#include <cstdio>
#include <cstring>

namespace ultra::dmgq {
namespace {


constexpr uintptr_t kHandle = 0x8777D0;
const uint8_t kOrigHandle[8] = {0x83, 0xEC, 0x14, 0x53, 0x8B, 0x5C, 0x24, 0x1C};
constexpr uintptr_t kModsOn = 0xE0C978, kSettings = 0xF88C30, kOne = 0xD7A24C, kProduct = 0x8E6430;
constexpr size_t kMaxParts = 64;

using VBool = x32::GuestFn<x32::CC_THISCALL, bool(void*, int)>;
using VFloat = x32::GuestFn<x32::CC_THISCALL, float(void*)>;
using VPtr = x32::GuestFn<x32::CC_THISCALL, void*(void*)>;
using Product = x32::GuestFn<x32::CC_STDCALL, float(int, uint32_t)>;

bool SafeCopy(void* dst, const void* src, size_t n) {
    __try { memcpy(dst, src, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
template <class T> bool Rd(uintptr_t a, T& v) { return SafeCopy(&v, reinterpret_cast<const void*>(a), sizeof v); }

DWORD g_mainTid;
float g_one = 1.0f;
DWORD g_logMs = 10000;

// ---------------------------------------------------------------- REPLACE
bool g_replace;
struct RStats { long calls, done, fallback, adds, part_fault, other_thread; } g_r;
DWORD g_rLast;
using AddDmg = x32::GuestFn<x32::CC_THISCALL, void(void*, float)>;

void LogReplace() {
    Log("dmgq replace: goi %ld, C++ %ld, ban goc (fallback) %ld, AddDamage %ld, part read faults %ld, other thread %ld",   // "goi" (calls) and "ban goc" (original) stay: bsptool comp_legacy.json parses them
        g_r.calls, g_r.done, g_r.fallback, g_r.adds, g_r.part_fault, g_r.other_thread);
}
void FlushReplace() { if (g_replace) LogReplace(); }

bool g_hookOk;
void Comp(CompStats& s) {
    s.mode = g_hookOk ? "replace" : "off"; s.calls = g_r.done; s.fallback = g_r.fallback; s.bad = g_r.part_fault;
}

// Doc + kiem moi thu ban goc co the cham (khong goi ham nao). false -> fallback.
struct RPtrs { uint32_t vt, fnKind, fnAdd, fnAlt, cls; uint8_t modsOn; uint32_t setA0, set94; float minf; };
bool ReplaceCheck(uintptr_t u, const Legacy32_HitRecord& r, const Legacy32_PartHit* parts, int np, RPtrs& o) {
    o = {};
    if (!Rd(u, o.vt) || !o.vt || !Rd(o.vt + 0x5C, o.fnKind) || !o.fnKind || !Rd(o.vt + 0x1AC, o.fnAdd) || !o.fnAdd) return false;
    float arm;
    if (!Rd(u + 0x368, arm) || !Rd(kModsOn, o.modsOn) || !Rd(0xD7A244, o.minf)) return false;
    if (o.modsOn) {
        uint32_t st = 0;
        if (!Rd(kSettings, st) || !st || !Rd(st + 0xA0, o.setA0) || !Rd(st + 0x94, o.set94)) return false;
        uint32_t x;
        if (!Rd(u + 0x3F0, x)) return false;
    }
    bool needCls = r.hull_segment != -1, anyPart = false;   // than: chi can khi has6 && +0Ch < 0 (chua biet has6 -> doi hoi san)
    for (int i = 0; i < np; ++i) {
        if (parts[i].part == -1) continue;
        anyPart = true;
        needCls |= parts[i].kind == 4;
    }
    if (needCls && (!Rd(u + 0x354, o.cls) || !o.cls)) {
        if (r.hull_segment != -1 && !anyPart) o.cls = 0;     // than co the khong can giap thay the: kiem lai luc chay
        else return false;
    }
    if (o.cls) { uint32_t cvt = 0; if (!Rd(o.cls, cvt) || !cvt || !Rd(cvt + 0x24, o.fnAlt) || !o.fnAlt) return false; }
    if (r.shot && (r.hull_segment != -1 || anyPart)) {
        uint32_t svt = 0, f58 = 0, f108 = 0;
        if (!Rd(r.shot, svt) || !svt || !Rd(svt + 0x58, f58) || !f58 || !Rd(svt + 0x108, f108) || !f108) return false;
    }
    return true;
}

// HitContext nhu 0x470510 / 0x4705C0 doc (shot->vt[58h], vt[108h]()+ACh -> ProductForUnit(1, chu))
dmg::HitContext ReadCtx(const Legacy32_HitRecord& r, const RPtrs& o) {
    dmg::HitContext c; c.weapon_scale = g_one; c.owner_mod_dmg = g_one;
    if (!r.shot) return c;
    uint32_t svt = 0, f58 = 0, f108 = 0;
    Rd(r.shot, svt); Rd(svt + 0x58, f58); Rd(svt + 0x108, f108);
    void* shot = reinterpret_cast<void*>(uintptr_t(r.shot));
    c.weapon_scale = x32::fn_cast<VFloat>(uintptr_t(f58))(shot);
    const uintptr_t ow = reinterpret_cast<uintptr_t>(x32::fn_cast<VPtr>(uintptr_t(f108))(shot));
    uint32_t own = 0;
    if (ow && Rd(ow + 0xAC, own) && own && o.modsOn && o.set94) c.owner_mod_dmg = x32::fn_cast<Product>(kProduct)(1, own);
    return c;
}
// ProductForUnit(2, has20 ? [unit+3F0h] : unit) khi bat bo dieu chinh, khong thi [D7A24C] (0x87781F / 0x877935)
float ArmourMod(void* unit, const RPtrs& o) {
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    const bool has20 = x32::fn_cast<VBool>(uintptr_t(o.fnKind))(unit, 0x20);
    if (!(o.modsOn && o.setA0)) return g_one;
    uint32_t x = uint32_t(u);
    if (has20) Rd(u + 0x3F0, x);
    return x32::fn_cast<Product>(kProduct)(2, x);
}

// ---- luot than / bo phan: CUNG chuoi goi exe (0x8777DD.. / 0x8778D8..); ReplaceEntry va Plan64 dung chung
void GatherHull(void* unit, const Legacy32_HitRecord& r, RPtrs& o, float& scaled, dmg::HitContext& c) {
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    float armour;
    if (x32::fn_cast<VBool>(uintptr_t(o.fnKind))(unit, 6) && 0.0f > r.pos[1]) {
        if (!o.fnAlt) {                                  // ReplaceCheck cho qua vi chua biet has6: doc lai
            uint32_t cls = 0, cvt = 0;
            Rd(u + 0x354, cls); if (cls) Rd(cls, cvt); if (cvt) Rd(cvt + 0x24, o.fnAlt);
            o.cls = cls;
        }
        armour = x32::fn_cast<VFloat>(uintptr_t(o.fnAlt))(reinterpret_cast<void*>(uintptr_t(o.cls)));
    } else Rd(u + 0x368, armour);
    scaled = ArmourMod(unit, o) * armour;
    c = ReadCtx(r, o);
}
struct PartInput { float scaled, ws, om; };   // what the game's getters answer for one part
void GatherPart(void* unit, const Legacy32_HitRecord& r, const Legacy32_PartHit& e, const RPtrs& o, PartInput& p) {
    p = PartInput{};
    if (e.part == -1) return;
    float armour;
    if (e.kind == 4) armour = x32::fn_cast<VFloat>(uintptr_t(o.fnAlt))(reinterpret_cast<void*>(uintptr_t(o.cls)));
    else Rd(reinterpret_cast<uintptr_t>(unit) + 0x368, armour);
    p.scaled = ArmourMod(unit, o) * armour;
    const dmg::HitContext c = ReadCtx(r, o);   // asked again for every part, as the game does
    p.ws = c.weapon_scale; p.om = c.owner_mod_dmg;
}
// the part that takes most; index -1 = none
int WorstPart(const Legacy32_HitRecord& r, const Legacy32_PartHit* parts, const PartInput* in, int n, float least, float& best) {
    int at = -1; best = least;
    for (int i = 0; i < n; ++i) {
        if (parts[i].part == -1) continue;
        dmg::HitContext c; c.weapon_scale = in[i].ws; c.owner_mod_dmg = in[i].om;
        const float v = dmg::part_damage(r, parts[i], in[i].scaled, c);
        if (v > best) { best = v; at = i; }
    }
    return at;
}

// 1 = da xu ly (AL = 1), 0 = chay ban goc
int __cdecl ReplaceEntry(void* unit, uint32_t recp) {
    ++g_r.calls;
    if (!g_mainTid) g_mainTid = GetCurrentThreadId();
    if (GetCurrentThreadId() != g_mainTid) ++g_r.other_thread;   // van chay: ham thuan + vcall nhu exe, chi dem
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    auto* rec = reinterpret_cast<Legacy32_HitRecord*>(uintptr_t(recp));
    Legacy32_HitRecord r;
    Legacy32_PartHit parts[kMaxParts];
    if (!SafeCopy(&r, rec, sizeof r)) { ++g_r.fallback; return 0; }
    int np = r.part_count > 0 ? r.part_count : 0;
    if (np > int(kMaxParts) || (np && !SafeCopy(parts, reinterpret_cast<const void*>(uintptr_t(r.parts)), size_t(np) * sizeof(Legacy32_PartHit)))) {
        ++g_r.fallback; return 0;
    }
    RPtrs o;
    if (!ReplaceCheck(u, r, parts, np, o)) { ++g_r.fallback; return 0; }
    ++g_r.done;
    const AddDmg add = x32::fn_cast<AddDmg>(uintptr_t(o.fnAdd));
    // ---- luot than (0x8777DD..0x8778D6)
    if (r.hull_segment != -1) {
        float scaled; dmg::HitContext c;
        GatherHull(unit, r, o, scaled, c);
        const float hull = dmg::hull_damage(r, scaled, c);
        if (hull > 0.0f) { rec->applied = hull; add(unit, hull); ++g_r.adds; }
    }
    // ---- luot bo phan (0x8778D8..0x877A37): doc lai ban ghi sau AddDamage than (exe doc [ebx+3Ch]/[ebx+40h] truc tiep)
    if (!SafeCopy(&r, rec, sizeof r)) { ++g_r.part_fault; return 1; }
    np = r.part_count > 0 ? r.part_count : 0;
    if (np > int(kMaxParts) || (np && !SafeCopy(parts, reinterpret_cast<const void*>(uintptr_t(r.parts)), size_t(np) * sizeof(Legacy32_PartHit)))) {
        ++g_r.part_fault; return 1;
    }
    PartInput pp[kMaxParts];
    for (int i = 0; i < np; ++i) GatherPart(unit, r, parts[i], o, pp[i]);   // getter moi bo phan, dung thu tu exe
    float best;
    const int idx = WorstPart(r, parts, pp, np, o.minf, best);
    if (idx > -1 && best > 0.0f) { rec->applied = best; add(unit, best); ++g_r.adds; }
    const DWORD now = GetTickCount();
    if (now - g_rLast >= g_logMs) { g_rLast = now; LogReplace(); }
    return 1;
}

}  // namespace

void GuestHit(x32::Cpu& c);   // register_dmgq.inc
void Install() {
    g_replace = IniInt("dmgq", "replace", 0) != 0;
    if (!g_replace) return;
    g_logMs = DWORD(IniInt("dmgq", "log_s", 10)) * 1000;
    Rd(kOne, g_one);
    g_hookOk = HookFn("collide dmgq handler", kHandle, kOrigHandle, 8, &GuestHit);
    CompRegister("dmgq", "replace", &Comp);
    AddFlush(&FlushReplace);
    Log("dmgq: damage of a hit in C++: %s", g_hookOk ? "on" : "not installed, the game's function runs");
}

}  // namespace ultra::dmgq

#include "../../register_dmgq.inc"
