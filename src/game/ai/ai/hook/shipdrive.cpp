// SHIPDRIVE A1 (08/12, ocean-64): shadow cho 0x9F3F80 DriveOrderRing (AI tau: huong -> banh lai, vong ga, thoat ket,
// sector chan; thiscall blk, float dt, RET 4). Ban goc chay va game dung ket qua cua no. C++ sd::drive_order_ring_009f3f80
// (MOD\migrate\ai\src\ship_drive.cpp, khop tung byte heap voi exe trong Unicorn PC24: 3000 the gioi 0 lech, 21/21 dot bien
// opcode bi bat) chay tren BAN SAO trang thai truoc (sd::Overlay) roi so voi ket qua ban goc. Shadow THU DONG: khong ghi
// gi vao bo nho game.
//   bsp_ultra.ini [shipdrive] enabled=1 mode=shadow|replace
// v2 (08/12 toi, sau crash SHADOW_ALL AV 0x9EC28A): AI tau chay tren NHIEU luong worker. v1 dung bo dem static chung va
// chep nguoc pre/post vao blk that -> luong nay ghi trang thai tau khac vao blk -> AV va DIFF rac. v2: bo dem thread_local,
// lib ghi vao ban sao qua overlay, khong chep nguoc.
// Vung ghi cua ham (harness so toan heap): blk+0..+A90, unit+102C, unit+1034, vong unit+838/+83C + 32*[unit+97C]. Overlay:
// blk+0..+A90 va unit+800..+1040 (chua ca vong, +97C, +102C, +1034).
// FPU (v3): luong worker o PC53 (fnstcw 027F). PC24 -> drive_order_ring_009f3f80, PC53 -> ..._pc53 (claude2 a1_drive_pc53:
// 3000 the gioi 0 lech, 21/21 dot bien, x86 0 lech o ca 2 che do). CW khac (PC64) -> dem "other cw", khong so.
// Log moi 10 s: goi (da so), lech, bo qua, pc53; 20 lan lech dau co chi tiet.
// Han che: luong khac co the doi doi tuong ngoai vung (tau khac, node) giua luc goc chay va lib chay -> DIFF hiem co the gia.
// REPLACE (v4, 09/12, CHUA THU trong game; shadow v3 dat SHADOW_ALL5: 97957 lan so 0 lech): mode=replace -> lib ghi that
// thay exe (PC24/PC53; CW khac, tau ngoai harness -> exe). Cu check_every lan (mac dinh 64, dem chung) thi chay duong
// shadow (exe that + lib tren ban sao, so). Lech -> log, va 0x9F3F80 chay exe den het tien trinh (mau subai/gunbot).
// Noi goi duy nhat 0x9F50C6 khong doc EAX/ECX/EDX/XMM sau call (callsite_regs_xmm.py) -> lib thay exe an toan thanh ghi.
//   [shipdrive] mode=replace check_every=64
// Log replace moi 10 s: "shipdrive: replace N by C++, exe fallback N, check N differ N, skipped N, pc53 N, other cw N".
// [shipstuck] (features/shipstuck.cpp) cung hook loi vao 0x9F3F80: phai TAT khi bat [shipdrive].
// Bo qua (khong so) neu vtable unit +50h khac 0x6DFD60 (harness chi kiem ham huong nay) hoac con tro hong.
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "ship_drive.h"
#include <cstdio>
#include <cstring>

