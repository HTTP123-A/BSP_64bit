// xcamera_and_input7af150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/property_or_zero.h"
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input7af150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input7af150e {
namespace {
// 7AF150
void CameraPath_DeriveKnots(CameraPath* self) {
    auto* parent14 = self->parent14.get();
    if (parent14 && self->wrapByte24 - s32(addressOf(parent14)) >> 2 >= 2) {
        auto* parent142 = self->parent14.get();
        const s32 value = parent142 ? self->wrapByte24 - s32(addressOf(parent142)) >> 2 : 0;
        const s32 value2 = value - 1;
        auto* parent143 = self->parent14.get();
        checked::checkIndex<4>(advance(self, 4), value2);
        auto* parent1432 = (*advance(parent143, s32(u32(value2) << 2))).get();
        checked::checkIndex<4>(advance(self, 4), 0);
        auto* object = as<Object_6>((*self->parent14.get()).get());
        Object_2 local{};
        local.field_0 = object->field_0 - parent1432->field_0;
        local.field_4 = object->field_4 - parent1432->field_4;
        local.field_8 = object->field_8 - parent1432->field_8;
        const float x_0 = local.field_0;
        const float x_4 = local.field_4;
        const float x_8 = local.field_8;
        const bool yes = 1.0f > x_0 * x_0 + x_4 * x_4 + x_8 * x_8;
        self->field_24 = yes;
        Object_3 local2{};
        local2.field_0 = 0.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local.field_0 = 0.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        self->field_1C = 0.0f;
        Vec3 place{};
        Vec3 place2{};
        Vec3 place3{};
        Vec3 place4{};
        Vec3 place5{};
        Vec3 place6{};
        struct { Vector3 part; u8 rest[8]; } vector3_{};
        Vector3& vector3 = vector3_.part;
        struct { Vector3 part; u8 rest[8]; } vector32_{};
        Vector3& vector32 = vector32_.part;
        for (s32 i = 0; i < exe::function_415870(self); ++i) {
            Vec3* p{};
            if (i == 0) {
                checked::checkIndex<4>(advance(self, 4), 0);
                auto* object2 = as<Object_6>((*self->parent14.get()).get());
                place.x = object2->field_0;
                place.y = object2->field_4;
                place.z = object2->field_8;
                p = &place;
            }
            else {
                checked::checkIndex<4>(advance(self, 4), i);
                auto* object3 = (*advance(self->parent14.get(), s32(u32(i) << 2))).get();
                place6.x = object3->field_0;
                place6.y = object3->field_4;
                place6.z = object3->field_8;
                auto* componentMin = exe::Vector3_ComponentMin(&vector3, &local2, &place6);
                place3.x = componentMin->x;
                place3.y = componentMin->y;
                place3.z = componentMin->z;
                p = &place3;
            }
            local2.field_0 = p->x;
            local2.field_4 = p->y;
            local2.field_8 = p->z;
            Vec3* p2{};
            if (i == 0) {
                checked::checkIndex<4>(advance(self, 4), 0);
                auto* object4 = as<Object_6>((*self->parent14.get()).get());
                place4.x = object4->field_0;
                place4.y = object4->field_4;
                place4.z = object4->field_8;
                p2 = &place4;
            }
            else {
                checked::checkIndex<4>(advance(self, 4), i);
                auto* object5 = (*advance(self->parent14.get(), s32(u32(i) << 2))).get();
                place5.x = object5->field_0;
                place5.y = object5->field_4;
                place5.z = object5->field_8;
                auto* componentMax = exe::Vector3_ComponentMax(&vector32, &local, &place5);
                place2.x = componentMax->x;
                place2.y = componentMax->y;
                place2.z = componentMax->z;
                p2 = &place2;
            }
            local.field_0 = p2->x;
            local.field_4 = p2->y;
            local.field_8 = p2->z;
            checked::checkIndex<4>(advance(self, 4), i);
            (*advance(self->parent14.get(), s32(u32(i) << 2)))->field_18 = self->field_1C;
            s32 value3{};
            if (i >= exe::function_415870(self) - 1) {
                value3 = self->field_24 != 0;
            }
            else {
                value3 = i + 1;
            }
            auto* parent144 = self->parent14.get();
            checked::checkIndex<4>(advance(self, 4), i);
            auto* parent1442 = (*advance(parent144, s32(u32(i) << 2))).get();
            local2.field_18 = parent1442->field_0;
            local2.field_1C = parent1442->field_4;
            local2.field_20 = parent1442->field_8;
            checked::checkIndex<4>(advance(self, 4), value3);
            auto* object6 = (*advance(self->parent14.get(), s32(u32(value3) << 2))).get();
            local2.field_24 = object6->field_0;
            local2.field_28 = object6->field_4;
            local2.field_2C = object6->field_8;
            local.field_C = local2.field_24 - local2.field_18;
            local.field_10 = local2.field_28 - local2.field_1C;
            local.field_14 = local2.field_2C - local2.field_20;
            const float x_10 = local.field_10;
            const float x_C = local.field_C;
            const float x_14 = local.field_14;
            const float x = x_10 * x_10 + x_C * x_C + x_14 * x_14;
            const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
            checked::checkIndex<4>(advance(self, 4), i);
            (*advance(self->parent14.get(), s32(u32(i) << 2)))->field_1C = x2;
            auto* parent145 = self->parent14.get();
            checked::checkIndex<4>(advance(self, 4), i);
            const float x_1C = (*advance(parent145, s32(u32(i) << 2)))->field_1C;
            local2.field_C = local.field_C / x_1C;
            local2.field_10 = local.field_10 / x_1C;
            local2.field_14 = local.field_14 / x_1C;
            checked::checkIndex<4>(advance(self, 4), i);
            auto* p3 = &(*advance(self->parent14.get(), s32(u32(i) << 2)))->field_C;
            p3->x = local2.field_C;
            p3->y = local2.field_10;
            p3->z = local2.field_14;
            if (i < exe::function_415870(self) - 1) {
                checked::checkIndex<4>(advance(self, 4), i);
                const float x3 = (*advance(self->parent14.get(), s32(u32(i) << 2)))->field_1C + self->field_1C;
                self->field_1C = x3;
            }
        }
        auto* parent146 = self->parent14.get();
        const s32 value4 = parent146 ? self->wrapByte24 - s32(addressOf(parent146)) >> 2 : 0;
        const s32 value5 = value4 - 1;
        checked::checkIndex<4>(advance(self, 4), value5);
        auto* object7 = (*advance(self->parent14.get(), s32(u32(value5) << 2))).get();
        const float x4 = self->field_24 == 0 ? object7->field_1C : 0.0f;
        self->field_28 = object7->field_18 + x4;
    }
    else {
        self->field_28 = 0.0f;
        self->field_1C = 0.0f;
        auto* parent147 = self->parent14.get();
        if (parent147 && self->wrapByte24 - s32(addressOf(parent147)) >> 2 == 1) {
            checked::checkIndex<4>(advance(self, 4), 0);
            auto* object8 = as<Object_6>((*self->parent14.get()).get());
            object8->field_1C = 0.0f;
            object8->field_18 = 0.0f;
            object8->field_C = g_F8758C;
            object8->field_10 = g_F87590;
            object8->field_14 = g_F87594;
        }
    }
    self->field_18 = 1;
}

// 7AFAC0
void CameraPath_SampleLocalLinear(CameraPath* self, float x1, Vec3* to, Vec3* to2) {
    s32 value = 0;
    Ref<Object_5>* parent14{};
    for (;;) {
        auto* parent142 = self->parent14.get();
        checked::checkIndex<4>(advance(self, 4), value);
        auto* parent1422 = (*advance(parent142, s32(u32(value) << 2))).get();
        checked::checkIndex<4>(advance(self, 4), value);
        parent14 = self->parent14.get();
        const float x = parent14[value]->field_1C + parent1422->field_18;
        if (!(x1 > x)) break;
        ++value;
    }
    const s32 value2 = parent14 ? self->wrapByte24 - s32(addressOf(parent14)) >> 2 : 0;
    const s32 value3 = value >= value2 - 1 ? 0 : value + 1;
    auto* parent143 = self->parent14.get();
    checked::checkIndex<4>(advance(self, 4), value);
    auto* parent1432 = (*advance(parent143, s32(u32(value) << 2))).get();
    checked::checkIndex<4>(advance(self, 4), value);
    const float x_1C = (*advance(self->parent14.get(), s32(u32(value) << 2)))->field_1C;
    Object_7 local{};
    local.field_C = (x1 - parent1432->field_18) / x_1C;
    checked::checkIndex<4>(advance(self, 4), value3);
    auto* object = (*advance(self->parent14.get(), s32(u32(value3) << 2))).get();
    local.field_0 = object->field_0;
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    checked::checkIndex<4>(advance(self, 4), value);
    auto* object2 = (*advance(self->parent14.get(), s32(u32(value) << 2))).get();
    Vec3 place{};
    place.x = object2->field_0;
    place.y = object2->field_4;
    place.z = object2->field_8;
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    auto* lerpStaged = exe::Vector3f_LerpStaged(&vector3f, place.x, place.y, place.z, local.field_0, local.field_4, local.field_8, local.field_C);
    to->x = lerpStaged->x;
    to->y = lerpStaged->y;
    to->z = lerpStaged->z;
    if (!to2) return;
    checked::checkIndex<4>(advance(self, 4), value);
    auto* object3 = (*advance(self->parent14.get(), s32(u32(value) << 2))).get();
    auto* p = &object3->field_C;
    to2->x = object3->field_C.x;
    to2->y = p->y;
    to2->z = p->z;
}

// 7AFD60
void CameraPath_SampleWorldLinear(CameraPath* self, float t, Vec3* position, Vec3* direction) {
    auto* sampleLocalLinear = exe::CameraPath_SampleLocalLinear(self, t, position, direction);
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, sampleLocalLinear);
    Vector4f vector4f{};
    vector4f.field_0 = position->x;
    vector4f.field_4 = position->y;
    vector4f.field_8 = position->z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, &entityPose_14->world);
    vector4f.field_10 = transform->field_0;
    vector4f.field_14 = transform->field_4;
    vector4f.field_18 = transform->field_8;
    vector4f.field_1C = transform->field_C;
    const float x = 1.0f / vector4f.field_1C;
    vector4f.field_0 = vector4f.field_10 * x;
    vector4f.field_4 = vector4f.field_14 * x;
    vector4f.field_8 = x * vector4f.field_18;
    position->x = vector4f.field_0;
    position->y = vector4f.field_4;
    position->z = vector4f.field_8;
    if (!direction) return;
    auto* entityPose_142 = self->entityPose_14.get();
    if (entityPose_142->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_142, transform);
    auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector4f, direction, &entityPose_142->world, 0);
    direction->x = result->x;
    direction->y = result->y;
    direction->z = result->z;
}

