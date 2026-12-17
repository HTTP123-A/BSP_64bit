// xsavebd6100o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebd6100o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsavebd6100o {
namespace {
// BD6100
// to be polished: plain form, because: plain form asked for
void enter_BD6100(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    wordC = edi;
    edi = arg2;
    if (carry || zero) goto atBD619E;
atBD6115:
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto atBD6120;
    eax = game::exe::var::data::data_109CEE5;
atBD6120:
    if (memory<u8>(eax + esi) == 0x20u) goto atBD6193;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto atBD6131;
    eax = game::exe::var::data::data_109CEE5;
atBD6131:
    if (memory<u8>(eax + esi) == 0xDu) goto atBD6193;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto atBD6142;
    eax = game::exe::var::data::data_109CEE5;
atBD6142:
    if (memory<u8>(eax + esi) == 0xAu) goto atBD6193;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto atBD6153;
    eax = game::exe::var::data::data_109CEE5;
atBD6153:
    if (memory<u8>(eax + esi) == 9) goto atBD6193;
    if (edi == 0) goto atBD6163;
    ecx = edi;
    eax = edi;
    goto atBD616A;
atBD6163:
    ecx = game::exe::var::data::data_109CEE5;
    eax = ecx;
atBD616A:
    setLow(ecx, memory<u8>(ecx + esi));
    setLow(edx, memory<u8>(eax + esi));
    eax = memory<u32>(game::exe::var::data::data_109CEE0);
    setLow(ecx, u32(s8(u8(ecx)) >> 4));
    word10 = eax;
    setLow(edx, u8(edx) << 4);
    setLow(ecx, u8(ecx) | u8(edx));
    word14 = 1;
    part<u8>(arg1, 0) = u8(u8(ecx));
    ecx = entry + 4;
    word18 = 1;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::mission::writeToFile, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded + 0x90);
atBD6193:
    esi += 1;
    if (esi < ebx) goto atBD6115;
atBD619E:
    if (edi == 0) goto atBD61B5;
    word10 = 1;
    ebx += 1;
    word14 = ebx;
    word18 = edi;
    enter(c, entry - 0x18, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded + 0xAE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded + 0xB5);  // SizedStoragePool_ReturnBlock
atBD61B5:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
}

// BD63B0
// to be polished: plain form, because: plain form asked for
void enter_BD63B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    u32 &word98 = memory<u32>(entry - 0x98);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::script::EHHandler_LuaReader_StoreValue_00cc5af8;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word84 = esi;
    word88 = edi;
    edi = edx;
    eax = memory<u32>(edi);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ecx;
    if (!zero) goto atBD642A;
    edi = memory<u32>(edi + 4);
    enter(c, entry - 0x88, game::exe::fn::lua::text, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x2C);  // LuaObject_GetString
    esi = eax;
    if (esi == 0) goto atBD63F2;
    edx = eax + 1;
atBD63E5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atBD63E5;
    eax -= edx;
    goto atBD63F4;
atBD63F2:
    eax = 0;
