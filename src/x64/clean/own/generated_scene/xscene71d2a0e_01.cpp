// xscene71d2a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene71d2a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene71d2a0e {
namespace {
// 71D2A0
s32 PathFollower_RemainingOrMinusOne(DirectorPathObject* self) {
    auto* child_14 = self->field_14.get();
    Object_2* result{};
    if (!child_14) {
        result = nullptr;
    }
    else {
        result = callVirtual<Object_2*>(child_14, 9);
    }
    if (result != &self->field_40) return -1;
    return callVirtual<s32>(self, 5 /* RemainingCount */);
}

// 71D2E0
s32 PathFollower_RemainingCount(DirectorPathObject* self) {
    auto* child_14 = self->field_14.get();
    Object_2* result{};
    if (!child_14) {
        result = nullptr;
    }
    else {
        result = callVirtual<Object_2*>(child_14, 9);
    }
    auto* object = &self->field_40;
    if (result == object) return self->flag20;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        const s32 value = (object->field_8 - value_4) / 12;
        if (value > 0) return 0;
    }
    return -1;
}

// 71D340
void PathFollower_SendAddUserPathPoint(DirectorPathObject* self, Vec3* to) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 95);
    sessionMessage.entries = to->x;
    sessionMessage.field_24 = to->y;
    const float z = to->z;
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage95;
    sessionMessage.field_28 = z;
    sessionMessage.position = 1;
    exe::Session_RouteMessage(self->followMode08->session_34, &sessionMessage, 7, 0);
}

// 71D3E0
void PathFollower_SendClearUserPathPoint(DirectorPathObject* self) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 95);
    sessionMessage.entries = g_F87574;
    sessionMessage.field_24 = g_F87578;
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage95;
    sessionMessage.field_28 = g_F8757C;
    sessionMessage.position = 0;
    exe::Session_RouteMessage(self->followMode08->session_34, &sessionMessage, 7, 0);
}

// 71EB00
s32 PathFollowMode_Write(PathFollowMode* self, Object_7* object) {
    callVirtual(object, 3, {0, kText_followMode, 1, self->field_0});
    return callVirtual<s32>(object, 3, {0, kText_startMode, 1, self->field_4});
}

// 71EB60
void* EntityCommand_ActiveTargetDescriptor(EntityCommand* self) {
    const s32 value_30 = self->field_30;
    if (value_30 == 1) return &self->field_58;
    if (value_30 == 2) return &self->field_18C;
    if (g_E19BB0 & 1) return pointer<void>(game::exe::var::data::data_E19B98);
    global<u32>(game::exe::var::data::data_E19BB0) |= 1;
    g_E19BA0 = g_F87574;
    g_E19BA4 = g_F87578;
    g_E19BA8 = g_F8757C;
    g_E19B98 = 0;
    g_E19B9C = 0;
    global<u8>(game::exe::var::data::data_E19B98) = 0;
    g_E19B9A = 0;
    g_E19BAC = 0.0f;
    return pointer<void>(game::exe::var::data::data_E19B98);
}

// 71F110
void RefPtr_Assign(RefPtr* self, Ref<Object_10>* to) {
    auto* to2 = (*to).get();
    auto* child_4 = self->field_4.get();
    if (child_4 != to2) {
        self->field_4.address = addressOf(to2);
        hold(to2);
        if (child_4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_4->field_4}) == 0) callVirtual(child_4, 0);
    }
}

// 71F3E0
s32 function_71F3E0(Object_11* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    ::game::checked::checkIteratorRange(value_4, self->field_8);
    const s32 value = s32(u32(value_4) + u32(arg1) * 12u);
    ::game::checked::checkIteratorPoint(self, value);
    const s32 moveForward = exe::STL_Vector12_MoveForward(value + 12, self->field_8, value);
    self->field_8 -= 12;
    return moveForward;
}

// 71F4A0
RefHolderDB04* function_71F4A0(RefHolderDB04* self, u32 arg1) {
    self->field_0 = kTable_RefHolderDB04;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        letGo(child_4);
        self->field_4.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71F530
void RefHolderDB04_Destruct(RefHolderDB04* self) {
    self->field_0 = kTable_RefHolderDB04;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        letGo(child_4);
        self->field_4.address = 0;
    }
}

