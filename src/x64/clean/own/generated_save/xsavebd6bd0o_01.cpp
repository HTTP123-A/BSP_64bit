// xsavebd6bd0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebd6bd0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsavebd6bd0o {
namespace {
// BD6BD0
// to be polished: plain form, because: plain form asked for
void enter_BD6BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ArchiveTextWriter_EmitString;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    { const u8 left = memory<u8>(game::exe::var::mission::scrambled), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto atBD6C46;
    esi = (entry - 0x1C);
    eax = entry + 4;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word10 = (entry - 0x1C);
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto atBD6C3F;
    ecx = arg1;
    word20 = 1;
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0x54);  // NativeString_Resize
    if (arg1 == 0) goto atBD6C3F;
    eax = memory<u32>(esi);
    edx = arg2;
    word20 = eax;
    eax = memory<u32>(esi + 4);
    word24 = edx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0x6C);  // _memcpy
atBD6C3F:
    enter(c, entry - 0x1C, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0x74);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6C80;
atBD6C46:
    ecx = memory<u32>(game::exe::var::data::data_109CEE0);
    if (ecx == 0) goto atBD6C70;
    eax = arg2;
    if (eax != 0) goto atBD6C5D;
    eax = game::exe::var::data::data_109CEE5;
atBD6C5D:
    word18 = ecx;
    ecx = arg1;
    word1C = 1;
    word20 = ecx;
    word24 = eax;
    enter(c, entry - 0x24, game::exe::fn::mission::writeToFile, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0x9B);
    goto atBD6C80;
atBD6C70:
    ecx = memory<u32>(game::exe::var::mission::storage);
    edx = entry + 4;
    word18 = edx;
    enter(c, entry - 0x18, game::exe::fn::mission::appendText, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0xB0);  // SaveStorage_AppendArchiveBytes
atBD6C80:
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD6CA7;
    eax = arg1;
    word18 = 1;
    eax += 1;
    word1C = eax;
    word20 = ecx;
    enter(c, entry - 0x20, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0xD0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_ArchiveTextWriter_EmitString + 0xD7);  // SizedStoragePool_ReturnBlock
atBD6CA7:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word14;
    c.esp = entry + 0xC; return;
}

