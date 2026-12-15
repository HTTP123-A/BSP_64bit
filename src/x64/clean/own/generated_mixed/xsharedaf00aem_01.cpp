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
    enter(c, esp, 0x41DD40u, 0xAF00BCu);  // NativeString_Resize
    if (memory<u32>(edi) == esi) goto atAF00D6;
    ecx = memory<u32>(esp + 0x10);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x14);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xAF00D3u);  // _memcpy
    esp += 0xCu;
atAF00D6:
    ecx = esp + 0x10;
    memory<u32>(esp + 0x44) = esi;
    enter(c, esp, 0x4BCC00u, 0xAF00E3u);  // String_LowercaseAscii
    ecx = memory<u32>(esp + 0x10);
    push(c, 0x7FFFFFFFu);
    ecx += 0xFFFFFFFCu;
    push(c, ecx);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, 0x469840u, 0xAF00FEu);  // NativeString_Substring
    eax = memory<u32>(eax + 4);
    if (eax != esi) goto atAF0109;
    setLow(ebx, 0);
    goto atAF011C;
atAF0109:
    push(c, 0xD5D23Cu);  // ".ats"
    push(c, eax);
    enter(c, esp, 0xBF7FBFu, 0xAF0114u);  // __stricmp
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
    enter(c, esp, 0x419CC0u, 0xAF0134u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF013Bu);  // SizedStoragePool_ReturnBlock
atAF013B:
    if (u8(ebx) == 0) goto atAF03CC;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x1C) = esi;
    push(c, 0xCE7894u);
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x48) = u8(1);
    enter(c, esp, 0x41E870u, 0xAF015Eu);  // NativeString_Assign
    push(c, 0x7FFFFFFFu);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0x4C) = u8(2);
    enter(c, esp, 0x467CF0u, 0xAF0176u);  // NativeString_ReverseFindHeader
    push(c, 0xCE7898u);
    ecx = esp + 0x24;
    esi = eax;
    enter(c, esp, 0x41E870u, 0xAF0186u);  // NativeString_Assign
    push(c, 0x7FFFFFFFu);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esp + 0x18;
    enter(c, esp, 0x467CF0u, 0xAF0199u);  // NativeString_ReverseFindHeader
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
    enter(c, esp, 0x419CC0u, 0xAF01B7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF01BEu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0xAF01DBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF01E2u);  // SizedStoragePool_ReturnBlock
atAF01E2:
    if (s32(esi) < 0) goto atAF0258;
    esi += 1;
    push(c, esi);
    push(c, 0);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, 0x469840u, 0xAF01FAu);  // NativeString_Substring
    esi = eax;
    eax = esp + 0x18;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(3);
    if (zero) goto atAF0232;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x20;
    enter(c, esp, 0x41DD40u, 0xAF0217u);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atAF0232;
    ecx = memory<u32>(esp + 0x18);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x1C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xAF022Fu);  // _memcpy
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
    enter(c, esp, 0x419CC0u, 0xAF024Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF0256u);  // SizedStoragePool_ReturnBlock
    goto atAF0266;
atAF0258:
    push(c, 0xD5D7D0u);
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E350u, 0xAF0266u);  // NativeString_AssignCString
atAF0266:
    push(c, 0xD5D7CCu);  // "ats"
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0xAF0274u);  // NativeString_Assign
    push(c, 0);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(0x109CEECu);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x3C;
    push(c, eax);
    memory<u8>(esp + 0x54) = u8(4);
    enter(c, esp, 0x886280u, 0xAF0295u);  // Vfs_EnumerateResourceList
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x44) = u8(6);
    if (zero) goto atAF02B9;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xAF02B2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF02B9u);  // SizedStoragePool_ReturnBlock
atAF02B9:
    if (memory<u32>(esp + 0x38) == 0) goto atAF0383;
atAF02C4:
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, 0x557A90u, 0xAF02D2u);  // PooledStringList_PopFront
    edx = esp + 0x20;
    ecx = edi;
    memory<u8>(esp + 0x44) = u8(7);
    enter(c, esp, 0xAEF3C0u, 0xAF02E2u);  // TextureAtlas_SplitNameMatches
    if (u8(eax) == 0) goto atAF0354;
    setLow(ebx, 0);
    esi = 0;
    ebx = ebx;
atAF02F0:
    if (s32(esi) >= s32(memory<u32>(ebp + 0x14))) goto atAF0344;
    edx = memory<u32>(ebp + 0x10);
    ecx = memory<u32>(edx + esi * 4);
    eax = edx + esi * 4;
    enter(c, esp, 0xB33E40u, 0xAF0303u);  // LogicalTextureBase_GetNameAddress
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
    enter(c, esp, 0xBF7FBFu, 0xAF0331u);  // __stricmp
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
    enter(c, esp, 0xAEF280u, 0xAF0354u);  // TextureAtlas_RegisterDescriptor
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
    enter(c, esp, 0x419CC0u, 0xAF0371u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF0378u);  // SizedStoragePool_ReturnBlock
atAF0378:
    if (memory<u32>(esp + 0x38) != 0) goto atAF02C4;
atAF0383:
    ecx = esp + 0x30;
    memory<u8>(esp + 0x44) = u8(1);
    enter(c, esp, 0x4D05E0u, 0xAF0391u);  // PooledStringList_ClearStorage
    ecx = memory<u32>(esp + 0x34);
    push(c, ecx);
    enter(c, esp, 0xBF65ACu, 0xAF039Bu);  // _free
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
    enter(c, esp, 0x419CC0u, 0xAF03C3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF03CAu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0xAF03EFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xAF03F6u);  // SizedStoragePool_ReturnBlock
atAF03F6:
    ecx = memory<u32>(esp + 0x2C);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x38u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0xAF00AE, "auto_mixed", "sub_AF00AE", enter_AF00AE},
};
const bool installed = install(rows);
}  // namespace
}
