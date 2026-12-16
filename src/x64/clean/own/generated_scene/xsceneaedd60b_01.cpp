// xsceneaedd60b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaedd60b_calls.h"
#include "../auto/plain_support.h"

namespace game::xsceneaedd60b {
namespace {
// AEDD60
// to be polished: plain form, because: plain form asked for
void enter_AEDD60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_TerrainBlockF32_WriteChunk;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word24 = ebp;
    word28 = esi;
    word2C = edi;
    word30 = 1;
    esi = ecx;
    edi = 0;
    word34 = 3;
    ecx = entry - 0x1C;
    word1C = edi;
    word18 = edi;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x34);  // NativeString_Resize
    eax = word18;
    if (eax == edi) goto atAEDDB2;
    ecx = word1C;
    ecx += 1;
    word30 = ecx;
    word34 = game::exe::var::rdata::rdata_D5D49C;  // "F32"
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x4F);  // _memcpy
atAEDDB2:
    ebp = arg1;
    edx = entry - 0x1C;
    word30 = edx;
    ecx = ebp;
    word4 = edi;
    enter(c, entry - 0x30, game::exe::fn::models::BSP_StreamWriter_BeginChunk, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x66);  // StreamWriter_BeginChunk
    ecx = word18;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAEDDED;
    eax = word1C;
    word30 = 1;
    eax += 1;
    word34 = eax;
    word38 = ecx;
    enter(c, entry - 0x38, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x86);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x8D);  // SizedStoragePool_ReturnBlock
atAEDDED:
    word30 = ebx;
    ebx = 0;
    if (s32(memory<u32>(esi + 0x30)) <= s32(edi)) goto atAEDE38;
    eax = memory<u32>(esi + 0x2C);
atAEDDF8:
    if (s32(eax) <= 0) goto atAEDE2E;
atAEDE00:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    word34 = ebx;
    word38 = edi;
    ecx = entry + 4;
    word3C = ecx;
    ecx = esi;
    enter(c, entry - 0x3C, edx, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0xB0);
    fpu.push(part<float>(arg1, 0));
    eax = entry - 0x20;
    word34 = eax;
    word38 = ecx;
    ecx = ebp;
    part<float>(word38, 0) = float(fpu.pop());
    enter(c, entry - 0x38, game::exe::fn::files::BSP_StreamWriter_WriteFloatAndDebit, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0xC4);  // StreamWriter_WriteFloatAndDebit
    eax = memory<u32>(esi + 0x2C);
    edi += 1;
    if (s32(edi) < s32(eax)) goto atAEDE00;
atAEDE2E:
    ebx += 1;
    edi = 0;
    if (s32(ebx) < s32(memory<u32>(esi + 0x30))) goto atAEDDF8;
atAEDE38:
    word34 = 1;
    word38 = 3;
    ecx = entry - 0x14;
    word14 = edi;
    word10 = edi;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0xED);  // NativeString_Resize
    eax = word10;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = word30;
    if (zero) goto atAEDE6C;
    ecx = word14;
    ecx += 1;
    word30 = ecx;
    word34 = game::exe::var::rdata::rdata_D5D49C;  // "F32"
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::memcpy, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x109);  // _memcpy
atAEDE6C:
    edx = entry - 0x14;
    word30 = edx;
    ecx = ebp;
    word4 = 1;
    enter(c, entry - 0x30, game::exe::fn::models::BSP_StreamWriter_EndChunk, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x120);  // StreamWriter_EndChunk
    eax = word10;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    edi = word2C;
    esi = word28;
    word4 = 0xFFFFFFFFu;
    ebp = word24;
    if (zero) goto atAEDEAA;
    ecx = word14;
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x143);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk + 0x14A);  // SizedStoragePool_ReturnBlock
atAEDEAA:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_TerrainBlockF32_WriteChunk), "auto_scene", "TerrainBlockF32_WriteChunk", enter_AEDD60},
};
const bool installed = install(rows);
}  // namespace
}
