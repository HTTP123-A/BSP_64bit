// geom2_install.cpp - [math_geom] geom2 (stage11_wire_1412, agent B, 14/12/2026). CHUA THU trong game.
// Rows 10..12 (agent E): 85E4D0 / 480A90 / 92D000 of mgf_geom3.h (agent D), same rest_lift owner check; 92D000 calls the exe child
// 00903860 on Game32Env in both modes (compare runs that child twice; it writes only *h, a local).
// The 10 clean functions of modules/math_geom/src/mgf_geom2.h (stage11_math_1412 agent rl, proven bit-exact against the exe code
// at PC24 and PC53) take the place of the machine translation that [rest_lift] replace=1 runs at these addresses today.
//   [math_geom]
//   geom2=0       0 = nothing | 1 = replace | 2 = compare: the old target and the clean one both run, every return / written word is
//                 compared bit for bit (NaN bits too), the first 20 differences are logged, the game gets the OLD result
//   geom2_exe=0   1 = also hook an address that nobody hooked (vanilla bytes, prolog checked; compare then runs the exe's own code
//                 through a trampoline). 0 = only the jumps of rest_lift are taken over.
// Owner check (gui_cpp_install.cpp pattern): HookOwner(va) must name "rest_lift " and the E9 at va must still lead to the target
// rest_lift recorded; then HookRetarget(va, our thunk) and the old target (rest_lift entry or its keep-registers thunk) is what
// compare mode calls. An address owned by anyone else (fast_leaves, b8, camera ports, frame_cost, ...) is left alone with a log line.
// No HookKeepThunk: the thunks (geom2_entries.h) keep eax (unless it is the result), ecx, edx and xmm0-7 themselves.
// Installed in main.cpp after rest_lift and every installer that may take over a rest_lift jump (frame_cost), before gui_cpp,
// fast_leaves and direct_calls (dcall drops a rest_lift row whose E9 no longer leads to rest_lift's stub, so direct calls into the
// machine translation stop too).
#include "ultra.h"
#include <cstdio>
#include <cstring>
#include "geom2_entries.h"

