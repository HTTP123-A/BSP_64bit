// xai9a2fb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a2fb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9a2fb0 {
namespace {
// 9A2FB0
s32 BotTaskCloseToShipFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskCloseToShip>(allocate(1364u));
    if (!allocate2) return 0;
    return exe::BotTaskCloseToShip_ConstructFromStream(allocate2, arg1, arg2);
}

// 9A3750
void BotStateDepthChargeAttackRun_Enter(BotStateDepthChargeAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 9A4860
bool function_9A4860() {
    return true;
}

// 9A54F0
s32 BotTaskDepthCharge_Slot10() {
    return 4;
}

// 9A56C0
void BotTask_SetState(BotTask* self, Object_4* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9A5F10
Object_6* BotTaskDepthCharge_GetAimPoint(BotTaskDepthCharge* self, Object_6* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9A71C0
void BotStateDogfightAttackRun_Enter(BotStateDogfightAttackRun* self) {
    self->field_20 = 0.0f;
    self->field_18 = 0.4f;
}

// 9A7A40
float VirtualReturnZeroFloat() {
    return 0.0f;
}

// 9A99F0
s32 BotTaskDogfight_Slot10() {
    return 7;
}

// 9A9E10
void BotTaskDogfight_DebugDraw(BotTaskDogfight* self) {
    exe::function_99B6E0();
    if (self->field_35D == 0) return;
    if (!(g_F8A3A4 & 1)) {
        global<u32>(game::exe::var::data::data_F8A3A4) |= 1;
        g_F8A394 = 1.0f;
        g_F8A398 = 0.0f;
        g_F8A39C = 0.0f;
        g_F8A3A0 = 1.0f;
    }
    if (!(g_F8A3B8 & 1)) {
        global<u32>(game::exe::var::data::data_F8A3B8) |= 1;
        g_F8A3A8 = 0.0f;
        g_F8A3AC = 0.0f;
        g_F8A3B0 = 1.0f;
        g_F8A3B4 = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_24 = self->field_370;
    debugDraw.field_28 = self->field_374;
    debugDraw.field_2C = self->field_378;
    auto* wireSphereMarker = exe::DebugDraw_WireSphereMarker(&debugDraw.field_24, game::exe::var::data::data_F8A3A8, 1e+01f, game::exe::var::data::data_F8A394, 1);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    const s32 worldValid = entityPose_3FC->worldValid;
    debugDraw.field_18 = self->field_370;
    debugDraw.field_1C = self->field_374;
    debugDraw.field_20 = self->field_378;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC, wireSphereMarker);
    debugDraw.field_24 = entityPose_3FC->field_FC - debugDraw.field_18;
    debugDraw.field_28 = entityPose_3FC->field_100 - debugDraw.field_1C;
    debugDraw.field_2C = entityPose_3FC->field_104 - debugDraw.field_20;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&debugDraw.field_24);
    auto* entityPose_3FC2 = self->entityPose_3FC.get();
    if (entityPose_3FC2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC2, 0);
    auto* object = &entityPose_3FC2->world;
    auto* entityPose_3FC3 = self->entityPose_3FC.get();
    const float x = entityPose_3FC2->world.field_24 * lengthFloatThreshold;
    const float x2 = object->field_28 * lengthFloatThreshold;
    debugDraw.field_0 = lengthFloatThreshold * object->field_20;
    debugDraw.field_4 = x;
    debugDraw.field_8 = x2;
    if (entityPose_3FC3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC3, object);
    const u32 global_F8A390 = g_F8A390;
    debugDraw.field_18 = debugDraw.field_0 + entityPose_3FC3->field_FC;
    debugDraw.field_1C = entityPose_3FC3->field_100 + debugDraw.field_4;
    debugDraw.field_20 = entityPose_3FC3->field_104 + debugDraw.field_8;
    debugDraw.field_0 = debugDraw.field_18;
    debugDraw.field_4 = debugDraw.field_1C;
    debugDraw.field_8 = debugDraw.field_20;
    if (!(global_F8A390 & 1)) {
        const u32 value = global_F8A390 | 1;
        g_F8A390 = value;
        g_F8A380 = 1.0f;
        g_F8A384 = 1.0f;
        g_F8A388 = 1.0f;
        g_F8A38C = 1.0f;
        if (!(value & 1)) {
            g_F8A390 = value | 1;
            g_F8A380 = 1.0f;
            g_F8A384 = 1.0f;
            g_F8A388 = 1.0f;
            g_F8A38C = 1.0f;
        }
    }
    auto* wireSphereMarker2 = exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A380, 1e+01f, game::exe::var::data::data_F8A380, 1);
    auto* entityPose_3FC4 = self->entityPose_3FC.get();
    if (entityPose_3FC4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC4, wireSphereMarker2);
    auto* object2 = &entityPose_3FC4->world;
    const float x_9E8 = entityPose_3FC4->field_9E8;
    debugDraw.field_18 = object2->field_10 * x_9E8;
    debugDraw.field_1C = object2->field_14 * x_9E8;
    u32 global_F8A3CC = g_F8A3CC;
    debugDraw.field_20 = x_9E8 * object2->field_18;
    debugDraw.field_24 = debugDraw.field_18 * lengthFloatThreshold;
    debugDraw.field_28 = debugDraw.field_1C * lengthFloatThreshold;
    debugDraw.field_2C = lengthFloatThreshold * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 * 0.5f;
    debugDraw.field_1C = debugDraw.field_28 * 0.5f;
    debugDraw.field_20 = 0.5f * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 + debugDraw.field_0;
    debugDraw.field_28 = debugDraw.field_1C + debugDraw.field_4;
    debugDraw.field_2C = debugDraw.field_20 + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_24;
    debugDraw.field_10 = debugDraw.field_28;
    debugDraw.field_14 = debugDraw.field_2C;
    if (!(global_F8A3CC & 1)) {
        global_F8A3CC |= 1;
        g_F8A3BC = 0.0f;
        g_F8A3CC = global_F8A3CC;
        g_F8A3C0 = 1.0f;
        g_F8A3C4 = 0.5f;
        g_F8A3C8 = 1.0f;
    }
    if (!(global_F8A3CC & 1)) {
        g_F8A3CC = global_F8A3CC | 1;
        g_F8A3BC = 0.0f;
        g_F8A3C0 = 1.0f;
        g_F8A3C4 = 0.5f;
        g_F8A3C8 = 1.0f;
    }
    const s32 value2 = global<s32>(game::exe::var::data::data_F8A3BC);
    const s32 value3 = global<s32>(game::exe::var::data::data_F8A3C0);
    const s32 value4 = global<s32>(game::exe::var::data::data_F8A3C4);
    const s32 value5 = global<s32>(game::exe::var::data::data_F8A3C8);
    auto* lineRgbaFloats = exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value2, value3, value4, value5, value2, value3, value4, value5);
    auto* entityPose_3FC5 = self->entityPose_3FC.get();
    if (entityPose_3FC5->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3FC5, lineRgbaFloats);
    auto* object3 = &entityPose_3FC5->world;
    const float x_9E4 = entityPose_3FC5->field_9E4;
    debugDraw.field_24 = object3->field_0 * x_9E4;
    debugDraw.field_28 = object3->field_4 * x_9E4;
    u32 global_F8A3E0 = g_F8A3E0;
    debugDraw.field_2C = x_9E4 * object3->field_8;
    debugDraw.field_18 = debugDraw.field_24 * lengthFloatThreshold;
    debugDraw.field_1C = debugDraw.field_28 * lengthFloatThreshold;
    debugDraw.field_20 = lengthFloatThreshold * debugDraw.field_2C;
    debugDraw.field_24 = debugDraw.field_18 * 0.5f;
    debugDraw.field_28 = debugDraw.field_1C * 0.5f;
    debugDraw.field_2C = 0.5f * debugDraw.field_20;
    debugDraw.field_18 = debugDraw.field_24 + debugDraw.field_0;
    debugDraw.field_1C = debugDraw.field_28 + debugDraw.field_4;
    debugDraw.field_20 = debugDraw.field_2C + debugDraw.field_8;
    debugDraw.field_C = debugDraw.field_18;
    debugDraw.field_10 = debugDraw.field_1C;
    debugDraw.field_14 = debugDraw.field_20;
    if (!(global_F8A3E0 & 1)) {
        g_F8A3D0 = 0.0f;
        global_F8A3E0 |= 1;
        g_F8A3D4 = 0.5f;
        g_F8A3E0 = global_F8A3E0;
        g_F8A3D8 = 1.0f;
        g_F8A3DC = 1.0f;
    }
    if (!(global_F8A3E0 & 1)) {
        g_F8A3D0 = 0.0f;
        g_F8A3E0 = global_F8A3E0 | 1;
        g_F8A3D4 = 0.5f;
        g_F8A3D8 = 1.0f;
        g_F8A3DC = 1.0f;
    }
    const s32 value6 = global<s32>(game::exe::var::data::data_F8A3D0);
    const s32 value7 = global<s32>(game::exe::var::data::data_F8A3D4);
    const s32 value8 = global<s32>(game::exe::var::data::data_F8A3D8);
    const s32 value9 = global<s32>(game::exe::var::data::data_F8A3DC);
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value6, value7, value8, value9, value6, value7, value8, value9);
}

