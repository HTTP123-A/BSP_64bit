// xai9b9f20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b9f20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b9f20e {
namespace {
// 9B9F20
void BotTaskPullUp_Save(BotTaskPullUp* self, Object_2* object) {
    exe::BotTaskConditioned_Save(self, object);
    callVirtual(object, 3, {0, kText_safePitch, 2, self->field_400});
    callVirtual(object, 3, {0, kText_refPitch, 2, self->field_3FC});
    callVirtual(object, 3, {0, kText_started, 3, self->field_404});
}

// 9B9FD0
s32 BotTaskTightTurn_Save(BotTaskTightTurn* self, Object_2* object) {
    exe::BotTaskPullUp_Save(self, object);
    return callVirtual<s32>(object, 3, {0, kText_left, 3, self->field_408});
}

// 9BA020
// to polish: block left with break
void BotTaskTightTurn_Tick(BotTaskTightTurn* self, u32) {
    do {
        if (self->field_404 == 0) {
            const bool rollCompleted = exe::BotTaskManeuver_RollCompleted(self);
            self->field_404 = rollCompleted;
            if (!rollCompleted) break;
        }
        const float x = self->field_408 == 0 ? -1.0f : 1.0f;
        self->field_27C = 1.0f;
        self->field_280 = 1;
        const float x2 = x * 1.5707964f;
        self->field_2AC = 0.0f;
        self->field_2B0 = 1;
        self->field_2DC = 0;
        self->field_2C8 = x2;
        self->field_2D0 = 1;
        float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(self->field_2F4->field_C68, x2);
        if (!(subtractWrappedAngle > 0.0f)) subtractWrappedAngle = -0.0f - subtractWrappedAngle;
        float x3 = 2.0f - subtractWrappedAngle / 0.17453294f;
        if (0.0f > x3) {
            x3 = 0.0f;
        }
        else if (x3 > 1.0f) x3 = 1.0f;
        self->field_2A0 = x3;
        self->field_2A4 = 1;
        self->field_2D4 = 0;
        const float interpolateClamped = exe::Math_InterpolateClamped(-0x42F105CB, 0, 0x3d0efa35, 1.0f, self->field_3FC - self->field_2F4->field_C64);
        self->field_28C = 1;
        self->field_288 = interpolateClamped * x;
        self->field_2D8 = 0;
    } while (false);
    if (callVirtual<bool>(self->field_3F8.get(), 0)) exe::BotTask_Retire(self);
    self->field_2E4 &= 0xFBu;
}

// 9BA1E0
void BotTaskLeaveAlone_Save(BotTaskLeaveAlone* self, Object_2* object) {
    exe::BotTaskConditioned_Save(self, object);
}

// 9BA1F0
s32 BotTaskBarrelRoll_Save(BotTaskBarrelRoll* self, Object_2* object) {
    exe::BotTaskPullUp_Save(self, object);
    callVirtual(object, 3, {0, kText_barrelRollSpeed, 2, self->field_408});
    return callVirtual<s32>(object, 3, {0, kText_started, 3, self->field_404});
}

// 9BA270
s32 BotTaskFlikFlak_Save(BotTaskFlikFlak* self, Object_2* object) {
    exe::BotTaskConditioned_Save(self, object);
    callVirtual(object, 3, {0, kText_left, 3, self->field_400});
    return callVirtual<s32>(object, 3, {0, kText_timer, 2, self->field_3FC});
}

// 9BA2F0
void BotTaskGainAltitude_Tick(BotTaskGainAltitude* self, s32 refreshWorld, u32) {
    self->field_2E4 &= 0xFBu;
    Object_9 local{};
    Object_10 local2{};
    if (!self->entityPose_3F8) {
        double value = float(self->entityPose_2F4->field_C68 / 1.0471975803375244);
        if (-1.0 > value) {
            value = -1.0;
        }
        else if (value > 1.0) value = 1.0;
        local.field_0 = float(value + 0.0);
        local.field_4 = float(0.0 + 1.0);
        double uniformFloatRange = exe::Random_UniformFloatRange(1, -0x42333333, s32(floatBits(0.1f)));
        if (-1.0 > uniformFloatRange) {
            uniformFloatRange = -1.0;
        }
        else if (uniformFloatRange > 1.0) uniformFloatRange = 1.0;
        double value_9EC = self->entityPose_2F4->field_9EC;
        local.field_0 = float(uniformFloatRange + local.field_0);
        local.field_4 = float(local.field_4 + 1.0);
        if (-1.0 > value_9EC) {
            value_9EC = -1.0;
        }
        else if (value_9EC > 1.0) value_9EC = 1.0;
        local.field_0 = float(value_9EC + local.field_0);
        local.field_4 = float(1.0 + local.field_4);
        const double value_4 = local.field_4;
        const double value2 = value_4 == 0.0 ? 0.0 : float(local.field_0 / value_4);
        self->field_294 = float(value2);
        self->field_298 = 1;
        self->field_2D0 = 0;
    }
    else {
        auto* entityPose_2F4 = self->entityPose_2F4.get();
        if (entityPose_2F4->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_2F4, refreshWorld);
        part<float>(local2.field_0, 0) = entityPose_2F4->field_FC;
        auto* entityPose_3F8 = self->entityPose_3F8.get();
        const s32 worldValid = entityPose_3F8->worldValid;
        part<float>(local2.field_0, 4) = entityPose_2F4->field_104;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3F8, refreshWorld);
        const double value_104 = entityPose_3F8->field_104;
        local.field_0 = float(double(entityPose_3F8->field_FC) - part<float>(local2.field_0, 0));
        local.field_4 = float(value_104 - part<float>(local2.field_0, 4));
        const double value_0 = local.field_0;
        const double value_42 = local.field_4;
        const double value3 = float(value_0 * value_0 + value_42 * value_42);
        const double value4 = !(value3 > 1e-10) ? 0.0 : float(std::sqrt(value3));
        if (value4 > 1000.0) {
            const double value5 = float(std::atan2(local.field_0, local.field_4));
            self->field_2D0 = 2;
            self->field_2C4 = float(value5);
        }
        else {
            self->field_2C8 = float(0.0);
            self->field_2D0 = 1;
        }
    }
    const double result = callVirtualFloat(self->entityPose_2F4.get(), 14);
    auto* planeClass_2F8 = self->planeClass_2F8.get();
    local2.field_0 = result;
    const double minControlSpeed = exe::PlaneClass_MinControlSpeed(planeClass_2F8);
    auto* planeClass_2F82 = self->planeClass_2F8.get();
    at<double>(&local, 0) = local2.field_0 - minControlSpeed;
    local2.field_0 = planeClass_2F82->cruiseSpeed;
    const double minControlSpeed2 = exe::PlaneClass_MinControlSpeed(planeClass_2F82);
    double value6 = float(at<double>(&local, 0) / (local2.field_0 - minControlSpeed2));
    if (0.0 > value6) {
        value6 = 0.0;
    }
    else if (value6 > 1.0) value6 = 1.0;
    self->field_2D4 = 2;
    self->field_2C0 = float(value6 * 0.7853981852531433);
    self->field_27C = float(1.0);
    self->field_280 = 1;
    self->field_2AC = float(0.0);
    self->field_2B0 = 1;
    self->field_2DC = 0;
    if (!self->entityPose_3F8) {
        auto* entityPose_2F42 = self->entityPose_2F4.get();
        if (entityPose_2F42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_2F42, 0);
        if (!(entityPose_2F42->field_100 > self->field_3FC)) return;
    }
    else {
        auto* entityPose_2F43 = self->entityPose_2F4.get();
        s32 refreshWorld2{};
        if (entityPose_2F43->worldValid == 0) refreshWorld2 = exe::EntityPose_RefreshWorld(entityPose_2F43, 0);
        auto* entityPose_3F82 = self->entityPose_3F8.get();
        if (entityPose_3F82->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3F82, refreshWorld2);
        if (!(entityPose_2F43->field_100 > double(entityPose_3F82->field_100) + self->field_3FC)) return;
    }
    exe::BotTask_Retire(self);
}