namespace ultra::shipdrive {
namespace {
static_assert(sizeof(void*) == 4, "32-bit DLL only");
constexpr uintptr_t kDrive = ::game::exe::fn::ships::BSP_ShipAi_DriveOrderRing;
const uint8_t kOrig[7] = {0x83, 0xEC, 0x24, 0x0F, 0x57, 0xC9, 0x56};   // sub esp,24h ; xorps xmm1,xmm1 ; push esi
constexpr uintptr_t kShipGlobalsFn = ::game::exe::fn::settings::get, kHullHeading = ::game::exe::fn::shared::UnitInstance_GetHullHeading;
constexpr uint32_t kBlkSpan = 0xA90, kUnitLo = 0x800, kUnitHi = 0x1040;

using DriveFn = void(__thiscall*)(uint8_t*, float);
using GlobalsFn = uint8_t*(__cdecl*)();
DriveFn g_tramp;
bool g_replace;
int g_checkEvery = 64;
volatile long g_calls, g_diff, g_skip, g_pc53, g_otherCw;
volatile long g_off, g_rep, g_fallback, g_check, g_seq;   // replace: g_off = 1 -> exe den het tien trinh
volatile LONG64 g_last;
LARGE_INTEGER g_freq;

uint8_t* UnitOf(uint8_t* blk) {
    uint8_t* u = Field<uint8_t*>(blk, 0x3FC);
    if (!Ptr(u)) return nullptr;
    void** vt = *reinterpret_cast<void***>(u);
    if (!Ptr(vt) || reinterpret_cast<uintptr_t>(vt[0x50 / 4]) != kHullHeading) return nullptr;
    const int idx = Field<int>(u, 0x97C);
    if (idx < 0 || 0x838u + 32u * uint32_t(idx) + 8u > kUnitHi) return nullptr;
    return u;
}
uint32_t A(const void* p) { return uint32_t(reinterpret_cast<uintptr_t>(p)); }
uint32_t Globals() { return A(reinterpret_cast<GlobalsFn>(kShipGlobalsFn)()); }
int PcMode() {   // 0 = PC24, 1 = PC53, -1 = khac
    unsigned short cw;
    __asm { fnstcw cw }
    const unsigned pc = cw & 0x0300u;
    return pc == 0 ? 0 : pc == 0x0200u ? 1 : -1;
}
using LibFn = void (*)(const sd::Mem&, uint32_t, uint32_t, float);
LibFn LibFor(int mode) { return mode ? &sd::drive_order_ring_009f3f80_pc53 : &sd::drive_order_ring_009f3f80; }

void MaybeLog() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    const LONG64 last = g_last;
    if (double(now.QuadPart - last) > 10.0 * double(g_freq.QuadPart) &&
        InterlockedCompareExchange64(&g_last, now.QuadPart, last) == last)
    {
        if (g_replace)
            Log("shipdrive: replace %ld by C++, exe fallback %ld, check %ld differ %ld, skipped %ld, pc53 %ld, other cw %ld%s",
                g_rep, g_fallback, g_check, g_diff, g_skip, g_pc53, g_otherCw, g_off ? " (BACK TO EXE)" : "");
        else
            Log("shipdrive: %ld calls, %ld differences, %ld skipped, %ld pc53, %ld other cw (not compared)", g_calls, g_diff,
                g_skip, g_pc53, g_otherCw);
    }
}

// exe that chay (game dung ket qua), lib chay tren ban sao trang thai truoc; true = lech
bool ShadowCall(uint8_t* blk, uint8_t* u, float dt, LibFn lib) {
    thread_local uint8_t libBlk[kBlkSpan], libUnit[kUnitHi - kUnitLo];
    memcpy(libBlk, blk, kBlkSpan);                  // trang thai truoc
    memcpy(libUnit, u + kUnitLo, sizeof libUnit);
    g_tramp(blk, dt);                               // ban goc tren bo nho that (game dung ket qua nay)
    const sd::Overlay ov[2] = {{A(blk), A(blk) + kBlkSpan, libBlk}, {A(u) + kUnitLo, A(u) + kUnitHi, libUnit}};
    sd::Mem m{nullptr, 0};
    m.ov = ov;
    m.nov = 2;
    lib(m, Globals(), A(blk), dt);                  // lib chi ghi vao ban sao
    InterlockedIncrement(&g_calls);
    const uint32_t ring = 0x838u + 32u * uint32_t(Field<int>(u, 0x97C)) - kUnitLo;
    const bool unitDiff = memcmp(libUnit + (0x102C - kUnitLo), u + 0x102C, 4) != 0 ||
                          memcmp(libUnit + (0x1034 - kUnitLo), u + 0x1034, 4) != 0 ||
                          memcmp(libUnit + ring, u + kUnitLo + ring, 8) != 0;
    if (!unitDiff && memcmp(libBlk, blk, kBlkSpan) == 0) return false;
    if (InterlockedIncrement(&g_diff) <= 20) {
        char buf[400];
        int n = _snprintf(buf, sizeof buf, "shipdrive: DIFF blk %p dt %g thread %lu:", blk, dt, GetCurrentThreadId());
        int shown = 0;
        for (uint32_t k = 0; k < kBlkSpan && shown < 6 && n > 0 && n < int(sizeof buf); k += 4)
            if (memcmp(libBlk + k, blk + k, 4) != 0) {
                float a, b; memcpy(&a, blk + k, 4); memcpy(&b, libBlk + k, 4);
                n += _snprintf(buf + n, sizeof buf - n, " +%03X orig %g lib %g;", k, a, b);
                ++shown;
            }
        if (unitDiff && n > 0 && n < int(sizeof buf)) {
            float o[4], l[4];
            memcpy(&o[0], u + 0x102C, 4); memcpy(&l[0], libUnit + (0x102C - kUnitLo), 4);
            memcpy(&o[1], u + 0x1034, 4); memcpy(&l[1], libUnit + (0x1034 - kUnitLo), 4);
            memcpy(&o[2], u + kUnitLo + ring, 8); memcpy(&l[2], libUnit + ring, 8);
            _snprintf(buf + n, sizeof buf - n, " unit 102C %g/%g 1034 %g/%g ring %g,%g/%g,%g", o[0], l[0], o[1], l[1],
                      o[2], o[3], l[2], l[3]);
        }
        buf[sizeof buf - 1] = 0;
        Log("%s", buf);
    }
    return true;
}

void __fastcall DriveHook(uint8_t* blk, void*, float dt) {
    uint8_t* u = Ptr(blk) ? UnitOf(blk) : nullptr;
    if (!u) { InterlockedIncrement(&g_skip); g_tramp(blk, dt); MaybeLog(); return; }
    const int mode = PcMode();
    if (mode < 0) { InterlockedIncrement(&g_otherCw); g_tramp(blk, dt); MaybeLog(); return; }
    if (mode == 1) InterlockedIncrement(&g_pc53);   // dem so lan PC53 (van so)
    const LibFn lib = LibFor(mode);
    if (!g_replace) { ShadowCall(blk, u, dt, lib); MaybeLog(); return; }
    if (g_off) { InterlockedIncrement(&g_fallback); g_tramp(blk, dt); MaybeLog(); return; }
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq) % g_checkEvery == 0) {   // kiem: exe chay that, so voi lib
        InterlockedIncrement(&g_check);
        if (ShadowCall(blk, u, dt, lib) && InterlockedExchange(&g_off, 1) == 0)
            Log("shipdrive: replace: a checked call differs from the exe, 0x9F3F80 runs the exe for the rest of the process");
        MaybeLog();
        return;
    }
    lib(sd::Mem{nullptr, 0}, Globals(), A(blk), dt);   // ghi that, cung luong goi
    InterlockedIncrement(&g_rep);
    MaybeLog();
}

