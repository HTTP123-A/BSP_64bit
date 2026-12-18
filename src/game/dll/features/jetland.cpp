// JETLAND in C++ (08/12, session L; C41 B-1B does not land). The asm JETLAND of 07/12 (exe .ultra2 0x12519E0..0x1251ACB,
// tested: 2 AI jets landed) caps the AI pilot's target speed [ctl+2B4h] at the six landing-pattern stores to
// StallSpd [cls+184h] x 4 for classes with JetEngines (byte [cls+144h]). The B-1B (VC 1030, B-29 frame) has no JetEngines
// (WINGSWEEP2 needs that) but MaxSpd 125 / StallSpd 25, so it kept the prop-plane circuit speed and never reached the
// runway (auto-test land 300 s: closest 449 m).
// Here: the same six sites, taken over in memory (stock bytes or the asm patch's jmp; all six or none), and the test is
//   JetEngines  OR  MaxSpd [cls+188h] >= [jetland] min_maxspd (default 110: every jet >= 143, the fastest prop plane 102.9)
//   cap = StallSpd x [jetland] factor (default 4.0), then min(cap, [jetland] cap_max) when cap_max > 0
// [jetland] enabled=1. With the DLL off the asm JETLAND of the exe works as before.
#include "ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"

namespace ultra::jetland {
namespace {
// the six stores of the pilot target speed (plane = [ctl+2F0h], class = [plane+538h])
constexpr uintptr_t kSiteJl1 = 0x9B08B6;   // fstp dword [eax+2B4h]
constexpr uintptr_t kSiteJl2 = 0x9B1205;   // fstp dword [eax+2B4h]
constexpr uintptr_t kSiteJl3 = 0x9B1D40;   // movss [eax+2B4h], xmm0
constexpr uintptr_t kSiteJl4 = 0x9B1DCE;   // fstp dword [ecx+2B4h]
constexpr uintptr_t kSiteJl5 = 0x9B1FDF;   // fstp dword [ebp+2B4h]
constexpr uintptr_t kSiteJl6 = 0x9B2C49;   // movss [eax+2B4h], xmm0

float g_factor = 4.0f, g_minMaxSpd = 110.0f, g_capMax = 0.0f;
volatile long g_calls, g_clamped, g_faults;
uintptr_t g_back[6];

void __cdecl Clamp(uint8_t* ctl) {
    InterlockedIncrement(&g_calls);
    __try {
        uint8_t* plane = Field<uint8_t*>(ctl, 0x2F0);
        if (!Ptr(plane)) return;
        uint8_t* cls = Field<uint8_t*>(plane, 0x538);
        if (!Ptr(cls)) return;
        const bool jet = Field<uint8_t>(cls, 0x144) != 0;
        const float maxSpd = Field<float>(cls, 0x188);
        if (!jet && !(g_minMaxSpd > 0 && maxSpd >= g_minMaxSpd)) return;
        float cap = Field<float>(cls, 0x184) * g_factor;
        if (g_capMax > 0 && cap > g_capMax) cap = g_capMax;
        float& target = Field<float>(ctl, 0x2B4);
        if (target > cap) {
            const long n = InterlockedIncrement(&g_clamped);
            if (n <= 20 || (n & 1023) == 0)
                Log("jetland: #%ld class %p (jet %d, MaxSpd %.1f, StallSpd %.1f) landing target %.1f -> %.1f m/s", n, static_cast<void*>(cls), jet,
                    maxSpd, Field<float>(cls, 0x184), target, cap);
            target = cap;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (InterlockedIncrement(&g_faults) <= 5) Log("jetland: read fault (ctl %p)", static_cast<void*>(ctl));
    }
}

// every thunk: the replaced store, then Clamp(ctl) with all registers, flags and the x87/SSE state kept
#define JL_SAVE_CALL(reg)          \
    __asm pushfd                   \
    __asm pushad                   \
    __asm cld                      \
    __asm mov ebx, esp             \
    __asm sub esp, 512             \
    __asm and esp, 0FFFFFFF0h      \
    __asm fxsave [esp]             \
    __asm push reg                 \
    __asm call Clamp               \
    __asm add esp, 4               \
    __asm fxrstor [esp]            \
    __asm mov esp, ebx             \
    __asm popad                    \
    __asm popfd

__declspec(naked) void Thunk1() { __asm fstp dword ptr [eax + 2B4h] JL_SAVE_CALL(eax) __asm jmp dword ptr [g_back + 0] }
__declspec(naked) void Thunk2() { __asm fstp dword ptr [eax + 2B4h] JL_SAVE_CALL(eax) __asm jmp dword ptr [g_back + 4] }
__declspec(naked) void Thunk3() { __asm movss dword ptr [eax + 2B4h], xmm0 JL_SAVE_CALL(eax) __asm jmp dword ptr [g_back + 8] }
__declspec(naked) void Thunk4() { __asm fstp dword ptr [ecx + 2B4h] JL_SAVE_CALL(ecx) __asm jmp dword ptr [g_back + 12] }
__declspec(naked) void Thunk5() { __asm fstp dword ptr [ebp + 2B4h] JL_SAVE_CALL(ebp) __asm jmp dword ptr [g_back + 16] }
__declspec(naked) void Thunk6() { __asm movss dword ptr [eax + 2B4h], xmm0 JL_SAVE_CALL(eax) __asm jmp dword ptr [g_back + 20] }

// The asm JETLAND's cap routine (0x12519E0, EAX = ctl, keeps everything, ret): the C++ versions of the landing functions (bot_ai_lift lh_*,
// b8 9B22C0) call it after the store. With this feature on it goes to the same Clamp (big8 13/12, CHUA THU).
constexpr uintptr_t kRoutine = 0x12519E0;
__declspec(naked) void RoutineThunk() { JL_SAVE_CALL(eax) __asm ret }

struct Site {
    const char* name;
    uintptr_t at;
    uint8_t len;
    uint8_t orig[8];
    uint8_t asmJmp[8];   // the asm JETLAND (jetland_patch.json)
    const void* cpp;
};
}  // namespace

void Install() {
    g_factor = IniFloat("jetland", "factor", 4.0f);
    g_minMaxSpd = IniFloat("jetland", "min_maxspd", 110.0f);
    g_capMax = IniFloat("jetland", "cap_max", 0.0f);
    const Site sites[6] = {
        {"jetland 1", kSiteJl1, 6, {0xD9, 0x98, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0x95, 0x11, 0x8A, 0x00, 0x90}, &Thunk1},
        {"jetland 2", kSiteJl2, 6, {0xD9, 0x98, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0x5A, 0x08, 0x8A, 0x00, 0x90}, &Thunk2},
        {"jetland 3", kSiteJl3, 8, {0xF3, 0x0F, 0x11, 0x80, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0x33, 0xFD, 0x89, 0x00, 0x90, 0x90, 0x90}, &Thunk3},
        {"jetland 4", kSiteJl4, 6, {0xD9, 0x99, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0xB9, 0xFC, 0x89, 0x00, 0x90}, &Thunk4},
        {"jetland 5", kSiteJl5, 6, {0xD9, 0x9D, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0xBC, 0xFA, 0x89, 0x00, 0x90}, &Thunk5},
        {"jetland 6", kSiteJl6, 8, {0xF3, 0x0F, 0x11, 0x80, 0xB4, 0x02, 0x00, 0x00}, {0xE9, 0x66, 0xEE, 0x89, 0x00, 0x90, 0x90, 0x90}, &Thunk6},
    };
    const char* found[6];
    for (int i = 0; i < 6; ++i) {   // all six checked before any is written
        const auto* p = reinterpret_cast<const uint8_t*>(sites[i].at);
        if (memcmp(p, sites[i].orig, sites[i].len) == 0) found[i] = "stock";
        else if (memcmp(p, sites[i].asmJmp, sites[i].len) == 0) found[i] = "asm JETLAND";
        else {
            char hex[3 * 8 + 1] = {};
            for (int j = 0; j < sites[i].len; ++j) wsprintfA(hex + 3 * j, "%02X ", p[j]);
            Log("%s: unknown bytes at %08X (%s) - C++ JETLAND NOT installed, the exe code stays", sites[i].name, sites[i].at, hex);
            return;
        }
        g_back[i] = sites[i].at + sites[i].len;
    }
    DWORD old[6];
    for (int i = 0; i < 6; ++i) {
        if (!VirtualProtect(reinterpret_cast<void*>(sites[i].at), sites[i].len, PAGE_EXECUTE_READWRITE, &old[i])) {
            Log("%s: VirtualProtect failed %lu - C++ JETLAND NOT installed", sites[i].name, GetLastError());
            for (int j = 0; j < i; ++j) VirtualProtect(reinterpret_cast<void*>(sites[j].at), sites[j].len, old[j], &old[j]);
            return;
        }
    }
    for (int i = 0; i < 6; ++i) {
        auto* p = reinterpret_cast<uint8_t*>(sites[i].at);
        uint8_t b[8];
        b[0] = 0xE9;
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(sites[i].cpp) - (sites[i].at + 5));
        memcpy(b + 1, &rel, 4);
        for (int j = 5; j < sites[i].len; ++j) b[j] = 0x90;
        memcpy(p, b, sites[i].len);
        VirtualProtect(p, sites[i].len, old[i], &old[i]);
        FlushInstructionCache(GetCurrentProcess(), p, sites[i].len);
        Log("%s: %08X was %s -> C++ %08X", sites[i].name, sites[i].at, found[i], reinterpret_cast<uintptr_t>(sites[i].cpp));
    }
    if (::liftlab::B8(0x9B0300) || ::liftlab::B8(0x9B0FE0) || ::liftlab::B8(0x9B1420) || ::liftlab::B8(0x9B1ED0) || ::liftlab::B8(0x9B22C0)) {
        static const uint8_t kOrig[5] = {0x9C, 0x51, 0x52, 0x8B, 0x88};
        const bool ok = HookJmp("jetland cap routine", kRoutine, kOrig, 5, reinterpret_cast<const void*>(&RoutineThunk));
        if (!ok) Log("jetland: 12519E0 not redirected: C++ versions of the landing functions would use the asm cap");
    }
    Log("jetland: C++ landing speed cap active (JetEngines or MaxSpd >= %.1f; cap = StallSpd x %.2f%s)", g_minMaxSpd, g_factor,
        g_capMax > 0 ? ", max cap_max" : "");
}
long Clamped() { return g_clamped; }
}  // namespace ultra::jetland