atBD63F4:
    word8C = 0;
    word90 = eax;
    ecx = edi;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x4E);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto atBD6813;
    ecx = memory<u32>(edi);
    word8C = ecx;
    word90 = esi;
    word94 = eax;
    enter(c, entry - 0x94, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x63);  // _memcpy
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD642A:
    if (eax != 1) goto atBD644D;
    edi = memory<u32>(edi + 4);
    enter(c, entry - 0x88, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x87);  // LuaObject_GetInteger
    memory<u32>(edi) = eax;
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD644D:
    if (eax != 2) goto atBD6470;
    edi = memory<u32>(edi + 4);
    enter(c, entry - 0x88, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0xAA);  // LuaObject_GetNumber
    memory<float>(edi) = float(fpu.pop());
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD6470:
    word8C = ebx;
    ebx = 3;
    if (eax != ebx) goto atBD6499;
    edi = memory<u32>(edi + 4);
    enter(c, entry - 0x8C, game::exe::fn::mission::yesNo, game::exe::fn::script::BSP_LuaReader_StoreValue + 0xD2);  // LuaObject_GetBoolean
    ebx = word8C;
    memory<u8>(edi) = u8(u8(eax));
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD6499:
    if (eax != 4) goto atBD64FF;
    enter(c, entry - 0x8C, game::exe::fn::mission::isWhole, game::exe::fn::script::BSP_LuaReader_StoreValue + 0xF3);  // LuaObject_IsInteger
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto atBD64D0;
    enter(c, entry - 0x8C, game::exe::fn::scriptArgs::toInteger, game::exe::fn::script::BSP_LuaReader_StoreValue + 0xFE);  // LuaObject_GetInteger
    edi = memory<u32>(edi + 4);
    ecx = eax;
    enter(c, entry - 0x8C, memory<u32>(game::exe::var::script::colourOfNumberValue), game::exe::fn::script::BSP_LuaReader_StoreValue + 0x109);
    ebx = word8C;
    memory<u32>(edi) = eax;
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD64D0:
    enter(c, entry - 0x8C, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x125);  // LuaObject_IsTable
    if (u8(eax) == 0) goto atBD6812;
    edi = memory<u32>(edi + 4);
    ecx = esi;
    enter(c, entry - 0x8C, memory<u32>(game::exe::var::script::colourOfTableValue), game::exe::fn::script::BSP_LuaReader_StoreValue + 0x138);
    ebx = word8C;
    memory<u32>(edi) = eax;
    edi = word88;
    esi = word84;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atBD64FF:
    { const u32 left = eax, right = 5, result = u32(left - right); zero = result == 0; }
    word90 = ebp;
    if (!zero) goto atBD65C2;
    word94 = ebx;
    edx = entry - 0x48;
    word98 = edx;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x164);  // LuaObject_GetByIndex
    ebx = eax;
    word94 = 2;
    eax = entry - 0x5C;
    word98 = eax;
    ecx = esi;
    word4 = 0;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x17F);  // LuaObject_GetByIndex
    ebp = eax;
    word94 = 1;
    ecx = entry - 0x70;
    word98 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x197);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x1A6);  // LuaObject_GetNumber
    part<float>(word80, 0) = float(fpu.pop());
    ecx = ebp;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x1B1);  // LuaObject_GetNumber
    part<float>(word7C, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x1BC);  // LuaObject_GetNumber
    part<float>(word78, 0) = float(fpu.pop());
    edi = memory<u32>(edi + 4);
    fpu.push(part<float>(word80, 0));
    memory<float>(edi) = float(fpu.pop());
    ecx = entry - 0x70;
    fpu.push(part<float>(word7C, 0));
    part<u8>(word4, 0) = u8(1);
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    memory<float>(edi + 8) = float(fpu.pop());
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x1E8);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x1F9);  // LuaObject_Destruct
    ecx = entry - 0x48;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x20D);  // LuaObject_Destruct
    goto atBD6811;
atBD65C2:
    if (eax != 6) goto atBD6641;
    word94 = 2;
    edx = entry - 0x5C;
    word98 = edx;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x223);  // LuaObject_GetByIndex
    ebp = eax;
    word94 = 1;
    eax = entry - 0x48;
    word98 = eax;
    ecx = esi;
    word4 = ebx;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x23A);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x249);  // LuaObject_GetNumber
    part<float>(word78, 0) = float(fpu.pop());
    ecx = ebp;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x254);  // LuaObject_GetNumber
    part<float>(word7C, 0) = float(fpu.pop());
    edi = memory<u32>(edi + 4);
    fpu.push(part<float>(word78, 0));
    memory<float>(edi) = float(fpu.pop());
    ecx = entry - 0x48;
    fpu.push(part<float>(word7C, 0));
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<float>(edi + 4) = float(fpu.pop());
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x278);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x28C);  // LuaObject_Destruct
    goto atBD6811;
atBD6641:
    if (eax != 7) goto atBD66CF;
    edi = memory<u32>(edi + 4);
    eax = 0;
    ebp = edi;
