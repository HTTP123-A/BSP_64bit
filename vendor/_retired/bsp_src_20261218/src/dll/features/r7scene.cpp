// r7scene.cpp (B1 / R7.3, 09/12, CHUA THU trong game) - see r7scene.h. x86 only (bsp_ultra.dll, MSVC inline asm).
#include "ultra.h"
#include "r7scene.h"

namespace ultra::r7scene {
namespace {
constexpr uint32_t kMaxDepth = 4;
struct Tls { Ctx c[kMaxDepth]; uint32_t depth; };
thread_local Tls t_win;                       // per thread: main thread in battle, renderer worker 0xB33C20 while loading
uintptr_t g_next;                             // what the call site called before us (0xB43410 or another hook)
volatile long g_enters, g_leaves, g_maxDepth, g_overflows;
bool g_installed;

// cdecl helpers called from the thunk with all registers saved. No floating point (x87 PC24/PC53 left as it is).
extern "C" void __cdecl R7sEnter(uint32_t pass, const uint32_t* a) {
    Tls& t = t_win;
    _InterlockedIncrement(&g_enters);
    if (t.depth < kMaxDepth) { t.c[t.depth] = Ctx{pass, a[0], a[1], a[2], a[3], a[4], a[5]}; }
    else _InterlockedIncrement(&g_overflows);
    t.depth++;
    if (static_cast<long>(t.depth) > g_maxDepth) g_maxDepth = static_cast<long>(t.depth);
}
extern "C" void __cdecl R7sLeave() {
    Tls& t = t_win;
    _InterlockedIncrement(&g_leaves);
    if (t.depth) t.depth--;
}

// thiscall target with 6 stack arguments, callee pops 18h
__declspec(naked) void Thunk() {
    __asm {
        pushad
        pushfd
        lea eax, [esp + 40]        // pushfd 4 + pushad 32 + return address 4 -> first stack argument
        push eax
        push ecx
        call R7sEnter
        add esp, 8
        popfd
        popad
        push dword ptr [esp + 24]  // the 6 arguments again (each push moves the next one to [esp + 24])
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [g_next]    // ECX / EDX as the caller left them; pops the 6 copies
        pushad
        pushfd
        call R7sLeave
        popfd
        popad                      // EAX / EDX of the callee come back unchanged
        ret 18h
    }
}
}  // namespace

const Ctx* Current() { const Tls& t = t_win; return t.depth && t.depth <= kMaxDepth ? &t.c[t.depth - 1] : nullptr; }
uint32_t Depth() { return t_win.depth; }
void* ThunkAddress() { return reinterpret_cast<void*>(&Thunk); }
Stats GetStats() { return Stats{static_cast<uint32_t>(g_enters), static_cast<uint32_t>(g_leaves), static_cast<uint32_t>(g_maxDepth), static_cast<uint32_t>(g_overflows)}; }
bool Installed() { return g_installed; }

bool PatchCallSite(uintptr_t site, uintptr_t expect, bool chain) {
    uint8_t* s = reinterpret_cast<uint8_t*>(site);
    if (s[0] != 0xE8) { Log("r7scene: %08X is not a call (byte %02X): NOT hooked", static_cast<unsigned>(site), s[0]); return false; }
    const uintptr_t target = site + 5 + *reinterpret_cast<const int32_t*>(site + 1);
    if (target == reinterpret_cast<uintptr_t>(&Thunk)) { Log("r7scene: %08X already calls the thunk", static_cast<unsigned>(site)); return true; }
    if (target != expect && !chain) { Log("r7scene: %08X calls %08X, expected %08X ([r7] chain=0): NOT hooked", static_cast<unsigned>(site), static_cast<unsigned>(target), static_cast<unsigned>(expect)); return false; }
    if (target != expect) Log("r7scene: %08X calls %08X (another hook): chained, it runs after the window opens", static_cast<unsigned>(site), static_cast<unsigned>(target));
    DWORD old;
    if (!VirtualProtect(s, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    g_next = target;
    MemoryBarrier();
    *reinterpret_cast<int32_t*>(site + 1) = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&Thunk) - (site + 5));
    VirtualProtect(s, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), s, 5);
    return true;
}

bool Install() {
    if (g_installed) return true;
    if (!IniInt("r7", "scene", 0)) return false;
    g_installed = PatchCallSite(0xB44AF2, 0xB43410, IniInt("r7", "chain", 1) != 0);
    Log("r7scene: engine draw window on C01 0xB44AF2 %s (next %08X)", g_installed ? "ON" : "FAILED", static_cast<unsigned>(g_next));
    return g_installed;
}
}  // namespace ultra::r7scene
