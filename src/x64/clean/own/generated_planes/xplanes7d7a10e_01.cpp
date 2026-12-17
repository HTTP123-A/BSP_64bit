// xplanes7d7a10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7d7a10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7d7a10e {
namespace {
// 7D7A10
void OwnedPtrHolder_Destruct(OwnedPtrHolder* self) {
    self->field_0 = kTable_PlaneFlightController;
    auto* child_10 = self->field_10.get();
    if (child_10) callVirtual(child_10, 0, {1});
}

// 7D7EA0
PlaneFlightController* PlaneFlightController_Construct(PlaneFlightController* self, Object_4* plane) {
    self->field_0 = kTable_PlaneFlightController;
    self->field_4 = 0;
    self->field_5 = 0;
    self->field_8.address = addressOf(plane);
    self->field_C = plane->field_538;
    auto* allocate2 = as<Object_6>(allocate(208u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->table = kTable_PlaneFlightController_;
        allocate2->field_A4 = 0;
        allocate2->field_C0 = 0.0f;
        allocate2->field_C4 = 0;
        allocate2->field_88 = g_F87574;
        allocate2->field_8C = g_F87578;
        allocate2->field_90 = g_F8757C;
        allocate2->field_CC = 0.0f;
        allocate2->field_C8 = 0.0f;
    }
    self->field_90 = 99.0f;
    self->field_10.address = addressOf(allocate2);
    self->field_14 = 0;
    self->field_8C = 0.0f;
    self->field_98 = 1.0f;
    self->field_9C = 1.0f;
    self->field_AC = 0.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, g_F87330, g_F87334);
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    auto* setRandomUnitDirection = exe::Vector3f_SetRandomUnitDirection(&vector3f);
    const float x = setRandomUnitDirection->y * uniformFloatRange;
    const float x2 = setRandomUnitDirection->z * uniformFloatRange;
    self->field_F0 = uniformFloatRange * setRandomUnitDirection->x;
    self->field_F4 = x;
    self->field_F8 = x2;
    self->field_FC = 0;
    return self;
}

// 7D7FF0
PlaneFlightController* function_7D7FF0(PlaneFlightController* self, u32 arg1) {
    auto* child_10 = self->field_10.get();
    self->field_0 = kTable_PlaneFlightController;
    if (child_10) callVirtual(child_10, 0, {1});
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7DD9B0
MPlaneFighter* MPlaneFighter_Construct(MPlaneFighter* self, s32 arg1) {
    exe::PlaneUnitInstance_Construct(self, arg1, 0);
    self->field_0 = kTable_MPlaneFighter;
    self->field_10 = kTable_MPlaneFighter_;
    self->field_24 = kTable_MPlaneFighter__;
    self->field_170 = kTable_MPlaneFighter___;
    self->field_1E4 = kTable_MPlaneFighter____;
    self->field_310 = kTable_MPlaneFighter_____;
    self->field_38C = kTable_MPlaneFighter______;
    self->field_72C = kTable_MPlaneFighter_______;
    self->field_C4 = 19;
    self->field_AAC = 10;
    return self;
}

// 7DDAE0
MPlaneFighter* MPlaneFighterClass_Create(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(3732);
    std::memset(new_, 0, 3732u);
    MPlaneFighter* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::MPlaneFighter_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 7DDE00
PlaneSubRecord* PlaneSubRecord_InitDefaults(PlaneSubRecord* self) {
    self->field_0 = 1.0f;
    self->field_4 = 0;
    self->field_8 = 0.0f;
    return self;
}

// 7DDEA0
void PlaneSubBlock_ResetTimer40(PlaneSubBlock* self) {
    self->field_40 = 6e+01f;
}

// 7DECF0
void PlaneNeighbours_Destruct(PlaneNeighbours* self) {
    self->field_0 = kTable_PlaneNeighbours;
    exe::FollowObserverMember_Destroy(&self->field_9C);
    const s32 value_70 = self->field_70;
    auto* callbackOwner = &self->field_5C;
    if (value_70 != 0) exe::free_BF6989(value_70);
    exe::CallbackOwner_Destroy(callbackOwner);
    const s32 value_50 = self->field_50;
    auto* callbackOwner2 = &self->field_3C;
    if (value_50 != 0) exe::free_BF6989(value_50);
    exe::CallbackOwner_Destroy(callbackOwner2);
    const s32 value_30 = self->field_30;
    auto* callbackOwner3 = &self->field_1C;
    if (value_30 != 0) exe::free_BF6989(value_30);
    exe::CallbackOwner_Destroy(callbackOwner3);
    exe::TickSubnode_BaseCleanup(self);
}

// 7E2300
void PlaneEngineBase_Bind(PlaneEngineBase* self, s32 arg1, Ref<Object_15>* to, float x3, float x4) {
    self->field_4 = arg1;
    auto* to2 = (*to).get();
    auto* child_8 = self->field_8.get();
    if (child_8 != to2) {
        self->field_8.address = addressOf(to2);
        hold(to2);
        if (child_8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_8->field_4}) == 0) callVirtual(child_8, 0);
    }
    self->field_24 = x3;
    self->field_18 = x4;
}

// 7E23E0
void PlaneEngine_OnDestroyed(PlaneEngine* self, Object_18* object, s32 arg2) {
    PointEffect& pointEffect = argumentObject<PointEffect>(1);
    if (self->field_8 == 0) {
        if (self->field_9 == 0) callVirtual(self, 3);
        auto* child_0 = pointEffect.field_0.get();
        if (child_0 && child_0->field_4A4 != 0) {
            auto* result = exe::function_4181A0(advance(child_0->field_538.get(), 328), pointEffect.field_4);
            const float x = result->x;
            const s32 value_4A4 = child_0->field_4A4;
            auto* child_538 = child_0->field_538.get();
            Object_18 local{};
            local.field_10 = 0;
            local.field_C = 0;
            local.field_8 = 1;
            Vec3 place{};
            place.x = x;
            const float y = result->y;
            local.field_4.address = addressOf(&place);
            place.y = y;
            place.z = result->z;
            pointEffect.field_0.address = addressOf(&local);
            local.table = 0u;
            auto* child_220 = child_538->field_220.get();
            if (child_220) {
                local.table = addressOf(child_220);
                hold(child_220);
            }
            const s32 create = exe::PointEffect_Create(&pointEffect, value_4A4, local.table, local.field_4, local.field_8, local.field_C, local.field_10);
            auto* retainedReference = &self->field_4;
            exe::RetainedReference_Assign(retainedReference, create);
            auto* child_02 = pointEffect.field_0.get();
            if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
            auto* child_03 = retainedReference->field_0.get();
            if (child_03) child_03->field_9 = 1;
        }
        self->field_8 = 1;
    }
}

// 7E2510
PlaneRecord* PlaneRecord_InitZero(PlaneRecord* self, s32 value) {
    self->nx = 0;
    self->ny = 0;
    self->field_C = 0.0f;
    self->extra = 0.0f;
    self->field_14 = 0.0f;
    self->nz = value;
    self->field_18 = 1.0f;
    self->field_1C = 0;
    return self;
}

// 7EABC0
PlaneActuatorBlock* PlaneActuatorBlock_Construct(PlaneActuatorBlock* self, Object_25* object) {
    auto* tickSubnode = !object ? nullptr : as<TickSubnode>(advance(object, 784));
    self->movingAny = kTable_CommandControllerBase;
    self->channelB = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_11 = 1;
    self->field_14 = 0;
    self->channelA = 2;
    exe::TickSubnode_Reparent(tickSubnode, self);
    self->movingAny = kTable_PlaneActuatorBlock;
    self->field_1C.address = addressOf(object);
    self->field_28 = 0;
    self->field_30 = 1;
    self->field_40 = -1.0f;
    self->field_44 = 0;
    self->field_4C = 1;
    self->field_5C = -1.0f;
    self->field_60 = 0;
    self->field_68 = 1;
    self->field_78 = -1.0f;
    self->field_7C = -1.0f;
    String string{};
    string.construct(pointer<char>(kText_default));
    auto* child_360 = self->field_1C->field_360.get();
    auto* object2 = !child_360 ? nullptr : child_360->field_160.get();
    auto* child_C = object2->field_C.get();
    self->field_20.address = addressOf(child_C);
    auto* child_130 = child_C->field_130.get();
    if (!child_130) {
        self->field_24 = -1;
    }
    else {
        self->field_24 = exe::function_B78670(child_130->field_2C, &string);
        auto* child_538 = self->field_1C->field_538.get();
        if (child_538->field_5D4 != 0) {
            const float x_5C8 = child_538->field_5C8;
            const float x_5CC = child_538->field_5CC;
            const float x_5D0 = child_538->field_5D0;
            self->field_28 = 1;
            self->field_29 = 0;
            self->channelC = 0.0f;
            self->field_38 = x_5CC;
            self->field_3C = x_5C8;
            self->field_34 = 1.0f / x_5D0;
        }
        if (child_538->field_5F4 != 0) {
            const float x_5E8 = child_538->field_5E8;
            const float x_5EC = child_538->field_5EC;
            const float x_5F0 = child_538->field_5F0;
            self->field_60 = 1;
            self->field_61 = 0;
            self->field_64 = 0.0f;
            self->field_70 = x_5EC;
            self->field_74 = x_5E8;
            self->field_6C = 1.0f / x_5F0;
        }
        if (child_538->field_5E4 != 0) {
            const float x_5D8 = child_538->field_5D8;
            const float x_5DC = child_538->field_5DC;
            const float x = 1.0f / child_538->field_5E0;
            self->field_44 = 1;
            self->field_45 = 0;
            self->field_48 = 0.0f;
            self->field_54 = x_5DC;
            self->field_58 = x_5D8;
            self->field_50 = x;
        }
    }
    string.destroy();
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_OwnedPtrHolder_Destruct_00D06848), "auto_planes", "OwnedPtrHolder_Destruct", GAME_MEMBER(OwnedPtrHolder_Destruct)},
    {EXE_ROW(fn::render::BSP_PlaneFlightController_Construct), "auto_planes", "PlaneFlightController_Construct", GAME_MEMBER(PlaneFlightController_Construct)},
    {EXE_ROW(fn::planes::function_7D7FF0), "auto_planes", "function_7D7FF0", GAME_MEMBER(function_7D7FF0)},
    {EXE_ROW(fn::planes::BSP_MPlaneFighter_Construct), "auto_planes", "MPlaneFighter_Construct", GAME_MEMBER(MPlaneFighter_Construct)},
    {EXE_ROW(fn::planes::MPlaneFighterClass_Create), "auto_planes", "MPlaneFighterClass_Create", GAME_MEMBER(MPlaneFighterClass_Create)},
    {EXE_ROW(fn::planes::BSP_PlaneSubRecord_InitDefaults_007dde00), "auto_planes", "PlaneSubRecord_InitDefaults", GAME_MEMBER(PlaneSubRecord_InitDefaults)},
    {EXE_ROW(fn::planes::stopLoops), "auto_planes", "PlaneSubBlock_ResetTimer40", GAME_MEMBER(PlaneSubBlock_ResetTimer40)},
    {EXE_ROW(fn::planes::PlaneNeighbours_Destruct), "auto_planes", "PlaneNeighbours_Destruct", GAME_MEMBER(PlaneNeighbours_Destruct)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineBase_Bind), "auto_planes", "PlaneEngineBase_Bind", GAME_MEMBER(PlaneEngineBase_Bind)},
    {EXE_ROW(fn::planes::setEngineOnFire), "auto_planes", "PlaneEngine_OnDestroyed", GAME_MEMBER(PlaneEngine_OnDestroyed)},
    {EXE_ROW(fn::planes::BSP_PlaneRecord_InitZero_007e2510), "auto_planes", "PlaneRecord_InitZero", GAME_MEMBER(PlaneRecord_InitZero)},
    {EXE_ROW(fn::models::BSP_PlaneActuatorBlock_Construct), "auto_planes", "PlaneActuatorBlock_Construct", GAME_MEMBER(PlaneActuatorBlock_Construct)},
};
extern "C" const x32::Fn k3a_007D7EA0 = GAME_MEMBER(PlaneFlightController_Construct); extern "C" void k3_007D7EA0(x32::Cpu& c) { k3a_007D7EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DDE00 = GAME_MEMBER(PlaneSubRecord_InitDefaults); extern "C" void k3_007DDE00(x32::Cpu& c) { k3a_007DDE00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D7A10 = GAME_MEMBER(OwnedPtrHolder_Destruct); extern "C" void k3_007D7A10(x32::Cpu& c) { k3a_007D7A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DD9B0 = GAME_MEMBER(MPlaneFighter_Construct); extern "C" void k3_007DD9B0(x32::Cpu& c) { k3a_007DD9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E2300 = GAME_MEMBER(PlaneEngineBase_Bind); extern "C" void k3_007E2300(x32::Cpu& c) { k3a_007E2300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
