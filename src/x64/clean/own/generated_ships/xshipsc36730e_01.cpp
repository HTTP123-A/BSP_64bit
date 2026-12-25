// xshipsc36730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc36730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshipsc36730e {
namespace {
// C37450
void DYN_ConvexHull_Destroy(DYN* self) {
    auto* child_0 = self->field_0.get();
    if (!child_0) return;
    const s32 value_C = child_0->field_C;
    if (value_C != 0) exe::free(value_C);
    const s32 value_0 = child_0->field_0;
    if (value_0 != 0) exe::free(value_0);
    exe::free_BF65AC(child_0);
}

// C40F50
DYN* DYN_ConvexHull_CopyHandle(DYN* self, Object_4* object) {
    const s32 value_0 = object->field_0;
    Object_3* allocate2{};
    if (value_0 == 0) {
        allocate2 = nullptr;
    }
    else {
        allocate2 = as<Object_3>(allocate(104u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = 0;
            allocate2->field_4 = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
            allocate2->field_10 = 0;
            allocate2->field_14 = 0;
        }
        exe::DYN_ConvexHull_CopyInternal(value_0, allocate2);
    }
    self->field_0.address = addressOf(allocate2);
    self->field_4 = object->field_4;
    return self;
}

// C47F60
s32 function_C47F60(Object_5* self, s32 arg1) {
    self->field_30 &= ~arg1;
    call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_109ECD8});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109ECD8});
}

// C47F90
s32 function_C47F90(Object_6* self, u32 arg1) {
    self->field_30 |= arg1;
    call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_109ECD8});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109ECD8});
}

// C47FC0
s32 function_C47FC0(Object_7* self, s32 arg1) {
    self->field_2C &= ~arg1;
    call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_109ECD8});
    exe::DYN_Body_ClearManifolds(self->field_4);
    return call<s32>(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_109ECD8});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::endHull), "auto_ships", "DYN_ConvexHull_Destroy", GAME_MEMBER(DYN_ConvexHull_Destroy)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_CopyHandle_00C40F50), "auto_ships", "DYN_ConvexHull_CopyHandle", GAME_MEMBER(DYN_ConvexHull_CopyHandle)},
    {EXE_ROW(fn::hullBody::removeGroups), "auto_ships", "function_C47F60", GAME_MEMBER(function_C47F60)},
    {EXE_ROW(fn::hullBody::addGroups), "auto_ships", "function_C47F90", GAME_MEMBER(function_C47F90)},
    {EXE_ROW(fn::ship::breakPeriscopeOf), "auto_ships", "function_C47FC0", GAME_MEMBER(function_C47FC0)},
};
extern "C" const x32::Fn k3a_00C37450 = GAME_MEMBER(DYN_ConvexHull_Destroy); extern "C" void k3_00C37450(x32::Cpu& c) { k3a_00C37450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C40F50 = GAME_MEMBER(DYN_ConvexHull_CopyHandle); extern "C" void k3_00C40F50(x32::Cpu& c) { k3a_00C40F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
