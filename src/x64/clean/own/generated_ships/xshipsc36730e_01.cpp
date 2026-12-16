// xshipsc36730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc36730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshipsc36730e {
namespace {
// C36730
// to polish: 2 places without a name
void* DYN_ConvexHull_FindNeighborSlot(Object_1* t, s32 a, s32 b) {
    s32 value = 2;
    auto* object = t;
    for (;;) {
        const s32 value2 = (value - 1) % 3;
        const s32 value3 = value % 3;
        const s32 value_0 = object->items_0[0];
        if ((value_0 == a && at<s32>(t, value2 * 4) == b) || (value_0 == b && at<s32>(t, value2 * 4) == a)) return &t->items_C[value3];
        ++value;
        object = advance(object, 4);
        if (value - 2 >= 3) return pointer<void>(game::exe::var::data::data_E1750C);
    }
}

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
    {EXE_ROW(fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730), "auto_ships", "DYN_ConvexHull_FindNeighborSlot", GAME_STDCALL(DYN_ConvexHull_FindNeighborSlot)},
    {EXE_ROW(fn::physics::endHull), "auto_ships", "DYN_ConvexHull_Destroy", GAME_MEMBER(DYN_ConvexHull_Destroy)},
    {EXE_ROW(fn::ships::DYN_ConvexHull_CopyHandle_00C40F50), "auto_ships", "DYN_ConvexHull_CopyHandle", GAME_MEMBER(DYN_ConvexHull_CopyHandle)},
    {EXE_ROW(fn::hullBody::removeGroups), "auto_ships", "function_C47F60", GAME_MEMBER(function_C47F60)},
    {EXE_ROW(fn::hullBody::addGroups), "auto_ships", "function_C47F90", GAME_MEMBER(function_C47F90)},
    {EXE_ROW(fn::ship::breakPeriscopeOf), "auto_ships", "function_C47FC0", GAME_MEMBER(function_C47FC0)},
};
extern "C" const x32::Fn k3a_00C37450 = GAME_MEMBER(DYN_ConvexHull_Destroy); extern "C" void k3_00C37450(x32::Cpu& c) { k3a_00C37450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C40F50 = GAME_MEMBER(DYN_ConvexHull_CopyHandle); extern "C" void k3_00C40F50(x32::Cpu& c) { k3a_00C40F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C36730 = GAME_STDCALL(DYN_ConvexHull_FindNeighborSlot); extern "C" void k3_00C36730(x32::Cpu& c) { k3a_00C36730(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