// COMP line (MOD/native/COMP_LINE.md, 09/12): chi doc bo dem (luong reporter / luc thoat)
void Comp(CompStats& s) {
    if (g_replace) {
        s.calls = g_rep + g_check;                          // C++ ghi that + lan kiem (exe + lib so)
        s.fallback = g_fallback + g_skip + g_otherCw;       // tra ve exe: sau khi tat, ngoai harness / con tro hong, CW khac
        s.bad = g_diff;
        s.mode = g_off ? "off" : "replace";
    } else {
        s.calls = g_calls; s.bad = g_diff; s.mode = "shadow";   // skipped / other cw: khong so, khong tinh fallback
    }
}
}  // namespace

void Install() {
    QueryPerformanceFrequency(&g_freq);
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    g_last = now.QuadPart;
    char mode[16] = {};
    IniString("shipdrive", "mode", "shadow", mode, sizeof mode);
    g_replace = _stricmp(mode, "replace") == 0;
    g_checkEvery = IniInt("shipdrive", "check_every", 64);
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) { Log("shipdrive: trampoline alloc failed - NOT installed"); return; }
    memcpy(t, kOrig, sizeof kOrig);
    t[sizeof kOrig] = 0xE9;
    const int32_t rel = int32_t((kDrive + sizeof kOrig) - (uintptr_t(t) + sizeof kOrig + 5));
    memcpy(t + sizeof kOrig + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    g_tramp = reinterpret_cast<DriveFn>(t);
    if (HookJmp("shipdrive", kDrive, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&DriveHook))) {
    RegisterCalls(nullptr, kDrive, "shipdrive", nullptr, [](unsigned long long& n) -> bool {
        n = static_cast<unsigned long long>(static_cast<unsigned long>(g_calls))
            + static_cast<unsigned long>(g_rep) + static_cast<unsigned long>(g_fallback)
            + static_cast<unsigned long>(g_skip) + static_cast<unsigned long>(g_otherCw);
        return true;
    });
        Log("shipdrive: 0x9F3F80 -> DriveHook v4 (mode %s, check_every %d; A1; shadow = lib on a copy, thread_local, "
            "PC24/PC53 by fnstcw)", g_replace ? "replace" : "shadow", g_replace ? g_checkEvery : 0);
        CompRegister("shipdrive", g_replace ? "replace" : "shadow", &Comp);
    }
}
}  // namespace ultra::shipdrive