// 9AA9E0
void BotTaskDogfight_Stop(BotTaskDogfight* self) {
    auto* child_310 = self->field_310.get();
    if (child_310) callVirtual(child_310, 2);
    const float global_F87574 = g_F87574;
    const float global_F87578 = g_F87578;
    const float global_F8757C = g_F8757C;
    if (self->field_3B0.observer_14) {
        auto* observer_14 = self->field_3B0.observer_14.get();
        auto* object = &self->field_3B0;
        if (observer_14) {
            exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = 0;
        }
    }
    self->field_3A4 = global_F87574;
    self->field_3A8 = global_F87578;
    self->field_3AC = global_F8757C;
    self->field_3C8 = 0;
}

// 9ACD90
void BotStateKamikazeAim_DebugDraw(BotApproachKamikaze* self) {
    auto* singleton = exe::DebugFeatureOwner_GetSingleton(self);
    if (singleton->field_2C != 0) {
        auto* profile = self->profile.get();
        if (!(g_F8A408 & 1)) {
            global<u32>(game::exe::var::data::data_F8A408) |= 1;
            g_F8A3F8 = 1.0f;
            g_F8A3FC = 1.0f;
            g_F8A400 = 1.0f;
            g_F8A404 = 1.0f;
        }
        if (!(g_F8A41C & 1)) {
            global<u32>(game::exe::var::data::data_F8A41C) |= 1;
            g_F8A40C = 1.0f;
            g_F8A410 = 1.0f;
            g_F8A414 = 0.0f;
            g_F8A418 = 1.0f;
        }
        u32 local[3]{};
        exe::DebugDraw_WireSphereMarker(callVirtual<DebugDraw*>(profile, 0, {local}), game::exe::var::data::data_F8A40C, 5.0f, game::exe::var::data::data_F8A3F8, 1);
    }
}

