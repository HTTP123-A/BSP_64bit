// ll_install.cpp (claude3 g4_install_lua_1212, rewritten by y_lua_lift_unlock 12/12): installs the lua_lift machine lift into
// bsp_ultra.dll, same recipe as effect_install.cpp. CHUA THU in game.
// Sites: the LL32_HOOKABLE rows of modules/lua_lift/src/ll_game32.cpp (one verdict per site in modules/lua_lift/out/unlock.tsv).
// LL32_EH rows (functions with a C++ EH frame) run on the guest path (src/ll_guest32.cpp: exe-layout frame on the real stack, the
// exe's own unwind funclets) and are only installed with seh=1.
// Gates: owners (phylift wins its three VAs), kept registers (features/keepregs.inc; needs [hook] preserve_regs=1 unless the stub
// restores them), HookJmp's byte check (ret_bad / livein_bad, a patched prologue).
// LL32_PARTIAL rows (no mismatch against the exe, but call sites the test never reached) need partial=1.
// [lua_lift] replace=1 (default 0), seh=0, partial=0, groups=0x3F (bit k = gk), sites=, exclude= (hex VA lists), fail_break=0, keep_check=1.
// NOT [lua] (that section is the Lua sandbox).
#include "../ultra.h"
#include "../../modules/lift_lab/bsp_lift_lab.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
struct LlSiteView {   // = struct Ll32Site in modules/lua_lift/src/ll_game32.cpp (layout only; own name, no ODR clash)
    int idx; uint32_t va; char conv; uint8_t pop; uint8_t group; uint8_t flags;
    void* lift_entry; void* hand_entry; const char* name; const char* why; uint8_t n; uint8_t prolog[16];
};
const LlSiteView* ll32_site(int i);
extern const int ll32_nsites;
extern void* ll32_orig[];
extern void(__cdecl* ll32_fail_hook)(int site, uint32_t va, uint32_t got, uint32_t want);
void* ll32_entry(int i);
extern volatile long ll32_calls[];
int ll32_want(int i);
int ll32_set_option(const char* key, const char* val);
void ll32_stats(long long* calls, long long* esp_bad, long long* fallback);
extern volatile long ll32_left[];      // frames a Lua error / C++ throw left behind, per site
extern volatile long ll32_guest_max;   // deepest use of a private host stack (bytes) on the EH path
}