// 7B03C0
void CameraPath_SampleWorld_7B03C0(CameraPath* self, float t, Vec3* position, Vec3* direction, s32 flag) {
    exe::CameraPath_SampleLocalCubic(self, t, position, direction, flag);
    auto* entityPose_14 = self->entityPose_14.get();
    Vector4f vector4f{};
    vector4f.field_0 = position->x;
    vector4f.field_4 = position->y;
    vector4f.field_8 = position->z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, &entityPose_14->local);
    vector4f.field_10 = transform->field_0;
    vector4f.field_14 = transform->field_4;
    vector4f.field_18 = transform->field_8;
    vector4f.field_1C = transform->field_C;
    const float x = 1.0f / vector4f.field_1C;
    vector4f.field_0 = vector4f.field_10 * x;
    vector4f.field_4 = vector4f.field_14 * x;
    vector4f.field_8 = x * vector4f.field_18;
    position->x = vector4f.field_0;
    position->y = vector4f.field_4;
    position->z = vector4f.field_8;
    if (direction) {
        auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector4f, direction, &self->entityPose_14->local, 0);
        direction->x = result->x;
        direction->y = result->y;
        direction->z = result->z;
    }
}

// 7B04C0
void CameraPath_SampleWorld_7B04C0(CameraPath* self, float x1, Vec3* to, Vec3* to2, s32 arg4) {
    auto* sampleLocalCubic = exe::CameraPath_SampleLocalCubic(self, x1, to, to2, arg4);
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, sampleLocalCubic);
    Vector4f vector4f{};
    vector4f.field_0 = to->x;
    vector4f.field_4 = to->y;
    vector4f.field_8 = to->z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, &entityPose_14->world);
    vector4f.field_10 = transform->field_0;
    vector4f.field_14 = transform->field_4;
    vector4f.field_18 = transform->field_8;
    vector4f.field_1C = transform->field_C;
    const float x = 1.0f / vector4f.field_1C;
    vector4f.field_0 = vector4f.field_10 * x;
    vector4f.field_4 = vector4f.field_14 * x;
    vector4f.field_8 = x * vector4f.field_18;
    to->x = vector4f.field_0;
    to->y = vector4f.field_4;
    to->z = vector4f.field_8;
    if (!to2) return;
    auto* entityPose_142 = self->entityPose_14.get();
    if (entityPose_142->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_142, transform);
    auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector4f, to2, &entityPose_142->world, 0);
    to2->x = result->x;
    to2->y = result->y;
    to2->z = result->z;
}