atBD6651:
    ebx = eax + 1;
    word94 = ebx;
    ecx = entry - 0x70;
    word98 = ecx;
    ecx = esi;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x2B1);  // LuaObject_GetByIndex
    word4 = 5;
    eax = 0;
    edi = edi;
atBD6670:
    edi = eax + 1;
    word94 = edi;
    edx = entry - 0x48;
    word98 = edx;
    ecx = entry - 0x70;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x2D2);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x2E1);  // LuaObject_GetNumber
    memory<float>(ebp) = float(fpu.pop());
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x2F5);  // LuaObject_Destruct
    eax = edi;
    ebp += 4;
    if (s32(eax) < 4) goto atBD6670;
    ecx = entry - 0x70;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x313);  // LuaObject_Destruct
    eax = ebx;
    if (s32(eax) < 4) goto atBD6651;
    goto atBD6811;
atBD66CF:
    if (eax != 8) goto atBD67ED;
    word94 = 4;
    eax = entry - 0x20;
    word98 = eax;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x334);  // LuaObject_GetByIndex
    ebp = eax;
    word94 = ebx;
    ecx = entry - 0x34;
    word98 = ecx;
    ecx = esi;
    word4 = 7;
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x34E);  // LuaObject_GetByIndex
    ebx = eax;
    word94 = 2;
    edx = entry - 0x5C;
    word98 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x366);  // LuaObject_GetByIndex
    word78 = eax;
    word94 = 1;
    eax = entry - 0x48;
    word98 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x98, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x380);  // LuaObject_GetByIndex
    ecx = eax;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x38F);  // LuaObject_GetNumber
    part<float>(word7C, 0) = float(fpu.pop());
    ecx = word78;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x39C);  // LuaObject_GetNumber
    part<float>(word78, 0) = float(fpu.pop());
    ecx = ebx;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x3A7);  // LuaObject_GetNumber
    part<float>(word80, 0) = float(fpu.pop());
    ecx = ebp;
    enter(c, entry - 0x90, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x3B2);  // LuaObject_GetNumber
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    eax = memory<u32>(edi + 4);
    part<float>(word70, 0) = float(fpu.pop());
    ecx = word70;
    fpu.push(part<float>(word78, 0));
    memory<u32>(eax) = ecx;
    part<float>(word6C, 0) = float(fpu.pop());
    edx = word6C;
    fpu.push(part<float>(word80, 0));
    memory<u32>(eax + 4) = edx;
    part<float>(word68, 0) = float(fpu.pop());
    ecx = word68;
    fpu.push(part<float>(word74, 0));
    memory<u32>(eax + 8) = ecx;
    part<float>(word64, 0) = float(fpu.pop());
    edx = word64;
    ecx = entry - 0x48;
    memory<u32>(eax + 0xC) = edx;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x405);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x416);  // LuaObject_Destruct
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x427);  // LuaObject_Destruct
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x90, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x43B);  // LuaObject_Destruct
    goto atBD6811;
atBD67ED:
    if (eax != 0xAu) goto atBD6811;
    enter(c, entry - 0x90, game::exe::fn::lua::text, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x447);  // LuaObject_GetString
    word94 = eax;
    enter(c, entry - 0x94, game::exe::fn::other::fn_BF8417, game::exe::fn::script::BSP_LuaReader_StoreValue + 0x44D);
    word74 = eax;
    eax = memory<u32>(edi + 4);
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = x0.u[0];
atBD6811:
    ebp = word90;
atBD6812:
    ebx = word8C;
atBD6813:
    ecx = wordC;
    edi = word88;
    esi = word84;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded), "auto_save", "ArchiveTextWriter_EmitCompactEncoded", enter_BD6100},
    {s32(game::exe::fn::script::BSP_LuaReader_StoreValue), "auto_save", "LuaReader_StoreValue", enter_BD63B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD6100 = &::game::xsavebd6100o::enter_BD6100; extern "C" void k3_00BD6100(x32::Cpu& c) { k3a_00BD6100(c); }   // K3 direct target (batch 6: adapter of this module)
