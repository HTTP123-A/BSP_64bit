// fade_watch.cpp (L 13/12) - fades to black that call a script function at the end.
// usn_19_coralus 13/12 16:07: the screen went black and stayed black; Blackout(true, "luaMoveToPh2", 3) never called luaMoveToPh2.
// CAUSE (a race in the original game): the mission's Think runs every 3.0 s (0xD7A2B0) and asks for the same 3 s fade again each time, because the finished
// objective stays "active". Every request starts the 3 s again (5B9BA0), and the function is called one screen update AFTER the 3 s are over (5B9800). At a steady
// frame rate the next request always comes just before that update. An uneven frame rate lets it through now and then, so the smoother the game, the worse.
// FIX, [exefix] fade_keep=1 (default): a request for the fade that is already under way (same function, same darkness) doesn't start it again.
// [exefix] fade_watch=1 (default): logs the requests, and once per fade when its function still waits 2 s after the end of the fade.
// Narrative screen [0xE198C4]+A4h: +C0h darkness now, +C4h target, +C8h seconds left, +CCh {length, text} function to call.
#include "../ultra.h"
#include <windows.h>
#include <intrin.h>
#include <cstdlib>
#include <cstring>

namespace ultra::fadewatch {
using u32 = uint32_t;
namespace {
struct State { u32 hud, screen, left, length, text, game, iface, ifaceNow, ifacePending, host, queued; float dark, target, frame, time; uint8_t shown, wanted; char name[64]; };
u32 M(u32 a) { return *reinterpret_cast<const volatile u32*>(static_cast<uintptr_t>(a)); }
float F(u32 a) { return *reinterpret_cast<const volatile float*>(static_cast<uintptr_t>(a)); }
// Another thread's data: a pointer may go away while we read (L 13/12: it did while a mission loaded; the handled fault cost the session its crash dump).
// ReadProcessMemory on ourselves fails instead of faulting.
template <class T> bool Get(u32 a, T& v) { return a >= 0x10000 && ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), &v, sizeof v, nullptr); }
bool Read(State& s) {
    u32 flags = 0;
    if (!Get(0xE198C4, s.hud) || !Get(s.hud + 0xA4, s.screen) || !Get(0xE188A8, s.game)) return false;
    if (!Get(s.screen + 0xC0, s.dark) || !Get(s.screen + 0xC4, s.target) || !Get(s.screen + 0xC8, s.left) || !Get(s.screen + 0xCC, s.length) || !Get(s.screen + 0xD0, s.text)) return false;
    if (!Get(s.screen + 4, flags) || !Get(s.hud + 4, s.ifaceNow) || !Get(s.hud + 0x20, s.ifacePending) || !Get(s.game + 0x21F0, s.frame) || !Get(0xF876A4, s.time)) return false;
    s.shown = static_cast<uint8_t>(flags); s.wanted = static_cast<uint8_t>(flags >> 8);
    if (!Get(s.game + 0x1A08, s.host) || !s.host || !Get(s.host + 0x10, s.queued)) s.queued = 0;
    s.name[0] = 0;
    if (s.length && s.length < sizeof s.name && s.text) {
        if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(static_cast<uintptr_t>(s.text)), s.name, s.length, nullptr)) return false;
        s.name[s.length] = 0;
    }
    return true;
}
DWORD WINAPI Watch(void*) {
    float since = -1.0f; bool told = false;
    for (;; Sleep(500)) {
        State s{};
        const bool waiting = Read(s) && s.length && s.length < 64 && static_cast<int>(s.left) <= 0;   // float <= 0
        if (!waiting) {
            if (told) Log("fade_watch: the waiting function is gone (ran, or a new fade replaced it)");
            since = -1.0f; told = false; continue;
        }
        if (since < 0.0f || s.time < since) { since = s.time; continue; }
        if (told || s.time - since < 2.0f) continue;
        told = true;
        Log("fade_watch: STUCK FADE: function \"%s\" waits since %.1f s | darkness %.2f target %.2f | narrative screen %08X shown %u wanted %u | interface %X pending %X | "
            "frame time %.4f | queued Lua calls %u | controlled unit %08X",
            s.name, s.time - since, s.dark, s.target, s.screen, s.shown, s.wanted, s.ifaceNow, s.ifacePending, s.frame, s.queued, M(0xE188D8));
    }
}

// 5B9BA0 thiscall(screen: float darkness, float seconds, {length, text}* function) ret 0Ch
using ArmFn = void(__fastcall*)(u32 screen, u32, float target, float seconds, const u32* name);
ArmFn g_arm;
bool g_keep, g_log;
volatile LONG g_kept, g_lines;
void __fastcall Arm(u32 screen, u32 edx, float target, float seconds, const u32* name) {
    const u32 n = name ? name[0] : 0;
    const char* const text = n ? reinterpret_cast<const char*>(static_cast<uintptr_t>(name[1])) : "";
    const float left = F(screen + 0xC8);
    const bool same = n && M(screen + 0xCC) == n && F(screen + 0xC4) == target &&
                      !_strnicmp(reinterpret_cast<const char*>(static_cast<uintptr_t>(M(screen + 0xD0))), text, n);
    const bool keep = g_keep && same && left <= seconds;   // never later than asked for
    if (g_log && (!keep || left >= 0.0f) && InterlockedIncrement(&g_lines) <= 200)
        Log("fade: darkness %.2f in %.2f s, then \"%.*s\", asked from %08X%s (%.3f s left)", target, seconds, static_cast<int>(n < 63 ? n : 63), text,
            static_cast<u32>(reinterpret_cast<uintptr_t>(_ReturnAddress())), keep ? ": already under way, kept" : same ? ": started again" : "", left);
    if (keep) { InterlockedIncrement(&g_kept); return; }
    g_arm(screen, edx, target, seconds, name);
}
void Flush() { if (g_kept) Log("BSPCHECK fade_kept=%ld", g_kept); }
}  // namespace
void Install() {
    g_keep = IniInt("exefix", "fade_keep", 1) != 0;
    g_log = IniInt("exefix", "fade_watch", 1) != 0;
    if (!g_keep && !g_log) return;
    static const uint8_t kBytes[10] = {0xD9, 0x44, 0x24, 0x08, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04};   // fld [esp+8]; movss xmm0, [esp+4]
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (t) {
        memcpy(t, kBytes, sizeof kBytes);
        t[10] = 0xE9;
        const int32_t rel = static_cast<int32_t>(0x5B9BA0 + 10 - (static_cast<u32>(reinterpret_cast<uintptr_t>(t)) + 15));
        memcpy(t + 11, &rel, 4);
        FlushInstructionCache(GetCurrentProcess(), t, 32);
        g_arm = reinterpret_cast<ArmFn>(t);
        if (HookJmp("fade: ArmBlackoutFade", 0x5B9BA0, kBytes, sizeof kBytes, reinterpret_cast<const void*>(&Arm))) {
            AddFlush(&Flush);
            Log("fade: keep %d log %d (CHUA THU)", g_keep, g_log);
        }
    }
    if (!g_log) return;
    if (HANDLE h = CreateThread(nullptr, 0x10000, &Watch, nullptr, 0, nullptr)) CloseHandle(h);
}
}  // namespace ultra::fadewatch
