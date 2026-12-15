// lua_cpp_install.cpp - [lua_cpp]: readable Lua helpers, script events, mission rules and script functions (modules/lua_cpp, compared with the game's own code by
// tools/harness/gui_fuzz.py, FUZZ_MODULE=lua_cpp) take the place of their machine translations (lua_lift) or of the game's code.
//   [lua_cpp]
//   enabled=0        0 = as before | 1 = the C++, and the new functions Ultra.* of new_functions.h | 2 = compare: functions that only read run both ways
//   skip=            packages or addresses left alone, e.g. skip=script_bindings,0x8A9730
// Runs after every other hook, and only where the jump at the address is still the one of the module named in the row.
// Rows of module "exe" are script functions nobody has translated: their entry in the game's table {name, function} (0xE0B7B8, 560 entries) is pointed at the C++
// before the Lua states are made; no byte of code changes. An entry that another part of the DLL already changed is left alone.
// A Lua error leaves these functions by longjmp: /EHsc runs the destructors of the local objects then too (tools/harness/lua_longjmp_test.cpp).
#include "ultra.h"
#include "luabridge.h"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>

namespace ultra::luacpp {
namespace {
constexpr int kMax = 1024;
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
#define GUI_HOOK(CONVENTION, POP)                                                                             \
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
GUI_HOOK(__fastcall, stackBytes<A...>(2))
GUI_HOOK(__stdcall, stackBytes<A...>(0))
GUI_HOOK(__cdecl, 0)
#define GUI_ROW(VA, OWNER, FN, NAME, RESULT) GUI_ROW_(VA, OWNER, FN, NAME, __COUNTER__)
#define GUI_ROW_(VA, OWNER, FN, NAME, I) {VA, OWNER, NAME, reinterpret_cast<const void*>(&ultra::luacpp::Hook<&FN, I>::replace), reinterpret_cast<const void*>(&ultra::luacpp::Hook<&FN, I>::compare), ultra::luacpp::Hook<&FN, I>::pop, I},
}  // namespace ultra::luacpp

#include "module_packages.inc"
#include "new_functions.h"

namespace ultra::luacpp {
namespace {
struct Keep { uintptr_t va; unsigned keep, xmm, pure; };
const Keep kKeep[] = {
#include "module_keep.inc"
    {0, 0, 0, 0}};
const Keep& keepOf(uintptr_t va) {
    for (const Keep& k : kKeep) if (k.va == va) return k;
    return kKeep[sizeof kKeep / sizeof kKeep[0] - 1];
}
// the registers features/keepregs.inc keeps for these functions (callers after a vtable-free path the generator does not follow)
unsigned keepMore(uintptr_t va) {
    if (va == 0x8890F0 || va == 0x8DA130 || va == 0x8DA140) return 6;
    return va == 0x5C9B10 || va == 0x5EE440 ? 2 : 0;
}
// the game's table of script functions: points the entry of this function at the C++
struct Entry { const char* name; uintptr_t function; };
bool swapEntry(const Row& r) {
    if (*reinterpret_cast<const uint8_t*>(r.va) == 0xE9) return false;       // somebody else's hook at the function itself
    Entry* const table = reinterpret_cast<Entry*>(0xE0B7B8);
    for (int i = 0; i < 560; ++i) {
        if (table[i].function != r.va) continue;
        DWORD old;
        if (!VirtualProtect(&table[i].function, sizeof(uintptr_t), PAGE_READWRITE, &old)) return false;
        table[i].function = reinterpret_cast<uintptr_t>(r.replace);
        VirtualProtect(&table[i].function, sizeof(uintptr_t), old, &old);
        return true;
    }
    return false;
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
    Log("BSPCHECK lua_cpp_mode=%d lua_cpp_on=%d lua_cpp_rows=%d lua_cpp_used=%d lua_cpp_calls=%lld lua_cpp_bad=%lld", g_mode, g_installed, g_rows, used, calls, bad);
    for (const Package& p : kPackages) {
        char line[900]; int n = 0; line[0] = 0;
        for (int i = 0; i < p.count; ++i) {
            const Counters& c = g_count[p.rows[i].index];
            if (c.bad) Log("lua_cpp: %08X %s DIFFERENT %ld of %lu", static_cast<unsigned>(p.rows[i].va), p.rows[i].name, c.bad, static_cast<unsigned long>(c.calls));
            if (c.calls && n < static_cast<int>(sizeof line) - 32) n += snprintf(line + n, sizeof line - n, " %X=%lu", static_cast<unsigned>(p.rows[i].va), static_cast<unsigned long>(c.calls));
        }
        if (n) Log("lua_cpp %s calls:%s", p.name, line);
    }
}
// Where the jump at va goes. Equal to the target HookOwner recorded = still that module's hook. (HookIsOurs knows only targets inside this DLL and
// the keep-registers arena; ui_menu and others jump to stubs in pages of their own.)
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
    g_mode = IniInt("lua_cpp", "enabled", 0);
    if (g_mode != 1 && g_mode != 2) return;
    char skip[512];
    IniString("lua_cpp", "skip", "", skip, sizeof skip);
    for (const Package& p : kPackages) {
        int on = 0;
        g_rows += p.count;
        for (int i = 0; i < p.count; ++i) {
            const Row& r = p.rows[i];
            if (r.index >= kMax || skipped(skip, p.name, r.va)) continue;
            const Keep& k = keepOf(r.va);
            if (!strcmp(r.owner, "exe")) {
                if (g_mode != 1) continue;
                if (swapEntry(r)) ++on;
                else Log("lua_cpp: %08X %s: the script table does not point at the game's function: left alone", static_cast<unsigned>(r.va), r.name);
                continue;
            }
            if (g_mode == 2 && !k.pure) continue;
            uintptr_t old = 0, now = 0;
            const char* const owner = HookOwner(r.va, &old);
            if (!owner || strncmp(owner, r.owner, strlen(r.owner)) != 0 || !jumpTarget(r.va, &now) || now != old) {
                Log("lua_cpp: %08X %s belongs to %s, not to %s: left alone", static_cast<unsigned>(r.va), r.name, owner ? owner : "the game", r.owner);
                continue;
            }
            g_count[r.index].old = old;
            const void* const target = HookKeepThunk(r.va, k.keep | keepMore(r.va), r.pop, k.xmm, g_mode == 2 ? r.compare : r.replace);
            if (!target || !HookRetarget(r.name, r.va, target, &g_count[r.index].calls)) continue;
            ++on;
        }
        g_installed += on;
        Log("lua_cpp: %s %d of %d functions", p.name, on, p.count);
    }
    if (g_mode == 1 && !skipped(skip, "new_functions", 0xFFFFFFFF)) {
#define LUA_NEW(NAME, FN) luab::Add(NAME, reinterpret_cast<lua::CFunction>(&ultra::luacpp::Hook<&lua_cpp::new_functions::FN, __COUNTER__>::replace));
#include "new_functions.inc"
#undef LUA_NEW
        luab::Install();
    }
    if (g_installed) CompRegister("lua_cpp", g_mode == 2 ? "compare" : "replace", &Report);
    Log("lua_cpp: enabled=%d, %d of %d installed - CHUA THU", g_mode, g_installed, g_rows);
}
}  // namespace ultra::luacpp
