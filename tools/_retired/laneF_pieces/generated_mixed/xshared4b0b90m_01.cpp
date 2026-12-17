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
    enter(c, esp, game::exe::fn::other::SoldierRegistry_LinkAndRebalance_004B0660, game::exe::fn::shared::fn_4B0B90 + 0x8);  // SoldierRegistry_LinkAndRebalance_004B0660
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x10);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x17);  // SizedStoragePool_ReturnBlock
    ebx = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0xFu);
    if (zero) goto at4D51FB;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x31);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x38);  // SizedStoragePool_ReturnBlock
at4D51FB:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x10u);
    if (zero) goto at4D521E;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x54);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x5B);  // SizedStoragePool_ReturnBlock
at4D521E:
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 8);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::shared::fn_4D51C3 + 0x6D);
    if (u8(eax) == 0) goto at4D526E;
    push(c, 2);
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::files::BSP_VFS_OpenStreamInto, game::exe::fn::shared::fn_4D51C3 + 0x81);  // VFS_OpenStreamInto
    edx = esp + 0x2C;
    push(c, edx);
    memory<u8>(esp + 0xC8) = u8(0x11u);
    enter(c, esp, game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x93);  // AvoidZoneRegistry_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::BSP_AvoidZoneRegistry_LoadFromStream, game::exe::fn::shared::fn_4D51C3 + 0x9A);  // AvoidZoneRegistry_LoadFromStream
    ecx = esp + 0x2C;
    memory<u8>(esp + 0xC4) = u8(0x10u);
    enter(c, esp, game::exe::fn::files::BSP_VFS_ReleaseStream, game::exe::fn::shared::fn_4D51C3 + 0xAB);  // VFS_ReleaseStream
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4D51C3 + 0xD9);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto at4D52B6;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4D51C3 + 0xF0);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4D51C3 + 0x13E);  // NativeString_Resize
    edi = memory<u32>(esp + 0x28);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x24);
    if (zero) goto at4D531F;
    ecx = ebp + 1;
    push(c, ecx);
    push(c, game::exe::var::strings::dot);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4D51C3 + 0x159);  // _memcpy
    esp += 0xCu;
at4D531F:
    push(c, 0x7FFFFFFFu);
    edx = esp + 0x28;
    setLow(ebx, 0x13u);
    push(c, edx);
    ecx = esp + 0x24;
    memory<u8>(esp + 0xCC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, game::exe::fn::shared::fn_4D51C3 + 0x178);  // NativeString_ReverseFindHeader
    push(c, eax);
    push(c, 0);
    eax = esp + 0x34;
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::shared::fn_4D51C3 + 0x189);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x1C;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x14u);
    if (zero) goto at4D5383;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4D51C3 + 0x1A5);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at4D5383;
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x20);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4D51C3 + 0x1BD);  // _memcpy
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x1DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x1E6);  // SizedStoragePool_ReturnBlock
at4D53A9:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x12u);
    if (zero) goto at4D53C8;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x1FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x205);  // SizedStoragePool_ReturnBlock
at4D53C8:
    eax = 0;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4D51C3 + 0x21C);  // NativeString_Resize
    esi = memory<u32>(esp + 0x28);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(esp + 0x24);
    if (zero) goto at4D53FD;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::ema);  // ".ema"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4D51C3 + 0x237);  // _memcpy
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4D51C3 + 0x25A);  // NativeString_Resize
    ecx = memory<u32>(esp + 0x20);
    push(c, edi);
    ecx += ebp;
    push(c, esi);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4D51C3 + 0x268);  // _memcpy
    esp += 0xCu;
at4D542E:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x12u);
    if (zero) goto at4D544D;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x283);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x28A);  // SizedStoragePool_ReturnBlock
at4D544D:
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, game::exe::fn::effects::resolveName, game::exe::fn::shared::fn_4D51C3 + 0x29A);  // VFS_ResolveExistingName
    setLow(ebx, memory<u8>(esp + 0x37));
    if (u8(ebx) == 0) goto at4D5495;
    if (u8(eax) == 0) goto at4D5495;
    eax = memory<u32>(game::exe::var::theGame);
    edx = eax + 0x2198;
    ecx = eax + 0x650;
    push(c, edx);
    enter(c, esp, game::exe::fn::script::hasCheckpointCall, game::exe::fn::shared::fn_4D51C3 + 0x2BD);
    if (u8(eax) != 0) goto at4D5495;
    edi = memory<u32>(esp + 0x38);
    push(c, 0);
    push(c, 9);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::setGameMode, game::exe::fn::shared::fn_4D51C3 + 0x2D0);  // Game_SetGameMode
    goto at4D5499;
at4D5495:
    edi = memory<u32>(esp + 0x38);