// 7B0610
s32 function_7B0610(Object_12* self, float x1) {
    s32 value = 0;
    for (;;) {
        checked::checkIndex<4>(advance(self, 4), value);
        if (!(x1 >= advance(self->field_8.get(), s32(u32(value) << 2))->get()->field_18)) return value - 1;
        ++value;
    }
}

// 7B28F0
CameraPathComponent* CameraPathComponent_Construct(CameraPathComponent* self, s32 entity) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = entity;
    self->field_1C = 0.0f;
    self->field_18 = 1;
    self->field_20 = 0;
    self->field_0 = kText_x;
    return self;
}

// memreview: a key that the group of a scene file has not, and every key of such a group, is an empty property (type 0, text "")
template <class Key> SceneProperty* findIn(Word bag, const Key& key, const char* name) { return ::scene::orZero(u32(bag) ? exe::ScenePropertyBag_Find(bag, key) : nullptr, name); }
template <class Key> auto textIn(Word bag, const Key& key, const char* name) {
    SceneProperty* const found = u32(bag) ? exe::ScenePropertyBag_Find(bag, key) : nullptr;
    if (found) return exe::SceneProperty_GetStringValue(found);
    ::scene::orZero(found, name);                                        // the line in the log; that empty one lives outside the game's memory, so no function of the game gets it
    return s32(game::exe::var::strings::empty);
}

