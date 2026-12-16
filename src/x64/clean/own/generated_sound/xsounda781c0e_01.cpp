// xsounda781c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda781c0e_calls.h"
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
// to polish: 4 places without a name
LogicalDialogRecord* LogicalDialogRecord_Assign(LogicalDialogRecord* self, String* name) {
    as<String>(self)->assign(*name);
    auto* string = advance(name, 8);
    auto* string2 = &self->field_8;
    string2->assign(*string);
    Object_4* object = pointer<Object_4>(at<s32>(name, 16));
    auto* child_10 = self->field_10.get();
    if (child_10 != object) {
        self->field_10.address = addressOf(object);
        hold(object);
        if (child_10 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
    }
    self->field_14 = at<float>(name, 20);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogLogicalProfileB_Construct), "auto_sound", "StreamedDialogLogicalProfileB_Construct", GAME_MEMBER(StreamedDialogLogicalProfileB_Construct)},
    {EXE_ROW(fn::other::BSP_LogicalDialogRecord_Assign), "auto_sound", "LogicalDialogRecord_Assign", GAME_MEMBER(LogicalDialogRecord_Assign)},
};
extern "C" const x32::Fn k3a_00A78230 = GAME_MEMBER(LogicalDialogRecord_Assign); extern "C" void k3_00A78230(x32::Cpu& c) { k3a_00A78230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A781C0 = GAME_MEMBER(StreamedDialogLogicalProfileB_Construct); extern "C" void k3_00A781C0(x32::Cpu& c) { k3a_00A781C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
