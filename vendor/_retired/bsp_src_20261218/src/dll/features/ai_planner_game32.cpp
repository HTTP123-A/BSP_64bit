#include "ai_game32.h"
#include "../ultra.h"
#include "hitch_probe.h"   // hitch_1412 DRAFT_1 (CHUA THU): HITCH_STAGE(K_AI)
#include <cstring>

namespace ultra::aiplanner {
namespace {
struct Counter {
    volatile LONG calls, fallback, disabled;
};
Counter counts[aip::AI_NHOOKS]{};
void* originals[aip::AI_NHOOKS]{};
unsigned intervals[aip::AI_NHOOKS]{};
}

extern "C" uint32_t __cdecl planner_dispatch(uint32_t id, aip::AiFrame* frame) {
    HITCH_STAGE(K_AI);
    Counter& c = counts[id];
    const unsigned count = static_cast<unsigned>(InterlockedIncrement(&c.calls));
    const auto& h = aip::AI_HOOKS[id];
    const unsigned interval = intervals[id];
    const bool disabled = InterlockedCompareExchange(&c.disabled, 0, 0) != 0;
    if (!disabled && (!interval || count % interval))
        return aip::aip_thunk_body(id, frame);

    // Only reviewed read-only functions with integer results get a trampoline.
    const auto address = reinterpret_cast<uint32_t>(originals[id]);
    const uint32_t expected = aip::aip_xcall(address, frame->ecx, frame->edx, frame->stack, h.nstack);
    if (!disabled) {
        const uint32_t actual = aip::aip_thunk_body(id, frame);
        const uint32_t mask = h.kind == aip::RK_AL ? 0xffu : ~0u;
        if (((actual ^ expected) & mask) == 0) return actual;
        if (!InterlockedExchange(&c.disabled, 1))
            Log("aiplanner %08X: exe=%08X port=%08X; using exe", h.va, expected, actual);
    }
    InterlockedIncrement(&c.fallback);
    return expected;
}
}  // namespace ultra::aiplanner

using ultra::aiplanner::planner_dispatch;
#define aip_thunk_body planner_dispatch
#include "ai_thunks32.inc"
#undef aip_thunk_body
static_assert(sizeof(AI_THUNKS) / sizeof(AI_THUNKS[0]) == aip::AI_NHOOKS);

namespace ultra::aiplanner {
bool InstallSite(unsigned id, uint32_t va, const uint8_t* bytes, size_t len, unsigned every) {
    if (id >= aip::AI_NHOOKS || aip::AI_HOOKS[id].va != va) return false;
    intervals[id] = every;
    if (every) {
        if (va != 0x7788B0 && va != 0x7788D0 && va != 0x9F52F0) {
            Log("aiplanner %08X: no read-only shadow check; keeping exe", va);
            return false;
        }
        auto* copy = static_cast<uint8_t*>(VirtualAlloc(nullptr, len + 5, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        if (!copy) return false;
        memcpy(copy, bytes, len);
        copy[len] = 0xE9;
        const uint32_t rel = va - reinterpret_cast<uint32_t>(copy) - 5;
        memcpy(copy + len + 1, &rel, sizeof rel);
        DWORD old;
        if (!VirtualProtect(copy, len + 5, PAGE_EXECUTE_READ, &old) ||
            !FlushInstructionCache(GetCurrentProcess(), copy, len + 5)) {
            VirtualFree(copy, 0, MEM_RELEASE);
            return false;
        }
        originals[id] = copy;
    }
    if (HookJmpCounted("aiplanner", va, bytes, len, reinterpret_cast<void*>(AI_THUNKS[id]), &counts[id].calls)) return true;
    if (originals[id]) VirtualFree(originals[id], 0, MEM_RELEASE);
    originals[id] = nullptr;
    return false;
}

void Report(CompStats& stats) {
    unsigned used = 0;
    for (auto& c : counts) {
        const unsigned n = static_cast<unsigned>(InterlockedCompareExchange(&c.calls, 0, 0));
        stats.calls += n;
        used += n != 0;
        stats.bad += InterlockedCompareExchange(&c.disabled, 0, 0);
        stats.fallback += static_cast<unsigned>(InterlockedCompareExchange(&c.fallback, 0, 0));
    }
    Log("BSPCHECK aiport_calls=%lld aiport_used=%u", stats.calls, used);
}
}  // namespace ultra::aiplanner
