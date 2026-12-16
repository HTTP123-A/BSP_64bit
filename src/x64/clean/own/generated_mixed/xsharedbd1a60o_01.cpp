// xsharedbd1a60o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbd1a60o_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedbd1a60o {
namespace {
// BD1A60
// to be polished: plain form, because: plain form asked for
void enter_BD1A60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_StringBuilder_AppendCString;
    wordC = eax;
    eax = arg1;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u32 result = u32(eax); zero = result == 0; }
    word18 = esi;
    esi = ecx;
    if (zero) goto atBD1AF9;
    word1C = ebp;
    word20 = edi;
    word24 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_StringBuilder_AppendCString + 0x2F);  // NativeString_Assign
    edi = word14;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = word10;
    word4 = 0;
    if (zero) goto atBD1AC4;
    word24 = ebx;
    ebx = memory<u32>(esi);
    word28 = 1;
    eax = edi + ebx;
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_StringBuilder_AppendCString + 0x53);  // NativeString_Resize
    ecx = memory<u32>(esi + 4);
    word28 = edi;
    ecx += ebx;
    word2C = ebp;
    word30 = ecx;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_StringBuilder_AppendCString + 0x60);  // _memcpy
    ebx = word24;
atBD1AC4:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD1AE3;
    word24 = 1;
    edi += 1;
    word28 = edi;
    word2C = ebp;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_StringBuilder_AppendCString + 0x7C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_StringBuilder_AppendCString + 0x83);  // SizedStoragePool_ReturnBlock
atBD1AE3:
    edi = word20;
    ebp = word1C;
    eax = esi;
    esi = word18;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
atBD1AF9:
    ecx = wordC;
    eax = esi;
    esi = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// BD1D90
// to be polished: plain form, because: plain form asked for
void enter_BD1D90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_StringBuilder_AppendFloat;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word58 = ebx;
    word5C = ebp;
    ebx = ecx;
    eax = memory<u32>(ebx + 0x14);
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word60 = esi;
    word64 = edi;
    if (!zero) goto atBD1DBC;
    eax = game::exe::var::data::data_1090AB4;
atBD1DBC:
    fpu.push(part<float>(arg1, 0));
    memory<double>(entry - 0x6C) = fpu.pop();
    word70 = eax;
    eax = entry - 0x4C;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::sprintf, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0x41);  // _sprintf
    eax = entry - 0x4C;
    word54 = ebp;
    word50 = ebp;
    edx = eax + 1;
atBD1DE3:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atBD1DE3;
    eax -= edx;
    word68 = 1;
    word6C = eax;
    ecx = entry - 0x54;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0x6A);  // NativeString_Resize
    esi = word50;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = word54;
    if (zero) goto atBD1E18;
    ecx = edi + 1;
    word68 = ecx;
    edx = entry - 0x4C;
    word6C = edx;
    word70 = esi;
    enter(c, entry - 0x70, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0x85);  // _memcpy
atBD1E18:
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atBD1E41;
    ebp = memory<u32>(ebx);
    word68 = 1;
    eax = edi + ebp;
    word6C = eax;
    ecx = ebx;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0x9F);  // NativeString_Resize
    ecx = memory<u32>(ebx + 4);
    word68 = edi;
    ecx += ebp;
    word6C = esi;
    word70 = ecx;
    enter(c, entry - 0x70, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0xAC);  // _memcpy
    ebp = 0;
atBD1E41:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD1E60;
    word68 = 1;
    edi += 1;
    word6C = edi;
    word70 = esi;
    enter(c, entry - 0x70, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0xC9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_StringBuilder_AppendFloat + 0xD0);  // SizedStoragePool_ReturnBlock
atBD1E60:
    ecx = wordC;
    edi = word64;
    esi = word60;
    ebp = word5C;
    eax = ebx;
    ebx = word58;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_StringBuilder_AppendCString), "auto_mixed", "StringBuilder_AppendCString", enter_BD1A60},
    {s32(game::exe::fn::other::BSP_StringBuilder_AppendFloat), "auto_mixed", "StringBuilder_AppendFloat", enter_BD1D90},
};
const bool installed = install(rows);
}  // namespace
}
