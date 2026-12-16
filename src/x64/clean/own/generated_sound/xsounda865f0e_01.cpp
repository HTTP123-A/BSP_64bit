// xsounda865f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda865f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda865f0e {
namespace {
// A865F0
s32 DialogTable_FindRecordByName(DialogTable* self, Object_2* actualNameHeader) {
    auto* child_8 = self->field_8.get();
    auto* object = advance(child_8, self->field_C * 20);
    s32 value = 0;
    for (; child_8 != object; child_8 = advance(child_8, 20)) {
        const s32 value_0 = child_8->field_0;
        const s32 value_02 = actualNameHeader->field_0;
        if (value_0 == value_02) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_02 != 0 ? -1 : 0;
            }
            else if (value_02 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_8->field_4, actualNameHeader->field_4);
            }
            if (stricmp == 0) return value;
        }
        ++value;
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DialogTable_FindRecordByName), "auto_sound", "DialogTable_FindRecordByName", GAME_MEMBER(DialogTable_FindRecordByName)},
};
extern "C" const x32::Fn k3a_00A865F0 = GAME_MEMBER(DialogTable_FindRecordByName); extern "C" void k3_00A865F0(x32::Cpu& c) { k3a_00A865F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