namespace ultra::geom2inst {
namespace {
int g_mode, g_hooked;
volatile long g_logs;
uint8_t* g_tramp;
size_t g_trampUsed;

void __cdecl LogDiff(int row, const char* what, uint32_t at, uint64_t old, uint64_t now) {
    if (InterlockedIncrement(&g_logs) > 20) return;
    unsigned short cw;   // same thread, CW unchanged since the call: the precision both ways ran at
    __asm fnstcw cw
    Log("geom2: DIFF %08X %s pc=%s %s at %08X old %08X%08X clean %08X%08X", static_cast<unsigned>(geom2::kRow[row].va), geom2::kRow[row].name,
        ((cw >> 8) & 2u) ? "53" : "24", what, static_cast<unsigned>(at), static_cast<unsigned>(old >> 32), static_cast<unsigned>(old),
        static_cast<unsigned>(now >> 32), static_cast<unsigned>(now));
}
// geom2_diff_1412: inputs of the first 5 calls that differ (taken before the old target ran)
void __cdecl LogInputs(int row, const geom2::Snap& s) {
    char line[400];
    int n = snprintf(line, sizeof line, "geom2: DIFF-IN %08X %s cw=%04X pc=%s ecx=%08X edx=%08X eax=%08X ret=%08X args=%08X,%08X,%08X,%08X,%08X,%08X",
                     static_cast<unsigned>(geom2::kRow[row].va), geom2::kRow[row].name, s.cw, ((s.cw >> 8) & 2u) ? "53" : "24", s.f.ecx, s.f.edx,
                     s.f.eax, s.f.ret, s.f.a[0], s.f.a[1], s.f.a[2], s.f.a[3], s.f.a[4], s.f.a[5]);
    if (n > 0 && s.n > 0 && n < static_cast<int>(sizeof line)) {
        n += snprintf(line + n, sizeof line - n, " %s=", row == 10 ? "in" : "step,start");
        for (int k = 0; k < s.n && n > 0 && n < static_cast<int>(sizeof line) - 10; ++k)
            n += snprintf(line + n, sizeof line - n, k ? ",%08X" : "%08X", s.w[k]);
    }
    Log("%s", line);
}
void Report(CompStats& s) {
    long long calls = 0, diff = 0;
    char line[400]; int n = 0; line[0] = 0;
    for (int i = 0; i < geom2::kRows; ++i) {
        const geom2::Counters& c = geom2::g_count[i];
        calls += static_cast<unsigned long>(c.calls); diff += c.diff;
        if (c.calls && n < static_cast<int>(sizeof line) - 40)
            n += snprintf(line + n, sizeof line - n, " %X=%lu/%ld", static_cast<unsigned>(geom2::kRow[i].va), static_cast<unsigned long>(c.calls), c.diff);
    }
    s.calls = calls; s.bad = diff; s.mode = g_mode == 2 ? "compare" : "replace";
    Log("BSPCHECK geom2_mode=%d geom2_hooked=%d geom2_calls=%lld geom2_diff=%lld", g_mode, g_hooked, calls, diff);
    if (n) Log("geom2 calls/diff:%s", line);
}
bool jumpTarget(uintptr_t va, uintptr_t* to) {
    const auto* p = reinterpret_cast<const uint8_t*>(va);
    if (*p != 0xE9) return false;
    int32_t rel;
    memcpy(&rel, p + 1, 4);
    *to = va + 5 + static_cast<uintptr_t>(rel);
    return true;
}
// exe-original hook in compare mode: the prolog (position independent: sub esp / fld / mov / xorps / push) + jmp back
void* Trampoline(const geom2::Row& r) {
    constexpr size_t kSize = 4096;
    if (!g_tramp) {
        g_tramp = static_cast<uint8_t*>(VirtualAlloc(nullptr, kSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_tramp) return nullptr;
    }
    if (g_trampUsed + 32 > kSize) return nullptr;
    uint8_t* const t = g_tramp + g_trampUsed;
    g_trampUsed += 32;
    memcpy(t, r.prolog, r.n);
    t[r.n] = 0xE9;
    const int32_t rel = static_cast<int32_t>((r.va + r.n) - (reinterpret_cast<uintptr_t>(t) + r.n + 5));
    memcpy(t + r.n + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, r.n + 5u);
    return t;
}
}  // namespace

void Install() {
    g_mode = IniInt("math_geom", "geom2", 0);
    if (g_mode != 1 && g_mode != 2) return;
    const bool exe = IniInt("math_geom", "geom2_exe", 0) != 0;
    geom2::g_diff = &LogDiff;
    geom2::g_inputs = &LogInputs;
    for (int i = 0; i < geom2::kRows; ++i) {
        const geom2::Row& r = geom2::kRow[i];
        const void* const thunk = reinterpret_cast<const void*>(g_mode == 2 ? r.compare : r.replace);
        char nm[80];
        snprintf(nm, sizeof nm, "geom2 %s", r.name);
        uintptr_t old = 0, now = 0;
        const char* const owner = HookOwner(r.va, &old);
        if (owner && strncmp(owner, "rest_lift ", 10) == 0 && jumpTarget(r.va, &now) && now == old) {
            geom2::g_count[i].old = old;
            if (HookRetarget(nm, r.va, thunk, &geom2::g_count[i].calls)) {
                ++g_hooked;
                Log("geom2: %08X %s taken over from %s (old target %08X)", static_cast<unsigned>(r.va), r.name, owner, static_cast<unsigned>(old));
            }
            continue;
        }
        if (!owner && exe && memcmp(reinterpret_cast<const void*>(static_cast<uintptr_t>(r.va)), r.prolog, r.n) == 0) {
            void* const tr = g_mode == 2 ? Trampoline(r) : nullptr;
            if (g_mode == 2 && !tr) { Log("geom2: %08X %s trampoline FAILED, left alone", static_cast<unsigned>(r.va), r.name); continue; }
            geom2::g_count[i].old = reinterpret_cast<uintptr_t>(tr);
            if (HookJmpCounted(nm, r.va, r.prolog, r.n, thunk, &geom2::g_count[i].calls)) {   // refuses leaves / ret_bad / inner_patch rows
                ++g_hooked;
                Log("geom2: %08X %s hooked over the exe's own code (geom2_exe=1)", static_cast<unsigned>(r.va), r.name);
            }
            continue;
        }
        Log("geom2: %08X %s belongs to %s (jump %s), not to rest_lift: left alone", static_cast<unsigned>(r.va), r.name,
            owner ? owner : "the game", !owner ? "none" : (jumpTarget(r.va, &now) && now == old) ? "as recorded" : "changed since");
    }
    if (g_hooked) CompRegister("geom2", g_mode == 2 ? "compare" : "replace", &Report);
    Log("geom2: mode=%d geom2_exe=%d, %d of %d functions installed - CHUA THU", g_mode, exe ? 1 : 0, g_hooked, geom2::kRows);
}
}  // namespace ultra::geom2inst
