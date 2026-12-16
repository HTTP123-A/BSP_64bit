// xsounda77d10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda77d10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda77d10e {
namespace {
// A77D10
// to polish: 2 places without a name
void StreamedDialogPhysicalPair_Destroy(StreamedDialogPhysicalPair* self) {
    auto* child_0 = self->field_0.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
        self->field_0.address = 0;
    }
    auto* child_4 = self->field_4.get();
    if (child_4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4, 4)}) == 0) callVirtual(child_4, 0);
        self->field_4.address = 0;
    }
}

// A77DD0
void StreamedDialogConfiguration_Destroy(StreamedDialogConfiguration* self) {
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    exe::StreamedDialogRecord_Destroy(self);
}

// A780B0
void StreamedDialogLogical_Destroy(StreamedDialogLogical* self) {
    self->field_0 = kTable_StreamedDialogLogical;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        letGo(child_4);
        self->field_4.address = 0;
    }
    exe::StreamedDialogConfiguration_Destroy(&self->field_30);
    exe::StreamedDialogConfiguration_Destroy(&self->field_10);
    self->field_8.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogPhysicalPair_Destroy), "auto_sound", "StreamedDialogPhysicalPair_Destroy", GAME_MEMBER(StreamedDialogPhysicalPair_Destroy)},
    {EXE_ROW(fn::files::BSP_StreamedDialogConfiguration_Destroy), "auto_sound", "StreamedDialogConfiguration_Destroy", GAME_MEMBER(StreamedDialogConfiguration_Destroy)},
    {EXE_ROW(fn::sound::StreamedDialogLogical_Destroy), "auto_sound", "StreamedDialogLogical_Destroy", GAME_MEMBER(StreamedDialogLogical_Destroy)},
};
extern "C" const x32::Fn k3a_00A77DD0 = GAME_MEMBER(StreamedDialogConfiguration_Destroy); extern "C" void k3_00A77DD0(x32::Cpu& c) { k3a_00A77DD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
