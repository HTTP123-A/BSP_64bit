// xplanes7ec490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7ec490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7ec490e {
namespace {
// 7EC490
void PlaneFxComponent_Destruct(PlaneFxComponent* self) {
    self->field_0 = kTable_PlaneFxComponent;
    exe::PlaneFxComponent_StopAllEffects(self, 0);
    for (s32 i = 0; i < self->field_8.field_4; ++i) {
        auto* object = self->field_8.field_0.get()[i].get();
        if (object) {
            auto* child_4 = object->field_4.get();
            if (child_4) {
                letGo(child_4);
                object->field_4.address = 0;
            }
            exe::free(object);
        }
    }
    auto* liveEffectReferences = &self->field_F8;
    exe::LiveEffectReferences_Resize(liveEffectReferences, 0);
    exe::free_BF6989(liveEffectReferences->field_0);
    exe::EffectVector_Destruct(&self->field_CC);
    exe::EffectVector_Destruct(&self->field_A0);
    exe::EffectVector_Destruct(&self->field_74);
    exe::EffectVector_Destruct(&self->field_48);
    auto* podArray4 = &self->field_8;
    exe::function_7C3000(podArray4, 0);
    exe::free_BF6989(podArray4->field_0);
}

// 7EC5A0
// to polish: block left with break, long
void PlaneFxComponent_LoadFromClass(PlaneFxComponent* self, Entity* entity, s32 arg2) {
    self->entity_4.address = addressOf(entity);
    auto* unitClass = entity->unitClass.get();
    self->field_44 = float(0.0);
    double value{};
    if (!callVirtual<bool>(entity, 23 /* IsKindOf */, {16}) && !callVirtual<bool>(entity, 23 /* IsKindOf */, {22})) {
        value = 1.0;
    }
    else {
        value = 0.5;
    }
    self->field_1C = float(value);
    const s32 singleton = exe::GameTuning_GetSingleton(0);
    const double value_6B8 = pointer<Object_12>(singleton)->field_6B8;
    EffectHandle effectHandle{};
    effectHandle.field_4 = floatOf(singleton);
    const double value_6BC = pointer<Object_12>(singleton)->field_6BC;
    self->field_4C = entity->field_4A4;
    auto* child_E8 = unitClass->field_E8.get();
    auto* child_50 = self->field_50.get();
    if (child_50 != child_E8) {
        self->field_50.address = addressOf(child_E8);
        hold(child_E8);
        if (child_50 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_50->field_4}) == 0) callVirtual(child_50, 0);
    }
    String string{};
    do {
        self->field_6C = float(value_6BC);
        auto* p = &unitClass->field_F0;
        self->field_60 = float(value_6B8);
        if (*p == 0) {
            if (!callVirtual<bool>(entity, 23 /* IsKindOf */, {16}) && !callVirtual<bool>(entity, 23 /* IsKindOf */, {22})) {
                exe::NativeString_Assign(&string, kText_DyingSmallPlane);
                exe::function_440580(p, exe::EffectHandle_AcquireByName(&effectHandle, &string, 1));
            }
            else {
                exe::NativeString_Assign(&string, kText_DyingBigPlane);
                exe::function_440580(p, exe::EffectHandle_AcquireByName(&effectHandle, &string, 1));
            }
            auto* child_0 = effectHandle.field_0.get();
            if (child_0) {
                letGo(child_0);
                effectHandle.field_0.address = 0;
            }
            string.destroy();
            if (*p == 0) break;
        }
        const s32 value_4A4 = entity->field_4A4;
        exe::PlaneEngineBase_Bind(&self->field_74, value_4A4, p, value_6BC, value_6B8);
    } while (false);
    do {
        self->field_94 = float(0.0);
        self->field_9C = float(0.0);
        auto* p2 = &unitClass->field_F8;
        self->field_C0 = float(0.0);
        self->field_C8 = float(0.0);
        if (*p2 == 0) {
            s32 acquireByName{};
            if (!callVirtual<bool>(entity, 23 /* IsKindOf */, {16}) && !callVirtual<bool>(entity, 23 /* IsKindOf */, {22})) {
                exe::NativeString_Assign(&string, kText_FallingSmallPlane);
                acquireByName = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
            }
            else {
                exe::NativeString_Assign(&string, kText_FallingBigPlane);
                acquireByName = exe::EffectHandle_AcquireByName(&effectHandle, &string, 1);
            }
            exe::function_440580(p2, acquireByName);
            auto* child_02 = effectHandle.field_0.get();
            if (child_02) {
                letGo(child_02);
                effectHandle.field_0.address = 0;
            }
            string.destroy();
            if (*p2 == 0) break;
        }
        const s32 value_4A42 = entity->field_4A4;
        exe::PlaneEngineBase_Bind(&self->field_CC, value_4A42, p2, value_6BC, value_6B8);
    } while (false);
    s32 value2{};
    do {
        const s32 value_4 = bitsOf(effectHandle.field_4);
        const s32 value3 = u8(arg2);
        self->field_EC = float(0.0);
        self->field_F4 = float(0.0);
        self->field_24 = pointer<Object_12>(value_4)->field_6C0;
        self->field_28 = 0;
        self->field_28 = u8(value3);
        self->field_2C = float(0.0);
        if (u8(value3) != 0) {
            auto* entity_4 = self->entity_4.get();
            if (entity_4->field_BC8 != 0 || !callVirtual<bool>(entity_4, 23 /* IsKindOf */, {23}) || entity_4->field_C24 != 0) {
                value2 = 1;
                break;
            }
        }
        value2 = 0;
    } while (false);
    self->field_14 = u8(value2);
    if (u8(value2) == 0) {
        self->field_68 = float(0.0);
        self->field_70 = float(0.0);
        self->field_30 = float(0.0);
        exe::PlaneFxComponent_StopAllEffects(self, value2);
    }
    else {
        self->field_68 = float(1.0);
        self->field_70 = float(1.0);
        self->field_30 = float(1.0);
        exe::PlaneFxComponent_StartClassLoops(self);
    }
    const s32 value_140 = unitClass->field_140;
    Object_10 local{};
    local.field_4.address = 0;
    local.field_8 = 0;
    local.field_C = 0;
    const s32 value4 = unitClass->field_140 + 1;
    exe::STL_CheckedFloatVector_Resize(&local, value4, 0);
    const double uniformFloatRange = exe::Random_UniformFloatRange(1, 0, s32(floatBits(0.2f)));
    effectHandle.field_4 = exe::Random_UniformFloatRange(1, 8.0f, 1.0f);
    effectHandle.field_0.address = 0;
    if (value4 > 0) {
        const double value5 = float(double(value4 - 1));
        at<double>(&string, 0) = effectHandle.field_4 - uniformFloatRange;
        Object_14* object = nullptr;
        do {
            auto* child_4 = local.field_4.get();
            effectHandle.field_4 = float(double(s32(effectHandle.field_0.address)) / value5);
            if (!child_4 || addressOf(object) >= u32(local.field_8 - s32(addressOf(child_4)) >> 2)) child_4 = local.field_4.get();
            object = advance(object, 1);
            effectHandle.field_0.address = addressOf(object);
            at<float>(child_4, s32(addressOf(object)) * 4 + -4) = float(effectHandle.field_4 * at<double>(&string, 0) + uniformFloatRange);
        } while (s32(addressOf(object)) < value4);
    }
    u32 value6 = 1u;
    Object_15* child_42{};
    u32 value7{};
    s32 value_8{};
    Object_15* child_43{};
    u32 value8{};
    for (;;) {
        child_42 = local.field_4.get();
        if (!child_42 || value6 >= u32(local.field_8 - s32(addressOf(child_42)) >> 2)) break;
        do {
            value8 = value6 + 1;
            value7 = exe::RandomThreads_NextU32(1) % value8;
            child_43 = local.field_4.get();
            if (child_43) {
                value_8 = local.field_8;
                if (value7 < u32(value_8 - s32(addressOf(child_43)) >> 2)) break;
            }
            value_8 = local.field_8;
            child_43 = local.field_4.get();
        } while (false);
        auto* p3 = &child_43->items_0[s32(value7)];
        if (!child_43 || value6 >= u32(value_8 - s32(addressOf(child_43)) >> 2)) child_43 = local.field_4.get();
        const double value_0 = child_43->items_0[s32(value6)];
        child_43->items_0[s32(value6)] = *p3;
        *p3 = float(value_0);
        value6 = value8;
    }
    self->field_40 = float(0.0);
    if (value_140 > 0) {
        auto* podArray4 = &self->field_8;
        s32 value9 = 0;
        do {
            Object_16* allocate2{};
            if (unitClass->field_144 == 0) {
                allocate2 = as<Object_16>(allocate(64u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->field_4 = 0;
                    allocate2->field_9 = 0;
                    allocate2->field_8 = 0;
                    allocate2->field_0 = kTable_PlaneFxComponent_;
                }
                const s32 value_82 = podArray4->field_8;
                if (podArray4->field_4 == value_82) {
                    s32 value10 = value_82 * 2;
                    if (value10 <= 1) value10 = 1;
                    exe::PodArray4_Reserve(podArray4, value10);
                }
            }
            else {
                allocate2 = as<Object_16>(allocate(12u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->field_4 = 0;
                    allocate2->field_9 = 0;
                    allocate2->field_8 = 0;
                    allocate2->field_0 = kTable_PlaneFxComponent__;
                }
                const s32 value_83 = podArray4->field_8;
                if (podArray4->field_4 == value_83) {
                    s32 value11 = value_83 * 2;
                    if (value11 <= 1) value11 = 1;
                    exe::PodArray4_Reserve(podArray4, value11);
                }
            }
            auto* p4 = as<Ref<Object_16>>(podArray4->field_0.get() + podArray4->field_4);
            if (p4) (*p4).address = addressOf(allocate2);
            ++podArray4->field_4;
            const s32 value12 = value_140 <= 1 ? -1 : value9;
            auto* child_6F4 = entity->field_6F4.get();
            const s32 value13 = !child_6F4 ? 0 : child_6F4->field_160;
            auto* child_44 = local.field_4.get();
            auto* object2 = podArray4->field_0.get()[value9].get();
            if (!child_44 || u32(value9) >= u32(local.field_8 - s32(addressOf(child_44)) >> 2)) child_44 = local.field_4.get();
            const s32 value_02 = bitsOf(child_44->items_0[value9]);
            callVirtual(object2, 0, {exe::Entity_GetVisualClassField160(entity), value13, value12, value_02});
            ++value9;
        } while (value9 < value_140);
        child_42 = local.field_4.get();
    }
    if (child_42) exe::free(child_42);
}

// 7EF9D0
void PlaneSquadron_Destruct(PlaneSquadron* self) {
    auto* unitTickElement = &self->field_310;
    self->vtable = kTable_PlaneSquadron;
    self->field_10 = kTable_PlaneSquadron_;
    self->field_24 = kTable_PlaneSquadron__;
    self->field_170 = kTable_PlaneSquadron___;
    self->field_1E4 = kTable_PlaneSquadron____;
    unitTickElement->field_0 = kTable_PlaneSquadron_____;
    exe::ObserverMember9348_Destruct(&self->field_3F0);
    exe::UnitTickElement_Destruct(unitTickElement);
    exe::UnitOwnerEntity_Destruct(self);
}

// 7EFA90
s32 PlaneSquadron_GetField1E4(PlaneSquadron* self) {
    return self->field_1E4;
}

// 7EFAD0
PlaneSquadron* function_7EFAD0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -36);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7EFAE0
PlaneSquadron* function_7EFAE0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -784);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7EFAF0
PlaneSquadron* function_7EFAF0(PlaneSquadron* self, u32 arg1) {
    auto* planeSquadron = advance(self, -16);
    exe::PlaneSquadron_Destruct(planeSquadron);
    if (arg1 & 1) exe::free_BF6989(planeSquadron);
    return planeSquadron;
}

