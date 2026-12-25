// xscenebdb680e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebdb680e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebdb680e {
namespace {
// BDBFD0
NameList* NameList_FindInsensitive(NameList* self, Object_8* object, s32 arg1, Object_9* child_02, u32, Object_9* object2) {
    for (; child_02 != object2; child_02 = child_02->field_0.get()) {
        const s32 value_8 = child_02->field_8;
        const s32 value_0 = object->field_0;
        if (value_8 == value_0) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_02->field_C, object->field_4);
            }
            if (stricmp == 0) break;
        }
    }
    self->head.address = addressOf(child_02);
    self->words = arg1;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::NameList_FindInsensitive), "auto_scene", "NameList_FindInsensitive", GAME_REGISTERS(NameList_FindInsensitive)},
};
const bool installed = install(rows);
}  // namespace
}
