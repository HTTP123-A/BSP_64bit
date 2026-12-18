// small_calls_core.h (claude3 modern_algos_1312, 13/12/2026; CHUA THU in game). Two small system calls asked far too often.
// Separate header so that the offline test runs exactly this code.
#pragma once
#include <windows.h>
#include <cstdint>

namespace small_calls {
using u32 = uint32_t;

// ---- "may I write [p, p+size)?" = the exe cave 0xCE1C00 (CACHEGUARD W2): VirtualQuery says committed, writable, no guard
// page, and the range ends inside that region. The cave remembers 4 regions for 1 ms; scenes write into many more buffers
// than 4 in turn, so it asked Windows again and again. Here: 256 places, found by the address's 64 KB block in one step.
// The trust time stays 1 ms by default (the cave's own rule: a device reset takes far longer than that).
struct Region { u32 base, end, time; };
struct RegionCache {
    static constexpr u32 kN = 256;
    Region r[kN];
    unsigned long long asked, queries, differ;
};
inline u32 InterruptTime() { return *reinterpret_cast<const volatile u32*>(0x7FFE0008); }   // 100 ns units, as the cave

inline bool QueryWritable(u32 p, u32 end, Region& out) {   // the cave's slow path, same tests
    MEMORY_BASIC_INFORMATION m;
    if (!VirtualQuery(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), &m, sizeof m)) return false;
    if (m.State != MEM_COMMIT || (m.Protect & PAGE_GUARD) || !(m.Protect & 0xCC)) return false;
    const u32 b = u32(reinterpret_cast<uintptr_t>(m.BaseAddress)), e = b + u32(m.RegionSize);
    if (end > e) return false;
    out.base = b;
    out.end = e;
    return true;
}
inline u32 Writable(RegionCache& c, u32 p, u32 size, u32 trust100ns, bool verify) {
    if (!p) return 0;
    const u32 end = p + size;
    if (end < p) return 0;
    ++c.asked;
    Region& r = c.r[((p >> 16) ^ (p >> 24)) & (RegionCache::kN - 1)];
    const u32 now = InterruptTime();
    if (now - r.time < trust100ns && p >= r.base && end <= r.end) {
        if (verify) { Region t; if (!QueryWritable(p, end, t)) ++c.differ; }
        return 1;
    }
    ++c.queries;
    if (!QueryWritable(p, end, r)) return 0;
    r.time = InterruptTime();
    return 1;
}

// ---- XInputGetState on a pad that is not plugged in: the XInput dll opens registry keys and asks the driver each time
// (about 0.2 ms per frame). After "not connected" the same pad number is asked again only every `againMs` ms; the answer in
// between is the same error code, and like the real call it leaves the caller's state block alone.
using XiGet = DWORD(WINAPI*)(DWORD, void*);
struct Pads { DWORD next[4]; bool off[4]; unsigned long long asked, real; };
inline DWORD PadState(Pads& pads, XiGet real, DWORD user, void* state, DWORD againMs) {
    ++pads.asked;
    if (user < 4 && pads.off[user] && LONG(GetTickCount() - pads.next[user]) < 0) return ERROR_DEVICE_NOT_CONNECTED;
    ++pads.real;
    const DWORD r = real(user, state);
    if (user < 4) {
        pads.off[user] = r == ERROR_DEVICE_NOT_CONNECTED;
        pads.next[user] = GetTickCount() + againMs;
    }
    return r;
}
}  // namespace small_calls
