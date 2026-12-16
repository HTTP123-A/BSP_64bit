// xships70d5d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships70d5d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships70d5d0e {
namespace {
// 70D5D0
// to polish: 3 places without a name
float ShipGroup_StationExtent(ShipGroup* self) {
    const s32 value_4F8 = self->field_4F8;
    s32 value{};
    float x{};
    float x2{};
    if (value_4F8 < 4) {
        value = 0;
        x = 1.0f;
        x2 = 1.0f;
    }
    else {
        s32 value2 = (u32(value_4F8 - 4) >> 2) + 1;
        auto* object = as<Object_3>(advance(self, self->field_500 * 4 + 92));
        value = value2 * 4;
        x2 = 1.0f;
        x = 1.0f;
        for (;;) {
            float x3 = -0.0f - at<float>(object, -52);
            if (0.0f > x3) {
                x3 = 0.0f;
            }
            else if (x3 > 1.2e+03f) x3 = 1.2e+03f;
            if (x3 > x2) {
                x = x3;
            }
            else {
                x3 = x2;
            }
            float x4 = -0.0f - object->field_0;
            if (0.0f > x4) {
                x4 = 0.0f;
            }
            else if (x4 > 1.2e+03f) x4 = 1.2e+03f;
            if (x4 > x3) {
                x = x4;
            }
            else {
                x4 = x3;
            }
            float x5 = -0.0f - object->field_34;
            if (0.0f > x5) {
                x5 = 0.0f;
            }
            else if (x5 > 1.2e+03f) x5 = 1.2e+03f;
            if (x5 > x4) {
                x = x5;
            }
            else {
                x5 = x4;
            }
            x2 = -0.0f - object->field_68;
            if (0.0f > x2) {
                x2 = 0.0f;
            }
            else if (x2 > 1.2e+03f) x2 = 1.2e+03f;
            if (x2 > x5) {
                x = x2;
            }
            else {
                x2 = x5;
            }
            object = advance(object, 208);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    if (value < value_4F8) {
        auto* object2 = as<Object_4>(advance(self, (self->field_500 + value * 13) * 4 + 40));
        s32 value4 = value_4F8 - value;
        for (;;) {
            float x6 = -0.0f - object2->field_0;
            if (0.0f > x6) {
                x6 = 0.0f;
            }
            else if (x6 > 1.2e+03f) x6 = 1.2e+03f;
            if (x6 > x2) {
                x = x6;
                x2 = x6;
            }
            object2 = advance(object2, 52);
            const s32 value5 = value4 - 1;
            if (value4 == 1) break;
            value4 = value5;
        }
    }
    if (5.0f > x) return 5.0f;
    if (!(x2 > 4e+02f)) return x;
    return 4e+02f;
}

// 70E450
s32 ShipGroup_ControllerAreaKey(ShipGroup* self) {
    if (self->field_4F8 <= 0) return 0;
    auto* object = &self->field_18;
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0 && callVirtual<bool>(child_0, 23, {6})) {
            const s32 result = callVirtual<s32>(child_0, 133);
            if (value <= result) value = result;
        }
        ++value2;
        object = advance(object, 52);
        if (value2 >= self->field_4F8) return value;
    }
}

// 70F720
bool UnitPartCollisionShape_TestSphere(UnitPartCollisionShape* self, s32 arg1, float x2, s32 arg3) {
    auto* body = self->body.get();
    if (!(body->flags & 2)) exe::Transform_RefreshWorldMatrix(body);
    const s32 inverseWorldMatrix = exe::Node_GetInverseWorldMatrix(self->body);
    return exe::GeomMesh_CollectSphereHits(self->owner, &body->world, inverseWorldMatrix, arg1, x2, arg3);
}

// 710AD0
// to polish: block left with break
void UnitPartInstance_AttachSpatialNode(UnitPartInstance* self) {
    if (self->field_184 != 0) return;
    s32 result{};
    UnitPartInstance* unitPartInstance{};
    do {
        result = callVirtual<s32>(self->entityPose_164.get(), 23, {28});
        if (u8(result) == 0) {
            result = callVirtual<s32>(self->entityPose_164.get(), 23, {27});
            if (u8(result) == 0) {
                result = callVirtual<s32>(self->entityPose_164.get(), 23, {54});
                if (u8(result) == 0) {
                    result = callVirtual<s32>(self->entityPose_164.get(), 23, {68});
                    unitPartInstance = pointer<UnitPartInstance>(addressOf(self) & 0xFFFFFF00u);
                    if (u8(result) == 0) break;
                    unitPartInstance = pointer<UnitPartInstance>((addressOf(unitPartInstance) & 0xFFFFFF00u) | 1);
                    break;
                }
            }
        }
        unitPartInstance = self;
        unitPartInstance = pointer<UnitPartInstance>((addressOf(unitPartInstance) & 0xFFFFFF00u) | 1);
    } while (false);
    auto* entityPose_164 = self->entityPose_164.get();
    if (entityPose_164->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_164, result);
    auto* singleton = exe::SpatialIndex_GetSingleton(0);
    exe::SpatialIndex_AttachNode(singleton, self, exe::UnitPartInstance_FindSpatialParent(self), &entityPose_164->world, unitPartInstance);
    self->field_184 = 1;
}

// 710B80
void UnitPartInstance_DetachSpatialNode(UnitPartInstance* self) {
    if (self->field_184 != 0) {
        exe::SpatialIndex_DetachNode(exe::SpatialIndex_GetSingleton(self), self);
        self->field_184 = 0;
    }
}

// 711020
Object_11* UnitPartCollisionShape_CopyConstruct(Object_11* destination, Object_12* source) {
    if (!destination) return destination;
    const float x_4 = source->field_4;
    destination->field_0 = kTable_UnitPartCollisionShape;
    const s32 value_1C = source->field_1C;
    destination->field_4 = x_4;
    const float x_8 = source->field_8;
    destination->field_1C = value_1C;
    destination->field_8 = x_8;
    destination->field_0 = kTable_UnitPartCollisionShape_;
    const s32 value_20 = source->field_20;
    destination->field_C = source->field_C;
    destination->field_20 = value_20;
    destination->field_10 = source->field_10;
    destination->field_14 = source->field_14;
    const s32 value_24 = source->field_24;
    destination->field_18 = source->field_18;
    destination->field_24 = value_24;
    return destination;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipGroup_StationExtent_0070d5d0), "auto_ships", "ShipGroup_StationExtent", GAME_MEMBER(ShipGroup_StationExtent)},
    {EXE_ROW(fn::ships::BSP_ShipGroup_ControllerAreaKey), "auto_ships", "ShipGroup_ControllerAreaKey", GAME_MEMBER(ShipGroup_ControllerAreaKey)},
    {EXE_ROW(fn::ships::UnitPartCollisionShape_TestSphere), "auto_ships", "UnitPartCollisionShape_TestSphere", GAME_MEMBER(UnitPartCollisionShape_TestSphere)},
    {EXE_ROW(fn::other::BSP_UnitPartInstance_AttachSpatialNode), "auto_ships", "UnitPartInstance_AttachSpatialNode", GAME_MEMBER(UnitPartInstance_AttachSpatialNode)},
    {EXE_ROW(fn::other::BSP_UnitPartInstance_DetachSpatialNode), "auto_ships", "UnitPartInstance_DetachSpatialNode", GAME_MEMBER(UnitPartInstance_DetachSpatialNode)},
    {EXE_ROW(fn::other::BSP_UnitPartCollisionShape_CopyConstruct), "auto_ships", "UnitPartCollisionShape_CopyConstruct", GAME_STDCALL(UnitPartCollisionShape_CopyConstruct)},
};
extern "C" const x32::Fn k3a_0070E450 = GAME_MEMBER(ShipGroup_ControllerAreaKey); extern "C" void k3_0070E450(x32::Cpu& c) { k3a_0070E450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00710AD0 = GAME_MEMBER(UnitPartInstance_AttachSpatialNode); extern "C" void k3_00710AD0(x32::Cpu& c) { k3a_00710AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00710B80 = GAME_MEMBER(UnitPartInstance_DetachSpatialNode); extern "C" void k3_00710B80(x32::Cpu& c) { k3a_00710B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070D5D0 = GAME_MEMBER(ShipGroup_StationExtent); extern "C" void k3_0070D5D0(x32::Cpu& c) { k3a_0070D5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00711020 = GAME_STDCALL(UnitPartCollisionShape_CopyConstruct); extern "C" void k3_00711020(x32::Cpu& c) { k3a_00711020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
