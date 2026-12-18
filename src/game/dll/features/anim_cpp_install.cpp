// anim_cpp_install.cpp - [anim_cpp]: readable animation and model functions (modules/anim_cpp, checked against the game's own code by tools/harness/anim_fuzz.py)
// take the place of their machine translations (model_anim). Built like gui_cpp_install.cpp. CHUA THU (not flown).
//   [anim_cpp]
//   enabled=0        0 = translations as before | 1 = the C++ | 2 = compare: functions that only read run both ways (old result used), the others stay old
//   skip=            packages or addresses left alone, e.g. skip=trace,0xB92500
// Installed after every other hook and only where the jump at the address is still the one of model_anim: a function taken over by another part of the DLL
// (frame_cost_calls), or by nobody, is left alone. Log: one line per package, at exit "BSPCHECK anim_cpp_..." and the calls of each function.
#include "ultra.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>

extern "C" {
extern volatile long ma32_direct_on;
int ma32_direct_build();
}

namespace ultra::animcpp {
namespace {
constexpr int kMax = 256;
struct Counters { volatile long calls, bad; uintptr_t old; };
Counters g_count[kMax];
}  // namespace
struct Row { uintptr_t va; const char *owner, *name; const void *replace, *compare; unsigned pop; int index; };
struct Package { const char* name; const Row* rows; int count; };

template <class... A> constexpr unsigned stackBytes(unsigned registers) {
    unsigned bytes = 0, k = 0;
    ((bytes += k++ < registers ? 0u : static_cast<unsigned>((sizeof(A) + 3) & ~size_t(3))), ...);
    return bytes;
}
// what stands at the game's address: counts, then runs the C++ (replace) or both (compare: only functions that write nothing)
template <auto F, int I, class T = decltype(F)> struct Hook;
#define ANIM_HOOK(CONVENTION, POP)                                                                             \
    template <auto F, int I, class R, class... A> struct Hook<F, I, R(CONVENTION*)(A...)> {                   \
        static constexpr unsigned pop = POP;                                                                  \
        static R CONVENTION replace(A... a) { ++g_count[I].calls; return F(a...); }                           \
        static R CONVENTION compare(A... a) {                                                                 \
            ++g_count[I].calls;                                                                               \
            const auto old = reinterpret_cast<R(CONVENTION*)(A...)>(g_count[I].old);                          \
            if constexpr (std::is_void_v<R>) old(a...);                                                       \
            else {                                                                                            \
                const R before = old(a...), now = F(a...);                                                    \
                if (std::memcmp(&before, &now, sizeof(R)) != 0 && !(before != before && now != now)) ++g_count[I].bad; \
                return before;                                                                                \
            }                                                                                                 \
        }                                                                                                     \
    };
ANIM_HOOK(__fastcall, stackBytes<A...>(2))
ANIM_HOOK(__stdcall, stackBytes<A...>(0))
ANIM_HOOK(__cdecl, 0)
#define ANIM_ROW(VA, OWNER, FN, NAME, RESULT) ANIM_ROW_(VA, OWNER, FN, NAME, __COUNTER__)
#define ANIM_ROW_(VA, OWNER, FN, NAME, I) {VA, OWNER, NAME, reinterpret_cast<const void*>(&ultra::animcpp::Hook<&FN, I>::replace), reinterpret_cast<const void*>(&ultra::animcpp::Hook<&FN, I>::compare), ultra::animcpp::Hook<&FN, I>::pop, I},
}  // namespace ultra::animcpp

#include "anim_packages.inc"

