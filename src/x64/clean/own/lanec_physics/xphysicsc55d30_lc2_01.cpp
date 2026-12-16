// xphysicsc55d30_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc55d30_lc2_calls.h"

namespace game::xphysicsc55d30_lc2 {
namespace {
// C55D30
Object_3* Dyn_SAPRadixBroadPhaseManager_CreateObject(SAPRadixBroadPhaseManager_Dyn* self, s32 arg1, Object_2* object, s32 arg3) {
    auto* allocate2 = as<Object_3>(allocate(36u));
    if (!allocate2) {
        exe::DynRadixEntries_AppendObject(self, 0);
        return nullptr;
    }
    allocate2->field_0 = arg1;
    allocate2->field_1C = u8(arg3);
    allocate2->field_4 = object->field_0;
    allocate2->field_8 = object->field_4;
    allocate2->field_C = object->field_8;
    allocate2->field_10 = object->field_C;
    allocate2->field_14 = object->field_10;
    allocate2->field_18 = object->field_14;
    exe::DynRadixEntries_AppendObject(self, allocate2);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Dyn_SAPRadixBroadPhaseManager_CreateObject), "lanec_physics", "Dyn_SAPRadixBroadPhaseManager_CreateObject", GAME_MEMBER(Dyn_SAPRadixBroadPhaseManager_CreateObject)},
};
const bool installed = install(rows);
}  // namespace
}
