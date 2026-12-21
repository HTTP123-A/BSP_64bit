// xlua781430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xlua781430e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout781430e {
namespace {
// 781430
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_781430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NetTableKey_SetString;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    ebx = ecx;
    word24 = eax;
    ecx = entry - 0x14;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_NetTableKey_SetString + 0x2B);  // NativeString_Assign
    esi = eax;
    edi = ebx + 4;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto at781490;
    eax = memory<u32>(esi);
    word24 = 1;
    word28 = eax;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NetTableKey_SetString + 0x48);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at781490;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(edi + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NetTableKey_SetString + 0x5D);  // _memcpy
at781490:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at7814B7;
    eax = word14;
    word24 = 1;
    eax += 1;
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NetTableKey_SetString + 0x80);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NetTableKey_SetString + 0x87);  // SizedStoragePool_ReturnBlock
at7814B7:
    ecx = wordC;
    edi = word20;
    memory<u32>(ebx) = 1;
    esi = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 781430 typed name kept for callers in this unit
void TableKey_SetString(NetTableKey* self, char* text2) { callVia<u32>(enter_781430, ::game::exe::fn::other::BSP_NetTableKey_SetString, self, {text2}); }   // lane F 17.12: forwards to the plain form at 781430 (direct), one path; typed text in tools/_retired/laneF_gen

// 781540
String* TableEntry_CopyName(NetTableSyncEntity* self, String* out) {
    auto* string = &self->field_4;
    out->length = 0;
    out->characters.address = 0;
    out->assign(*string);
    return out;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NetTableKey_SetString), "auto_shared_lua", "TableKey_SetString", enter_781430},
    {EXE_ROW(fn::other::BSP_NetTableSyncEntity_CopyName), "auto_shared_lua", "TableEntry_CopyName", GAME_MEMBER(TableEntry_CopyName)},
};
extern "C" const x32::Fn k3a_00781430 = enter_781430; extern "C" void k3_00781430(x32::Cpu& c) { k3a_00781430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00781540 = GAME_MEMBER(TableEntry_CopyName); extern "C" void k3_00781540(x32::Cpu& c) { k3a_00781540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