namespace ultra::animcpp {
namespace {
struct Keep { uintptr_t va; unsigned keep, xmm, pure; };
const Keep kKeep[] = {
#include "anim_keep.inc"
    {0, 0, 0, 0}};
const Keep& keepOf(uintptr_t va) {
    for (const Keep& k : kKeep) if (k.va == va) return k;
    return kKeep[sizeof kKeep / sizeof kKeep[0] - 1];
}
int g_mode, g_installed, g_rows;

bool skipped(const char* list, const char* package, uintptr_t va) {
    char word[64];
    for (const char* p = list; *p;) {
        while (*p == ',' || *p == ' ') ++p;
        size_t n = strcspn(p, ", ");
        if (n && n < sizeof word) {
            memcpy(word, p, n); word[n] = 0;
            if (!_stricmp(word, package) || strtoul(word, nullptr, 16) == va) return true;
        }
        p += n;
    }
    return false;
}

void Report(CompStats& s) {
    long long calls = 0, bad = 0;
    int used = 0;
    for (const Package& p : kPackages) for (int i = 0; i < p.count; ++i) {
        const Counters& c = g_count[p.rows[i].index];
        calls += static_cast<unsigned long>(c.calls); bad += c.bad; used += c.calls != 0;
    }
    s.calls = calls; s.bad = bad; s.mode = g_mode == 2 ? "compare" : "replace";
    Log("BSPCHECK anim_cpp_mode=%d anim_cpp_on=%d anim_cpp_rows=%d anim_cpp_used=%d anim_cpp_calls=%lld anim_cpp_bad=%lld", g_mode, g_installed, g_rows, used, calls, bad);
    for (const Package& p : kPackages) {
        char line[900]; int n = 0; line[0] = 0;
        for (int i = 0; i < p.count; ++i) {
            const Counters& c = g_count[p.rows[i].index];
            if (c.bad) Log("anim_cpp: %08X %s DIFFERENT %ld of %lu", static_cast<unsigned>(p.rows[i].va), p.rows[i].name, c.bad, static_cast<unsigned long>(c.calls));
            if (c.calls && n < static_cast<int>(sizeof line) - 32) n += snprintf(line + n, sizeof line - n, " %X=%lu", static_cast<unsigned>(p.rows[i].va), static_cast<unsigned long>(c.calls));
        }
        if (n) Log("anim_cpp %s calls:%s", p.name, line);
    }
}
// Where the jump at va goes. Equal to the target HookOwner recorded = still that module's hook. (HookIsOurs knows only targets inside this DLL and
// the keep-registers arena; model_anim jumps to stubs in pages of its own.)
bool jumpTarget(uintptr_t va, uintptr_t* to) {
    const auto* p = reinterpret_cast<const uint8_t*>(va);
    if (*p != 0xE9) return false;
    int32_t rel;
    memcpy(&rel, p + 1, 4);
    *to = va + 5 + static_cast<uintptr_t>(rel);
    return true;
}
}  // namespace

void Install() {
    g_mode = IniInt("anim_cpp", "enabled", 0);
    if (g_mode != 1 && g_mode != 2) return;
    char skip[512];
    IniString("anim_cpp", "skip", "", skip, sizeof skip);
    for (const Package& p : kPackages) {
        int on = 0;
        g_rows += p.count;
        for (int i = 0; i < p.count; ++i) {
            const Row& r = p.rows[i];
            if (r.index >= kMax || skipped(skip, p.name, r.va)) continue;
            const Keep& k = keepOf(r.va);
            if (g_mode == 2 && !k.pure) continue;
            uintptr_t old = 0, now = 0;
            const char* const owner = HookOwner(r.va, &old);
            if (!owner || strncmp(owner, r.owner, strlen(r.owner)) != 0 || !jumpTarget(r.va, &now) || now != old) {
                Log("anim_cpp: %08X %s belongs to %s, not to %s: left alone", static_cast<unsigned>(r.va), r.name, owner ? owner : "the game", r.owner);
                continue;
            }
            g_count[r.index].old = old;
            const void* const target = HookKeepThunk(r.va, k.keep, r.pop, k.xmm, g_mode == 2 ? r.compare : r.replace);
            if (!target || !HookRetarget(r.name, r.va, target, &g_count[r.index].calls)) continue;
            ++on;
        }
        g_installed += on;
        Log("anim_cpp: %s %d of %d functions", p.name, on, p.count);
    }
    // translated functions call each other through a table without passing the game address: forget the rows that are ours now
    if (g_installed && ma32_direct_on) Log("anim_cpp: model_anim direct table rebuilt, %d rows", ma32_direct_build());
    if (g_installed) CompRegister("anim_cpp", g_mode == 2 ? "compare" : "replace", &Report);
    Log("anim_cpp: enabled=%d, %d of %d installed - CHUA THU", g_mode, g_installed, g_rows);
}
}  // namespace ultra::animcpp
