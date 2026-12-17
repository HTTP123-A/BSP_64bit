// xsharedaf00aem_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedaf00aem_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedaf00aem {
namespace {
// AF00AE
// to be polished: plain form, because: stack at ret
void enter_AF00AE(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_AF00AE + 0xE);  // NativeString_Resize
    if (memory<u32>(edi) == esi) goto atAF00D6;
    ecx = memory<u32>(esp + 0x10);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x14);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_AF00AE + 0x25);  // _memcpy
    esp += 0xCu;
atAF00D6:
    ecx = esp + 0x10;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, game::exe::fn::other::BSP_String_LowercaseAscii, game::exe::fn::shared::fn_AF00AE + 0x35);  // String_LowercaseAscii
    ecx = memory<u32>(esp + 0x10);
    push(c, 0x7FFFFFFFu);
    ecx += u32(-4);
    push(c, ecx);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::shared::fn_AF00AE + 0x50);  // NativeString_Substring
    eax = memory<u32>(eax + 4);
    if (eax != esi) goto atAF0109;
    setLow(ebx, 0);
    goto atAF011C;
atAF0109:
    push(c, game::exe::var::text::ats);  // ".ats"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::shared::fn_AF00AE + 0x66);  // __stricmp
    esp += 8;
    setLow(ebx, (eax == 0) ? 1 : 0);
atAF011C:
    ecx = memory<u32>(esp + 0x2C);
    if (ecx == esi) goto atAF013B;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x86);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x8D);  // SizedStoragePool_ReturnBlock
atAF013B:
    if (u8(ebx) == 0) goto atAF03CC;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x1C) = esi;
    push(c, game::exe::var::rdata::rdata_CE7894);
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x48) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_AF00AE + 0xB0);  // NativeString_Assign
    push(c, 0x7FFFFFFFu);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0x4C) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, game::exe::fn::shared::fn_AF00AE + 0xC8);  // NativeString_ReverseFindHeader
    push(c, game::exe::var::rdata::rdata_CE7898);
    ecx = esp + 0x24;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_AF00AE + 0xD8);  // NativeString_Assign
    push(c, 0x7FFFFFFFu);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, game::exe::fn::shared::fn_AF00AE + 0xEB);  // NativeString_ReverseFindHeader
    if (s32(eax) <= s32(esi)) goto atAF019F;
    esi = eax;
atAF019F:
    ecx = memory<u32>(esp + 0x24);
    if (ecx == 0) goto atAF01BE;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x109);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x110);  // SizedStoragePool_ReturnBlock
atAF01BE:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(1);
    if (zero) goto atAF01E2;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x12D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x134);  // SizedStoragePool_ReturnBlock
atAF01E2:
    if (s32(esi) < 0) goto atAF0258;
    esi += 1;
    push(c, esi);
    push(c, 0);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::shared::fn_AF00AE + 0x14C);  // NativeString_Substring
    esi = eax;
    eax = esp + 0x18;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(3);
    if (zero) goto atAF0232;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_AF00AE + 0x169);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAF0232;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x1C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_AF00AE + 0x181);  // _memcpy
    esp += 0xCu;
atAF0232:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(1);
    if (zero) goto atAF0266;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x1A1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x1A8);  // SizedStoragePool_ReturnBlock
    goto atAF0266;
atAF0258:
    push(c, game::exe::var::rdata::rdata_D5D7D0);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::shared::fn_AF00AE + 0x1B8);  // NativeString_AssignCString
atAF0266:
    push(c, game::exe::var::text::ats_D5D7CC);  // "ats"
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_AF00AE + 0x1C6);  // NativeString_Assign
    push(c, 0);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x3C;
    push(c, eax);
    memory<u8>(esp + 0x54) = u8(4);
    enter(c, esp, game::exe::fn::mission::listFiles, game::exe::fn::shared::fn_AF00AE + 0x1E7);  // Vfs_EnumerateResourceList
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(6);
    if (zero) goto atAF02B9;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x204);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x20B);  // SizedStoragePool_ReturnBlock
atAF02B9:
    if (memory<u32>(esp + 0x38) == 0) goto atAF0383;
atAF02C4:
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_PooledStringList_PopFront, game::exe::fn::shared::fn_AF00AE + 0x224);  // PooledStringList_PopFront
    edx = esp + 0x20;
    ecx = edi;
    memory<u8>(esp + 0x44) = u8(7);
    enter(c, esp, game::exe::fn::render::BSP_TextureAtlas_SplitNameMatches, game::exe::fn::shared::fn_AF00AE + 0x234);  // TextureAtlas_SplitNameMatches
    if (u8(eax) == 0) goto atAF0354;
    setLow(ebx, 0);
    esi = 0;
    ebx = ebx;
atAF02F0:
    if (s32(esi) >= s32(memory<u32>(ebp + 0x14))) goto atAF0344;
    edx = memory<u32>(ebp + 0x10);
    ecx = memory<u32>(edx + esi * 4);
    eax = edx + esi * 4;
    enter(c, esp, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, game::exe::fn::shared::fn_AF00AE + 0x255);  // LogicalTextureBase_GetNameAddress
    edx = memory<u32>(eax);
    ecx = memory<u32>(edi);
    if (edx == ecx) goto atAF030F;
    setLow(eax, 0);
    goto atAF0339;
atAF030F:
    if (edx != 0) goto atAF031B;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    eax = ecx;
    goto atAF0334;
atAF031B:
    if (ecx != 0) goto atAF0324;
    eax = ecx + 1;
    goto atAF0334;
atAF0324:
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(eax + 4);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::shared::fn_AF00AE + 0x283);  // __stricmp
    esp += 8;
atAF0334:
    setLow(eax, (eax == 0) ? 1 : 0);
atAF0339:
    setLow(ebx, u8(ebx) | u8(eax));
    esi += 1;
    if (u8(ebx) == 0) goto atAF02F0;
    goto atAF0354;
atAF0344:
    if (u8(ebx) != 0) goto atAF0354;
    eax = esp + 0x20;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::scene::addFile, game::exe::fn::shared::fn_AF00AE + 0x2A6);  // TextureAtlas_RegisterDescriptor
atAF0354:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(6);
    if (zero) goto atAF0378;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x2C3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x2CA);  // SizedStoragePool_ReturnBlock
atAF0378:
    if (memory<u32>(esp + 0x38) != 0) goto atAF02C4;
atAF0383:
    ecx = esp + 0x30;
    memory<u8>(esp + 0x44) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_PooledStringList_ClearStorage, game::exe::fn::shared::fn_AF00AE + 0x2E3);  // PooledStringList_ClearStorage
    ecx = memory<u32>(esp + 0x34);
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_AF00AE + 0x2ED);  // _free
    ecx = memory<u32>(esp + 0x20);
    esp += 4;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x34) = 0;
    memory<u8>(esp + 0x44) = u8(0);
    if (zero) goto atAF03CA;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x315);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x31C);  // SizedStoragePool_ReturnBlock
atAF03CA:
    esi = 0;
atAF03CC:
    eax = memory<u32>(esp + 0x14);
    edi = pop(c);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(esp + 0x38) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto atAF03F6;
    edx = memory<u32>(esp);
    push(c, 1);
    edx += 1;
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_AF00AE + 0x341);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_AF00AE + 0x348);  // SizedStoragePool_ReturnBlock
atAF03F6:
    ecx = memory<u32>(esp + 0x2C);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x38u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_AF00AE), "auto_mixed", "sub_AF00AE", enter_AF00AE},
};
const bool installed = install(rows);
}  // namespace
}
