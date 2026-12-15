// xshared4b0b90m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4b0b90m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4b0b90m {
namespace {
// 4B0B90
// to be polished: plain form, because: stack at ret
void enter_4B0B90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0);
    push(c, edi);
    enter(c, esp, 0x4B0660u, 0x4B0B98u);  // SoldierRegistry_LinkAndRebalance_004B0660
    ebx = pop(c);
    ebp = pop(c);
    eax = edi;
    edi = pop(c);
    esi = pop(c);
    esp += 0xCu;
    c.esp = esp + 0x14; return;
}

// 4D51C3
// to be polished: plain form, because: esp from ebp
void enter_4D51C3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x4D51D3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D51DAu);  // SizedStoragePool_ReturnBlock
    ebx = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0xFu);
    if (zero) goto at4D51FB;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x4D51F4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D51FBu);  // SizedStoragePool_ReturnBlock
at4D51FB:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x10u);
    if (zero) goto at4D521E;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x4D5217u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D521Eu);  // SizedStoragePool_ReturnBlock
at4D521E:
    ecx = memory<u32>(0x109CEECu);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 8);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, 0x4D5230u);
    if (u8(eax) == 0) goto at4D526E;
    push(c, 2);
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, 0xBE4380u, 0x4D5244u);  // VFS_OpenStreamInto
    edx = esp + 0x2C;
    push(c, edx);
    memory<u8>(esp + 0xC8) = u8(0x11u);
    enter(c, esp, 0x4C17D0u, 0x4D5256u);  // AvoidZoneRegistry_GetSingleton
    ecx = eax;
    enter(c, esp, 0x4248A0u, 0x4D525Du);  // AvoidZoneRegistry_LoadFromStream
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xC4) = u8(0x10u);
    enter(c, esp, 0xBE44A0u, 0x4D526Eu);  // VFS_ReleaseStream
at4D526E:
    edi = memory<u32>(esp + 0x38);
    esi = memory<u32>(edi + 0x5FC);
    esi += 0x90Cu;
    eax = esp + 0x1C;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    if (zero) goto at4D52B6;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x4D529Cu);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto at4D52B6;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x4D52B3u);  // _memcpy
    esp += 0xCu;
at4D52B6:
    { const u8 left = memory<u8>(edi + 0x61C), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edi + 0x614);
    memory<u8>(esp + 0xC4) = u8(0x12u);
    if (!zero) goto at4D52E4;
    if (memory<u32>(edi + 0x1FE4) != ebx) goto at4D52E4;
    if (eax == 9) goto at4D52E4;
    { const u32 left = eax, right = 8, result = u32(left - right); zero = result == 0; }
    if (zero) goto at4D52E7;
    eax = 8;
at4D52E4:
    { const u32 left = eax, right = 8, result = u32(left - right); zero = result == 0; }
at4D52E7:
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x3F) = u8((zero) ? 1 : 0);
    memory<u32>(esp + 0x2C) = ebx;
    memory<u32>(esp + 0x30) = ebx;
    enter(c, esp, 0x41DD40u, 0x4D5301u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x28);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x24);
    if (zero) goto at4D531F;
    ecx = ebp + 1;
    push(c, ecx);
    push(c, 0xCE3A70u);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x4D531Cu);  // _memcpy
    esp += 0xCu;
at4D531F:
    push(c, 0x7FFFFFFFu);
    edx = esp + 0x28;
    setLow(ebx, 0x13u);
    push(c, edx);
    ecx = esp + 0x24;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, 0x467CF0u, 0x4D533Bu);  // NativeString_ReverseFindHeader
    push(c, eax);
    push(c, 0);
    eax = esp + 0x34;
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, 0x469840u, 0x4D534Cu);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x1C;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x14u);
    if (zero) goto at4D5383;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0x4D5368u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at4D5383;
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x20);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x4D5380u);  // _memcpy
    esp += 0xCu;
at4D5383:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(u8(ebx));
    if (zero) goto at4D53A9;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x4D53A2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D53A9u);  // SizedStoragePool_ReturnBlock
at4D53A9:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x12u);
    if (zero) goto at4D53C8;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x4D53C1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D53C8u);  // SizedStoragePool_ReturnBlock
at4D53C8:
    eax = 0;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = eax;
    enter(c, esp, 0x41DD40u, 0x4D53DFu);  // NativeString_Resize
    esi = memory<u32>(esp + 0x28);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(esp + 0x24);
    if (zero) goto at4D53FD;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCE7838u);  // ".ema"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x4D53FAu);  // _memcpy
    esp += 0xCu;
at4D53FD:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x15u);
    if (zero) goto at4D542E;
    eax = memory<u32>(esp + 0x1C);
    ebp = eax;
    push(c, 1);
    eax += edi;
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x4D541Du);  // NativeString_Resize
    ecx = memory<u32>(esp + 0x20);
    push(c, edi);
    ecx += ebp;
    push(c, esi);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x4D542Bu);  // _memcpy
    esp += 0xCu;
at4D542E:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x12u);
    if (zero) goto at4D544D;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x4D5446u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D544Du);  // SizedStoragePool_ReturnBlock
at4D544D:
    ecx = memory<u32>(0x109CEECu);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, 0xBDF4C0u, 0x4D545Du);  // VFS_ResolveExistingName
    setLow(ebx, memory<u8>(esp + 0x37));
    if (u8(ebx) == 0) goto at4D5495;
    if (u8(eax) == 0) goto at4D5495;
    eax = memory<u32>(0xE188A8u);
    edx = eax + 0x2198;
    ecx = eax + 0x650;
    push(c, edx);
    enter(c, esp, 0x7F8D60u, 0x4D5480u);
    if (u8(eax) != 0) goto at4D5495;
    edi = memory<u32>(esp + 0x38);
    push(c, 0);
    push(c, 9);
    ecx = edi;
    enter(c, esp, 0x4BC890u, 0x4D5493u);  // Game_SetGameMode
    goto at4D5499;
