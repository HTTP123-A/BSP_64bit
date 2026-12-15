// WPN (MIGRATE_NEXT 07/12 step 1): C++ weapon selection for the player's jet, replaces the asm WPNCYCLE6 (+KINDOFF) and AAMAIM.
// Install() is called from main.cpp when bsp_ultra.ini [wpn] enabled=1. The test API is only used by MOD\native\test\wpn.
#pragma once
#include <cstdint>

namespace ultra::wpn {
void Install();
// Extra key source for test automation (features\autostart.cpp): fn(vk) = true while that virtual key is injected-down.
// Injected keys work without window focus. nullptr (default) = keys exactly as the asm read them (GetFocus + GetAsyncKeyState).
using KeySourceFn = x32::GuestFn<x32::CC_CDECL, bool(int vk)>;
void SetExtraKeySource(KeySourceFn fn);
// What our patch at 0x8BE3DA inside luaMW_GetPlayerActWeapon answers, for a C++ version of that whole function ([last46]): the address of the role's
// name; "look" for a garbage index (a mission is loading), "planeaim" in the aim modes 4..7. OwnsAimSite: that patch is ours and active.
uint32_t __cdecl RoleName(uint32_t index);
bool OwnsAimSite();

namespace test {
struct Thunks {
    void* hud;    // called like the asm WCU: "call" from 0x60ABF0 with esi = plane HUD, returns ecx = [esi+0B8h]
    void* filt;   // jumped to from 0x7C0DC9 (esi = device, ebp = plane)
    void* after;  // jumped to from 0x7C0E19 (esi = device, ebp = plane)
    void* aim;    // jumped to from 0x8BE3DA (eax = role index)
};
Thunks Get();
void Reset(bool mirror);   // forget all state (new run); mirror = also write the asm bss 0x1255000.. like Install does
}  // namespace test
}  // namespace ultra::wpn
