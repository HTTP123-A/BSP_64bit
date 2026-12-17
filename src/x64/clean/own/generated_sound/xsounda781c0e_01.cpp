// xsounda781c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda781c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda781c0e {
namespace {
// A781C0
StreamedDialogLogicalProfileB* StreamedDialogLogicalProfileB_Construct(StreamedDialogLogicalProfileB* self, s32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 1.0f;
    self->field_28 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 1.0f;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_4D = 0;
    self->field_4E = 0;
    self->field_50 = arg1;
    self->field_54 = 1.0f;
    self->field_58 = 0;
    self->field_0 = kTable_StreamedDialogLogicalProfileB;
    return self;
}

// A78230
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A78230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = ecx;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    wordC = edi;
    if (zero) goto atA7825F;
    eax = memory<u32>(ebx);
    word10 = 1;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x17);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto atA7825F;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(esi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x2C);  // _memcpy
atA7825F:
    word10 = ebp;
    edi = ebx + 8;
    ebp = esi + 8;
    if (ebp == edi) goto atA7828F;
    ecx = memory<u32>(edi);
    word14 = 1;
    word18 = ecx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x46);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atA7828F;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(ebp + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x5C);  // _memcpy
atA7828F:
    eax = memory<u32>(ebx + 0x10);
    edi = memory<u32>(esi + 0x10);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = word10;
    if (zero) goto atA782C5;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    if (zero) goto atA782AB;
    eax += 4;
    word10 = eax;
    enter(c, entry - 0x10, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x7B);
atA782AB:
    if (edi == 0) goto atA782C5;
    edx = edi + 4;
    word10 = edx;
    enter(c, entry - 0x10, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x89);
    if (eax != 0) goto atA782C5;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0xC, edx, game::exe::fn::other::BSP_LogicalDialogRecord_Assign + 0x95);
atA782C5:
    fpu.push(memory<float>(ebx + 0x14));
    edi = wordC;
    memory<float>(esi + 0x14) = float(fpu.pop());
    eax = esi;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogLogicalProfileB_Construct), "auto_sound", "StreamedDialogLogicalProfileB_Construct", GAME_MEMBER(StreamedDialogLogicalProfileB_Construct)},
    {EXE_ROW(fn::other::BSP_LogicalDialogRecord_Assign), "auto_sound", "LogicalDialogRecord_Assign", enter_A78230},
};
extern "C" const x32::Fn k3a_00A78230 = enter_A78230; extern "C" void k3_00A78230(x32::Cpu& c) { k3a_00A78230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A781C0 = GAME_MEMBER(StreamedDialogLogicalProfileB_Construct); extern "C" void k3_00A781C0(x32::Cpu& c) { k3a_00A781C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
