// frame_cost_calls_ac.h - [frame_cost] calls_p1 bodies (part 1, rows 16-20): app_core clock / job pool / singletons (claude2 frame_cost_1312,
// 13/12/2026). CHUA THU trong game. Included once by frame_cost_calls_core.h (DLL: frame_cost_calls.cpp; offline test: test_fc.cpp).
#pragma once

extern "C" {
using fcc::u8; using fcc::u32; using fcc::M;

// BEE080 thiscall FrameClock_SampleRawTimestamp(u32 out[4]) ret 4 -> out. Paused (+69): the frozen sample +20..+2C; else
// QueryPerformanceCounter (import slot CE2270, read per call as the exe) and the clock's frequency +60/+64. Loads and stores in the exe's order.
u32 __fastcall fcc_bee080(u32 self, u32, u32 out) {
    if (M<u8>(self + 0x69)) {
        const u32 a = M<u32>(self + 0x20), b = M<u32>(self + 0x24);
        M<u32>(out) = a;
        const u32 c = M<u32>(self + 0x28);
        M<u32>(out + 4) = b;
        const u32 d = M<u32>(self + 0x2C);
        M<u32>(out + 8) = c;
        M<u32>(out + 0xC) = d;
        return out;
    }
    u32 q[2];
    reinterpret_cast<int(__stdcall*)(u32*)>(static_cast<uintptr_t>(M<u32>(0xCE2270)))(q);
    M<u32>(out) = q[0];
    const u32 lo = M<u32>(self + 0x60);
    M<u32>(out + 4) = q[1];
    const u32 hi = M<u32>(self + 0x64);
    M<u32>(out + 8) = lo;
    M<u32>(out + 0xC) = hi;
    return out;
}
void fcc_check_bee080(fcc::Frame& f) {                 // the counter moves: the exe code runs once, the frozen / frequency words are checked
    const bool paused = M<u8>(f.ecx + 0x69) != 0;
    u32 want[4] = {M<u32>(f.ecx + 0x20), M<u32>(f.ecx + 0x24), M<u32>(f.ecx + 0x28), M<u32>(f.ecx + 0x2C)};
    if (!paused) { want[2] = M<u32>(f.ecx + 0x60); want[3] = M<u32>(f.ecx + 0x64); }
    f.eax = fcc::OldThis<u32>(fcc::FCC_BEE080, f.ecx, f.edx, f.a[0]);
    const bool overlap = f.a[0] < f.ecx + 0x70 && f.ecx < f.a[0] + 16;   // out inside the clock: the words read before are not a prediction
    f.ok = f.eax == f.a[0] && (overlap || (M<u32>(f.a[0] + 8) == want[2] && M<u32>(f.a[0] + 0xC) == want[3] &&
                                           (!paused || (M<u32>(f.a[0]) == want[0] && M<u32>(f.a[0] + 4) == want[1]))));
}

// BE3020 thiscall FrameJobPool_Enqueue(fn, arg) ret 8: entry n (+20) of the 8-byte table at +24 = (fn, arg), n + 1. EAX = n.
u32 __fastcall fcc_be3020(u32 self, u32, u32 fn, u32 arg) {
    const u32 n = M<u32>(self + 0x20);
    M<u32>(self + n * 8 + 0x24) = fn;
    M<u32>(self + n * 8 + 0x28) = arg;
    M<u32>(self + 0x20) += 1;
    return n;
}
void fcc_check_be3020(fcc::Frame& f) {
    const u32 n = M<u32>(f.ecx + 0x20);
    f.eax = fcc::OldThis<u32>(fcc::FCC_BE3020, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = f.eax == n && M<u32>(f.ecx + 0x20) == n + 1 && M<u32>(f.ecx + n * 8 + 0x24) == f.a[0] && M<u32>(f.ecx + n * 8 + 0x28) == f.a[1];
}

// 4C1130 / 424C40 / 419CC0 SomeSingleton_Get() -> the global; the first call (global 0: lock, new, constructor, exit registration under SEH)
// runs the exe's own code through the trampoline (fcc_fallback).
}  // extern "C"
namespace fcc {
template <int Id, fcc::u32 Global> __forceinline fcc::u32 fcc_singleton(fcc::u32 self, fcc::u32 edx) {
    const fcc::u32 g = fcc::M<fcc::u32>(Global);
    if (g) return g;
    ++fcc_fallback[Id];
    return fcc::OldThis<fcc::u32>(Id, self, edx);
}
}  // namespace fcc
extern "C" {
u32 __fastcall fcc_4c1130(u32 self, u32 edx) { return fcc::fcc_singleton<fcc::FCC_4C1130, 0x109CF08u>(self, edx); }
u32 __fastcall fcc_424c40(u32 self, u32 edx) { return fcc::fcc_singleton<fcc::FCC_424C40, 0xF8753Cu>(self, edx); }
u32 __fastcall fcc_419cc0(u32 self, u32 edx) { return fcc::fcc_singleton<fcc::FCC_419CC0, 0x1090AA8u>(self, edx); }
void fcc_check_singleton(fcc::Frame& f) {
    const u32 want = f.id == fcc::FCC_4C1130 ? M<u32>(0x109CF08u) : f.id == fcc::FCC_424C40 ? M<u32>(0xF8753Cu) : M<u32>(0x1090AA8u);
    f.eax = fcc::OldThis<u32>(f.id, f.ecx, f.edx);
    f.ok = !want || f.eax == want;
}
}  // extern "C"