// BD7180
// to be polished: plain form, because: plain form asked for
void enter_BD7180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaObject_SetTypedValue;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg3;
    { const u32 result = u32(eax); zero = result == 0; }
    word38 = esi;
    esi = ecx;
    if (!zero) goto atBD7222;
    eax = arg1;
    if (eax != 0) goto atBD71CE;
    eax = arg4;
    ecx = arg2;
    word3C = eax;
    word40 = ecx;
    ecx = esi;
    enter(c, entry - 0x40, game::exe::fn::mission::setTextAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x3C);  // LuaObject_SetCString
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD71CE:
    if (eax != 1) goto atBD71F4;
    edx = arg4;
    eax = arg2;
    word3C = edx;
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::mission::setTextAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x62);  // LuaObject_SetStringAtIndex
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD71F4:
    if (eax != 2) goto atBD7A09;
    ecx = arg4;
    edx = truncated(part<float>(arg2, 0));
    word3C = ecx;
    word40 = edx;
    ecx = esi;
    enter(c, entry - 0x40, game::exe::fn::mission::setTextAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x90);  // LuaObject_SetStringAtIndex
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7222:
    word3C = ebp;
    ebp = 1;
    if (eax != ebp) goto atBD72F0;
    eax = arg1;
    if (eax != 0) goto atBD729B;
    eax = arg2;
    word40 = eax;
    ecx = entry + 4;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0xC6);  // NativeString_Assign
    ecx = arg4;
    word40 = ecx;
    edx = entry + 4;
    word44 = edx;
    ecx = esi;
    word4 = 0;
    enter(c, entry - 0x44, game::exe::fn::scriptArgs::setField, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0xDF);  // LuaObject_SetNativeStringInteger
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD7A08;
    eax = arg1;
    word40 = ebp;
    eax += ebp;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x101);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x108);  // SizedStoragePool_ReturnBlock
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD729B:
    if (eax != ebp) goto atBD72C3;
    eax = arg4;
    ecx = arg2;
    word40 = eax;
    word44 = ecx;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::luaObject::setIntegerAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x130);  // LuaObject_SetIntegerAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD72C3:
    if (eax != 2) goto atBD7A08;
    edx = arg4;
    eax = truncated(part<float>(arg2, 0));
    word40 = edx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::luaObject::setIntegerAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x15D);  // LuaObject_SetIntegerAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD72F0:
    if (eax != 2) goto atBD73BF;
    eax = arg1;
    if (eax != 0) goto atBD7364;
    ecx = arg2;
    word40 = ecx;
    ecx = entry + 4;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x18F);  // NativeString_Assign
    fpu.push(part<float>(arg4, 0));
    word40 = ecx;
    edx = entry + 4;
    part<float>(word40, 0) = float(fpu.pop());
    word44 = edx;
    ecx = esi;
    word4 = ebp;
    enter(c, entry - 0x44, game::exe::fn::mission::setNumberAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x1A7);  // LuaObject_SetNumberField
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD7A08;
    eax = arg1;
    word40 = ebp;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x1CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x1D1);  // SizedStoragePool_ReturnBlock
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7364:
    if (eax != ebp) goto atBD738D;
    fpu.push(part<float>(arg4, 0));
    eax = arg2;
    word40 = ecx;
    part<float>(word40, 0) = float(fpu.pop());
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x1FA);  // LuaObject_SetNumericElement
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD738D:
    if (eax != 2) goto atBD7A08;
    fpu.push(part<float>(arg4, 0));
    word40 = ecx;
    ecx = truncated(part<float>(arg2, 0));
    part<float>(word40, 0) = float(fpu.pop());
    word44 = ecx;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x22C);  // LuaObject_SetNumericElement
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD73BF:
    if (eax != 3) goto atBD7470;
    eax = arg1;
    if (eax != 0) goto atBD741B;
    edx = arg2;
    word40 = edx;
    ecx = entry + 4;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x25E);  // NativeString_Assign
    eax = arg4;
    word40 = eax;
    ecx = entry + 4;
    word44 = ecx;
    ecx = esi;
    word4 = 2;
    enter(c, entry - 0x44, game::exe::fn::lua::setBool, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x277);  // LuaObject_SetBoolean
    ecx = entry + 4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x288);  // NativeString_DestroyStorage
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD741B:
    if (eax != ebp) goto atBD7441;
    edx = arg4;
    eax = arg2;
    word40 = edx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::mission::setYesNoAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x2AE);  // LuaObject_SetBooleanAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7441:
    if (eax != 2) goto atBD7A08;
    ecx = arg4;
    edx = truncated(part<float>(arg2, 0));
    word40 = ecx;
    word44 = edx;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::mission::setYesNoAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x2DD);  // LuaObject_SetBooleanAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7470:
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    word40 = edi;
    if (!zero) goto atBD7527;
    ecx = arg4;
    enter(c, entry - 0x40, memory<u32>(game::exe::var::mission::numberOfReference), game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x304);
    edi = eax;
    eax = arg1;
    if (eax != 0) goto atBD74D6;
    eax = arg2;
    word44 = eax;
    ecx = entry + 4;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x31C);  // NativeString_Assign
    word44 = edi;
    ecx = entry + 4;
    word48 = ecx;
    ecx = esi;
    word4 = 3;
    enter(c, entry - 0x48, game::exe::fn::scriptArgs::setField, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x331);  // LuaObject_SetNativeStringInteger
    ecx = entry + 4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x342);  // NativeString_DestroyStorage
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD74D6:
    if (eax != ebp) goto atBD74FB;
    edx = arg2;
    word44 = edi;
    word48 = edx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::luaObject::setIntegerAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x367);  // LuaObject_SetIntegerAtIndex
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD74FB:
    if (eax != 2) goto atBD7A07;
    eax = truncated(part<float>(arg2, 0));
    word44 = edi;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::luaObject::setIntegerAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x393);  // LuaObject_SetIntegerAtIndex
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7527:
    if (eax != 5) goto atBD7648;
    ecx = entry - 0x34;
    enter(c, entry - 0x40, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x3B9);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 4;
    if (!zero) goto atBD758A;
    edi = arg2;
    word44 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x3D7);  // NativeString_Assign
    ecx = entry + 4;
    word44 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x44, game::exe::fn::mission::setTableAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x3E8);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x3F6);  // NativeString_DestroyStorage
    word44 = edi;
    edx = entry - 0x20;
    word48 = edx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::lua::byName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x403);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(6);
    goto atBD75D3;
atBD758A:
    if (eax != ebp) goto atBD75AE;
    edi = arg2;
    word44 = edi;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x41A);  // LuaObject_SetNewTableAtIndex
    word44 = edi;
    eax = entry - 0x20;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x427);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(7);
    goto atBD75D3;
atBD75AE:
    if (eax != 2) goto atBD75EB;
    edi = truncated(part<float>(arg2, 0));
    word44 = edi;
    ecx = esi;
    enter(c, entry - 0x44, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x441);  // LuaObject_SetNewTableAtIndex
    word44 = edi;
    ecx = entry - 0x20;
    word48 = ecx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x44E);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(8);
atBD75D3:
    word44 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x45D);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x46B);  // LuaObject_Destruct
atBD75EB:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x47F);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = 2;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x491);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 8));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = 3;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x4A3);  // LuaObject_SetNumericElement
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x4B4);  // LuaObject_Destruct
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7648:
    { const u32 left = eax, right = 6, result = u32(left - right); zero = result == 0; }
    word44 = ebx;
    if (!zero) goto atBD772E;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x4DB);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = 9;
    word4 = ebx;
    if (!zero) goto atBD76AC;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x4FA);  // NativeString_Assign
    edx = entry + 4;
    word48 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x50B);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x518);  // NativeString_DestroyStorage
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x525);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0xBu);
    goto atBD76F5;
