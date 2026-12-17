// xsavebd6990o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebd6990o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    word8 = game::exe::fn::eh::BSP_ArchiveTextWriter_EmitIndent;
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
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x34);  // NativeString_Resize
    ecx = word14;
    if (ecx <= ebx) goto atBD69E0;
    eax = word10;
    word24 = ecx;
    word28 = 0x20u;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memset, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x49);  // _memset
    ecx = word14;
atBD69E0:
    eax = word10;
    if (eax == ebx) goto atBD69FC;
    word24 = ecx;
    word28 = 9;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memset, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x61);  // _memset
    eax = word10;
    ecx = word14;
atBD69FC:
    if (memory<u8>(game::exe::var::mission::scrambled) == u8(ebx)) goto atBD6A49;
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
    enter(c, entry - 0x30, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x98);  // NativeString_Resize
    if (word14 == ebx) goto atBD6A42;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word2C = eax;
    eax = word10;
    word30 = eax;
    word34 = ecx;
    enter(c, entry - 0x34, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0xAF);  // _memcpy
atBD6A42:
    enter(c, entry - 0x28, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0xB7);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6A7B;
atBD6A49:
    edx = memory<u32>(game::exe::var::data::data_109CEE0);
    if (edx == ebx) goto atBD6A6B;
    if (eax != ebx) goto atBD6A5C;
    eax = game::exe::var::data::data_109CEE5;
atBD6A5C:
    word24 = edx;
    word28 = 1;
    word2C = ecx;
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::mission::writeToFile, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0xD6);
    goto atBD6A7B;
atBD6A6B:
    ecx = memory<u32>(game::exe::var::mission::storage);
    edx = entry - 0x14;
    word24 = edx;
    enter(c, entry - 0x24, game::exe::fn::mission::appendText, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0xEB);  // SaveStorage_AppendArchiveBytes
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
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x10B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent + 0x112);  // SizedStoragePool_ReturnBlock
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
    word8 = game::exe::fn::eh::BSP_ArchiveTextWriter_EmitTerminator;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    word1C = esi;
    eax = game::exe::var::rdata::rdata_CE4390;
    if (!zero) goto atBD6AE7;
    eax = game::exe::var::rdata::rdata_CE438C;
atBD6AE7:
    word20 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0x31);  // NativeString_Assign
    { const u8 left = memory<u8>(game::exe::var::mission::scrambled), right = 0, result = u8(left - right); zero = result == 0; }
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
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0x6E);  // NativeString_Resize
    if (word14 == 0) goto atBD6B49;
    eax = memory<u32>(esi);
    edx = word10;
    word28 = eax;
    eax = memory<u32>(esi + 4);
    word2C = edx;
    word30 = eax;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0x86);  // _memcpy
atBD6B49:
    enter(c, entry - 0x24, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0x8E);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6B8A;
atBD6B50:
    ecx = memory<u32>(game::exe::var::data::data_109CEE0);
    if (ecx == 0) goto atBD6B7A;
    eax = word10;
    if (eax != 0) goto atBD6B67;
    eax = game::exe::var::data::data_109CEE5;
atBD6B67:
    word20 = ecx;
    ecx = word14;
    word24 = 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::mission::writeToFile, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0xB5);
    goto atBD6B8A;
atBD6B7A:
    ecx = memory<u32>(game::exe::var::mission::storage);
    edx = entry - 0x14;
    word20 = edx;
    enter(c, entry - 0x20, game::exe::fn::mission::appendText, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0xCA);  // SaveStorage_AppendArchiveBytes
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
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0xEA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator + 0xF1);  // SizedStoragePool_ReturnBlock
atBD6BB1:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word1C;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_ArchiveTextWriter_EmitIndent), "auto_save", "ArchiveTextWriter_EmitIndent", enter_BD6990},
    {s32(game::exe::fn::files::BSP_ArchiveTextWriter_EmitTerminator), "auto_save", "ArchiveTextWriter_EmitTerminator", enter_BD6AC0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD6990 = &::game::xsavebd6990o::enter_BD6990; extern "C" void k3_00BD6990(x32::Cpu& c) { k3a_00BD6990(c); }   // K3 direct target (batch 6: adapter of this module)
