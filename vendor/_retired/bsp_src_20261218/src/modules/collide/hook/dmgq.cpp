// DMGQ B6 S1 (08/12, collide-cpp): shadow hang doi trung hoan + handler trung cua unit, so voi C++ (dmg_core) ngay trong
// game. Chi doc + goi lai cac getter ma ban goc cung goi; KHONG doi gia tri nao cua game. CHUA THU trong game.
//   bsp_ultra.ini [dmgq] enabled=1 capture=4000 file=dmgq.bin log_s=10
//     capture : so lan goi handler toi da ghi ra file (0 = khong ghi, chi dem + log)
// Hook (byte goc kiem bang MOD\migrate\physics\tools\exe.py dis, HookJmp tu kiem lai):
//   0x926700 (7) cmp dword [F899C8h],0   -> DrainBegin: chup danh sach node (head [F899C4h], lui theo node+4h) + cong
//                                          +5Eh/+5Fh cua subject -> du doan thu tu bang dmg::HitQueue (LIFO)
//   0x926750 (5) call 0x9239A0          -> OnDispatch(node+8h): so voi du doan (dung / cong doi giua chung / ngoai danh sach)
//   0x9267BB (7) mov byte [E18684h],0  -> DrainEnd: con lai chua dispatch, log dinh ky
//   0x8777D0 (8) sub esp,14h; push ebx; mov ebx,[esp+1Ch]  -> HandlePre / goc / HandlePost:
//          Pre chep ban ghi 54h + mang PartHit, doc giap [unit+368h], goi vt[5Ch](6), vt[5Ch](20h), [unit+354h]->vt[24h]
//          (chi khi ban goc cung can), ProductForUnit 0x8E6430(2,..)/(1,chu), shot->vt[58h]/vt[108h] -> dmg::handle_hit;
//          Post so rec+48h (gia tri AddDamage cuoi) + AL voi du doan.
// REPLACE (09/12, CHUA THU trong game): [dmgq] replace=1 -> 0x8777D0 chay bang C++ (ReplaceEntry): cung thu tu nhu exe
//   (luot than: vt[5Ch](6), giap / [unit+354h]->vt[24h], vt[5Ch](20h), 0x8E6430(2,..), dmg::hull_damage voi shot->vt[58h] /
//   vt[108h] -> neu > 0: rec+48h = gia tri, unit->vt[1ACh](gia tri) [AddDamage]; luot bo phan doc lai SAU AddDamage than,
//   giu lon nhat (> strict), > 0 -> rec+48h + AddDamage; tra AL = 1). Fallback: moi con tro / vtable / ban ghi duoc doc thu
//   (SEH) TRUOC khi goi bat cu gi; loi -> nhay vao ban goc (Trampoline), game chay y nhu exe. replace=1 khong can enabled=1
//   (enabled=1 them shadow hang doi; so sanh handler tat khi replace vi exe khong chay). Log "dmgq replace: ..." moi log_s.
// Main thread (0x926700 o hang 6 / 14 cua fan-out). x87 rong o ca 4 cho. File nay gop dmg_core.cpp (DMG_NO_CAPI) -> mot TU.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#define DMG_NO_CAPI
#include "ultra.h"
#include "dmgq_cap.h"
#include "../damage/dmg_core.cpp"
#include "lg_client.h"   // DMGQ64 (logic64\adapter32)
#include "lg_dmgq64.h"   // DMGQ64 op 0x370/0x371 (collide\include)
#include <unordered_map>
#include <cstdio>
#include <cstring>
#include <vector>