// 7B3730
void CameraPath_LoadPathPoints(CameraPath* self, Object_15* object) {
    exe::ScenePath_LoadSourceHolder(self, object);
    auto* find = findIn(object->field_8, kText_PathPoints, "PathPoints");
    const s32 value_C = find->field_C;
    u32 local[32]{};
    for (s32 i = 0; i < exe::function_415870(self); ++i) {
        exe::FormatString128(local, kText_Point_002i, i);
        auto* find2 = findIn(value_C, local, "Point_");
        const s32 value_C2 = find2->field_C;
        checked::checkIndex<4>(advance(self, 4), i);
        auto* object2 = (*advance(self->parent14.get(), s32(u32(i) << 2))).get();
        auto* find3 = findIn(value_C2, kText_PathPointType, "PathPointType");
        object2->field_20 = find3->field_C;
        const s32 stringValue = textIn(value_C2, kText_RotRefEntity, "RotRefEntity");
        object2->field_24 = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue);
        auto* find4 = findIn(value_C2, kText_RotRefPos, "RotRefPos");
        const float text2 = find4->text;
        const float x_14 = find4->field_14;
        object2->field_28 = floatOf(find4->field_C);
        object2->field_2C = text2;
        object2->field_30 = x_14;
        auto* find5 = findIn(value_C2, kText_RotRefRot, "RotRefRot");
        const float text3 = find5->text;
        object2->field_34 = floatOf(find5->field_C);
        object2->field_38 = text3;
        auto* find6 = findIn(value_C2, kText_SustainBefore, "SustainBefore");
        const float x = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
        object2->field_3C = x;
        auto* find7 = findIn(value_C2, kText_SustainAfter, "SustainAfter");
        const float x2 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
        object2->field_40 = x2;
        auto* find8 = findIn(value_C2, kText_Speed, "Speed");
        const float x3 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
        object2->field_44 = x3;
    }
}

// 7B3A80
void CameraPath_Activate(CameraPath* self) {
    exe::Entity_InheritRaceAndActivateThunk(self);
    exe::CameraPath_LoadPathPoints(advance(self, 484), self->field_C0);
}

// 7F7C60
void PlayerRecord_SetCameraState(PlayerRecord* self, s32 arg1, Vec3* to, Vec3* to2, float x4, s32 arg5) {
    self->field_A8 = arg1;
    self->field_AC = to->x;
    self->field_B0 = to->y;
    self->field_B4 = to->z;
    self->field_B8 = to2->x;
    self->field_BC = to2->y;
    self->field_C0 = to2->z;
    self->field_C4 = x4;
    self->field_C8 = u8(arg5);
}