at4D5499:
    enter(c, esp, game::exe::fn::other::BSP_Scene_ClearPendingClassIds, game::exe::fn::shared::fn_4D51C3 + 0x2DB);  // Scene_ClearPendingClassIds
    ecx = memory<u32>(game::exe::var::mission::unitStock);
    enter(c, esp, game::exe::fn::other::STL_CheckedDwordVector_ClearEmbedded8_00468C90, game::exe::fn::shared::fn_4D51C3 + 0x2E6);  // STL_CheckedDwordVector_ClearEmbedded8_00468C90
    eax = memory<u32>(edi + 0x604);
    { const u32 result = u32(eax); zero = result == 0; }
    edx = eax;
    if (!zero) goto at4D54BA;
    edx = game::exe::var::data::data_E18B1C;
at4D54BA:
    eax = memory<u32>(edi + 0x5FC);
    ecx = memory<u32>(eax + 0x910);
    if (ecx != 0) goto at4D54CF;
    ecx = game::exe::var::data::data_E18B1C;
at4D54CF:
    push(c, 1);
    push(c, edx);
    push(c, eax);
    push(c, 0);
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::unitStock);
    enter(c, esp, game::exe::fn::files::BSP_SceneFile_Read, game::exe::fn::shared::fn_4D51C3 + 0x320);  // SceneFile_Read
    ecx = memory<u32>(game::exe::var::mission::unitStock);
    enter(c, esp, game::exe::fn::other::BSP_SceneDatabase_DestroyPendingObjects, game::exe::fn::shared::fn_4D51C3 + 0x32B);  // SceneDatabase_DestroyPendingObjects
    ecx = game::exe::var::data::data_10904E4;
    enter(c, esp, game::exe::fn::other::BSP_Scene_BuildClassPreloadAliases, game::exe::fn::shared::fn_4D51C3 + 0x335);  // Scene_BuildClassPreloadAliases
    enter(c, esp, game::exe::fn::other::BSP_Scene_ResolvePreloadAliases, game::exe::fn::shared::fn_4D51C3 + 0x33A);  // Scene_ResolvePreloadAliases
    eax = memory<u32>(edi + 0x604);
    if (eax != 0) goto at4D550C;
    eax = game::exe::var::data::data_E18B1C;
at4D550C:
    ecx = memory<u32>(edi + 0x5FC);
    edx = memory<u32>(ecx + 0x910);
    if (edx != 0) goto at4D5521;
    edx = game::exe::var::data::data_E18B1C;
at4D5521:
    push(c, 0);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::unitStock);
    push(c, 1);
    push(c, 0);
    push(c, edx);
    enter(c, esp, game::exe::fn::files::BSP_SceneFile_Read, game::exe::fn::shared::fn_4D51C3 + 0x372);  // SceneFile_Read
    if (u8(ebx) != 0) goto at4D5633;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) != 1) goto at4D5633;
    push(c, 0x314u);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::shared::fn_4D51C3 + 0x396);  // operator_new
    push(c, 0x314u);
    esi = eax;
    push(c, 0);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::shared::fn_4D51C3 + 0x3A5);  // _memset
    esp += 0x10u;
    memory<u32>(esp + 0x2C) = esi;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0xC4) = u8(0x16u);
    if (zero) goto at4D5586;
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_MultiScore_Construct, game::exe::fn::shared::fn_4D51C3 + 0x3C1);  // MultiScore_Construct
    goto at4D5588;
at4D5586:
    eax = 0;
at4D5588:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x98);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, edx, game::exe::fn::shared::fn_4D51C3 + 0x470);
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x490);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x497);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x4B7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x4BE);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_4D51C3 + 0x4DE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_4D51C3 + 0x4E5);  // SizedStoragePool_ReturnBlock
at4D56A8:
    ecx = esp + 0x9C;
    memory<u32>(esp + 0xC4) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_FileBlock_Destroy, game::exe::fn::shared::fn_4D51C3 + 0x4FC);  // FileBlock_Destroy
    ecx = memory<u32>(edi + 0x5FC);
    enter(c, esp, game::exe::fn::ocean::BSP_SceneRecord_ScatterClouds, game::exe::fn::shared::fn_4D51C3 + 0x507);  // SceneRecord_ScatterClouds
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
    {s32(game::exe::fn::shared::fn_4B0B90), "auto_mixed", "sub_4B0B90", enter_4B0B90},
    {s32(game::exe::fn::shared::fn_4D51C3), "auto_mixed", "sub_4D51C3", enter_4D51C3},
    {s32(game::exe::fn::shared::fn_4D8603), "auto_mixed", "sub_4D8603", enter_4D8603},
};
const bool installed = install(rows);
}  // namespace
}
