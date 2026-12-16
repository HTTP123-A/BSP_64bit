// xships92ca60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships92ca60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships92ca60e {
namespace {
// 92CA60
Object_1* function_92CA60(Object_1* object, Object_1* object2, Object_2* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
    return object;
}

// 92CBA0
void function_92CBA0(Object_3* object, Object_3* object2, Object_4* object3) {
    for (; object != object2; ++object) {
        object3->field_0 = object->field_0;
        object3->field_4 = object->field_4;
        object3->field_8 = object->field_8;
        object3->field_C = object->field_C;
        object3->field_10 = object->field_10;
        object3 = advance(object3, 20);
    }
}

// 92CD30
// to polish: 2 places without a name
void function_92CD30(Object_5* object, Object_5* object2, Object_6* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 92CED0
UnitMessage* UnitMessage_PartDestroyed_Construct(UnitMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 153);
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_1C = 0;
    self->field_20 = arg1;
    self->field_4 = 1;
    self->table = kTable_SessionMessage;
    return self;
}

// 92E250
Object_9* transform_box(Object_8* self, Object_9* object, Object_10* object2) {
    const float x_0 = self->field_0;
    Vec3 place{};
    place.x = self->field_C + x_0;
    const float x_4 = self->field_4;
    place.y = self->field_10 + x_4;
    const float x_8 = self->field_8;
    place.z = self->field_14 + x_8;
    Vector3f vector3f{};
    vector3f.field_0 = place.x * 0.5f;
    vector3f.field_4 = place.y * 0.5f;
    vector3f.field_8 = place.z * 0.5f;
    place.x = self->field_C - x_0;
    place.y = self->field_10 - x_4;
    place.z = self->field_14 - x_8;
    Vec3 place2{};
    place2.x = place.x * 0.5f;
    place2.y = place.y * 0.5f;
    place2.z = 0.5f * place.z;
    exe::Vector3f_TransformAffinePoint(&vector3f, &place, object2);
    const float x_02 = object2->field_0;
    Object_12 local{};
    if (x_02 > 0.0f) {
        local.field_0 = x_02;
    }
    else {
        local.field_0 = -0.0f - x_02;
    }
    const float x_42 = object2->field_4;
    if (x_42 > 0.0f) {
        local.field_4 = x_42;
    }
    else {
        local.field_4 = -0.0f - x_42;
    }
    const float x_82 = object2->field_8;
    if (x_82 > 0.0f) {
        local.field_8 = x_82;
    }
    else {
        local.field_8 = -0.0f - x_82;
    }
    const float x_10 = object2->field_10;
    if (x_10 > 0.0f) {
        local.field_10 = x_10;
    }
    else {
        local.field_10 = -0.0f - x_10;
    }
    const float x_14 = object2->field_14;
    if (x_14 > 0.0f) {
        local.field_14 = x_14;
    }
    else {
        local.field_14 = -0.0f - x_14;
    }
    const float x_18 = object2->field_18;
    if (x_18 > 0.0f) {
        local.field_18 = x_18;
    }
    else {
        local.field_18 = -0.0f - x_18;
    }
    const float x_20 = object2->field_20;
    if (x_20 > 0.0f) {
        local.field_20 = x_20;
    }
    else {
        local.field_20 = -0.0f - x_20;
    }
    const float x_24 = object2->field_24;
    if (x_24 > 0.0f) {
        local.field_24 = x_24;
    }
    else {
        local.field_24 = -0.0f - x_24;
    }
    const float x_28 = object2->field_28;
    if (x_28 > 0.0f) {
        local.field_28 = x_28;
    }
    else {
        local.field_28 = -0.0f - x_28;
    }
    Vector3f vector3f2{};
    exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f2, &place2, &local, 0);
    const float x_03 = vector3f2.field_0;
    const float x = place.x;
    vector3f.field_0 = x_03 + x;
    const float x_04 = vector3f.field_0;
    const float y = place.y;
    const float x_43 = vector3f2.field_4;
    vector3f.field_4 = y + x_43;
    const float z = place.z;
    const float x_83 = vector3f2.field_8;
    vector3f.field_8 = z + x_83;
    place.x = x - x_03;
    place.y = y - x_43;
    place.z = z - x_83;
    object->field_0 = place.x;
    object->field_4 = place.y;
    object->field_8 = place.z;
    object->field_C = x_04;
    object->field_10 = vector3f.field_4;
    object->field_14 = vector3f.field_8;
    return object;
}