// 7F7CD0
bool PlayerRecord_HasRecentCameraState(PlayerRecord* self) {
    return g_F876B0 - self->field_A8 < 30;
}

// 872320
float GamepadForce_ConstantRequestValue(GamepadForce* self) {
    return self->field_C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_CameraPath_DeriveKnots), "auto_camera_and_input", "CameraPath_DeriveKnots", GAME_MEMBER(CameraPath_DeriveKnots)},
    {EXE_ROW(fn::camera::BSP_CameraPath_SampleLocalLinear), "auto_camera_and_input", "CameraPath_SampleLocalLinear", GAME_MEMBER(CameraPath_SampleLocalLinear)},
    {EXE_ROW(fn::camera::BSP_CameraPath_SampleWorldLinear), "auto_camera_and_input", "CameraPath_SampleWorldLinear", GAME_MEMBER(CameraPath_SampleWorldLinear)},
    {EXE_ROW(fn::camera::BSP_CameraPath_SampleWorld), "auto_camera_and_input", "CameraPath_SampleWorld_7B03C0", GAME_MEMBER(CameraPath_SampleWorld_7B03C0)},
    {EXE_ROW(fn::camera::BSP_CameraPath_SampleWorld_007b04c0), "auto_camera_and_input", "CameraPath_SampleWorld_7B04C0", GAME_MEMBER(CameraPath_SampleWorld_7B04C0)},
    {EXE_ROW(fn::camera_and_input::fn_7B0610), "auto_camera_and_input", "function_7B0610", GAME_MEMBER(function_7B0610)},
    {EXE_ROW(fn::camera::BSP_CameraPathComponent_Construct), "auto_camera_and_input", "CameraPathComponent_Construct", GAME_MEMBER(CameraPathComponent_Construct)},
    {EXE_ROW(fn::camera::BSP_CameraPath_LoadPathPoints), "auto_camera_and_input", "CameraPath_LoadPathPoints", GAME_MEMBER(CameraPath_LoadPathPoints)},
    {EXE_ROW(fn::camera_and_input::CameraPath_Activate), "auto_camera_and_input", "CameraPath_Activate", GAME_MEMBER(CameraPath_Activate)},
    {EXE_ROW(fn::camera::BSP_PlayerRecord_SetCameraState), "auto_camera_and_input", "PlayerRecord_SetCameraState", GAME_MEMBER(PlayerRecord_SetCameraState)},
    {EXE_ROW(fn::camera::BSP_PlayerRecord_HasRecentCameraState), "auto_camera_and_input", "PlayerRecord_HasRecentCameraState", GAME_MEMBER(PlayerRecord_HasRecentCameraState)},
    {EXE_ROW(fn::camera_and_input::GamepadForce_ConstantRequestValue), "auto_camera_and_input", "GamepadForce_ConstantRequestValue", GAME_MEMBER(GamepadForce_ConstantRequestValue)},
};
extern "C" const x32::Fn k3a_007AFAC0 = GAME_MEMBER(CameraPath_SampleLocalLinear); extern "C" void k3_007AFAC0(x32::Cpu& c) { k3a_007AFAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B04C0 = GAME_MEMBER(CameraPath_SampleWorld_7B04C0); extern "C" void k3_007B04C0(x32::Cpu& c) { k3a_007B04C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AF150 = GAME_MEMBER(CameraPath_DeriveKnots); extern "C" void k3_007AF150(x32::Cpu& c) { k3a_007AF150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B03C0 = GAME_MEMBER(CameraPath_SampleWorld_7B03C0); extern "C" void k3_007B03C0(x32::Cpu& c) { k3a_007B03C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B0610 = GAME_MEMBER(function_7B0610); extern "C" void k3_007B0610(x32::Cpu& c) { k3a_007B0610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B3730 = GAME_MEMBER(CameraPath_LoadPathPoints); extern "C" void k3_007B3730(x32::Cpu& c) { k3a_007B3730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B28F0 = GAME_MEMBER(CameraPathComponent_Construct); extern "C" void k3_007B28F0(x32::Cpu& c) { k3a_007B28F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7C60 = GAME_MEMBER(PlayerRecord_SetCameraState); extern "C" void k3_007F7C60(x32::Cpu& c) { k3a_007F7C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7CD0 = GAME_MEMBER(PlayerRecord_HasRecentCameraState); extern "C" void k3_007F7CD0(x32::Cpu& c) { k3a_007F7CD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