// 7F0B30
void PlaneSquadron_SendCreateMessage(PlaneSquadron* self, s32 arg1) {
    auto* carrier = self->carrier.get();
    if (!carrier) return;
    const s32 value_404 = self->field_404;
    struct { SessionMessage part; u8 rest[12]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_PLANESQUADRON_CREATE_Construct(&sessionMessage, carrier->field_538->field_70, self, value_404, self->field_408);
    exe::Entity_SendMessageToPeer(self, arg1, &sessionMessage);
    sessionMessage.vtable = kTable_SessionMessage;
    exe::free(sessionMessage.field_118);
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 7F0F80
ObserverMember* ObserverMember_Initialize(ObserverMember* self, Observer* subject) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kText__8e;
    self->observer_14.address = addressOf(subject);
    self->field_10 = 1;
    if (subject) exe::Observer_RegisterPair(subject, self);
    return self;
}

// 7F1DE0
SquadronLaunchTask* SquadronLaunchTask_Construct(SquadronLaunchTask* self, TickSubnode* parentNode, Observer* squadron) {
    self->field_0 = kTable_CommandControllerBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_11 = 1;
    self->field_14 = 0;
    self->field_18 = 2;
    exe::TickSubnode_Reparent(parentNode, self);
    auto* observerMember = &self->field_20;
    self->field_0 = kTable_SquadronLaunchTask;
    self->field_1C = 0.0f;
    exe::ObserverMember_Initialize(observerMember, squadron);
    observerMember->field_0 = kTable_AirOps;
    return self;
}

// 7F1E70
void SquadronLaunchTask_Cleanup(SquadronLaunchTask* self) {
    self->field_0 = kTable_SquadronLaunchTask;
    auto* observer_14 = as<ObserverEndpoint>(self->field_20.observer_14.get());
    if (observer_14) exe::ObserverEndpoint_CleanupLiveCount(observer_14);
    exe::ObserverMember_Cleanup(&self->field_20);
    exe::TickSubnode_BaseCleanup(self);
}

// 7F2C60
PlaneSquadronTickableEntity* PlaneSquadronTickableEntity_Construct(PlaneSquadronTickableEntity* self, s32 id) {
    exe::UnitOwnerEntity_Construct(self, id);
    auto* tickRegistration = &self->field_310;
    exe::TickRegistration_Construct(tickRegistration, self, 3);
    self->field_0 = kTable_PlaneSquadron;
    self->field_10 = kTable_PlaneSquadron_;
    self->field_24 = kTable_PlaneSquadron__;
    self->field_170 = kTable_PlaneSquadron___;
    self->field_1E4 = kTable_PlaneSquadron____;
    tickRegistration->field_0 = kTable_PlaneSquadron_____;
    self->field_34C = 0;
    self->field_350 = 0;
    self->field_35C = 0;
    self->field_360 = 0;
    self->field_361 = 0;
    self->field_364 = -1;
    self->field_368 = 0;
    self->field_369 = 1;
    self->field_36A = 0;
    self->field_36C = 0.0f;
    self->field_378 = 1;
    self->field_379 = 0;
    exe::PilotBotSettings_Init(&self->field_37C);
    self->field_3BC = 0;
    self->field_3C0 = 1.0f;
    self->field_3C4 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_3F4 = 0;
    self->field_3F8 = 0;
    self->field_3FC = 0;
    self->field_404 = 0;
    self->field_400 = 1;
    self->field_3F0 = kTable_WarningManager;
    self->field_3CC = 0;
    self->field_3D0 = 0;
    self->field_3D4 = 0;
    self->field_3D8 = 0;
    self->field_3DC = 0;
    self->field_3E0 = 0;
    self->field_370 = 1;
    self->field_3E4 = 1;
    self->field_3C8 = 0;
    self->field_3B0 = 0;
    self->field_3B4 = 0;
    self->field_3B8 = 0;
    self->field_358 = 0;
    self->field_C4 = 24;
    self->field_354 = 19;
    self->field_3E8 = 1.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_Destruct), "auto_planes", "PlaneFxComponent_Destruct", GAME_MEMBER(PlaneFxComponent_Destruct)},
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_LoadFromClass), "auto_planes", "PlaneFxComponent_LoadFromClass", GAME_MEMBER(PlaneFxComponent_LoadFromClass)},
    {EXE_ROW(fn::planes::BSP_PlaneSquadron_Destruct), "auto_planes", "PlaneSquadron_Destruct", GAME_MEMBER(PlaneSquadron_Destruct)},
    {EXE_ROW(fn::planes::PlaneSquadron_GetField1E4), "auto_planes", "PlaneSquadron_GetField1E4", GAME_MEMBER(PlaneSquadron_GetField1E4)},
    {EXE_ROW(fn::planes::function_7EFAD0), "auto_planes", "function_7EFAD0", GAME_MEMBER(function_7EFAD0)},
    {EXE_ROW(fn::planes::function_7EFAE0), "auto_planes", "function_7EFAE0", GAME_MEMBER(function_7EFAE0)},
    {EXE_ROW(fn::planes::function_7EFAF0), "auto_planes", "function_7EFAF0", GAME_MEMBER(function_7EFAF0)},
    {EXE_ROW(fn::planes::PlaneSquadron_SendCreateMessage), "auto_planes", "PlaneSquadron_SendCreateMessage", GAME_MEMBER(PlaneSquadron_SendCreateMessage)},
    {EXE_ROW(fn::app::BSP_ObserverMember_Initialize), "auto_planes", "ObserverMember_Initialize", GAME_MEMBER(ObserverMember_Initialize)},
    {EXE_ROW(fn::ai::BSP_SquadronLaunchTask_Construct), "auto_planes", "SquadronLaunchTask_Construct", GAME_MEMBER(SquadronLaunchTask_Construct)},
    {EXE_ROW(fn::planes::SquadronLaunchTask_Cleanup), "auto_planes", "SquadronLaunchTask_Cleanup", GAME_MEMBER(SquadronLaunchTask_Cleanup)},
    {EXE_ROW(fn::planes::makeSquadron), "auto_planes", "PlaneSquadronTickableEntity_Construct", GAME_MEMBER(PlaneSquadronTickableEntity_Construct)},
};
extern "C" const x32::Fn k3a_007EC490 = GAME_MEMBER(PlaneFxComponent_Destruct); extern "C" void k3_007EC490(x32::Cpu& c) { k3a_007EC490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EF9D0 = GAME_MEMBER(PlaneSquadron_Destruct); extern "C" void k3_007EF9D0(x32::Cpu& c) { k3a_007EF9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F0F80 = GAME_MEMBER(ObserverMember_Initialize); extern "C" void k3_007F0F80(x32::Cpu& c) { k3a_007F0F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F2C60 = GAME_MEMBER(PlaneSquadronTickableEntity_Construct); extern "C" void k3_007F2C60(x32::Cpu& c) { k3a_007F2C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