// 71F9F0
Vec3Vector* Vec3Vector_Assign(Vec3Vector* self, Vec3Vector* vec3Vector) {
    if (self != vec3Vector) {
        const s32 value_4 = vec3Vector->field_4;
        if (value_4 != 0) {
            const u32 value = (vec3Vector->field_8 - value_4) / 12;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->field_8 - value_42) / 12;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    exe::STL_Vector12_MoveForward(value_4, vec3Vector->field_8, value_42);
                    const s32 value_43 = vec3Vector->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4 + value_43 * 12;
                        return self;
                    }
                    const s32 value5 = (vec3Vector->field_8 - value_43) / 12;
                    self->field_8 = self->field_4 + value5 * 12;
                    return self;
                }
                u32 value6{};
                if (value_42 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - value_42) / 12;
                    value6 = value7;
                }
                s32 value_44{};
                s32 value_45{};
                if (value2 > value6) {
                    if (value_42 != 0) exe::free(value_42);
                    if (!exe::STL_Vector12_Buy(self, exe::STL_CheckedVector12_Size(vec3Vector))) return self;
                    value_45 = self->field_4;
                    value_44 = vec3Vector->field_4;
                }
                else {
                    value_44 = value_4 + exe::STL_CheckedVector12_Size(self) * 12;
                    exe::STL_Vector12_MoveForwardDispatch(value_4, value_44, value_42);
                    value_45 = self->field_8;
                }
                self->field_8 = exe::function_71F0B0(self, value_44, vec3Vector->field_8, value_45);
                return self;
            }
        }
        exe::function_585E70(self);
    }
    return self;
}

// 71FB90
DirectorPathObject* DirectorPathObject_Construct(DirectorPathObject* self, Object_5* object) {
    self->table = kTable_DirectorPathObject;
    self->followMode08.address = addressOf(object);
    self->startMode0c = 1;
    self->source14 = 5;
    self->field_14.address = 0;
    self->flag20 = 0;
    self->owner24 = 1;
    self->flag28 = 1;
    self->cursor18 = kTable_DirectorPathObject_;
    self->field_24.address = addressOf(object);
    self->field_28 = 0;
    self->field_2C = -1;
    self->field_3C = -1.0f;
    self->field_40.field_4 = 0;
    self->field_40.field_8 = 0;
    self->field_4C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PathFollower_RemainingOrMinusOne), "auto_scene", "PathFollower_RemainingOrMinusOne", GAME_MEMBER(PathFollower_RemainingOrMinusOne)},
    {EXE_ROW(fn::scene::PathFollower_RemainingCount), "auto_scene", "PathFollower_RemainingCount", GAME_MEMBER(PathFollower_RemainingCount)},
    {EXE_ROW(fn::scene::PathFollower_SendAddUserPathPoint), "auto_scene", "PathFollower_SendAddUserPathPoint", GAME_MEMBER(PathFollower_SendAddUserPathPoint)},
    {EXE_ROW(fn::scene::PathFollower_SendClearUserPathPoint), "auto_scene", "PathFollower_SendClearUserPathPoint", GAME_MEMBER(PathFollower_SendClearUserPathPoint)},
    {EXE_ROW(fn::scene::PathFollowMode_Write), "auto_scene", "PathFollowMode_Write", GAME_MEMBER(PathFollowMode_Write)},
    {EXE_ROW(fn::planes::orderedTarget), "auto_scene", "EntityCommand_ActiveTargetDescriptor", GAME_MEMBER(EntityCommand_ActiveTargetDescriptor)},
    {EXE_ROW(fn::other::BSP_RefPtr_Assign_0071f110), "auto_scene", "RefPtr_Assign", GAME_MEMBER(RefPtr_Assign)},
    {EXE_ROW(fn::scene::fn_71F3E0), "auto_scene", "function_71F3E0", GAME_MEMBER(function_71F3E0)},
    {EXE_ROW(fn::scene::function_71F4A0), "auto_scene", "function_71F4A0", GAME_MEMBER(function_71F4A0)},
    {EXE_ROW(fn::scene::RefHolderDB04_Destruct), "auto_scene", "RefHolderDB04_Destruct", GAME_MEMBER(RefHolderDB04_Destruct)},
    {EXE_ROW(fn::other::BSP_Vec3Vector_Assign), "auto_scene", "Vec3Vector_Assign", GAME_MEMBER(Vec3Vector_Assign)},
    {EXE_ROW(fn::other::BSP_DirectorPathObject_Construct), "auto_scene", "DirectorPathObject_Construct", GAME_MEMBER(DirectorPathObject_Construct)},
};
extern "C" const x32::Fn k3a_0071F110 = GAME_MEMBER(RefPtr_Assign); extern "C" void k3_0071F110(x32::Cpu& c) { k3a_0071F110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071F3E0 = GAME_MEMBER(function_71F3E0); extern "C" void k3_0071F3E0(x32::Cpu& c) { k3a_0071F3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071F9F0 = GAME_MEMBER(Vec3Vector_Assign); extern "C" void k3_0071F9F0(x32::Cpu& c) { k3a_0071F9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071EB60 = GAME_MEMBER(EntityCommand_ActiveTargetDescriptor); extern "C" void k3_0071EB60(x32::Cpu& c) { k3a_0071EB60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