namespace ultra::lualiftport {
namespace {
constexpr uint8_t kHookable = 1, kTrampOk = 2, kEh = 32, kPartial = 64;   // = LL32_HOOKABLE / LL32_TRAMP_OK / LL32_EH / LL32_PARTIAL

// Registers the exe callers keep across the call (features/keepregs.inc 12/12: 1 eax | 2 edx | 4 ecx) for the hookable
// lua_lift sites. Re-check with keepregs_table.py when the module is regenerated.
struct Keep { uint32_t va; unsigned keep; };
constexpr Keep kKeep[] = {
    {0x008890F0u, 6u}, {0x008DA130u, 6u}, {0x008DA140u, 6u}, {0x00A672D0u, 4u}, {0x00C43CA0u, 1u},
    {0x005C9B10u, 2u}, {0x005EE440u, 2u},   // EH path
};
// VAs of the lua_lift table another installer hooks while it is on. lua_binding is not listed: it swaps registry slots, so its
// port simply runs instead of the exe function (and may still call it).
struct Owner { uint32_t va; const char* who; };
constexpr Owner kOwners[] = {
    // physics_port lift (features/phy_lift_hooks.inc, [physics_port] replace=1 + enable_mask)
    {0x00891D50u, "phylift"}, {0x008A3E70u, "phylift"}, {0x008A4C90u, "phylift"},
};
bool OwnerOn(const char* who) {
    if (!strcmp(who, "phylift")) return IniInt("physics_port", "replace", 0) && (IniInt("physics_port", "enable_mask", 0) & 7);
    return true;
}
const char* OwnedBy(uint32_t va) {
    for (const Owner& o : kOwners)
        if (o.va == va && OwnerOn(o.who)) return o.who;
    return nullptr;
}
unsigned KeepOf(uint32_t va) {
    for (const Keep& k : kKeep) if (k.va == va) return k.keep;
    return 0;
}
// Registers the stub's normal path restores before "add esp, 156" (stub_keep.py: mov eax,[esp+144] / mov ecx,[esp+148] /
// mov edx,[esp+152]). Returns a keep mask (1 eax | 2 edx | 4 ecx); 0x80 = stub shape not recognised.
unsigned StubRestores(const void* entry) {
    const uint8_t* p = static_cast<const uint8_t*>(entry);
    if (p[0] == 0xE9) { int32_t rel; memcpy(&rel, p + 1, 4); p = p + 5 + rel; }   // incremental-link jump
    unsigned got = 0;
    for (int i = 0; i < 512; ++i) {
        if (p[i] == 0x81 && p[i + 1] == 0xC4 && p[i + 2] == 0x9C && !p[i + 3] && !p[i + 4] && !p[i + 5]) return got;
        if (p[i] == 0x8B && p[i + 2] == 0x24 && !p[i + 4] && !p[i + 5] && !p[i + 6]) {
            if (p[i + 1] == 0x84 && p[i + 3] == 0x90) got |= 1;   // mov eax, [esp+144]
            if (p[i + 1] == 0x94 && p[i + 3] == 0x98) got |= 2;   // mov edx, [esp+152]
            if (p[i + 1] == 0x8C && p[i + 3] == 0x94) got |= 4;   // mov ecx, [esp+148]
        }
    }
    return 0x80;
}

volatile LONG g_ok, g_tramp, g_espLogs;
void __cdecl LogLlEsp(int site, uint32_t va, uint32_t got, uint32_t want) {
    if (InterlockedIncrement(&g_espLogs) <= 20)
        Log("LLESP site=%d va=%08X esp got=%08X want=%08X", site, va, got, want);
}
constexpr size_t kPool = 0x3000;   // 251 sites * 32 bytes
uint8_t* g_pool; size_t g_poolUsed;
void* Trampoline(const uint8_t* bytes, size_t len, uintptr_t cont) {   // whole original prologue + jmp back (TRAMP_OK)
    if (!g_pool) {
        g_pool = static_cast<uint8_t*>(VirtualAlloc(nullptr, kPool, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (!g_pool) return nullptr;
    }
    if (g_poolUsed + 32 > kPool || len > 16) return nullptr;
    uint8_t* t = g_pool + g_poolUsed; g_poolUsed += 32;
    memcpy(t, bytes, len);
    t[len] = 0xE9; const int32_t rel = static_cast<int32_t>(cont - (reinterpret_cast<uintptr_t>(t) + len + 5)); memcpy(t + len + 1, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, len + 5);
    return t;
}
void Comp(CompStats& s) {
    long long calls = 0, espBad = 0, fallback = 0;
    ll32_stats(&calls, &espBad, &fallback);
    long left = 0;
    for (int i = 0; i < ll32_nsites; i++) left += ll32_left[i];
    s.calls = calls; s.fallback = fallback; s.bad = espBad; s.mode = "replace";
    Log("LLSTAT calls=%lld esp_bad=%lld fallback=%lld left=%ld guest_max=%ld", calls, espBad, fallback, left, ll32_guest_max);
    Log("BSPCHECK lualiftport_hooked=%ld lualiftport_calls=%lld lualiftport_esp_bad=%lld lualiftport_fallback=%lld lualiftport_tramp=%ld lualiftport_left=%ld",
        g_ok, calls, espBad, fallback, g_tramp, left);
}
}  // namespace

void Install() {
    if (!IniInt("lua_lift", "replace", 0)) return;
    static bool done;
    if (done) return;
    done = true;
    // replace is set from IniInt (already true here): IniString sees only literal keys, IniInt may also answer through
    // [replace_all] (settings.cpp) - passing the string would leave ll32_replace = 0 and install nothing.
    ll32_set_option("replace", "1");
    static const char* kKeys[] = {"groups", "sites", "exclude", "fail_break"};
    char buf[1024];
    for (const char* k : kKeys) {
        IniString("lua_lift", k, "", buf, sizeof buf);
        if (buf[0]) ll32_set_option(k, buf);
        else if (!strcmp(k, "groups")) ll32_set_option(k, "0x3F");
    }
    ll32_fail_hook = &LogLlEsp;
    const bool seh = IniInt("lua_lift", "seh", 0) != 0;
    ll32_set_option("seh", seh ? "1" : "0");
    const bool partial = IniInt("lua_lift", "partial", 0) != 0;
    ll32_set_option("partial", partial ? "1" : "0");
    const bool preserve = IniInt("hook", "preserve_regs", 0) != 0;
    const bool keepCheck = IniInt("lua_lift", "keep_check", 1) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0, partOff = 0, owned = 0, keepOff = 0, perGroup[6] = {};
    for (int i = 0; i < ll32_nsites; i++) {
        const LlSiteView& s = *ll32_site(i);
        if (!seh && (s.flags & kEh) && (s.flags & kHookable)) { ++sehOff; continue; }
        if (!partial && (s.flags & kPartial) && (s.flags & kHookable)) { ++partOff; continue; }
        if (!ll32_want(i)) { ++off; continue; }
        if (!(s.flags & kHookable) && !::liftlab::Has(s.va)) { ++off; continue; }   // HOOK_NOTES "hook" = KHÔNG (ll32_want checks it too)
        if (const char* who = OwnedBy(s.va)) {
            ++owned; Log("lua_lift %08X %s: skipped, owned by [%s]", s.va, s.name, who); continue;
        }
        void* entry = ll32_entry(i);
        if (!entry) { ++bad; continue; }
        const unsigned keep = KeepOf(s.va);
        if (keep && !preserve && keepCheck) {
            const unsigned got = StubRestores(entry);
            if (got == 0x80 || (keep & ~got)) {
                ++keepOff;
                Log("lua_lift %08X %s: skipped, callers keep%s%s%s but the stub does not restore them - set [hook] preserve_regs=1 "
                    "(or stub_keep.py + stub_writes3.json for ecx)", s.va, s.name, (keep & 1) ? " eax" : "", (keep & 4) ? " ecx" : "",
                    (keep & 2) ? " edx" : "");
                continue;
            }
        }
        if ((s.flags & kTrampOk) && !ll32_orig[i]) {
            ll32_orig[i] = Trampoline(s.prolog, s.n, s.va + s.n);
            if (ll32_orig[i]) InterlockedIncrement(&g_tramp);
        }
        char nm[96]; snprintf(nm, sizeof nm, "lua_lift %s", s.name);
        if (HookJmpCounted(nm, s.va, s.prolog, s.n, entry, CheckedLiftCounter(&ll32_calls[i]))) {
            ++ok;
            for (int g = 0; g < 6; ++g) if (s.group == (1u << g)) ++perGroup[g];
        } else ++bad;
    }
    g_ok = ok;
    Log("lua_lift: %d of %d sites REPLACED by the machine lift (g0..g5: %d %d %d %d %d %d; %d not selected / not hookable, "
        "%d owned by another installer, %d with an EH frame off - seh=1, %d partly proven off - partial=1, %d kept-register gate, %d failed, %ld trampolines) - claude3 "
        "port_lua_lift_1211 / y_lua_lift_unlock, CHUA THU", ok, ll32_nsites, perGroup[0], perGroup[1], perGroup[2], perGroup[3], perGroup[4],
        perGroup[5], off, owned, sehOff, partOff, keepOff, bad, g_tramp);
    if (ok) CompRegister("lualiftport", "replace", &Comp);
    else Log("BSPCHECK lualiftport_hooked=0");
}
}  // namespace ultra::lualiftport
