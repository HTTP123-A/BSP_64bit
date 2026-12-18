// EXITFIX (07/12, L session; crash reported by the DX11 session): EXIT PROGRAM from the pause menu in the middle of a mission
// (e.g. mission 22 Zuiryu with the "deck will be ready in..." countdown on the HUD) crashed with an AV reading 0x24 at
// 0x980D4C BSP_WarningManager_RemoveListener ("mov esi,[edi+24h]", edi = this).
// Cause (machine code): the only caller is the Lua binding RemoveListener (BSP_LuaBinding_RemoveListener 0x8C6990), which
// loads the manager from the global [0xF8A0C4] at 0x8C6AD9 and calls RemoveListener at 0x8C6AE7 without a null check. On an
// exit straight to Windows the manager is already gone (global = 0) while a mission script still removes its listeners.
// Fix: the call at 0x8C6AE7 goes to Guard: this == 0 -> skip the call (thiscall, 2 stack args, ret 8; the binding ignores the
// result), counted and logged; otherwise jump to the real 0x980D30. Switch: bsp_ultra.ini [exitfix] enabled=1.
#include "ultra.h"
#include <cstring>

namespace ultra::exitfix {
namespace {
constexpr uintptr_t kSiteCall = 0x8C6AE7;                  // call 0x980D30 (E8 44 A2 0B 00)
constexpr uintptr_t kRemoveListener = 0x980D30;            // BSP_WarningManager_RemoveListener, thiscall, ret 8
const uint8_t kOrig[5] = {0xE8, 0x44, 0xA2, 0x0B, 0x00};
uintptr_t g_real = kRemoveListener;
volatile long g_skipped;
long g_logged;

void __cdecl SkipNote() {
    const long n = InterlockedIncrement(&g_skipped);
    if (n <= 20) Log("exitfix: RemoveListener called with WarningManager [0xF8A0C4] = NULL (exit in progress): skipped (#%ld)", n);
}

__declspec(naked) void Guard() {
    __asm {
        test ecx, ecx
        jz skip
        jmp dword ptr [g_real]          // return address (0x8C6AEC) is already on the stack
    skip:
        call SkipNote                   // cdecl, no arguments (eax/ecx/edx are free here: ecx = 0, eax set below)
        xor eax, eax
        ret 8
    }
}
}  // namespace

long Skipped() { return g_skipped; }

void Install() {
    auto* p = reinterpret_cast<uint8_t*>(kSiteCall);
    if (memcmp(p, kOrig, sizeof kOrig) != 0) { Log("exitfix: bytes at %08X are not the original call - NOT installed", kSiteCall); return; }
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("exitfix: VirtualProtect failed %lu", GetLastError()); return; }
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&Guard) - (kSiteCall + 5));
    p[0] = 0xE8; memcpy(p + 1, &rel, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    Log("exitfix: call %08X -> guard %08X (RemoveListener on a null WarningManager is skipped)", kSiteCall, reinterpret_cast<uintptr_t>(&Guard));
}

namespace test { void* GuardAddr() { return reinterpret_cast<void*>(&Guard); } void Reset() { g_skipped = 0; g_logged = 0; } }
}  // namespace ultra::exitfix
