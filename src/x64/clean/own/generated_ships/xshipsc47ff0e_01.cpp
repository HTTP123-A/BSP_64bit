// xshipsc47ff0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc47ff0e_calls.h"

namespace game::xshipsc47ff0e {
namespace {
// C47FF0
s32 function_C47FF0(Object_1* self, u32 arg1) {
    self->field_2C |= arg1;
    call(imported(kImport_EnterCriticalSection), 0, {0x109ECD8u});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {0x109ECD8u});
}

// C48020
s32 function_C48020(Object_2* self, s32 arg1) {
    self->field_30 = arg1;
    call(imported(kImport_EnterCriticalSection), 0, {0x109ECD8u});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {0x109ECD8u});
}

// C48050
s32 function_C48050(Object_3* self, s32 arg1) {
    self->field_2C = arg1;
    call(imported(kImport_EnterCriticalSection), 0, {0x109ECD8u});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {0x109ECD8u});
}

x32::Rep rows[] = {
    {0xC47FF0, "auto_ships", "function_C47FF0", GAME_MEMBER(function_C47FF0)},
    {0xC48020, "auto_ships", "function_C48020", GAME_MEMBER(function_C48020)},
    {0xC48050, "auto_ships", "function_C48050", GAME_MEMBER(function_C48050)},
};
const bool installed = install(rows);
}  // namespace
}