// 9BA820
s32 Conditioned_GetTypeName() {
    return kText_conditioned;
}

// 9BA830
BotTaskConditioned* BotTaskConditioned_ConstructFromStream(BotTaskConditioned* self, s32 arg1, ArchiveReaderRef* archiveReaderRef) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, archiveReaderRef, 15);
    self->field_0 = kTable_BotTaskConditioned;
    Object_15 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_condition);
    self->field_3F8 = exe::BotCondition_LoadFromReader(local.field_0, local.field_4, local.field_8);
    return self;
}

// 9BA8F0
s32 BotTaskImmelmann_FactoryRecord() {
    return s32(game::exe::var::data::data_F8A4E8);
}

// 9BA920
s32 BotTaskImmelmann_GetName() {
    return kText_immelmann;
}

// 9BA960
BotTaskImmelmann* BotTaskImmelmann_ConstructFromStream(BotTaskImmelmann* self, s32 arg1, ArchiveReaderRef* archiveReaderRef) {
    Ref<ArchiveReaderRef> local{};
    local.address = addressOf(archiveReaderRef);
    auto* local2 = local.get();
    exe::BotTask_ConstructBaseFromStream(self, arg1, local2, 15);
    self->field_0 = kTable_BotTaskImmelmann;
    callVirtual(local2, 4 /* ForwardSlot10 */, {0, kText_stage, 1, &local});
    self->archiveReaderRef_3F8.address = local.address;
    return self;
}

