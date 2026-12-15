// xsavebd6990o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebd6990o_calls.h"
#include "../auto/plain_support.h"

namespace game::xsavebd6990o {
namespace {
// BD6990
// to be polished: plain form, because: plain form asked for
void enter_BD6990(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCC5B58u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    ebx = 0;
    word20 = esi;
    word14 = ebx;
    word10 = ebx;
    word24 = 1;
    word28 = ecx;
    ecx = entry - 0x14;
    word4 = ebx;
    enter(c, entry - 0x28, 0x41DD40u, 0xBD69C4u);  // NativeString_Resize
    ecx = word14;
    if (ecx <= ebx) goto atBD69E0;
    eax = word10;
    word24 = ecx;
    word28 = 0x20u;
    word2C = eax;
    enter(c, entry - 0x2C, 0xBF79F0u, 0xBD69D9u);  // _memset
    ecx = word14;
atBD69E0:
    eax = word10;
    if (eax == ebx) goto atBD69FC;
    word24 = ecx;
    word28 = 9;
    word2C = eax;
    enter(c, entry - 0x2C, 0xBF79F0u, 0xBD69F1u);  // _memset
    eax = word10;
    ecx = word14;
atBD69FC:
    if (memory<u8>(0x109CEE4u) == u8(ebx)) goto atBD6A49;
    esi = (entry - 0x28);
    ecx = entry - 0x14;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    word18 = (entry - 0x28);
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto atBD6A42;
    edx = word14;
    word2C = 1;
    word30 = edx;
    ecx = esi;
    enter(c, entry - 0x30, 0x41DD40u, 0xBD6A28u);  // NativeString_Resize
    if (word14 == ebx) goto atBD6A42;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word2C = eax;
    eax = word10;
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, 0xBF7680u, 0xBD6A3Fu);  // _memcpy
atBD6A42:
    enter(c, entry - 0x28, 0xBD6100u, 0xBD6A47u);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6A7B;
atBD6A49:
    edx = memory<u32>(0x109CEE0u);
    if (edx == ebx) goto atBD6A6B;
    if (eax != ebx) goto atBD6A5C;
    eax = 0x109CEE5u;
atBD6A5C:
    word24 = edx;
    word28 = 1;
    word2C = ecx;
    word30 = eax;
    enter(c, entry - 0x30, 0xBFB08Bu, 0xBD6A66u);
    goto atBD6A7B;
atBD6A6B:
    ecx = memory<u32>(0x109CECCu);
    edx = entry - 0x14;
    word24 = edx;
    enter(c, entry - 0x24, 0xBD49B0u, 0xBD6A7Bu);  // SaveStorage_AppendArchiveBytes
atBD6A7B:
    ecx = word10;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD6AA2;
    eax = word14;
    word24 = 1;
    eax += 1;
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, 0x419CC0u, 0xBD6A9Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, 0xBD1510u, 0xBD6AA2u);  // SizedStoragePool_ReturnBlock
atBD6AA2:
    ecx = wordC;
    esi = word20;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word1C;
    c.esp = entry + 4; return;
}

// BD6AC0
// to be polished: plain form, because: plain form asked for
void enter_BD6AC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCC5B78u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    word1C = esi;
    eax = 0xCE4390u;
    if (!zero) goto atBD6AE7;
    eax = 0xCE438Cu;
atBD6AE7:
    word20 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x20, 0x41E870u, 0xBD6AF1u);  // NativeString_Assign
    { const u8 left = memory<u8>(0x109CEE4u), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto atBD6B50;
    esi = (entry - 0x24);
    eax = entry - 0x14;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word18 = (entry - 0x24);
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto atBD6B49;
    ecx = word14;
    word28 = 1;
    word2C = ecx;
    ecx = esi;
    enter(c, entry - 0x2C, 0x41DD40u, 0xBD6B2Eu);  // NativeString_Resize
    if (word14 == 0) goto atBD6B49;
    eax = memory<u32>(esi);
    edx = word10;
    word28 = eax;
    eax = memory<u32>(esi + 4);
    word2C = edx;
    word30 = eax;
    enter(c, entry - 0x30, 0xBF7680u, 0xBD6B46u);  // _memcpy
atBD6B49:
    enter(c, entry - 0x24, 0xBD6100u, 0xBD6B4Eu);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6B8A;
atBD6B50:
    ecx = memory<u32>(0x109CEE0u);
    if (ecx == 0) goto atBD6B7A;
    eax = word10;
    if (eax != 0) goto atBD6B67;
    eax = 0x109CEE5u;
atBD6B67:
    word20 = ecx;
    ecx = word14;
    word24 = 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, 0xBFB08Bu, 0xBD6B75u);
    goto atBD6B8A;
atBD6B7A:
    ecx = memory<u32>(0x109CECCu);
    edx = entry - 0x14;
    word20 = edx;
    enter(c, entry - 0x20, 0xBD49B0u, 0xBD6B8Au);  // SaveStorage_AppendArchiveBytes
atBD6B8A:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD6BB1;
    eax = word14;
    word20 = 1;
    eax += 1;
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, 0x419CC0u, 0xBD6BAAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, 0xBD1510u, 0xBD6BB1u);  // SizedStoragePool_ReturnBlock
atBD6BB1:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word1C;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xBD6990, "auto_save", "ArchiveTextWriter_EmitIndent", enter_BD6990},
    {0xBD6AC0, "auto_save", "ArchiveTextWriter_EmitTerminator", enter_BD6AC0},
};
const bool installed = install(rows);
}  // namespace
}