// 9ADDD0
s32 BotTaskDropKamikaze_Slot10() {
    return 4;
}

// 9AE0D0
// to polish: 3 places without a name
Unit* BotTaskDropKamikaze_FlushPendingReleases(BotTaskDropKamikaze* self) {
    auto* unit_3FC = self->unit_3FC.get();
    if (unit_3FC) {
        unit_3FC = callVirtual<Unit*>(advance(unit_3FC, 1836), 14);
        if (u8(addressOf(unit_3FC)) != 0 && self->field_424 > 0) {
            do {
                unit_3FC = exe::Unit_RequestOrdnanceRelease(self->unit_3FC);
                --self->field_424;
            } while (self->field_424 > 0);
        }
    }
    auto* child_310 = self->field_310.get();
    self->field_424 = 0;
    if (!child_310) return unit_3FC;
    return callVirtual<Unit*>(child_310, 2);
}

// 9AE290
void BotTaskDropKamikaze_SetState(BotTaskDropKamikaze* self, Object_20* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9AE990
Object_21* BotTaskDropKamikaze_TargetRecord(BotTaskDropKamikaze* self, Object_21* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9AF070
s32 BotTaskKamikaze_Slot10() {
    return 8;
}

// 9AF230
void BotTaskKamikaze_SetState(BotTaskKamikaze* self, Object_23* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9AF5D0
Object_24* BotTaskKamikaze_TargetRecord(BotTaskKamikaze* self, Object_24* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9AF700
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9AF700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ai::BSP_BotTaskKamikaze_DestructBody, game::exe::fn::shared::fn_9AF700 + 0x8);  // BotTaskKamikaze_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9AF718;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9AF700 + 0x15);  // _free
at9AF718:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9AF920
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9AF920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ai::BSP_BotTaskDropKamikaze_DestructBody, game::exe::fn::shared::fn_9AF920 + 0x8);  // BotTaskDropKamikaze_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9AF938;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9AF920 + 0x15);  // _free
at9AF938:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9B02E0
void BotStateLandLine_Enter(BotApproachLand* self) {
    self->field_18 = 0;
    self->field_1C = 0.0f;
}

// 9B02F0
void BotStateLandLine_Exit(BotApproachLand* self) {
    self->field_18 = 0;
}

// 9B21C0
void BotStateLandPark_Exit(BotApproachLand* self) {
    self->field_18 = 0;
}

// 9B33B0
s32 BotTaskLand_Slot10() {
    return 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskCloseToShipFactory_Create), "lanec_ai", "BotTaskCloseToShipFactory_Create", GAME_STDCALL(BotTaskCloseToShipFactory_Create)},
    {EXE_ROW(fn::ai::BotStateDepthChargeAttackRun_Enter), "lanec_ai", "BotStateDepthChargeAttackRun_Enter", GAME_MEMBER(BotStateDepthChargeAttackRun_Enter)},
    {EXE_ROW(fn::ai::function_9A4860), "lanec_ai", "function_9A4860", GAME_STDCALL(function_9A4860)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_Slot10), "lanec_ai", "BotTaskDepthCharge_Slot10", GAME_STDCALL(BotTaskDepthCharge_Slot10)},
    {EXE_ROW(fn::ai::BSP_BotTask_SetState), "lanec_ai", "BotTask_SetState", GAME_MEMBER(BotTask_SetState)},
    {EXE_ROW(fn::ai::BotTaskDepthCharge_GetAimPoint), "lanec_ai", "BotTaskDepthCharge_GetAimPoint", GAME_MEMBER(BotTaskDepthCharge_GetAimPoint)},
    {EXE_ROW(fn::ai::BotStateDogfightAttackRun_Enter), "lanec_ai", "BotStateDogfightAttackRun_Enter", GAME_MEMBER(BotStateDogfightAttackRun_Enter)},
    {EXE_ROW(fn::ai::VirtualReturnZeroFloat), "lanec_ai", "VirtualReturnZeroFloat", GAME_STDCALL(VirtualReturnZeroFloat)},
    {EXE_ROW(fn::ai::BotTaskDogfight_Slot10), "lanec_ai", "BotTaskDogfight_Slot10", GAME_STDCALL(BotTaskDogfight_Slot10)},
    {EXE_ROW(fn::ai::BotTaskDogfight_DebugDraw), "lanec_ai", "BotTaskDogfight_DebugDraw", GAME_MEMBER(BotTaskDogfight_DebugDraw)},
    {EXE_ROW(fn::ai::BotTaskDogfight_Stop), "lanec_ai", "BotTaskDogfight_Stop", GAME_MEMBER(BotTaskDogfight_Stop)},
    {EXE_ROW(fn::ai::BotStateKamikazeAim_DebugDraw), "lanec_ai", "BotStateKamikazeAim_DebugDraw", GAME_MEMBER(BotStateKamikazeAim_DebugDraw)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_Slot10), "lanec_ai", "BotTaskDropKamikaze_Slot10", GAME_STDCALL(BotTaskDropKamikaze_Slot10)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_FlushPendingReleases), "lanec_ai", "BotTaskDropKamikaze_FlushPendingReleases", GAME_MEMBER(BotTaskDropKamikaze_FlushPendingReleases)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_SetState), "lanec_ai", "BotTaskDropKamikaze_SetState", GAME_MEMBER(BotTaskDropKamikaze_SetState)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_TargetRecord), "lanec_ai", "BotTaskDropKamikaze_TargetRecord", GAME_MEMBER(BotTaskDropKamikaze_TargetRecord)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_Slot10), "lanec_ai", "BotTaskKamikaze_Slot10", GAME_STDCALL(BotTaskKamikaze_Slot10)},
    {EXE_ROW(fn::ai::BSP_BotTaskKamikaze_SetState), "lanec_ai", "BotTaskKamikaze_SetState", GAME_MEMBER(BotTaskKamikaze_SetState)},
    {EXE_ROW(fn::ai::BotTaskKamikaze_TargetRecord), "lanec_ai", "BotTaskKamikaze_TargetRecord", GAME_MEMBER(BotTaskKamikaze_TargetRecord)},
    {s32(game::exe::fn::shared::fn_9AF700), "lanec_ai", "sub_9AF700", enter_9AF700},
    {s32(game::exe::fn::shared::fn_9AF920), "lanec_ai", "sub_9AF920", enter_9AF920},
    {EXE_ROW(fn::ai::BotStateLandLine_Enter), "lanec_ai", "BotStateLandLine_Enter", GAME_MEMBER(BotStateLandLine_Enter)},
    {EXE_ROW(fn::ai::BotStateLandLine_Exit), "lanec_ai", "BotStateLandLine_Exit", GAME_MEMBER(BotStateLandLine_Exit)},
    {EXE_ROW(fn::ai::BotStateLandPark_Exit), "lanec_ai", "BotStateLandPark_Exit", GAME_MEMBER(BotStateLandPark_Exit)},
    {EXE_ROW(fn::ai::BotTaskLand_Slot10), "lanec_ai", "BotTaskLand_Slot10", GAME_STDCALL(BotTaskLand_Slot10)},
};
extern "C" const x32::Fn k3a_009A56C0 = GAME_MEMBER(BotTask_SetState); extern "C" void k3_009A56C0(x32::Cpu& c) { k3a_009A56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AE290 = GAME_MEMBER(BotTaskDropKamikaze_SetState); extern "C" void k3_009AE290(x32::Cpu& c) { k3a_009AE290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AF230 = GAME_MEMBER(BotTaskKamikaze_SetState); extern "C" void k3_009AF230(x32::Cpu& c) { k3a_009AF230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