// ---- functions whose arguments come in registers
void enter_9BA2F0(Cpu& c) { enterPrivate(c, 1, [&] { return BotTaskGainAltitude_Tick(incoming<BotTaskGainAltitude*>(c.ecx), incoming<s32>(c.eax), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskPullUp_Save), "auto_ai", "BotTaskPullUp_Save", GAME_MEMBER(BotTaskPullUp_Save)},
    {EXE_ROW(fn::ai::BotTaskTightTurn_Save), "auto_ai", "BotTaskTightTurn_Save", GAME_MEMBER(BotTaskTightTurn_Save)},
    {EXE_ROW(fn::ai::BotTaskTightTurn_Tick), "auto_ai", "BotTaskTightTurn_Tick", GAME_MEMBER(BotTaskTightTurn_Tick)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Save), "auto_ai", "BotTaskLeaveAlone_Save", GAME_MEMBER(BotTaskLeaveAlone_Save)},
    {EXE_ROW(fn::ai::BotTaskBarrelRoll_Save), "auto_ai", "BotTaskBarrelRoll_Save", GAME_MEMBER(BotTaskBarrelRoll_Save)},
    {EXE_ROW(fn::ai::BotTaskFlikFlak_Save), "auto_ai", "BotTaskFlikFlak_Save", GAME_MEMBER(BotTaskFlikFlak_Save)},
    {s32(game::exe::fn::ai::BSP_BotTaskGainAltitude_Tick), "auto_ai", "BotTaskGainAltitude_Tick", enter_9BA2F0},
    {EXE_ROW(fn::ai::Conditioned_GetTypeName), "auto_ai", "Conditioned_GetTypeName", GAME_STDCALL(Conditioned_GetTypeName)},
    {EXE_ROW(fn::ai::BSP_BotTaskConditioned_ConstructFromStream), "auto_ai", "BotTaskConditioned_ConstructFromStream", GAME_MEMBER(BotTaskConditioned_ConstructFromStream)},
    {EXE_ROW(fn::ai::BotTaskImmelmann_FactoryRecord), "auto_ai", "BotTaskImmelmann_FactoryRecord", GAME_STDCALL(BotTaskImmelmann_FactoryRecord)},
    {EXE_ROW(fn::ai::BotTaskImmelmann_GetName), "auto_ai", "BotTaskImmelmann_GetName", GAME_STDCALL(BotTaskImmelmann_GetName)},
    {EXE_ROW(fn::ai::BSP_BotTaskImmelmann_ConstructFromStream), "auto_ai", "BotTaskImmelmann_ConstructFromStream", GAME_MEMBER(BotTaskImmelmann_ConstructFromStream)},
};
extern "C" const x32::Fn k3a_009B9F20 = GAME_MEMBER(BotTaskPullUp_Save); extern "C" void k3_009B9F20(x32::Cpu& c) { k3a_009B9F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BA830 = GAME_MEMBER(BotTaskConditioned_ConstructFromStream); extern "C" void k3_009BA830(x32::Cpu& c) { k3a_009BA830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BA960 = GAME_MEMBER(BotTaskImmelmann_ConstructFromStream); extern "C" void k3_009BA960(x32::Cpu& c) { k3a_009BA960(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