atBD76AC:
    if (eax != ebp) goto atBD76D0;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x53C);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x549);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0xCu);
    goto atBD76F5;
atBD76D0:
    if (eax != 2) goto atBD770C;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x563);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x570);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0xDu);
atBD76F5:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x57F);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x58C);  // LuaObject_Destruct
atBD770C:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x5A0);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 2;
    goto atBD795C;
atBD772E:
    if (eax != 7) goto atBD7858;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x5C0);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xEu;
    if (!zero) goto atBD7791;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x5DE);  // NativeString_Assign
    eax = entry + 4;
    word48 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x5EF);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x5FD);  // NativeString_DestroyStorage
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x60A);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0x10u);
    goto atBD77DA;
atBD7791:
    if (eax != ebp) goto atBD77B5;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x621);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x62E);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x11u);
    goto atBD77DA;
atBD77B5:
    if (eax != 2) goto atBD77F2;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x648);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x655);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x12u);
atBD77DA:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x664);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x672);  // LuaObject_Destruct
atBD77F2:
    esi = arg4;
    ebx = 4;
    goto atBD7800;
atBD7800:
    word48 = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x68A);  // LuaObject_SetNewTableAtIndex
    word48 = ebp;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x699);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x13u);
    eax = 0;
atBD7820:
    fpu.push(memory<float>(esi));
    word48 = ecx;
    edi = eax + 1;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = edi;
    ecx = entry - 0x20;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x6B3);  // LuaObject_SetNumericElement
    eax = edi;
    esi += 4;
    if (s32(eax) < 4) goto atBD7820;
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x6CB);  // LuaObject_Destruct
    ebp += 1;
    ebx -= 1;
    if (ebx != 0) goto atBD7800;
    goto atBD7965;
atBD7858:
    if (eax != 8) goto atBD798B;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x6EA);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = 0x14u;
    word4 = ebx;
    if (!zero) goto atBD78BB;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x709);  // NativeString_Assign
    edx = entry + 4;
    word48 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0x15u);
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x71A);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x727);  // NativeString_DestroyStorage
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byName, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x734);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0x16u);
    goto atBD7904;
atBD78BB:
    if (eax != ebp) goto atBD78DF;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x74B);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x758);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x17u);
    goto atBD7904;
atBD78DF:
    if (eax != 2) goto atBD791B;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::mission::setTableAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x772);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::lua::byIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x77F);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x18u);
atBD7904:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x78E);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x79B);  // LuaObject_Destruct
atBD791B:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x7AF);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 2;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x7C1);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 8));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 3;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x7D3);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 0xC));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 4;
atBD795C:
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, game::exe::fn::mission::setNumberAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x7E5);  // LuaObject_SetNumericElement
atBD7965:
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x7F6);  // LuaObject_Destruct
    ebx = word44;
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD798B:
    if (eax != 0xAu) goto atBD7A06;
    { const u32 bits = arg4; x0 = {}; x0.u[0] = bits; }
    arg3 = x0.u[0];
    eax = arg3;
    word48 = eax;
    ecx = entry + 0xC;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x82A);  // NativeString_FromInt
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x19u;
    if (!zero) goto atBD79CD;
    edx = arg2;
    ecx = entry + 0xC;
    word48 = ecx;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::luaObject::setString, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x84B);  // LuaObject_SetString
    goto atBD79F5;
atBD79CD:
    if (eax != ebp) goto atBD79DD;
    ecx = arg2;
    eax = entry + 0xC;
    word48 = eax;
    word4C = ecx;
    goto atBD79EE;
atBD79DD:
    if (eax != 2) goto atBD79F5;
    eax = truncated(part<float>(arg2, 0));
    edx = entry + 0xC;
    word48 = edx;
    word4C = eax;
atBD79EE:
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::luaObject::setLStringAtIndex, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x875);  // LuaObject_SetLStringAtIndex
atBD79F5:
    ecx = entry + 0xC;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::script::BSP_LuaObject_SetTypedValue + 0x886);  // NativeString_DestroyStorage
atBD7A06:
    ebx = word44;
atBD7A07:
    edi = word40;
atBD7A08:
    ebp = word3C;
atBD7A09:
    ecx = wordC;
    esi = word38;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_ArchiveTextWriter_EmitString), "auto_save", "ArchiveTextWriter_EmitString", enter_BD6BD0},
    {s32(game::exe::fn::script::BSP_LuaObject_SetTypedValue), "auto_save", "LuaObject_SetTypedValue", enter_BD7180},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD6BD0 = &::game::xsavebd6bd0o::enter_BD6BD0; extern "C" void k3_00BD6BD0(x32::Cpu& c) { k3a_00BD6BD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BD7180 = &::game::xsavebd6bd0o::enter_BD7180; extern "C" void k3_00BD7180(x32::Cpu& c) { k3a_00BD7180(c); }   // K3 direct target (batch 6: adapter of this module)
