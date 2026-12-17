// by hand: fix_scene, 15.12.2026; the judge: proven
#include "had7fe0_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::had7fe0 {
namespace {
// AD7FE0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_AD7FE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_FoliageSystem_SetBushTextureName;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebx;
    word34 = esi;
    word38 = edi;
    ebx = ecx;
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0;
    if (zero) goto atAD838E;
    word3C = game::exe::var::strings::empty;
    word40 = edi;
    enter(c, entry - 0x40, game::exe::fn::other::stricmp, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x3C);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto atAD838E;
    esi = ebx + 0x7C;
    word3C = esi;
    ecx = entry + 4;
    enter(c, entry - 0x3C, game::exe::fn::menu::equalNames, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x59);  // NativeString_EqualsInsensitive
    if (u8(eax) != 0) goto atAD838E;
    eax = entry + 4;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word3C = ebp;
    ebp = arg1;
    memory<u8>(ebx + 4) = u8(1);
    if (zero) goto atAD8070;
    word40 = 1;
    word44 = ebp;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x7C);  // NativeString_Resize
    if (ebp == 0) goto atAD8070;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word40 = eax;
    word44 = edi;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x8D);  // _memcpy
atAD8070:
    word40 = game::exe::var::text::normal_dds;  // "normal.dds"
    ecx = entry - 0x2C;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x9E);  // NativeString_Assign
    ebp += 0xFFFFFFFCu;
    word40 = ebp;
    word44 = 0;
    edx = entry - 0x1C;
    word48 = edx;
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0xB7);  // NativeString_Substring
    ecx = entry - 0x2C;
    word40 = ecx;
    edx = entry - 0x24;
    word44 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0xCD);  // NativeString_Concat
    esi = eax;
    edi = ebx + 0x84;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atAD80E2;
    eax = memory<u32>(esi);
    word40 = 1;
    word44 = eax;
    ecx = edi;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0xEA);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAD80E2;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    word40 = eax;
    eax = memory<u32>(esi + 4);
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0xFF);  // _memcpy
atAD80E2:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atAD8106;
    eax = word24;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x11F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x126);  // SizedStoragePool_ReturnBlock
atAD8106:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto atAD812A;
    eax = word1C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x143);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x14A);  // SizedStoragePool_ReturnBlock
atAD812A:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto atAD814E;
    eax = word2C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x167);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x16E);  // SizedStoragePool_ReturnBlock
atAD814E:
    word40 = game::exe::var::text::ats;  // ".ats"
    ecx = entry - 0x2C;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x17C);  // NativeString_Assign
    word40 = ebp;
    word44 = 0;
    edx = entry - 0x14;
    word48 = edx;
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x192);  // NativeString_Substring
    word40 = eax;
    edx = game::exe::var::text::Effects_Foliage;
    ecx = entry - 0x24;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x1A6);  // NativeString_ConstructPrefixedHeader
    ecx = entry - 0x2C;
    word40 = ecx;
    edx = entry - 0x1C;
    word44 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x1BC);  // NativeString_Concat
    esi = eax;
    edi = ebx + 0x8C;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto atAD81D1;
    eax = memory<u32>(esi);
    word40 = 1;
    word44 = eax;
    ecx = edi;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x1D9);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAD81D1;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    word40 = eax;
    eax = memory<u32>(esi + 4);
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x1EE);  // _memcpy
atAD81D1:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atAD81F5;
    eax = word1C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x20E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x215);  // SizedStoragePool_ReturnBlock
atAD81F5:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atAD8219;
    eax = word24;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x232);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x239);  // SizedStoragePool_ReturnBlock
atAD8219:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atAD823D;
    eax = word14;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x256);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x25D);  // SizedStoragePool_ReturnBlock
atAD823D:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto atAD8261;
    eax = word2C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x27A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x281);  // SizedStoragePool_ReturnBlock
atAD8261:
    word40 = game::exe::var::text::normal_ats;  // "normal.ats"
    ecx = entry - 0x2C;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x28F);  // NativeString_Assign
    word40 = ebp;
    word44 = 0;
    edx = entry - 0x24;
    word48 = edx;
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x2A5);  // NativeString_Substring
    word40 = eax;
    edx = game::exe::var::text::Effects_Foliage;
    ecx = entry - 0x1C;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x2B9);  // NativeString_ConstructPrefixedHeader
    ecx = entry - 0x2C;
    word40 = ecx;
    edx = entry - 0x14;
    word44 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x2CF);  // NativeString_Concat
    esi = eax;
    edi = ebx + 0x94;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    ebp = word3C;
    if (zero) goto atAD82E5;
    eax = memory<u32>(esi);
    word3C = 1;
    word40 = eax;
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x2ED);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAD82E5;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    word3C = eax;
    eax = memory<u32>(esi + 4);
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x302);  // _memcpy
atAD82E5:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto atAD8309;
    eax = word14;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x322);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x329);  // SizedStoragePool_ReturnBlock
atAD8309:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto atAD832D;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x346);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x34D);  // SizedStoragePool_ReturnBlock
atAD832D:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto atAD8351;
    eax = word24;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x36A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x371);  // SizedStoragePool_ReturnBlock
atAD8351:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto atAD8375;
    eax = word2C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x38E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x395);  // SizedStoragePool_ReturnBlock
atAD8375:
    edx = arg1;
    eax = arg2;
    word3C = 1;
    edx += 1;
    word40 = edx;
    word4 = 0xFFFFFFFFu;
    word44 = eax;
    goto atAD83A5;
atAD838E:
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAD83B1;
    ecx = arg1;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = edi;
atAD83A5:
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x3CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName + 0x3D1);  // SizedStoragePool_ReturnBlock
atAD83B1:
    ecx = wordC;
    edi = word38;
    esi = word34;
    ebx = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_FoliageSystem_SetBushTextureName), "auto_render", "FoliageSystem_SetBushTextureName", enter_AD7FE0},
};
extern "C" const x32::Fn k3a_00AD7FE0 = enter_AD7FE0; extern "C" void k3_00AD7FE0(x32::Cpu& c) { k3a_00AD7FE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
