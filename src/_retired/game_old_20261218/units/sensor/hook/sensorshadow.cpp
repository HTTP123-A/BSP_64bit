// sensorshadow.cpp - does an observer see a target (0x8048A0): our core (bsp_sensor.h) in place of the game's function. [sensor] check_every=N: every Nth call runs both and
// compares; after one difference the game's own function stays in use.
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "bsp_sensor.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <xmmintrin.h>

namespace ultra::sensor {
namespace {

constexpr uintptr_t kEval = 0x8048A0;            // fastcall ECX obs, EDX tgt; mask, scale, float* out; RET 0Ch
const uint8_t kOrig[8] = {0x83, 0xEC, 0x2C, 0x53, 0x56, 0x57, 0x8B, 0xF9};   // sub esp,2Ch ; push ebx/esi/edi ; mov edi,ecx
constexpr uintptr_t kEnvFn = 0x8E6430, kFlag922 = 0x922DC0, kAtan2Crt = 0xBF701A, kRefresh = 0x414DB0;

using KindFn = x32::GuestFn<x32::CC_THISCALL, bool(void*, int)>;
using CatFn = x32::GuestFn<x32::CC_THISCALL, int(void*)>;
using HeadFn = x32::GuestFn<x32::CC_THISCALL, float(void*)>;
using EnvFn = x32::GuestFn<x32::CC_THISCALL, float(void*, int, void*)>;
using BoolFn = x32::GuestFn<x32::CC_THISCALL, bool(void*)>;
using RefreshFn = x32::GuestFn<x32::CC_THISCALL, void(void*)>;
volatile long g_calls, g_diff, g_skip;
LARGE_INTEGER g_freq, g_last;

// ---- replace mode state (see the header)
bool g_replace;
int g_checkEvery = 64;
volatile long g_off;                    // 1 = a checked call differed: the exe for the rest of the process
volatile long g_seq, g_rep, g_fallback, g_otherPc, g_check, g_checkDiff, g_x87, g_pc53, g_badList;
volatile LONG64 g_sumQpc;               // QPC of the last summary ([ultra] report_s)

float __cdecl Atan2Cb(void*, float y, float x) {   // CRT _CIatan2: ST1 = y, ST0 = x
    float r;
    { x32::u32 e = 0; r = static_cast<float>(x32::asm_call_x87(static_cast<x32::u32>(kAtan2Crt), y, x)); (void)e; }
    return r;
}

bool Same(float a, float b) { return memcmp(&a, &b, 4) == 0; }

void Summary() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    const bool flush = Flushing();   // process exit (FlushReports): print once more, no exe code is called here
    // integer test: this also runs on the exe fallback path, under whatever x87 CW / MXCSR the caller has
    if (flush || now.QuadPart - g_last.QuadPart > 10 * g_freq.QuadPart) {
        g_last = now;
        Log("sensor: %ld calls, %ld differences, %ld skipped", g_calls, g_diff, g_skip);
    }
    // every [ultra] report_s (ReportMs(): 0 while FlushReports runs); QPC as the 10 s line; one thread logs each period
    const LONG64 period = LONG64(ReportMs()) * g_freq.QuadPart / 1000;
    const LONG64 last = InterlockedCompareExchange64(&g_sumQpc, 0, 0);   // atomic 64-bit read on x86
    if (g_replace && now.QuadPart - last >= period && InterlockedCompareExchange64(&g_sumQpc, now.QuadPart, last) == last) {
        Log("sensor: replace %ld by C++, exe fallback %ld, check %ld differ %ld (other x87 CW %ld; back to exe %ld) [PC53 %ld, PC24 x87 path %ld, bad list %ld]",
            g_rep, g_fallback, g_check, g_checkDiff, g_otherPc, g_off, g_pc53, g_x87, g_badList);
    }
}

// ---------------------------------------------------------------- replace
int CwPc() {   // 24 / 53, 0 = other (x87 rounding / precision / masks, or MXCSR not 1F80h: the C++ cores run on SSE)
    uint16_t cw = 0;
    cw = x32::asm_cw();
    if ((_mm_getcsr() & 0xFFC0u) != 0x1F80u) return 0;
    switch (cw & 0x0F3Fu) {
    case 0x003Fu: return 24;
    case 0x023Fu: return 53;
    default: return 0;
    }
}
float __cdecl HeadCb(void* obs) { return x32::fn_cast<HeadFn>(x32::vtab(obs)[0x50 / 4])(obs); }   // 0x804AE4

// every pointer the exe dereferences before its first call, and the ones after it that do not depend on a callee's answer
bool Pre(uint8_t* obs, uint8_t* tgt, uint8_t*& ocls, bool& table) {
    __try {
        ocls = Field<uint8_t*>(obs, 0x538);
        if (!Ptr(ocls)) return false;
        uint8_t* t = Field<uint8_t*>(ocls, 0xB4);
        table = t != nullptr;                                    // 0x8048B4 neg ; sbb: any non-zero value
        if (!table) return true;
        if (!Ptr(t)) return false;
        const x32::P4* vt = x32::vtab(tgt);
        if (!Ptr(vt) || !Ptr(vt[0x5C / 4]) || !Ptr(*reinterpret_cast<const x32::P4*>(obs))) return false;
        if (!Ptr(*reinterpret_cast<const x32::P4*>(tgt + 0x1E4)) || !Ptr(*reinterpret_cast<const x32::P4*>(obs + 0x1E4))) return false;
        if (At<uint8_t>(0xE0C978)) {
            uint8_t* mods = At<uint8_t*>(0xF88C30);
            if (!Ptr(mods)) return false;
            (void)Field<uint32_t>(mods, 0x118);
        }
        uint8_t* w = At<uint8_t*>(0xE188A8);
        if (!Ptr(w) || !Ptr(Field<uint8_t*>(w, 0x21C4))) return false;
        (void)Field<float>(Field<uint8_t*>(w, 0x21C4), 0x78);
        (void)tgt[0xC8]; (void)obs[0xC8]; (void)Field<float>(tgt, 0x104); (void)Field<float>(obs, 0x104); (void)Field<int>(obs, 0x54);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool SlotRead(const uint8_t* obs, const uint8_t* tgt, float& v) {
    __try { v = Field<float>(tgt, 0x1F4 + 0x34 * Field<int>(obs, 0x54)); return true; }   // 0x804B45 (only when an entry passes)
    __except (EXCEPTION_EXECUTE_HANDLER) { v = 0.0f; return false; }
}

// the exe's reads and calls of 0x8048A0 up to the entry loop, in its order (table != 0, Pre passed)
void Gather(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, uint8_t* ocls, BsrIn& in, const BsrEntry*& ents, int& n, uint32_t& lstBegin,
            const uint8_t** lstOut = nullptr, bool* refreshed = nullptr) {   // refreshed given (C1 readers): positions are not read; true = a pose was dirty
    in = BsrIn{};
    in.hasTable = 1;
    in.tgtKind5 = x32::fn_cast<KindFn>(x32::vtab(tgt)[0x5C / 4])(tgt, 5) ? 1 : 0;   // 0x8048D5
    if (in.tgtKind5) in.tgtSig = Field<float>(Field<uint8_t*>(tgt, 0x538), 0xB8);                        // 0x8048E7
    if (At<uint8_t>(0xE0C978)) {
        uint8_t* mods = At<uint8_t*>(0xF88C30);
        if (Field<uint32_t>(mods, 0x118)) {
            in.envOn = 1;
            in.env = x32::fn_cast<EnvFn>(kEnvFn)(mods, 0xC, obs);                                     // 0x80491E
        }
    }
    in.w74 = Field<float>(Field<uint8_t*>(At<uint8_t*>(0xE188A8), 0x21C4), 0x74);                       // 0x80493B
    in.tgtKind8 = x32::fn_cast<KindFn>(x32::vtab(tgt)[0x5C / 4])(tgt, 8) ? 1 : 0;   // 0x80497F
    if (in.tgtKind8) {
        in.tgtFlag922 = x32::fn_cast<BoolFn>(kFlag922)(tgt) ? 1 : 0;                                  // 0x804987
        if (!in.tgtFlag922) in.w78 = Field<float>(Field<uint8_t*>(At<uint8_t*>(0xE188A8), 0x21C4), 0x78);
    }
    bool fresh = false;
    if (!tgt[0xC8]) { x32::fn_cast<RefreshFn>(kRefresh)(tgt); fresh = true; }                       // 0x8049C4
    if (!refreshed) { in.tx = Field<float>(tgt, 0xFC); in.tz = Field<float>(tgt, 0x104); }
    if (!obs[0xC8]) { x32::fn_cast<RefreshFn>(kRefresh)(obs); fresh = true; }                       // 0x8049F0
    if (!refreshed) { in.ox = Field<float>(obs, 0xFC); in.oz = Field<float>(obs, 0x104); }
    else *refreshed = fresh;
    uint8_t* table = Field<uint8_t*>(ocls, 0xB4);                                                        // 0x804A0E (again)
    void* tc = tgt + 0x1E4;
    void* oc = obs + 0x1E4;
    const uint32_t catT = static_cast<uint32_t>(x32::fn_cast<CatFn>(x32::vtab(tc)[1])(tc));   // 0x804A67
    const uint32_t catO = static_cast<uint32_t>(x32::fn_cast<CatFn>(x32::vtab(oc)[1])(oc));   // 0x804A76
    const uint8_t* lst = table + 8 + (catO * 8 + catT) * 0xC;
    if (lstOut) *lstOut = lst;
    lstBegin = Field<uint32_t>(lst, 0);
    ents = reinterpret_cast<const BsrEntry*>(static_cast<uintptr_t>(lstBegin));
    n = Field<int>(lst, 4);
    in.mask = mask;
    in.scale = scale;
    if (!SlotRead(obs, tgt, in.tgtSlot)) InterlockedIncrement(&g_badList);
    if (n < 0) {   // the exe would walk memory until it faults; nothing sane to copy
        if (InterlockedIncrement(&g_badList) <= 5) Log("sensor: replace: entry count %d < 0 (obs %p) - no entry evaluated", n, static_cast<void*>(obs));
        n = 0;
    }
}

int Compute(int pc, const BsrIn& in, const BsrEntry* e, int n, uint8_t* obs, float* best) {
    if (pc == 53) { InterlockedIncrement(&g_pc53); return bsr_evaluate_pc53(&in, e, n, Atan2Cb, HeadCb, obs, best); }
    if (bsr_plain_exact(&in, e, n)) return bsr_evaluate_ex(&in, e, n, Atan2Cb, HeadCb, obs, best);
    InterlockedIncrement(&g_x87);
    return bsr_evaluate_x87(&in, e, n, Atan2Cb, HeadCb, obs, best, 24);
}

struct SensCtx {          // on EvalThunk's stack
    uint32_t eax, ecx, edx;   // +0 / +4 / +8: registers to leave (C++ path)
    uint8_t* obs;
    uint8_t* tgt;
    uint32_t mask;
    float scale;
    float* out;
    uint8_t* ocls;
    int pc;
    bool table;
};


void CheckDone(bool differ) {
    InterlockedIncrement(&g_check);
    if (!differ) return;
    InterlockedIncrement(&g_checkDiff);
    if (InterlockedExchange(&g_off, 1) == 0)
        Log("sensor: replace: a checked call differs from the exe, 0x8048A0 runs the exe for the rest of the process");
}

int ToExe() {   // counted fallback; the 60 s line must also come when every call goes to the exe (switched off, other CW)
    InterlockedIncrement(&g_fallback);
    Summary();
    return 1;
}

// 0 = done by C++ (registers in c), 1 = run the exe, 2 = run the exe and then SensCheck (sampled check)
int __fastcall SensDecide(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, float* out, SensCtx* c) {
    c->obs = obs; c->tgt = tgt; c->mask = mask; c->scale = scale; c->out = out;
    if (g_off) return ToExe();
    const int pc = CwPc();
    if (!pc) { InterlockedIncrement(&g_otherPc); return ToExe(); }
    c->pc = pc;
    if (!Pre(obs, tgt, c->ocls, c->table)) return ToExe();
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq) % g_checkEvery == 0) return 2;
    InterlockedIncrement(&g_rep);
    if (!c->table) {                                             // 0x8048C1: AL = 0 (EAX 0), nothing called or written
        c->eax = 0;
        c->ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obs));
        c->edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tgt));
        Summary();
        return 0;
    }
    BsrIn in;
    const BsrEntry* ents;
    int n;
    uint32_t begin;
    Gather(obs, tgt, mask, scale, c->ocls, in, ents, n, begin);
    float best = 0.0f;
    const int found = Compute(pc, in, ents, n, obs, &best);
    if (out) memcpy(out, &best, 4);                              // 0x804BC3
    c->eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | (found ? 1u : 0u);   // 0x804BB4 / 0x804BC7
    c->ecx = static_cast<uint32_t>(n) * 7u;                      // 0x804B9D lea ; sub (count re-read: unchanged)
    c->edx = begin;                                              // 0x804B9A / 0x804A95
    Summary();
    return 0;
}
// after the exe ran (check path): same reads and queries again, the core for the thread's precision, compare everything
void __fastcall SensCheck(SensCtx* c, const uint32_t* regs) {   // regs: EDX, ECX, EAX the exe left
    InterlockedIncrement(&g_calls);
    uint32_t eax, ecx, edx;
    float best = 0.0f;
    bool differ = false;
    if (!c->table) {
        eax = 0;
        ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->obs));
        edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->tgt));
    } else {
        BsrIn in;
        const BsrEntry* ents;
        int n;
        uint32_t begin;
        Gather(c->obs, c->tgt, c->mask, c->scale, c->ocls, in, ents, n, begin);
        const int found = Compute(c->pc, in, ents, n, c->obs, &best);
        eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->out)) & 0xFFFFFF00u) | (found ? 1u : 0u);
        ecx = static_cast<uint32_t>(n) * 7u;
        edx = begin;
        if (c->out && !Same(*c->out, best)) differ = true;
    }
    if (regs[2] != eax || regs[1] != ecx || regs[0] != edx) differ = true;
    if (differ && InterlockedIncrement(&g_diff) <= 20)
        Log("sensor: DIFF (replace check, PC%d): exe EAX %08X ECX %08X EDX %08X best %g, C++ %08X %08X %08X best %g", c->pc, regs[2], regs[1],
            regs[0], c->out ? double(*c->out) : 0.0, eax, ecx, edx, double(best));
    CheckDone(differ);
    Summary();
}

