// xshared4cad40o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4cad40o_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4cad40o {
namespace {
// 4CAD40
// to be polished: plain form, because: plain form asked for
void enter_4CAD40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC655F0u;
    wordC = eax;
    eax = arg1;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebp;
    word34 = esi;
    esi = ecx;
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at4CAD81;
    if (ecx == 0) goto at4CAD81;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, 0xBF9440u, 0x4CAD75u);  // _strstr
    if (eax == 0) goto at4CAD81;
    eax -= memory<u32>(esi + 4);
    goto at4CAD84;
at4CAD81:
    eax |= 0xFFFFFFFFu;
at4CAD84:
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (zero) goto at4CAEFC;
    word38 = ebx;
    ebx = arg2;
    word3C = edi;
at4CAD95:
    ecx = arg1;
    eax = memory<u32>(ecx);
    word40 = 0x7FFFFFFFu;
    eax += ebp;
    word44 = eax;
    edx = entry - 0x14;
    word48 = edx;
    ecx = esi;
    enter(c, entry - 0x48, 0x469840u, 0x4CADAFu);  // NativeString_Substring
    edi = eax;
    word40 = ebp;
    word44 = 0;
    eax = entry - 0x1C;
    word48 = eax;
    ecx = esi;
    word4 = 0;
    enter(c, entry - 0x48, 0x469840u, 0x4CADC8u);  // NativeString_Substring
    word40 = ebx;
    ecx = entry - 0x24;
    word44 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x44, 0x4261A0u, 0x4CADDAu);  // NativeString_Concat
    word40 = edi;
    edx = entry - 0x2C;
    word44 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x44, 0x4261A0u, 0x4CADECu);  // NativeString_Concat
    edi = eax;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at4CAE1B;
    eax = memory<u32>(edi);
    word40 = 1;
    word44 = eax;
    ecx = esi;
    enter(c, entry - 0x44, 0x41DD40u, 0x4CAE03u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at4CAE1B;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word40 = eax;
    eax = memory<u32>(edi + 4);
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0xBF7680u, 0x4CAE18u);  // _memcpy
at4CAE1B:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4CAE3F;
    eax = word2C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0x4CAE38u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0x4CAE3Fu);  // SizedStoragePool_ReturnBlock
at4CAE3F:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at4CAE63;
    eax = word24;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0x4CAE5Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0x4CAE63u);  // SizedStoragePool_ReturnBlock
at4CAE63:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at4CAE87;
    eax = word1C;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0x4CAE80u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0x4CAE87u);  // SizedStoragePool_ReturnBlock
at4CAE87:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at4CAEAE;
    eax = word14;
    word40 = 1;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0x4CAEA7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0x4CAEAEu);  // SizedStoragePool_ReturnBlock
at4CAEAE:
    eax = memory<u32>(ebx);
    ecx = memory<u32>(esi + 4);
    edx = arg1;
    edx = memory<u32>(edx + 4);
    eax += ebp;
    if (ecx == 0) goto at4CAEE5;
    if (edx == 0) goto at4CAEE5;
    if (s32(eax) >= 0) goto at4CAECC;
    eax = 0;
    goto at4CAED0;
at4CAECC:
    if (eax > memory<u32>(esi)) goto at4CAEE5;
at4CAED0:
    eax += ecx;
    word40 = edx;
    word44 = eax;
    enter(c, entry - 0x44, 0xBF9440u, 0x4CAED9u);  // _strstr
    if (eax == 0) goto at4CAEE5;
    eax -= memory<u32>(esi + 4);
    goto at4CAEE8;
at4CAEE5:
    eax |= 0xFFFFFFFFu;
at4CAEE8:
    { const u32 left = arg3, right = 1, result = u32(left - right); arg3 = result; zero = result == 0; }
    ebp = eax;
    if (zero) goto at4CAEFA;
    if (eax != 0xFFFFFFFFu) goto at4CAD95;
at4CAEFA:
    edi = word3C;
    ebx = word38;
at4CAEFC:
    ecx = wordC;
    esi = word34;
    ebp = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {0x4CAD40, "auto_mixed", "String_ReplaceSubstrings", enter_4CAD40},
};
const bool installed = install(rows);
}  // namespace
}