// 92E5B0
void UnitController_ApplyNetworkCorrection(UnitController* self, s32 arg1) {
    if (self->field_60 == 0) return;
    Vec3 place2{};
    auto* result = exe::function_C31F40(self->object_2C, &place2);
    const float x = result->x;
    const float z = result->z;
    auto* object_2C = self->object_2C.get();
    Object_14 local{};
    local.field_C = x;
    local.field_14 = z;
    auto* fieldAt8Accessor = exe::Object_FieldAt8Accessor(object_2C);
    auto* object_2C2 = self->object_2C.get();
    Vec3 place{};
    place.x = fieldAt8Accessor->field_24;
    place.z = fieldAt8Accessor->field_2C;
    auto* fieldAt8Accessor2 = exe::Object_FieldAt8Accessor(object_2C2);
    auto* fieldAt8Accessor3 = exe::Object_FieldAt8Accessor(self->object_2C);
    const float x2 = float(std::atan2(double(fieldAt8Accessor3->field_18), double(fieldAt8Accessor2->field_20)));
    auto* result2 = exe::function_C31F20(self->object_2C, &place2);
    const s32 y = bitsOf(result2->y);
    if (u8(arg1) == 0) {
        self->field_48 = self->field_48 + self->field_40 * 0.05f;
        self->field_4C = 0.05f * self->field_44 + self->field_4C;
        self->target = bitsOf(exe::Math_AddWrappedAngle(self->target, self->field_54 * 0.05f));
    }
    else {
        local.field_18 = self->field_58;
        local.field_20 = self->field_5C;
        local.field_C = x - local.field_18;
        local.field_14 = z - local.field_20;
    }
    const float x_40 = self->field_40;
    local.field_18 = self->field_48;
    const float x_44 = self->field_44;
    local.field_20 = self->field_4C;
    place2.x = place.x + local.field_C;
    const s32 target = self->target;
    const s32 value_54 = bitsOf(self->field_54);
    place2.z = place.z + local.field_14;
    place.x = local.field_18 + x_40;
    place.z = local.field_20 + x_44;
    const float addWrappedAngle = exe::Math_AddWrappedAngle(x2, y);
    const float addWrappedAngle2 = exe::Math_AddWrappedAngle(target, value_54);
    local.field_18 = place.x - place2.x;
    local.field_20 = place.z - place2.z;
    const float x3 = 0.8f * local.field_20;
    self->field_58 = local.field_18 * 0.8f;
    self->field_5C = x3;
    auto* object_2C3 = self->object_2C.get();
    local.field_0 = self->field_58;
    local.field_4 = 0.0f;
    local.field_8 = self->field_5C;
    auto* result3 = exe::function_C31F40(object_2C3, &place);
    auto* object_2C4 = self->object_2C.get();
    const float x4 = result3->y + local.field_4;
    const float x5 = result3->z + local.field_8;
    place2.x = result3->x + local.field_0;
    place2.y = x4;
    place2.z = x5;
    exe::Dyn_Body_SetLinearVelocity(object_2C4, &place2);
    const float x6 = exe::Math_SubtractWrappedAngle(addWrappedAngle2, addWrappedAngle) * 0.5f;
    exe::Math_AddWrappedAngle(y, x6);
    auto* result4 = exe::function_C31F20(self->object_2C, &place2);
    local.field_0 = result4->x;
    local.field_4 = result4->y;
    local.field_8 = result4->z;
    local.field_4 = exe::Math_AddWrappedAngle(local.field_4, x6);
    exe::Dyn_Body_SetAngularVelocity(self->object_2C, &local);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_92CA60), "auto_ships", "function_92CA60", GAME_CDECL(function_92CA60)},
    {EXE_ROW(fn::ships::fn_92CBA0), "auto_ships", "function_92CBA0", GAME_CDECL(function_92CBA0)},
    {EXE_ROW(fn::ships::fn_92CD30), "auto_ships", "function_92CD30", GAME_CDECL(function_92CD30)},
    {EXE_ROW(fn::ships::UnitMessage_PartDestroyed_Construct), "auto_ships", "UnitMessage_PartDestroyed_Construct", GAME_MEMBER(UnitMessage_PartDestroyed_Construct)},
    {EXE_ROW(fn::scene::boxInWorld), "auto_ships", "transform_box", GAME_MEMBER(transform_box)},
    {EXE_ROW(fn::network::BSP_UnitController_ApplyNetworkCorrection), "auto_ships", "UnitController_ApplyNetworkCorrection", GAME_MEMBER(UnitController_ApplyNetworkCorrection)},
};
extern "C" const x32::Fn k3a_0092E5B0 = GAME_MEMBER(UnitController_ApplyNetworkCorrection); extern "C" void k3_0092E5B0(x32::Cpu& c) { k3a_0092E5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092CA60 = GAME_CDECL(function_92CA60); extern "C" void k3_0092CA60(x32::Cpu& c) { k3a_0092CA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092CBA0 = GAME_CDECL(function_92CBA0); extern "C" void k3_0092CBA0(x32::Cpu& c) { k3a_0092CBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092CD30 = GAME_CDECL(function_92CD30); extern "C" void k3_0092CD30(x32::Cpu& c) { k3a_0092CD30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