// fastcall ECX obs, EDX tgt; stack mask, scale, out; ret 0Ch (as 0x8048A0)
void EvalGuest(x32::Cpu& c) {
    SensCtx x{}; const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; float scale; memcpy(&scale, x32::gp(sp + 8), 4);
    const int k = SensDecide((uint8_t*)(uintptr_t)cx, (uint8_t*)(uintptr_t)dx, x32::m32(sp + 4), scale, (float*)(uintptr_t)x32::m32(sp + 12), &x);
    if (!k) { c.eax = x.eax; c.ecx = x.ecx; c.edx = x.edx; c.esp = sp + 16; return; }
    c.eax = ax; c.ecx = cx; c.edx = dx; x32::core_fn(static_cast<x32::u32>(kEval))(c);
    if (k == 2) { const uint32_t regs[3] = {c.edx, c.ecx, c.eax}; SensCheck(&x, regs); c.eax = regs[2]; c.ecx = regs[1]; c.edx = regs[0]; }
}

// counters for the report
void Comp(CompStats& s) {
    s.calls = g_rep + g_check; s.fallback = g_fallback; s.bad = g_checkDiff + g_badList; s.mode = g_off ? "off" : "replace";
}

}  // namespace

void Install() {
    g_replace = IniInt("sensor", "replace", 0) != 0;
    g_checkEvery = IniInt("sensor", "check_every", 64);
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_last);
    g_sumQpc = g_last.QuadPart;
    AddFlush(&Summary);   // one more summary at exit (FlushReports); also when every call went to the exe
    if (g_replace) {
        if (HookFn("sensor", kEval, kOrig, sizeof kOrig, &EvalGuest)) {
            RegisterCalls(nullptr, kEval, "sensor", nullptr, [](unsigned long long& n) {
                n = static_cast<unsigned long long>(static_cast<unsigned long>(g_rep))
                    + static_cast<unsigned long>(g_check) + static_cast<unsigned long>(g_fallback);
                return true;
            });
            Log("sensor: 0x8048A0 -> EvalThunk (replace: C++ core bsr_evaluate / _pc53, exe checked every %d calls, PC24/PC53 only)", g_checkEvery);
            CompRegister("sensor", "replace", &Comp);
        }
    }
}
}  // namespace ultra::sensor