at4D5495:
    edi = memory<u32>(esp + 0x38);
at4D5499:
    enter(c, esp, 0x4C8AA0u, 0x4D549Eu);  // Scene_ClearPendingClassIds
    ecx = memory<u32>(0xE18680u);
    enter(c, esp, 0x468C90u, 0x4D54A9u);  // STL_CheckedDwordVector_ClearEmbedded8_00468C90
    eax = memory<u32>(edi + 0x604);
    { const u32 result = u32(eax); zero = result == 0; }
    edx = eax;
    if (!zero) goto at4D54BA;
    edx = 0xE18B1Cu;
at4D54BA:
    eax = memory<u32>(edi + 0x5FC);
    ecx = memory<u32>(eax + 0x910);
    if (ecx != 0) goto at4D54CF;
    ecx = 0xE18B1Cu;
at4D54CF:
    push(c, 1);
    push(c, edx);
    push(c, eax);
    push(c, 0);
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(0xE18680u);
    enter(c, esp, 0x46DF00u, 0x4D54E3u);  // SceneFile_Read
    ecx = memory<u32>(0xE18680u);
    enter(c, esp, 0x4697B0u, 0x4D54EEu);  // SceneDatabase_DestroyPendingObjects
    ecx = 0x10904E4u;
    enter(c, esp, 0x4D4720u, 0x4D54F8u);  // Scene_BuildClassPreloadAliases
    enter(c, esp, 0xBB5AC0u, 0x4D54FDu);  // Scene_ResolvePreloadAliases
    eax = memory<u32>(edi + 0x604);
    if (eax != 0) goto at4D550C;
    eax = 0xE18B1Cu;
at4D550C:
    ecx = memory<u32>(edi + 0x5FC);
    edx = memory<u32>(ecx + 0x910);
    if (edx != 0) goto at4D5521;
    edx = 0xE18B1Cu;
at4D5521:
    push(c, 0);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(0xE18680u);
    push(c, 1);
    push(c, 0);
    push(c, edx);
    enter(c, esp, 0x46DF00u, 0x4D5535u);  // SceneFile_Read
    if (u8(ebx) != 0) goto at4D5633;
    eax = memory<u32>(0xE188A8u);
    if (memory<u32>(eax + 0x1FE4) != 1) goto at4D5633;
    push(c, 0x314u);
    enter(c, esp, 0xBF55BEu, 0x4D5559u);  // operator_new
    push(c, 0x314u);
    esi = eax;
    push(c, 0);
    push(c, esi);
    enter(c, esp, 0xBF79F0u, 0x4D5568u);  // _memset
    esp += 0x10u;
    memory<u32>(esp + 0x2C) = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x16u);
    if (zero) goto at4D5586;
    push(c, 0);
    ecx = esi;
    enter(c, esp, 0x780DB0u, 0x4D5584u);  // MultiScore_Construct
    goto at4D5588;
at4D5586:
    eax = 0;
at4D5588:
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x98);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    memory<u32>(esp + 0x60) = x1.u[0];
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<u32>(esp + 0x68) = x0.u[0];
    memory<u32>(esp + 0x6C) = x0.u[0];
    memory<u32>(esp + 0x70) = x0.u[0];
    memory<u32>(esp + 0x74) = x1.u[0];
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x7C) = x0.u[0];
    memory<u32>(esp + 0x80) = x0.u[0];
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x1.u[0];
    memory<u32>(esp + 0x8C) = x0.u[0];
    memory<u32>(esp + 0x90) = x0.u[0];
    memory<u32>(esp + 0x94) = x0.u[0];
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x1.u[0];
    ecx = memory<u32>(ecx + 0x19CC);
    push(c, ecx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xD0) = u8(0x12u);
    enter(c, esp, edx, 0x4D5633u);
at4D5633:
    ecx = memory<u32>(esp + 0x20);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x10u);
    if (zero) goto at4D565A;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x4D5653u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D565Au);  // SizedStoragePool_ReturnBlock
at4D565A:
    ecx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(9);
    if (zero) goto at4D5681;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x4D567Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D5681u);  // SizedStoragePool_ReturnBlock
at4D5681:
    ecx = memory<u32>(esp + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(6);
    if (zero) goto at4D56A8;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x4D56A1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x4D56A8u);  // SizedStoragePool_ReturnBlock
at4D56A8:
    ecx = esp + 0x9C;
    memory<u32>(esp + 0xC4) = 0xFFFFFFFFu;
    enter(c, esp, 0xBDCB30u, 0x4D56BFu);  // FileBlock_Destroy
    ecx = memory<u32>(edi + 0x5FC);
    enter(c, esp, 0x4BA870u, 0x4D56CAu);  // SceneRecord_ScatterClouds
    ecx = memory<u32>(esp + 0xBC);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 4D8603
// to be polished: plain form, because: esp from ebp
void enter_4D8603(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp;
    u32& esp = c.esp;
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x4B0B90, "auto_mixed", "sub_4B0B90", enter_4B0B90},
    {0x4D51C3, "auto_mixed", "sub_4D51C3", enter_4D51C3},
    {0x4D8603, "auto_mixed", "sub_4D8603", enter_4D8603},
};
const bool installed = install(rows);
}  // namespace
}