namespace ultra::dmgq {
namespace {
static_assert(sizeof(void*) == 4, "exe structs exist only in the 32-bit DLL");

constexpr uintptr_t kDrainBegin = ::game::exe::fn::other::BSP_DeferredEntityEventQueue_Drain, kDispatchSite = 0x926750, kDrainEnd = 0x9267BB, kHandle = ::game::exe::fn::unitInstance::applyHitRecord;
const uint8_t kOrigDrainBegin[7] = {0x83, 0x3D, 0xC8, 0x99, 0xF8, 0x00, 0x00};
const uint8_t kOrigDispatch[5] = {0xE8, 0x4B, 0xD2, 0xFF, 0xFF};
const uint8_t kOrigDrainEnd[7] = {0xC6, 0x05, 0x84, 0x86, 0xE1, 0x00, 0x00};
const uint8_t kOrigHandle[8] = {0x83, 0xEC, 0x14, 0x53, 0x8B, 0x5C, 0x24, 0x1C};
constexpr uintptr_t kQueueHead = ::game::exe::var::data::queueHead, kQueueCount = ::game::exe::var::data::data_F899C8;
constexpr uintptr_t kModsOn = ::game::exe::var::modifiersOn, kSettings = ::game::exe::var::modifiers, kOne = ::game::exe::var::rdata::rdata_D7A24C, kProduct = ::game::exe::fn::sea::modifierProduct;
constexpr size_t kMaxNodes = 4096, kMaxParts = 64, kMaxDepth = 8;

uintptr_t g_fnDispatch = ::game::exe::fn::other::BSP_Entity_DispatchQueuedHit;
uintptr_t g_backDrainBegin = kDrainBegin + 7, g_backDispatch = kDispatchSite + 5, g_backDrainEnd = kDrainEnd + 7,
          g_backHandle = kHandle + 8;

using VBool = bool(__thiscall*)(void*, int);
using VFloat = float(__thiscall*)(void*);
using VPtr = void*(__thiscall*)(void*);
using Product = float(__stdcall*)(int, uint32_t);

bool SafeCopy(void* dst, const void* src, size_t n) {
    __try { memcpy(dst, src, n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
template <class T> bool Rd(uintptr_t a, T& v) { return SafeCopy(&v, reinterpret_cast<const void*>(a), sizeof v); }
bool SameBits(float a, float b) { uint32_t x, y; memcpy(&x, &a, 4); memcpy(&y, &b, 4); return x == y; }

// ---- hang doi
struct Snap { uint32_t node; bool gate; };
std::vector<Snap> g_snap;                     // thu tu exe se lay (head+4, lui theo +4)
std::vector<uint32_t> g_pred;                 // du doan dispatch tu dmg::HitQueue
size_t g_cursor;
bool g_inDrain;
DWORD g_mainTid;
struct QStats { long drains, nodes, dispatch, ok, gate_changed, flip_on, outside, missed, truncated, faults, other_thread; } g_q;

// ---- handler
struct Pending { uintptr_t rec; Legacy32_DmgqHit h; Legacy32_PartHit parts[kMaxParts]; float expect; bool cmp; };
Pending g_stack[kMaxDepth];
long g_depth;
struct HStats { long calls, in_drain, compared, match, mismatch, al_not1, faults, deep, logged; } g_h;
FILE* g_file;
long g_capture, g_written;
float g_one = 1.0f;
DWORD g_lastLog, g_logMs = 10000;

void Plan64();   // DMGQ64: mot plan moi lan xa (dinh nghia sau ReplaceCheck)

void DrainBegin() {
    const DWORD tid = GetCurrentThreadId();
    if (!g_mainTid) g_mainTid = tid;
    if (tid != g_mainTid) { ++g_q.other_thread; return; }
    g_inDrain = true; ++g_q.drains;
    g_snap.clear(); g_pred.clear(); g_cursor = 0;
    uint32_t head = 0, count = 0;
    if (!Rd(kQueueHead, head) || !Rd(kQueueCount, count)) { ++g_q.faults; return; }
    if (!count || !head) return;
    // exe: esi = [head+4] -> xu ly -> go node -> lap lai [head+4]  => thu tu = lui theo node+4h
    uint32_t n = 0;
    if (!Rd(head + 4, n)) { ++g_q.faults; return; }
    while (n && n != head) {
        if (g_snap.size() >= kMaxNodes) { ++g_q.truncated; break; }
        uint32_t ent = 0; uint8_t b5e = 1, b5f = 1;
        if (!Rd(n + 8, ent)) { ++g_q.faults; break; }
        if (ent && (!Rd(ent + 0x5E, b5e) || !Rd(ent + 0x5F, b5f))) ++g_q.faults;
        g_snap.push_back({n, ent != 0 && !b5e && !b5f});
        if (!Rd(n + 4, n)) { ++g_q.faults; break; }
    }
    g_q.nodes += long(g_snap.size());
    // Du doan bang lop C++: day theo thu tu cu -> moi (back = moi nhat = head+4), xa LIFO voi cong da chup
    dmg::HitQueue q;
    for (size_t i = g_snap.size(); i-- > 0;) {
        dmg::QueuedHit qh{};
        qh.rec.entity = g_snap[i].gate ? 1u : 0u;     // entity != 0 la dieu kien 1 cua cong; cong that o gate()
        qh.rec.unk44 = g_snap[i].node;                // mang node theo (truong chua dung)
        q.push(qh);
    }
    q.drain([](uint32_t) { return true; }, [](const dmg::QueuedHit& qh) { g_pred.push_back(qh.rec.unk44); });
    Plan64();
}

void OnDispatch(uint32_t rec) {
    if (!g_inDrain || GetCurrentThreadId() != g_mainTid) return;
    ++g_q.dispatch;
    const uint32_t node = rec - 8;
    for (size_t k = g_cursor; k < g_pred.size(); ++k) {
        if (g_pred[k] != node) continue;
        g_q.gate_changed += long(k - g_cursor);     // du doan dispatch nhung exe bo qua (cong doi do dispatch truoc)
        ++g_q.ok;
        g_cursor = k + 1;
        return;
    }
    for (const Snap& s : g_snap)
        if (s.node == node) { ++g_q.flip_on; return; }   // co trong danh sach nhung luc chup cong dong
    ++g_q.outside;                                       // node moi (day lai trong luc xa: re-entrancy cua exe)
}

void LogNow() {
    Log("dmgq: xa %ld lan, %ld node, dispatch %ld (dung thu tu %ld, cong doi %ld, cong mo %ld, ngoai ds %ld, thieu %ld), "
        "cat %ld, loi doc %ld, thread khac %ld",
        g_q.drains, g_q.nodes, g_q.dispatch, g_q.ok, g_q.gate_changed, g_q.flip_on, g_q.outside, g_q.missed, g_q.truncated,
        g_q.faults, g_q.other_thread);
    Log("dmgq: handler %ld (trong xa %ld), so %ld: khop %ld, LECH %ld, AL!=1 %ld, loi doc %ld, sau %ld; ghi %ld",
        g_h.calls, g_h.in_drain, g_h.compared, g_h.match, g_h.mismatch, g_h.al_not1, g_h.faults, g_h.deep, g_written);
    if (g_file) fflush(g_file);
}

void DrainEnd() {
    if (GetCurrentThreadId() != g_mainTid) return;
    if (g_inDrain) g_q.missed += long(g_pred.size() - g_cursor);
    g_inDrain = false;
    const DWORD now = GetTickCount();
    if (now - g_lastLog >= g_logMs) { g_lastLog = now; LogNow(); }
}

void HandlePre(void* unit, uint32_t recp) {
    ++g_h.calls;
    if (g_depth >= long(kMaxDepth)) { ++g_h.deep; ++g_depth; return; }
    Pending& p = g_stack[g_depth++];
    memset(&p.h, 0, sizeof p.h);
    p.rec = recp; p.cmp = false;
    Legacy32_DmgqHit& h = p.h;
    h.seq = uint32_t(g_h.calls);
    h.unit = uint32_t(reinterpret_cast<uintptr_t>(unit));
    if (g_inDrain) { h.flags |= DQ_IN_DRAIN; ++g_h.in_drain; }
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    bool ok = SafeCopy(&h.rec, reinterpret_cast<const void*>(recp), sizeof h.rec);
    int32_t np = ok ? h.rec.part_count : 0;
    if (np < 0) np = 0;
    if (np > int32_t(kMaxParts)) { np = int32_t(kMaxParts); h.flags |= DQ_PARTS_CUT; }
    if (ok && np && !SafeCopy(p.parts, reinterpret_cast<const void*>(uintptr_t(h.rec.parts)), size_t(np) * sizeof(Legacy32_PartHit))) ok = false;
    h.nparts_saved = uint32_t(np);
    h.pre_applied = h.rec.applied;
    uint32_t vt = 0, settings = 0; uint8_t modsOn = 0; uint32_t setA0 = 0, set94 = 0;
    ok = ok && Rd(u, vt) && Rd(u + 0x368, h.armour) && Rd(kModsOn, modsOn) && Rd(kSettings, settings) && settings &&
         Rd(settings + 0xA0, setA0) && Rd(settings + 0x94, set94);
    if (!ok) { h.flags |= DQ_READ_FAULT; ++g_h.faults; return; }
    uint32_t fnKind = 0;
    if (!Rd(vt + 0x5C, fnKind) || !fnKind) { h.flags |= DQ_READ_FAULT; ++g_h.faults; return; }
    const VBool kindOf = reinterpret_cast<VBool>(uintptr_t(fnKind));
    const Product product = reinterpret_cast<Product>(kProduct);
    // giap thay the: ban goc goi [unit+354h]->vt[24h] o luot than (has6 && +0Ch < 0) va bo phan kind 4 (part != -1)
    const bool has6 = h.rec.hull_segment != -1 ? kindOf(unit, 6) : false;
    bool needAlt = h.rec.hull_segment != -1 && has6 && h.rec.pos[1] < 0.0f, anyPart = false;
    for (int32_t i = 0; i < np; ++i) {
        needAlt |= p.parts[i].part != -1 && p.parts[i].kind == 4;
        anyPart |= p.parts[i].part != -1;
    }
    // ban goc khong goi getter nao (shot, 20h, 0x8E6430) khi khong co luot than lan bo phan -> minh cung khong
    if (h.rec.hull_segment == -1 && !anyPart) {
        h.cpp_best_idx = -1; p.expect = h.rec.applied; p.cmp = !(h.flags & DQ_PARTS_CUT);
        return;
    }
    if (has6) h.flags |= DQ_HAS_ALT;
    if (needAlt) {
        uint32_t cls = 0, cvt = 0, fnAlt = 0;
        if (!Rd(u + 0x354, cls) || !cls || !Rd(cls, cvt) || !Rd(cvt + 0x24, fnAlt) || !fnAlt) {
            h.flags |= DQ_READ_FAULT; ++g_h.faults; return;
        }
        h.alt_armour = reinterpret_cast<VFloat>(uintptr_t(fnAlt))(reinterpret_cast<void*>(uintptr_t(cls)));
        h.flags |= DQ_ALT_READ;
    }
    // he so giap: ProductForUnit(2, has20 ? [unit+3F0h] : unit) khi bat bo dieu chinh, khong thi [D7A24C]
    const bool has20 = kindOf(unit, 0x20);
    if (has20) h.flags |= DQ_HAS20;
    h.armour_mod = g_one;
    if (modsOn && setA0) {
        h.flags |= DQ_ARMOUR_MODS;
        uint32_t x = uint32_t(u);
        if (has20 && !Rd(u + 0x3F0, x)) { h.flags |= DQ_READ_FAULT; ++g_h.faults; return; }
        h.armour_mod = product(2, x);
    }
    // shot: vt[58h]() he so vu khi; vt[108h]()+ACh chu -> ProductForUnit(1, chu)
    h.weapon_scale = g_one; h.owner_mod = g_one;
    if (h.rec.shot) {
        uint32_t svt = 0, f58 = 0, f108 = 0;
        if (!Rd(h.rec.shot, svt) || !Rd(svt + 0x58, f58) || !Rd(svt + 0x108, f108) || !f58 || !f108) {
            h.flags |= DQ_READ_FAULT; ++g_h.faults; return;
        }
        void* shot = reinterpret_cast<void*>(uintptr_t(h.rec.shot));
        h.weapon_scale = reinterpret_cast<VFloat>(uintptr_t(f58))(shot);
        const uintptr_t o = reinterpret_cast<uintptr_t>(reinterpret_cast<VPtr>(uintptr_t(f108))(shot));
        uint32_t own = 0;
        if (o && Rd(o + 0xAC, own) && own) {
            h.flags |= DQ_OWNER;
            if (modsOn && set94) { h.flags |= DQ_DMG_MODS; h.owner_mod = product(1, own); }
        }
    }
    dmg::UnitArmour ua; ua.armour = h.armour; ua.alt_armour = h.alt_armour; ua.has_alt = has6; ua.armour_mod = h.armour_mod;
    dmg::HitContext hc; hc.weapon_scale = h.weapon_scale; hc.owner_mod_dmg = h.owner_mod;
    Legacy32_HitRecord r = h.rec;
    const dmg::HandleResult o = dmg::handle_hit(r, np ? p.parts : nullptr, ua, hc);
    h.cpp_hull = o.hull; h.cpp_best = o.best; h.cpp_calls = o.add_damage_calls; h.cpp_best_idx = o.best_part;
    p.expect = r.applied;          // rec+48h sau: gia tri AddDamage cuoi, hoac giu nguyen
    p.cmp = !(h.flags & DQ_PARTS_CUT);
}

void HandlePost(uint32_t eax) {
    --g_depth;
    if (g_depth >= long(kMaxDepth) || g_depth < 0) { if (g_depth < 0) g_depth = 0; return; }
    Pending& p = g_stack[g_depth];
    Legacy32_DmgqHit& h = p.h;
    if ((eax & 0xFF) == 1) h.flags |= DQ_EXE_AL; else ++g_h.al_not1;
    if (!(h.flags & DQ_READ_FAULT)) {
        if (!Rd(p.rec + 0x48, h.exe_applied)) { h.flags |= DQ_READ_FAULT; ++g_h.faults; }
        else if (p.cmp) {
            ++g_h.compared;
            if (SameBits(h.exe_applied, p.expect)) ++g_h.match;
            else {
                ++g_h.mismatch; h.flags |= DQ_MISMATCH;
                if (g_h.logged++ < 12)
                    Log("dmgq: LECH #%u unit %08X seg %d parts %u: exe +48 %.9g, C++ %.9g (than %.9g, bo phan %.9g idx %d, %d lan) "
                        "giap %.9g alt %.9g mod %.9g s %.9g chu %.9g flags %X",
                        h.seq, h.unit, h.rec.hull_segment, h.nparts_saved, h.exe_applied, p.expect, h.cpp_hull, h.cpp_best,
                        h.cpp_best_idx, h.cpp_calls, h.armour, h.alt_armour, h.armour_mod, h.weapon_scale, h.owner_mod, h.flags);
            }
        }
    }
    if (g_file && g_written < g_capture) {
        fwrite(&h, sizeof h, 1, g_file);
        if (h.nparts_saved) fwrite(p.parts, sizeof(Legacy32_PartHit), h.nparts_saved, g_file);
        if (++g_written == g_capture) { fflush(g_file); Log("dmgq: du %ld ban ghi", g_written); }
    }
}

__declspec(naked) void ThunkDrainBegin() {
    __asm {
        pushad
        pushfd
        call DrainBegin
        popfd
        popad
        cmp dword ptr ds:[0F899C8h], 0
        jmp dword ptr [g_backDrainBegin]
    }
}
__declspec(naked) void ThunkDispatch() {
    __asm {
        pushad
        pushfd
        push eax
        call OnDispatch
        add esp, 4
        popfd
        popad
        call dword ptr [g_fnDispatch]
        jmp dword ptr [g_backDispatch]
    }
}
__declspec(naked) void ThunkDrainEnd() {
    __asm {
        pushad
        pushfd
        call DrainEnd
        popfd
        popad
        mov byte ptr ds:[0E18684h], 0
        jmp dword ptr [g_backDrainEnd]
    }
}
__declspec(naked) void Trampoline() {      // 3 lenh goc bi de, roi ve 0x8777D8
    __asm {
        sub esp, 14h
        push ebx
        mov ebx, dword ptr [esp + 1Ch]
        jmp dword ptr [g_backHandle]
    }
}
__declspec(naked) void ThunkHandle() {     // ecx = unit, [esp+4] = rec; thiscall, ret 4
    __asm {
        pushad
        pushfd
        push dword ptr [esp + 28h]
        push ecx
        call HandlePre
        add esp, 8
        popfd
        popad
        push dword ptr [esp + 4]
        call Trampoline
        pushad
        pushfd
        push eax
        call HandlePost
        add esp, 4
        popfd
        popad
        ret 4
    }
}
// ---------------------------------------------------------------- REPLACE
bool g_replace;
long g_forceFallback;                         // selftest: >0 -> lan goi ke tiep bo sang ban goc
struct RStats { long calls, done, fallback, adds, part_fault, other_thread; } g_r;
DWORD g_rLast;
using AddDmg = void(__thiscall*)(void*, float);

void LogReplace() {
    Log("dmgq replace: goi %ld, C++ %ld, ban goc (fallback) %ld, AddDamage %ld, loi doc luot bo phan %ld, thread khac %ld",
        g_r.calls, g_r.done, g_r.fallback, g_r.adds, g_r.part_fault, g_r.other_thread);
}
void LogR64();
void FlushReplace() { if (g_replace) { LogReplace(); LogR64(); } }

// COMP dmgq (MOD\native\COMP_LINE.md): chi doc bo dem, khong goi exe / khoa / cap phat
bool g_hookOk, g_shadowOn;
void Comp(CompStats& s) {
    const long long qbad = g_shadowOn ? (long long)g_q.outside + g_q.missed + g_q.faults : 0;
    if (g_replace) {
        s.mode = g_hookOk ? "replace" : "off";
        s.calls = g_r.done; s.fallback = g_r.fallback; s.bad = (long long)g_r.part_fault + qbad;
    } else {
        s.mode = g_hookOk ? "shadow" : "off";
        s.calls = g_h.compared; s.fallback = 0;
        s.bad = (long long)g_h.mismatch + g_h.al_not1 + g_h.faults + qbad;
    }
}

// Doc + kiem moi thu ban goc co the cham (khong goi ham nao). false -> fallback.
struct RPtrs { uint32_t vt, fnKind, fnAdd, fnAlt, cls; uint8_t modsOn; uint32_t setA0, set94; float minf; };
bool ReplaceCheck(uintptr_t u, const Legacy32_HitRecord& r, const Legacy32_PartHit* parts, int np, RPtrs& o) {
    o = {};
    if (!Rd(u, o.vt) || !o.vt || !Rd(o.vt + 0x5C, o.fnKind) || !o.fnKind || !Rd(o.vt + 0x1AC, o.fnAdd) || !o.fnAdd) return false;
    float arm;
    if (!Rd(u + 0x368, arm) || !Rd(kModsOn, o.modsOn) || !Rd(::game::exe::var::rdata::rdata_D7A244, o.minf)) return false;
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
    c.weapon_scale = reinterpret_cast<VFloat>(uintptr_t(f58))(shot);
    const uintptr_t ow = reinterpret_cast<uintptr_t>(reinterpret_cast<VPtr>(uintptr_t(f108))(shot));
    uint32_t own = 0;
    if (ow && Rd(ow + 0xAC, own) && own && o.modsOn && o.set94) c.owner_mod_dmg = reinterpret_cast<Product>(kProduct)(1, own);
    return c;
}
// ProductForUnit(2, has20 ? [unit+3F0h] : unit) khi bat bo dieu chinh, khong thi [D7A24C] (0x87781F / 0x877935)
float ArmourMod(void* unit, const RPtrs& o) {
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    const bool has20 = reinterpret_cast<VBool>(uintptr_t(o.fnKind))(unit, 0x20);
    if (!(o.modsOn && o.setA0)) return g_one;
    uint32_t x = uint32_t(u);
    if (has20) Rd(u + 0x3F0, x);
    return reinterpret_cast<Product>(kProduct)(2, x);
}

// ---- luot than / bo phan: CUNG chuoi goi exe (0x8777DD.. / 0x8778D8..); ReplaceEntry va Plan64 dung chung
void GatherHull(void* unit, const Legacy32_HitRecord& r, RPtrs& o, float& scaled, dmg::HitContext& c) {
    const uintptr_t u = reinterpret_cast<uintptr_t>(unit);
    float armour;
    if (reinterpret_cast<VBool>(uintptr_t(o.fnKind))(unit, 6) && 0.0f > r.pos[1]) {
        if (!o.fnAlt) {                                  // ReplaceCheck cho qua vi chua biet has6: doc lai
            uint32_t cls = 0, cvt = 0;
            Rd(u + 0x354, cls); if (cls) Rd(cls, cvt); if (cvt) Rd(cvt + 0x24, o.fnAlt);
            o.cls = cls;
        }
        armour = reinterpret_cast<VFloat>(uintptr_t(o.fnAlt))(reinterpret_cast<void*>(uintptr_t(o.cls)));
    } else Rd(u + 0x368, armour);
    scaled = ArmourMod(unit, o) * armour;
    c = ReadCtx(r, o);
}
void GatherPart(void* unit, const Legacy32_HitRecord& r, const Legacy32_PartHit& e, const RPtrs& o, lg::DmgqPart& p) {
    p = lg::DmgqPart{e.kind, e.part, e.distance, 0.0f, 0.0f, 0.0f, {0, 0}};
    if (e.part == -1) return;
    float armour;
    if (e.kind == 4) armour = reinterpret_cast<VFloat>(uintptr_t(o.fnAlt))(reinterpret_cast<void*>(uintptr_t(o.cls)));
    else Rd(reinterpret_cast<uintptr_t>(unit) + 0x368, armour);
    p.scaled = ArmourMod(unit, o) * armour;
    const dmg::HitContext c = ReadCtx(r, o);   // 0x4705C0 goi shot->vt[58h]/vt[108h] moi bo phan
    p.ws = c.weapon_scale; p.om = c.owner_mod_dmg;
}

// ---- DMGQ64 ([dmgq64] enabled=1, can [dmgq] replace=1): toan bo phep tinh sat thuong o worker 64-bit (include\lg_dmgq64.h)
bool g_r64, g_clOk;
lg::Client g_cl;
uint32_t g_tick64, g_seq64;
double g_budgetPlan = 3000.0, g_budgetOne = 2000.0;
long g_maxPlan = 2048;
std::vector<uint8_t> g_buf64;
std::vector<lg::DmgqItem> g_pItems;
std::vector<lg::DmgqPart> g_pParts;
std::vector<lg::DmgqRes> g_pRes;
std::unordered_map<uint32_t, uint32_t> g_pIdx;   // rec -> item cua plan dang giu
struct S64 { long plans, planItems, planFail, planSkip, hitPlan, ones, oneFail, local, otherThread, bad, badLogged, faultsPlan; } g_s;
DWORD g_s64Last;

void LogR64() {
    if (!g_r64) return;
    Log("dmgq64: plan %ld (%ld muc, hong %ld, bo %ld, loi doc %ld); luot tinh o 64-bit %ld (theo plan %ld, 1 muc %ld), "
        "cuc bo (fallback) %ld (1 muc hong %ld, thread khac %ld), LECH 32/64 %ld; kenh: launches %u timeouts %u busy %u ring day %u "
        "tick hong %u, cho tb %.1f us max %.1f us",
        g_s.plans, g_s.planItems, g_s.planFail, g_s.planSkip, g_s.faultsPlan, g_s.hitPlan + g_s.ones, g_s.hitPlan, g_s.ones, g_s.local,
        g_s.oneFail, g_s.otherThread, g_s.bad, g_cl.launches, g_cl.timeouts, g_cl.busy, g_cl.ringFull, g_cl.badTicks,
        g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs);
}
void Comp64(CompStats& s) {   // chi doc bo dem
    s.mode = "remote64";
    s.calls = (long long)g_s.hitPlan + g_s.ones;
    s.fallback = g_s.local;
    s.bad = (long long)g_s.bad + g_cl.badTicks;
}

// mot chuyen: hdr + items + parts -> res (cung thu tu); false = worker khong tra loi kip / hong
bool Trip64(const lg::DmgqItem* it, uint32_t n, const lg::DmgqPart* parts, uint32_t np, lg::DmgqRes* res, double budget) {
    if (!g_clOk) return false;
    if (!g_cl.Healthy()) { g_cl.Recover(); return false; }
    const lg::DmgqPlanHdr h{lg::kDmgqPlanMagic, ++g_seq64, n, np};
    g_buf64.resize(sizeof h + size_t(n) * sizeof(lg::DmgqItem) + size_t(np) * sizeof(lg::DmgqPart));
    memcpy(g_buf64.data(), &h, sizeof h);
    memcpy(g_buf64.data() + sizeof h, it, size_t(n) * sizeof(lg::DmgqItem));
    if (np) memcpy(g_buf64.data() + sizeof h + size_t(n) * sizeof(lg::DmgqItem), parts, size_t(np) * sizeof(lg::DmgqPart));
    g_cl.Drain([](const lg::LgRec*) {});   // tra loi muon cua chuyen da qua han: bo
    const uint32_t t = ++g_tick64;
    bool ok = g_cl.BeginTick(t, 0.0) && g_cl.Post(lg::OP_DMGQ_PLAN, g_buf64.data(), uint32_t(g_buf64.size()), 1) && g_cl.EndTick() &&
              g_cl.WaitDone(t, budget);
    if (!ok) return false;
    bool got = false;
    g_cl.Drain([&](const lg::LgRec* r) {
        if (r->op != lg::OP_DMGQ_RES || r->tick != t || r->count != 1) return;
        const uint64_t have = r->size - sizeof(lg::LgRec);
        const auto* rh = lg::Payload<lg::DmgqResHdr>(r);
        if (have < sizeof *rh || rh->magic != lg::kDmgqResMagic || rh->seq != h.seq || rh->bad || rh->nItems != n ||
            have < sizeof *rh + uint64_t(n) * sizeof(lg::DmgqRes))
            return;
        memcpy(res, rh + 1, size_t(n) * sizeof(lg::DmgqRes));
        got = true;
    });
    return got && g_cl.TickOk(t);
}

lg::DmgqItem MakeItem(uint32_t recp, const Legacy32_HitRecord& r, const RPtrs& o) {
    lg::DmgqItem it{};
    it.key = recp; it.hull_base = r.hull_base; it.part_base = r.part_base; it.radius = r.radius;
    it.ignore_falloff = r.ignore_falloff; it.minf = o.minf;
    return it;
}
bool SameHull(const lg::DmgqItem& a, const lg::DmgqItem& b) {
    return (a.flags & lg::DQI_HULL) && (b.flags & lg::DQI_HULL) && !memcmp(&a.hull_base, &b.hull_base, 4 * sizeof(float));
}
bool SameParts(const lg::DmgqItem& a, const lg::DmgqPart* pa, const lg::DmgqItem& b, const lg::DmgqPart* pb) {
    return (a.flags & lg::DQI_PARTS) && (b.flags & lg::DQI_PARTS) && a.nParts == b.nParts &&
           !memcmp(&a.part_base, &b.part_base, offsetof(lg::DmgqItem, partFirst) - offsetof(lg::DmgqItem, part_base)) &&
           (!a.nParts || !memcmp(pa, pb, size_t(a.nParts) * sizeof(lg::DmgqPart)));
}
const lg::DmgqItem* PlanItem(uint32_t recp, const lg::DmgqRes** res) {
    const auto f = g_pIdx.find(recp);
    if (f == g_pIdx.end()) return nullptr;
    *res = &g_pRes[f->second];
    return &g_pItems[f->second];
}
void Bad64(const char* what, uint32_t recp, float a64, float loc) {
    ++g_s.bad;
    if (g_s.badLogged++ < 12) Log("dmgq64: LECH %s rec %08X: 64-bit %.9g, cuc bo %.9g", what, recp, a64, loc);
}

// luot than: plan khop -> dap an 64-bit; khong -> 1 muc; khong duoc -> cuc bo. Luon so voi cuc bo (re: vai phep float)
float Hull64(uint32_t recp, const Legacy32_HitRecord& r, const RPtrs& o, float scaled, const dmg::HitContext& c) {
    const float loc = dmg::hull_damage(r, scaled, c);
    if (!g_r64) return loc;
    if (GetCurrentThreadId() != g_mainTid) { ++g_s.otherThread; ++g_s.local; return loc; }
    lg::DmgqItem q = MakeItem(recp, r, o);
    q.flags = lg::DQI_HULL; q.hull_scaled = scaled; q.hull_ws = c.weapon_scale; q.hull_om = c.owner_mod_dmg;
    const lg::DmgqRes* pr = nullptr;
    const lg::DmgqItem* pi = PlanItem(recp, &pr);
    float v;
    if (pi && SameHull(*pi, q) && (pr->flags & lg::DQR_HULL)) { v = pr->hull; ++g_s.hitPlan; }
    else {
        lg::DmgqRes one{};
        if (Trip64(&q, 1, nullptr, 0, &one, g_budgetOne) && (one.flags & lg::DQR_HULL)) { v = one.hull; ++g_s.ones; }
        else { ++g_s.oneFail; ++g_s.local; return loc; }
    }
    if (!SameBits(v, loc)) { Bad64("than", recp, v, loc); return loc; }
    return v;
}
void Parts64(uint32_t recp, const Legacy32_HitRecord& r, const RPtrs& o, const lg::DmgqPart* pp, int np, float& best, int& idx) {
    lg::DmgqItem q = MakeItem(recp, r, o);
    q.flags = lg::DQI_PARTS; q.partFirst = 0; q.nParts = uint32_t(np);
    const lg::DmgqRes loc = lg::DmgqCompute(q, pp);
    best = loc.best; idx = loc.idx;
    bool any = false;
    for (int i = 0; i < np; ++i) any |= pp[i].part != -1;
    if (!g_r64 || !any) return;                      // khong bo phan nao: khong co phep tinh
    if (GetCurrentThreadId() != g_mainTid) { ++g_s.otherThread; ++g_s.local; return; }
    const lg::DmgqRes* pr = nullptr;
    const lg::DmgqItem* pi = PlanItem(recp, &pr);
    lg::DmgqRes v;
    if (pi && SameParts(*pi, g_pParts.data() + pi->partFirst, q, pp) && (pr->flags & lg::DQR_PARTS)) { v = *pr; ++g_s.hitPlan; }
    else if (Trip64(&q, 1, pp, uint32_t(np), &v, g_budgetOne) && (v.flags & lg::DQR_PARTS)) ++g_s.ones;
    else { ++g_s.oneFail; ++g_s.local; return; }
    if (!SameBits(v.best, loc.best) || v.idx != loc.idx) { Bad64("bo phan", recp, v.best, loc.best); return; }
    best = v.best; idx = v.idx;
}

// DrainBegin: moi hit trong hang doi co handler 0x8777D0 (vt[ECh] cua entity) -> 1 muc (getter nhu handler), 1 chuyen
void Plan64() {
    if (!g_r64) return;
    g_pItems.clear(); g_pParts.clear(); g_pRes.clear(); g_pIdx.clear();
    if (g_snap.empty() || !g_clOk) return;
    Legacy32_PartHit parts[kMaxParts];
    for (const Snap& sn : g_snap) {
        if (!sn.gate) continue;
        if (long(g_pItems.size()) >= g_maxPlan) { ++g_s.planSkip; continue; }
        const uint32_t recp = sn.node + 8;
        Legacy32_HitRecord r;
        uint32_t vt = 0, fn = 0;
        if (!SafeCopy(&r, reinterpret_cast<const void*>(uintptr_t(recp)), sizeof r) || !r.entity || !Rd(r.entity, vt) || !vt ||
            !Rd(vt + 0xEC, fn)) { ++g_s.faultsPlan; continue; }
        if (fn != kHandle || g_pIdx.count(recp)) { ++g_s.planSkip; continue; }
        const int np = r.part_count > 0 ? r.part_count : 0;
        if (np > int(kMaxParts) || (np && !SafeCopy(parts, reinterpret_cast<const void*>(uintptr_t(r.parts)), size_t(np) * sizeof(Legacy32_PartHit)))) {
            ++g_s.faultsPlan; continue;
        }
        RPtrs o;
        void* unit = reinterpret_cast<void*>(uintptr_t(r.entity));
        if (!ReplaceCheck(r.entity, r, parts, np, o)) { ++g_s.planSkip; continue; }
        lg::DmgqItem it = MakeItem(recp, r, o);
        if (r.hull_segment != -1) {
            float scaled; dmg::HitContext c;
            GatherHull(unit, r, o, scaled, c);
            it.flags |= lg::DQI_HULL; it.hull_scaled = scaled; it.hull_ws = c.weapon_scale; it.hull_om = c.owner_mod_dmg;
        }
        it.flags |= lg::DQI_PARTS; it.partFirst = uint32_t(g_pParts.size()); it.nParts = uint32_t(np);
        for (int i = 0; i < np; ++i) { lg::DmgqPart p; GatherPart(unit, r, parts[i], o, p); g_pParts.push_back(p); }
        g_pIdx[recp] = uint32_t(g_pItems.size());
        g_pItems.push_back(it);
    }
    if (g_pItems.empty()) return;
    g_pRes.resize(g_pItems.size());
    if (!Trip64(g_pItems.data(), uint32_t(g_pItems.size()), g_pParts.data(), uint32_t(g_pParts.size()), g_pRes.data(), g_budgetPlan)) {
        ++g_s.planFail; g_pItems.clear(); g_pParts.clear(); g_pRes.clear(); g_pIdx.clear();
        return;
    }
    ++g_s.plans; g_s.planItems += long(g_pItems.size());
}
void __cdecl R64AtExit() { if (g_clOk) { g_cl.Stop(); g_clOk = false; } }

// 1 = da xu ly (AL = 1), 0 = chay ban goc
int __cdecl ReplaceEntry(void* unit, uint32_t recp) {
    ++g_r.calls;
    if (!g_mainTid) g_mainTid = GetCurrentThreadId();
    if (GetCurrentThreadId() != g_mainTid) ++g_r.other_thread;   // van chay: ham thuan + vcall nhu exe, chi dem
    if (g_forceFallback > 0) { --g_forceFallback; ++g_r.fallback; return 0; }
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
    const AddDmg add = reinterpret_cast<AddDmg>(uintptr_t(o.fnAdd));
    // ---- luot than (0x8777DD..0x8778D6)
    if (r.hull_segment != -1) {
        float scaled; dmg::HitContext c;
        GatherHull(unit, r, o, scaled, c);
        const float hull = Hull64(recp, r, o, scaled, c);
        if (hull > 0.0f) { rec->applied = hull; add(unit, hull); ++g_r.adds; }
    }
    // ---- luot bo phan (0x8778D8..0x877A37): doc lai ban ghi sau AddDamage than (exe doc [ebx+3Ch]/[ebx+40h] truc tiep)
    if (!SafeCopy(&r, rec, sizeof r)) { ++g_r.part_fault; return 1; }
    np = r.part_count > 0 ? r.part_count : 0;
    if (np > int(kMaxParts) || (np && !SafeCopy(parts, reinterpret_cast<const void*>(uintptr_t(r.parts)), size_t(np) * sizeof(Legacy32_PartHit)))) {
        ++g_r.part_fault; return 1;
    }
    lg::DmgqPart pp[kMaxParts];
    for (int i = 0; i < np; ++i) GatherPart(unit, r, parts[i], o, pp[i]);   // getter moi bo phan, dung thu tu exe
    float best; int idx;
    Parts64(recp, r, o, pp, np, best, idx);
    if (idx > -1 && best > 0.0f) { rec->applied = best; add(unit, best); ++g_r.adds; }
    const DWORD now = GetTickCount();
    if (now - g_rLast >= g_logMs) { g_rLast = now; LogReplace(); LogR64(); }
    return 1;
}

__declspec(naked) void ThunkReplace() {   // ecx = unit, [esp+4] = rec; thiscall, ret 4
    __asm {
        pushad
        pushfd
        push dword ptr [esp + 28h]
        push ecx
        call ReplaceEntry
        add esp, 8
        test eax, eax
        jz fallback
        popfd
        popad
        mov al, 1
        ret 4
    fallback:
        popfd
        popad
        jmp Trampoline
    }
}
void InstallR64() {
    if (!g_mainTid) g_mainTid = GetCurrentThreadId();
    g_budgetPlan = double(IniInt("dmgq64", "budget_us", 3000));
    g_budgetOne = double(IniInt("dmgq64", "one_us", 2000));
    g_maxPlan = IniInt("dmgq64", "max_items", 2048);
    const int spin = IniInt("dmgq64", "spin_us", 200);
    int ringKb = IniInt("dmgq64", "ring_kb", 1024);
    if (ringKb < 64 || (ringKb & (ringKb - 1))) ringKb = 1024;
    char worker[MAX_PATH] = {};
    IniString("dmgq64", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = strrchr(worker, '\\')) strcpy_s(s + 1, sizeof worker - size_t(s + 1 - worker), "bsp_logic64.exe");
    }
    g_cl.module = "dmgq";   // S5: BSP.exe may serve this ring
    g_clOk = g_cl.Create(uint32_t(ringKb) * 1024u, uint32_t(ringKb) * 256u, worker, unsigned(spin < 0 ? 0 : spin));
    if (!g_clOk && g_cl.h) g_clOk = true;   // mapping co, worker cham: Recover() thu lai, cuc bo toi luc do
    g_r64 = true;
    atexit(&R64AtExit);
    CompRegister("dmgq64", "remote64", &Comp64);
    Log("dmgq64: worker %s %s (ring %d KB, spin %d us, plan %.0f us, 1 muc %.0f us, toi da %ld muc); 1 plan moi lan xa 0x926700, op 0x370/0x371",
        worker, g_cl.h && g_cl.WorkerPid() ? "da chay" : (g_clOk ? "dang chay" : "KHONG chay (cuc bo)"), ringKb, spin, g_budgetPlan,
        g_budgetOne, g_maxPlan);
}
}  // namespace

static bool InstallCountedDrainBegin() {
    if (!HookJmp("dmgq drain begin", kDrainBegin, kOrigDrainBegin, 7, reinterpret_cast<const void*>(&ThunkDrainBegin))) return false;
    RegisterCalls("dmgq", kDrainBegin, "drain begin", nullptr, [](unsigned long long& n) {
        n = static_cast<unsigned long long>(static_cast<unsigned long>(g_q.drains))
            + static_cast<unsigned long>(g_q.other_thread);
        return true;
    });
    return true;
}

void Install() {
    const bool shadow = IniInt("dmgq", "enabled", 0) != 0;
    g_replace = IniInt("dmgq", "replace", 0) != 0;
    if (!shadow && !g_replace) return;
    g_capture = shadow && !g_replace ? IniInt("dmgq", "capture", 4000) : 0;   // file chi co nghia khi exe con chay handler
    g_logMs = DWORD(IniInt("dmgq", "log_s", 10)) * 1000;
    Rd(kOne, g_one);
    g_snap.reserve(kMaxNodes); g_pred.reserve(kMaxNodes);
    if (g_capture > 0) {
        char name[MAX_PATH];
        IniString("dmgq", "file", "dmgq.bin", name, sizeof name);
        g_file = fopen(name, "wb");
        if (!g_file) Log("dmgq: khong mo duoc %s - chi dem, khong ghi", name);
        else {
            Legacy32_DmgqFileHeader fh{};
            memcpy(fh.magic, "DMGQ", 4); fh.version = 1; fh.hit_size = sizeof(Legacy32_DmgqHit);
            fh.part_size = sizeof(Legacy32_PartHit); fh.one = g_one;
            fwrite(&fh, sizeof fh, 1, g_file);
        }
    }
    // handler truoc: neu hook hang doi hong, van so duoc handler; va nguoc lai
    const bool h = HookJmpCounted(g_replace ? "dmgq handler replace" : "dmgq handler", kHandle, kOrigHandle, 8,
                           g_replace ? reinterpret_cast<const void*>(&ThunkReplace) : reinterpret_cast<const void*>(&ThunkHandle), g_replace ? &g_r.calls : &g_h.calls);
    g_hookOk = h; g_shadowOn = shadow;
    CompRegister("dmgq", g_replace ? "replace" : "shadow", &Comp);
    if (g_replace) {
        AddFlush(&FlushReplace);
        Log("dmgq: REPLACE handler 0x8777D0 %s (C++ dmg_core, fallback ban goc khi doc loi)", h ? "OK" : "KHONG - chay exe");
        if (h && IniInt("dmgq64", "enabled", 0)) InstallR64();
        if (!shadow) {
            if (g_r64 && !InstallCountedDrainBegin())
                Log("dmgq64: hook 0x926700 KHONG - moi luot di 1 muc (khong plan)");
            return;
        }
    }
    const bool a = InstallCountedDrainBegin();
    const bool b = a && HookJmp("dmgq drain end", kDrainEnd, kOrigDrainEnd, 7, reinterpret_cast<const void*>(&ThunkDrainEnd));
    const bool c = b && HookJmp("dmgq dispatch", kDispatchSite, kOrigDispatch, 5, reinterpret_cast<const void*>(&ThunkDispatch));
    if (a && !(b && c)) Log("dmgq: hook hang doi thieu (begin %d end %d dispatch %d) - so thu tu se sai, bo qua phan do", a, b, c);
    Log("dmgq: handler 0x8777D0 %s, hang doi 0x926700 %s; one %.9g, capture %ld", h ? "OK" : "KHONG", (a && b && c) ? "OK" : "KHONG",
        g_one, g_capture);
}

}  // namespace ultra::dmgq
