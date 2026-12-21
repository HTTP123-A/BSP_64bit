// xphysics4089e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/planes/airframe.h"
#include "own/camera_input/view_bridge.h"
#include "xphysics4089e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics4089e0e {
namespace {
// 4089E0
// to polish: 3 places without a name
Object_2* LegacySboString_GrowAllocation(LegacySboString* self, s32 newSize, s32 oldSize) {
    s32 value = newSize | 0xFu;
    if (u32(value) <= u32(-2)) {
        const s32 value_18 = self->field_18;
        const u32 value2 = u32(value_18) >> 1;
        if (highProductUnsigned(0xAAAAAAABu, u32(value)) >> 1 < value2 && u32(value_18) <= u32(-2 - s32(value2))) {
            value = s32(value2) + value_18;
        }
    }
    else {
        value = newSize;
    }
    auto* allocateBytes = exe::LegacySboString_AllocateBytes(value + 1);
    if (oldSize != 0) {
        auto* object = u32(self->field_18) < 16u ? &self->field_4 : pointer<Object_2>(at<s32>(&self->field_4, 0));
        exe::function_BF672C(allocateBytes, value + 1, object, oldSize);
    }
    if (u32(self->field_18) >= 16u) exe::free(at<s32>(&self->field_4, 0));
    auto* object2 = &self->field_4;
    object2->items_0[0] = 0;
    at<s32>(object2, 0) = addressOf(allocateBytes);
    self->field_18 = value;
    self->field_14 = oldSize;
    if (u32(value) < 16u) allocateBytes = object2;
    allocateBytes->items_0[oldSize] = 0;
    return allocateBytes;
}

// 408B60
Object_2* LegacySboString_AllocateBytes(u32 bytes) {
    u32 local{};
    local = bytes;
    u32 local2 = local;
    if (local2 == 0u) {
        local2 = 0u;
    }
    else if (0xFFFFFFFFu / local2 == 0u) {
        local = 0u;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return as<Object_2>(allocate(local2));
}

// 42A7E0
bool Plane_IsOnGround(Plane* self) {
    const s32 value_900 = game::planes::statusOf(as<game::planes::Plane>(self)).state;
    if (value_900 != 4 && value_900 != 5) return false;
    return true;
}

// 42AAD0
s32 PlaneChaseCamera_OnObservedReleased(PlaneChaseCamera* self, s32 arg1) {
    if (arg1 == self->field_378) self->field_378 = 0;
    return arg1;
}

// 42AAF0
void PlaneChaseCamera_SetTarget(PlaneChaseCamera* self, Observer* observer) {
    auto* observer_388 = self->observer_388.get();
    if (observer_388) exe::Observer_UnregisterPair(observer_388, &self->field_10);
    self->observer_388.address = addressOf(observer);
    if (observer) exe::Observer_RegisterPair(observer, &self->field_10);
    if (self->field_3F8 != 0) return;
    auto& pose = ::camera_input::mode(self);
    pose.offset = pose.distance = pose.slide = 0.0f;
    ::camera_input::publish(self);
    self->field_39C = 0.0f;
    self->field_3BC = 0.0f;
    self->field_3B8 = 0.0f;
    self->field_3B4 = 0.0f;
    self->field_3B0 = 0.0f;
    self->field_3C0 = 0.0f;
    self->field_3EC = 0.0f;
    self->field_3E8 = 0.0f;
    self->field_3E4 = 0.0f;
    self->field_3E0 = 0.0f;
    self->field_3DC = 0.0f;
    self->field_3D8 = 0.0f;
    self->field_3D4 = 0.0f;
    self->field_3F4 = 1.0f;
    self->field_3F0 = 0;
}

// 42ABD0
Observer* PlaneChaseCamera_GetTarget(PlaneChaseCamera* self) {
    return self->observer_388.get();
}

// 42AE50
Vector3f* Vector3f_ScaleInPlace(Vector3f* self, float x1) {
    self->field_0 *= x1;
    self->field_4 *= x1;
    self->field_8 = x1 * self->field_8;
    return self;
}

// 42CB30
void AirfieldCamera_Setup(AirfieldCamera* self, Object_10* unitPart) {
    callVirtual(self, 43 /* EntitySetParent */, {unitPart->field_7C});
    const auto* frame = callVirtual<const void*>(unitPart, 6);
    auto& pose = ::camera_input::mover(self);
    std::memcpy(pose.aim.data(), frame, sizeof(pose.aim));
    ::camera_input::publish(self);
}

// 42CBE0
s32 PlaneCockpitCamera_GetLookFrame(PlaneCockpitCamera* self, s32 arg1) {
    std::memcpy(pointer<void>(arg1), &self->field_3E8, 64u);
    return arg1;
}

// 42CC00
s32 PlaneCockpitCamera_GetChaseMatrix(PlaneCockpitCamera* self, s32 arg1) {
    auto& pose = ::camera_input::mover(self);
    std::memcpy(pose.aim.data(), &self->field_74, sizeof(pose.aim));
    ::camera_input::publish(self);
    std::memcpy(pointer<void>(arg1), pose.aim.data(), sizeof(pose.aim));
    return arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LegacySboString_GrowAllocation), "auto_physics", "LegacySboString_GrowAllocation", GAME_MEMBER(LegacySboString_GrowAllocation)},
    {EXE_ROW(fn::other::BSP_LegacySboString_AllocateBytes), "auto_physics", "LegacySboString_AllocateBytes", GAME_STDCALL(LegacySboString_AllocateBytes)},
    {EXE_ROW(fn::planes::isOnGround), "auto_physics", "Plane_IsOnGround", GAME_MEMBER(Plane_IsOnGround)},
    {EXE_ROW(fn::physics::PlaneChaseCamera_OnObservedReleased), "auto_physics", "PlaneChaseCamera_OnObservedReleased", GAME_MEMBER(PlaneChaseCamera_OnObservedReleased)},
    {EXE_ROW(fn::planes::BSP_PlaneChaseCamera_SetTarget), "auto_physics", "PlaneChaseCamera_SetTarget", GAME_MEMBER(PlaneChaseCamera_SetTarget)},
    {EXE_ROW(fn::physics::PlaneChaseCamera_GetTarget), "auto_physics", "PlaneChaseCamera_GetTarget", GAME_MEMBER(PlaneChaseCamera_GetTarget)},
    {EXE_ROW(fn::other::BSP_Vector3f_ScaleInPlace), "auto_physics", "Vector3f_ScaleInPlace", GAME_MEMBER(Vector3f_ScaleInPlace)},
    {EXE_ROW(fn::planes::BSP_AirfieldCamera_Setup), "auto_physics", "AirfieldCamera_Setup", GAME_MEMBER(AirfieldCamera_Setup)},
    {EXE_ROW(fn::physics::PlaneCockpitCamera_GetLookFrame), "auto_physics", "PlaneCockpitCamera_GetLookFrame", GAME_MEMBER(PlaneCockpitCamera_GetLookFrame)},
    {EXE_ROW(fn::physics::PlaneCockpitCamera_GetChaseMatrix), "auto_physics", "PlaneCockpitCamera_GetChaseMatrix", GAME_MEMBER(PlaneCockpitCamera_GetChaseMatrix)},
};
extern "C" const x32::Fn k3a_00408B60 = GAME_STDCALL(LegacySboString_AllocateBytes); extern "C" void k3_00408B60(x32::Cpu& c) { k3a_00408B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AAF0 = GAME_MEMBER(PlaneChaseCamera_SetTarget); extern "C" void k3_0042AAF0(x32::Cpu& c) { k3a_0042AAF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042CB30 = GAME_MEMBER(AirfieldCamera_Setup); extern "C" void k3_0042CB30(x32::Cpu& c) { k3a_0042CB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004089E0 = GAME_MEMBER(LegacySboString_GrowAllocation); extern "C" void k3_004089E0(x32::Cpu& c) { k3a_004089E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A7E0 = GAME_MEMBER(Plane_IsOnGround); extern "C" void k3_0042A7E0(x32::Cpu& c) { k3a_0042A7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AE50 = GAME_MEMBER(Vector3f_ScaleInPlace); extern "C" void k3_0042AE50(x32::Cpu& c) { k3a_0042AE50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
