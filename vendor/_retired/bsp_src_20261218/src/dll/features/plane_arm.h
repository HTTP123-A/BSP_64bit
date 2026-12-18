// plane_arm.h - second round of the planes' jobs (plane_law.cpp), also used by its test plane_tick32.cpp
#pragma once
#include <cstdint>
// Enters the free flight arm 0x7CC2F0 behind its first call (the plane's own vt+1EC, done in round 1): frame as its first instructions make it.
#pragma warning(push)
#pragma warning(disable : 4733)   // fs:[0] is the exe's own handler frame, as its code makes it
static __declspec(naked) void __fastcall ArmRest(uint32_t, uint32_t, uint32_t) {
    __asm {
        push 0FFFFFFFFh
        push 0C8CAD0h
        mov eax, dword ptr fs:[0]
        push eax
        mov dword ptr fs:[0], esp
        sub esp, 2Ch
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esi + 538h]
        push 7CC324h
        ret
    }
}
#pragma warning(pop)
