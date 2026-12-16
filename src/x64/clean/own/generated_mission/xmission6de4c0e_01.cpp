// xmission6de4c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission6de4c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission6de4c0e {
namespace {
// 6DE4C0
void MarkerManager_ClearPositionMarker(MarkerManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Object_2& local = argumentObject<Object_2>(2);
    auto* result = exe::function_6DBD40(exe::function_6DE150(&self->positionMarkerGroups, &local), arg1);
    auto* result2 = (*result).get();
    if (result2) {
        callVirtual(result2, 0, {1});
        (*result).address = 0;
    }
}

// 6E0E00
ObserverMember9348* ObserverMember9348_Construct(ObserverMember9348* self, Observer* observer) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_ObserverMember9348;
    self->observer_14.address = addressOf(observer);
    self->field_10 = 1;
    if (observer) exe::Observer_RegisterPair(observer, self);
    return self;
}

// 6E1B90
AttackerHandle* AttackerHandle_Repoint(AttackerHandle* self, Observer* observer) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer);
        if (!observer) {
            self->field_18 = 0;
            return self;
        }
        exe::Observer_RegisterPair(observer, self);
    }
    if (!observer) {
        self->field_18 = 0;
        return self;
    }
    self->field_18 = observer->field_174;
    return self;
}

// 6F7B30
s32 CommandClass_CompareFourthConstant(CommandClass* self, Object_8* object) {
    const s32 result = callVirtual<s32>(self, 4);
    return result - callVirtual<s32>(object, 4);
}

// 6F7F30
s32 CommandClass_BaseName() {
    return kText_undefined_command_name;
}

// 6F7F90
CommandClass* CommandClass_BaseScalarDeletingDestructor(CommandClass* self, u32 arg1) {
    self->table = kTable_CommandClass;
    auto* object_9 = g_E19A70.get();
    if (!object_9) {
        if (!(arg1 & 1)) return self;
    }
    else {
        bool leave = false;
        do {
            if (object_9->commandClass_8.get() == self) {
                leave = true;
                break;
            }
            object_9 = object_9->field_4.get();
        } while (object_9);
        if (!leave) {
            if (!(arg1 & 1)) return self;
        }
        else {
            exe::TMPL_DList_EraseNode(game::exe::var::data::data_E19A6C, object_9);
            if (!(arg1 & 1)) return self;
        }
    }
    exe::free(self);
    return self;
}

// 6F8010
s32 CommandClass_SetTarget_Name() {
    return kText_settarget;
}

// 6F80B0
s32 CommandClass_ClearTarget_Name() {
    return kText_cleartarget;
}

// 6F8150
s32 CommandClass_ClearOrders_Name() {
    return kText_clearorders;
}

// 6F8650
s32 CommandClass_Strafe_Name() {
    return kText_strafe;
}

// 6F8790
s32 CommandClass_Dogfight_Name() {
    return kText_dogfight;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::markerDropPlace), "auto_mission", "MarkerManager_ClearPositionMarker", GAME_MEMBER(MarkerManager_ClearPositionMarker)},
    {EXE_ROW(fn::other::BSP_ObserverMember9348_Construct), "auto_mission", "ObserverMember9348_Construct", GAME_MEMBER(ObserverMember9348_Construct)},
    {EXE_ROW(fn::mission::AttackerHandle_Repoint), "auto_mission", "AttackerHandle_Repoint", GAME_MEMBER(AttackerHandle_Repoint)},
    {EXE_ROW(fn::other::BSP_CommandClass_CompareFourthConstant), "auto_mission", "CommandClass_CompareFourthConstant", GAME_REGISTERS(CommandClass_CompareFourthConstant)},
    {EXE_ROW(fn::mission::CommandClass_BaseName), "auto_mission", "CommandClass_BaseName", GAME_STDCALL(CommandClass_BaseName)},
    {EXE_ROW(fn::mission::CommandClass_BaseScalarDeletingDestructor), "auto_mission", "CommandClass_BaseScalarDeletingDestructor", GAME_MEMBER(CommandClass_BaseScalarDeletingDestructor)},
    {EXE_ROW(fn::mission::CommandClass_SetTarget_Name), "auto_mission", "CommandClass_SetTarget_Name", GAME_STDCALL(CommandClass_SetTarget_Name)},
    {EXE_ROW(fn::mission::CommandClass_ClearTarget_Name), "auto_mission", "CommandClass_ClearTarget_Name", GAME_STDCALL(CommandClass_ClearTarget_Name)},
    {EXE_ROW(fn::mission::CommandClass_ClearOrders_Name), "auto_mission", "CommandClass_ClearOrders_Name", GAME_STDCALL(CommandClass_ClearOrders_Name)},
    {EXE_ROW(fn::mission::CommandClass_Strafe_Name), "auto_mission", "CommandClass_Strafe_Name", GAME_STDCALL(CommandClass_Strafe_Name)},
    {EXE_ROW(fn::mission::CommandClass_Dogfight_Name), "auto_mission", "CommandClass_Dogfight_Name", GAME_STDCALL(CommandClass_Dogfight_Name)},
};
extern "C" const x32::Fn k3a_006E0E00 = GAME_MEMBER(ObserverMember9348_Construct); extern "C" void k3_006E0E00(x32::Cpu& c) { k3a_006E0E00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
