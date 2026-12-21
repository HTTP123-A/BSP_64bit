// xai9be150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/planes/squadron_record.h"
#include "xai9be150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9be150e {
namespace {
// 9BE150
BotFollowParameters* BotFollowParameters_Copy(BotFollowParameters* self, Object_2* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_48 = object->field_48;
    self->field_4C = object->field_4C;
    self->field_50 = object->field_50;
    self->field_54 = object->field_54;
    self->field_58 = object->field_58;
    self->field_5C = object->field_5C;
    self->field_60 = object->field_60;
    self->field_64 = object->field_64;
    self->field_68 = object->field_68;
    self->field_69 = object->field_69;
    self->field_6C = object->field_6C;
    self->field_70 = object->field_70;
    self->field_74 = object->field_74;
    self->field_78 = object->field_78;
    self->field_7C = object->field_7C;
    self->field_80 = object->field_80;
    self->field_84 = object->field_84;
    self->field_88 = object->field_88;
    self->field_8C = object->field_8C;
    self->field_90 = object->field_90;
    self->field_94 = object->field_94;
    self->field_98 = object->field_98;
    self->field_9C = object->field_9C;
    self->field_A0 = object->field_A0;
    return self;
}

// 9BE2B0
void BotApproachMoveTo_Destruct(BotApproachMoveTo* self) {
    self->field_0 = kTable_BotApproachMoveTo;
    exe::TargetObserver_Destruct(&self->field_30);
}

// 9BE3E0
float BotStateFollow_WaitValue(BotStateFollow* self) {
    if (self->field_85 == 0) {
        auto* planeSquadron_4 = self->planeSquadron_4.get();
        auto* dropKamikaze = planeSquadron_4->dropKamikaze.get();
        if (dropKamikaze && planeSquadron_4->issue && self->field_18.target) {
            const s32 worldValid = dropKamikaze->worldValid;
            Vector3 vector3{};
            vector3.field_0 = self->field_30;
            vector3.field_4 = self->field_34;
            vector3.field_8 = self->field_38;
            if (worldValid == 0) exe::EntityPose_RefreshWorld(dropKamikaze, planeSquadron_4);
            auto* target = as<EntityPose>(self->field_18.target.get());
            vector3.field_C = dropKamikaze->field_FC.field_0 - vector3.field_0;
            vector3.field_10 = dropKamikaze->field_FC.field_4 - vector3.field_4;
            vector3.field_14 = dropKamikaze->field_FC.field_8 - vector3.field_8;
            vector3.field_0 = vector3.field_C;
            vector3.field_4 = vector3.field_10;
            vector3.field_8 = vector3.field_14;
            Math math{};
            math.field_0 = callVirtualFloat(target, 20);
            const s32 value_0 = bitsOf(math.field_0);
            math.field_0 = exe::Math_SubtractWrappedAngle(exe::Vector3_CompassHeading(&vector3), value_0);
            const float x = !(math.field_0 > 0.0f) ? -0.0f - math.field_0 : math.field_0;
            auto* botFollowParameters_6C = self->botFollowParameters_6C.get();
            math.field_0 = x;
            math.field_0 = exe::Math_InterpolateClamped(botFollowParameters_6C->field_2C, 0, botFollowParameters_6C->field_30, 1.0f, math.field_0);
            if (!(1.0f > math.field_0)) return math.field_0;
            auto* botFollowParameters_6C2 = self->botFollowParameters_6C.get();
            vector3.field_4 = 0.0f;
            const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
            const float interpolateClamped = exe::Math_InterpolateClamped(botFollowParameters_6C2->field_18, 1.0f, botFollowParameters_6C2->field_34, 0, lengthFloatThreshold);
            math.field_0 = interpolateClamped + math.field_0;
            float local{};
            local = 1.0f;
            math.field_0 = exe::Math_MinFloatByRef(&math, &local);
            return math.field_0;
        }
    }
    return 1.0f;
}

// 9BE590
void BotStateFollow_DebugDraw(BotApproachDepthCharge* self) {
    Object_17 local2{};
    if (self->field_85 == 0) {
        if (!(g_F8A57C & 1)) {
            global<u32>(game::exe::var::data::data_F8A57C) |= 1;
            g_F8A56C = float(0.0);
            g_F8A570 = float(1.0);
            g_F8A574 = float(0.0);
            g_F8A578 = float(1.0);
        }
        if (!(g_F8A554 & 1)) {
            global<u32>(game::exe::var::data::data_F8A554) |= 1;
            g_F8A544 = float(1.0);
            g_F8A548 = float(1.0);
            g_F8A54C = float(1.0);
            g_F8A550 = float(1.0);
        }
        auto* dropBalance2c = self->dropBalance2c.get();
        auto* dropKamikaze = dropBalance2c->dropKamikaze.get();
        if (dropKamikaze->worldValid == 0) exe::EntityPose_RefreshWorld(dropKamikaze, dropBalance2c);
        const s32 value = global<s32>(game::exe::var::data::data_F8A54C);
        const s32 value2 = global<s32>(game::exe::var::data::data_F8A550);
        auto* debugDraw2 = &self->field_60;
        auto* debugDraw3 = &dropKamikaze->field_FC;
        exe::DebugDraw_LineRgbaFloats(debugDraw3, debugDraw2, global<s32>(game::exe::var::data::data_F8A544), global<s32>(game::exe::var::data::data_F8A548), value, value2, global<s32>(game::exe::var::data::data_F8A56C), global<s32>(game::exe::var::data::data_F8A570), global<s32>(game::exe::var::data::data_F8A574), global<s32>(game::exe::var::data::data_F8A578));
        if (at<float>(self, 92) > 0.0) {
            if (!(g_F8A57C & 1)) {
                global<u32>(game::exe::var::data::data_F8A57C) |= 1;
                g_F8A56C = float(0.0);
                g_F8A570 = float(1.0);
                g_F8A574 = float(0.0);
                g_F8A578 = float(1.0);
            }
            const double value3 = at<float>(self, 92);
            local2.field_4 = bitsOf(float(value3));
            exe::DebugDraw_Circle64(&self->stickHalf58.field_20, game::exe::var::data::data_F8A56C, local2.field_4);
        }
    }
    at<double>(&local2, 0) = self->field_94;
    Object_16 local{};
    at<double>(&local, 0) = self->field_90;
    exe::DiagnosticPrintf(g_E188A8, 2e+01f, 6e+02f, kText_follow_2f_2f, local.field_0, local.field_4, local2.field_0, local2.field_4);
    const u32 global_F8A568 = g_F8A568;
    if (!(global_F8A568 & 1)) {
        const u32 value4 = global_F8A568 | 1;
        g_F8A568 = value4;
        g_F8A558 = float(1.0);
        g_F8A55C = float(0.0);
        g_F8A560 = float(0.0);
        g_F8A564 = float(1.0);
        if (!(value4 & 1)) {
            g_F8A568 = value4 | 1;
            g_F8A558 = float(1.0);
            g_F8A55C = float(0.0);
            g_F8A560 = float(0.0);
            g_F8A564 = float(1.0);
        }
    }
    auto* debugDraw4 = as<DebugDraw>(&self->stickHalf58.field_14);
    local.field_4 = bitsOf(float(3.0));
    auto* wireSphereMarker = exe::DebugDraw_WireSphereMarker(debugDraw4, game::exe::var::data::data_F8A558, local.field_4, game::exe::var::data::data_F8A558, 1);
    if (!(global<u8>(game::exe::var::data::data_F8A568) & 1)) {
        g_F8A568 |= 1;
        g_F8A558 = float(1.0);
        g_F8A55C = float(0.0);
        g_F8A560 = float(0.0);
        g_F8A564 = float(1.0);
    }
    if (!(g_F8A554 & 1)) {
        global<u32>(game::exe::var::data::data_F8A554) |= 1;
        g_F8A544 = float(1.0);
        g_F8A548 = float(1.0);
        g_F8A54C = float(1.0);
        g_F8A550 = float(1.0);
    }
    auto* dropKamikaze2 = self->dropBalance2c->dropKamikaze.get();
    if (dropKamikaze2->worldValid == 0) exe::EntityPose_RefreshWorld(dropKamikaze2, wireSphereMarker);
    const s32 value5 = global<s32>(game::exe::var::data::data_F8A54C);
    const s32 value6 = global<s32>(game::exe::var::data::data_F8A550);
    auto* debugDraw5 = &dropKamikaze2->field_FC;
    exe::DebugDraw_LineRgbaFloats(debugDraw5, debugDraw4, global<s32>(game::exe::var::data::data_F8A544), global<s32>(game::exe::var::data::data_F8A548), value5, value6, global<s32>(game::exe::var::data::data_F8A558), global<s32>(game::exe::var::data::data_F8A55C), global<s32>(game::exe::var::data::data_F8A560), global<s32>(game::exe::var::data::data_F8A564));
    const u32 value7 = global<u32>(game::exe::var::data::data_F8A57C);
    if (!(value7 & 1)) {
        const u32 value8 = value7 | 1;
        global<u32>(game::exe::var::data::data_F8A57C) = value8;
        g_F8A56C = float(0.0);
        g_F8A570 = float(1.0);
        g_F8A574 = float(0.0);
        g_F8A578 = float(1.0);
        if (!(value8 & 1)) {
            global<u32>(game::exe::var::data::data_F8A57C) = value8 | 1;
            g_F8A56C = float(0.0);
            g_F8A570 = float(1.0);
            g_F8A574 = float(0.0);
            g_F8A578 = float(1.0);
        }
    }
    auto* debugDraw6 = &self->stickHalf58;
    local.field_4 = bitsOf(float(5.0));
    exe::DebugDraw_WireSphereMarker(debugDraw6, game::exe::var::data::data_F8A56C, local.field_4, game::exe::var::data::data_F8A56C, 1);
    auto* issue = self->dropBalance2c->issue.get();
    if (!issue || !issue->carrier) return;
    auto* carrier = issue->carrier.get();
    if (carrier->worldValid == 0) exe::EntityPose_RefreshWorld(carrier, issue);
    auto* object = &carrier->world;
    DebugDraw debugDraw{};
    debugDraw.field_0 = carrier->world.field_20;
    debugDraw.field_4 = object->field_24;
    debugDraw.field_8 = object->field_28;
    debugDraw.field_4 = float(0.0);
    auto* normalize = exe::Vector3f_Normalize(&debugDraw.field_18, &debugDraw);
    debugDraw.field_0 = normalize->x;
    debugDraw.field_4 = normalize->y;
    const u32 value9 = global<u32>(game::exe::var::data::data_F8A57C);
    debugDraw.field_8 = normalize->z;
    debugDraw.field_C = float(debugDraw.field_0 * 100.0);
    debugDraw.field_10 = float(debugDraw.field_4 * 100.0);
    debugDraw.field_14 = float(100.0 * debugDraw.field_8);
    debugDraw.field_18.field_0 = float(double(debugDraw6->field_0) + debugDraw.field_C);
    debugDraw.field_1C = float(double(debugDraw6->field_4) + debugDraw.field_10);
    debugDraw.field_20 = float(double(debugDraw6->field_8) + debugDraw.field_14);
    debugDraw.field_0 = debugDraw.field_18.field_0;
    debugDraw.field_4 = debugDraw.field_1C;
    debugDraw.field_8 = debugDraw.field_20;
    if (!(value9 & 1)) {
        const u32 value10 = value9 | 1;
        global<u32>(game::exe::var::data::data_F8A57C) = value10;
        g_F8A56C = float(0.0);
        g_F8A570 = float(1.0);
        g_F8A574 = float(0.0);
        g_F8A578 = float(1.0);
        if (!(value10 & 1)) {
            global<u32>(game::exe::var::data::data_F8A57C) = value10 | 1;
            g_F8A56C = float(0.0);
            g_F8A570 = float(1.0);
            g_F8A574 = float(0.0);
            g_F8A578 = float(1.0);
        }
    }
    const s32 value11 = global<s32>(game::exe::var::data::data_F8A56C);
    const s32 value12 = global<s32>(game::exe::var::data::data_F8A570);
    const s32 value13 = global<s32>(game::exe::var::data::data_F8A574);
    const s32 value14 = global<s32>(game::exe::var::data::data_F8A578);
    exe::DebugDraw_LineRgbaFloats(debugDraw6, &debugDraw, value11, value12, value13, value14, value11, value12, value13, value14);
}

// 9BEAA0
void BotApproach_SaveAltitudeLeg(BotApproach* self, s32 arg1, s32 arg2, Object_19* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(&archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_target, 4, self->field_2C});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_minAlt, 2, self->field_30});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_diffAlt, 2, self->field_34});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_refDist, 2, self->field_38});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 9BEBA0
void BotApproach_RefreshTarget(BotApproach* self) {
    auto* planeSquadron_C = self->planeSquadron_C.get();
    if (planeSquadron_C->field_3AD == 0) self->field_2C = 0.0f;
    auto* entityPose_44 = self->entityPose_44.get();
    if (entityPose_44) {
        if (entityPose_44->worldValid == 0) planeSquadron_C = exe::EntityPose_RefreshWorld(entityPose_44, planeSquadron_C);
        self->field_48.x = entityPose_44->field_FC.field_0;
        self->field_48.y = entityPose_44->field_FC.field_4;
        self->field_48.z = entityPose_44->field_FC.field_8;
    }
    auto* entityPose_4 = self->entityPose_4.get();
    self->field_48.y = self->planeSquadron_C->field_394 - self->field_2C;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, planeSquadron_C);
    auto* p = &self->field_48;
    const float x = p->z - entityPose_4->field_FC.field_8;
    const float x2 = self->field_48.x - entityPose_4->field_FC.field_0;
    const float x3 = x * x + x2 * x2;
    const float x4 = !(x3 > 1e-10) ? 0.0f : std::sqrt(x3);
    self->field_64 = x4;
    exe::BotApproach_RefreshPathLeg(self, x4, p);
    const float x_28 = self->field_28;
    if (x_28 > 0.0f) {
        auto* entityPose_42 = self->entityPose_4.get();
        self->field_48.y = exe::BotPathLegManager_Altitude(exe::BotPathLegManager_Get(0), entityPose_42, p, x_28);
    }
}

// 9BED80
void BotStateFollow_Enter_Provisional(BotStateFollow* self) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotFollowParameters_Copy(self->botFollowParameters_6C, advance(singleton, 896));
    self->field_94 = 0.0f;
    self->field_90 = 0.0f;
    self->field_88 = self->botFollowParameters_6C->field_8;
    self->field_84 = 0;
    self->field_8C = 1.0f;
    auto* issue = self->planeSquadron_4->issue.get();
    if (issue) {
        issue->field_3E4 = 1;
        game::planes::recordOf(as<game::planes::Squadron>(issue)).roster.setWord(5, 1);   // the formation lives in the owner: the next export keeps it
        exe::PlaneSquadron_AssignFormationIndices(issue);
        auto* carrier = self->planeSquadron_4->issue->carrier.get();
        auto* target = as<EntityPose>(self->field_18.target.get());
        auto* targetObserver = &self->field_18;
        if (target != carrier) {
            if (target) exe::Observer_UnregisterPair(target, targetObserver);
            targetObserver->target.address = addressOf(carrier);
            if (carrier) exe::Observer_RegisterPair(carrier, targetObserver);
        }
    }
    self->field_85 = 0;
}

// 9C1C30
BotApproachMoveTo* BotApproachMoveTo_Construct(BotApproachMoveTo* self, Unit* unit2, Object_23* object) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, unit2, singleton->field_37C);
    self->field_0 = kTable_BotApproachMoveTo;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    self->field_2C = exe::Random_UniformFloatRange(1, 0, singleton2->field_540);
    const s32 result = callVirtual<s32>(object, 0);
    auto* targetObserver = &self->field_30;
    exe::InterfaceRequest_Construct(targetObserver, result);
    targetObserver->vtable = kTable_FrontEndManager;
    self->field_48 = object->field_4;
    self->field_4C = object->field_8;
    self->field_50 = object->field_C;
    self->field_54.field_0 = 0.5f;
    self->field_54.field_4 = -exe::Random_UniformFloatRange(1, 0, 0.5f);
    self->field_60 = 0.0f;
    self->field_5C = 0;
    self->field_68 = 5e+01f;
    if (unit2) {
        const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit2);
        if (isSquadronFlightLeader) {
            if (unit2->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit2, isSquadronFlightLeader);
            Vector2f vector2f{};
            vector2f.field_8 = unit2->worldPosition - self->field_48;
            vector2f.field_10 = unit2->field_104 - self->field_50;
            vector2f.field_0 = vector2f.field_8;
            vector2f.field_4 = vector2f.field_10;
            const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
            auto* planeClass_8 = self->planeClass_8.get();
            float x_268 = planeClass_8->field_268;
            if (x_268 > lengthWithCutoff) x_268 = lengthWithCutoff;
            self->field_60 = x_268 / planeClass_8->cruiseSpeed;
        }
    }
    exe::BotApproach_RefreshTarget(self);
    return self;
}

// 9C23B0
// to polish: 2 places without a name
float BotApproachMoveTo_TargetSpeed(BotApproachMoveTo* self) {
    auto* target = self->field_30.target.get();
    const double value_3A0 = self->field_C->field_3A0;
    if (target) {
        auto* planeClass_8 = self->planeClass_8.get();
        if (planeClass_8) {
            struct { Object_29 part; u8 rest[4]; } local_{};
            Object_29& local = local_.part;
            local.field_0 = float(double(planeClass_8->field_268) + self->field_68);
            const double result = callVirtualFloat(target, 14);
            if (local.field_0 > self->field_64) {
                auto* planeClass_82 = self->planeClass_8.get();
                at<double>(&local, 0) = result;
                const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_82);
                if (at<double>(&local, 0) > levelFlightSpeed) return float(result);
            }
        }
    }
    return float(value_3A0);
}

// 9C2430
void BotStateMoveToTask_Tick(BotTaskMoveTo* self, u32) {
    auto* pilotBot = &self->field_4;
    self->field_4.planeSquadron_0->pilotCommand_18->field_26C = 1;
    Object_33 local{};
    callVirtual(pilotBot->planeSquadron_0.get(), 0, {&local});
    auto* planeSquadron_0 = pilotBot->planeSquadron_0.get();
    auto* dropKamikaze = planeSquadron_0->dropKamikaze.get();
    if (dropKamikaze->worldValid == 0) exe::EntityPose_RefreshWorld(dropKamikaze, planeSquadron_0);
    local.field_C = local.field_0 - dropKamikaze->field_FC.field_0;
    local.field_14 = local.field_8 - dropKamikaze->field_FC.field_8;
    const float x_14 = local.field_14;
    const float x_C = local.field_C;
    const float x = x_14 * x_14 + x_C * x_C;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    auto* planeSquadron_02 = pilotBot->planeSquadron_0.get();
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeSquadron_02->isSquadron);
    const float blendDesiredSpeed = exe::BotState_BlendDesiredSpeed(self, exe::BotApproachMoveTo_TargetSpeed(planeSquadron_02), levelFlightSpeed, x2);
    auto* pilotCommand_18 = pilotBot->planeSquadron_0->pilotCommand_18.get();
    pilotCommand_18->field_2B4 = blendDesiredSpeed;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2D8 = 1;
    auto* planeSquadron_03 = pilotBot->planeSquadron_0.get();
    if (planeSquadron_03->dropKamikaze->field_C25 != 0) {
        auto* pilotCommand_182 = planeSquadron_03->pilotCommand_18.get();
        pilotCommand_182->field_2BC = 0.0f;
        pilotCommand_182->field_2D0 = 2;
        auto* pilotCommand_183 = pilotBot->planeSquadron_0->pilotCommand_18.get();
        pilotCommand_183->field_2C4 = 0.0f;
        pilotCommand_183->field_2CC = 1;
        return;
    }
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, local.field_4, 1.0f);
    exe::PilotBot_CommandHeadingToPoint(pilotBot, &local);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* planeSquadron_04 = pilotBot->planeSquadron_0.get();
    auto* bot_1C = planeSquadron_04->bot_1C.get();
    auto* pilotCommand_184 = planeSquadron_04->pilotCommand_18.get();
    bot_1C->field_40 = singleton->field_670;
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_184);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_184), pitchTargetOrLive);
}

// 9C25D0
BotStateMoveToCircle* BotStateMoveToCircle_Construct(BotStateMoveToCircle* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateMoveToCircle;
    s32 value{};
    if (exe::Random_UniformFloatRange(1, 0, 1.0f) >= 0.5f) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_18 = u8(value);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotFollowParameters_Copy), "auto_ai", "BotFollowParameters_Copy", GAME_MEMBER(BotFollowParameters_Copy)},
    {EXE_ROW(fn::ai::BotApproachMoveTo_Destruct), "auto_ai", "BotApproachMoveTo_Destruct", GAME_MEMBER(BotApproachMoveTo_Destruct)},
    {EXE_ROW(fn::shot::flightWait), "auto_ai", "BotStateFollow_WaitValue", GAME_MEMBER(BotStateFollow_WaitValue)},
    {EXE_ROW(fn::ai::BotStateFollow_DebugDraw), "auto_ai", "BotStateFollow_DebugDraw", GAME_MEMBER(BotStateFollow_DebugDraw)},
    {EXE_ROW(fn::other::BSP_BotApproach_SaveAltitudeLeg), "auto_ai", "BotApproach_SaveAltitudeLeg", GAME_MEMBER(BotApproach_SaveAltitudeLeg)},
    {EXE_ROW(fn::ai::BSP_BotApproach_RefreshTarget), "auto_ai", "BotApproach_RefreshTarget", GAME_MEMBER(BotApproach_RefreshTarget)},
    {EXE_ROW(fn::other::BSP_BotStateFollow_Enter_Provisional), "auto_ai", "BotStateFollow_Enter_Provisional", GAME_MEMBER(BotStateFollow_Enter_Provisional)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveTo_Construct), "auto_ai", "BotApproachMoveTo_Construct", GAME_MEMBER(BotApproachMoveTo_Construct)},
    {EXE_ROW(fn::ai::BSP_BotApproachMoveTo_TargetSpeed), "auto_ai", "BotApproachMoveTo_TargetSpeed", GAME_MEMBER(BotApproachMoveTo_TargetSpeed)},
    {EXE_ROW(fn::ai::BotStateMoveToTask_Tick), "auto_ai", "BotStateMoveToTask_Tick", GAME_MEMBER(BotStateMoveToTask_Tick)},
    {EXE_ROW(fn::other::BSP_BotStateMoveToCircle_Construct), "auto_ai", "BotStateMoveToCircle_Construct", GAME_MEMBER(BotStateMoveToCircle_Construct)},
};
extern "C" const x32::Fn k3a_009BE150 = GAME_MEMBER(BotFollowParameters_Copy); extern "C" void k3_009BE150(x32::Cpu& c) { k3a_009BE150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C1C30 = GAME_MEMBER(BotApproachMoveTo_Construct); extern "C" void k3_009C1C30(x32::Cpu& c) { k3a_009C1C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BE3E0 = GAME_MEMBER(BotStateFollow_WaitValue); extern "C" void k3_009BE3E0(x32::Cpu& c) { k3a_009BE3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BEAA0 = GAME_MEMBER(BotApproach_SaveAltitudeLeg); extern "C" void k3_009BEAA0(x32::Cpu& c) { k3a_009BEAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BEBA0 = GAME_MEMBER(BotApproach_RefreshTarget); extern "C" void k3_009BEBA0(x32::Cpu& c) { k3a_009BEBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BED80 = GAME_MEMBER(BotStateFollow_Enter_Provisional); extern "C" void k3_009BED80(x32::Cpu& c) { k3a_009BED80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C23B0 = GAME_MEMBER(BotApproachMoveTo_TargetSpeed); extern "C" void k3_009C23B0(x32::Cpu& c) { k3a_009C23B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C25D0 = GAME_MEMBER(BotStateMoveToCircle_Construct); extern "C" void k3_009C25D0(x32::Cpu& c) { k3a_009C25D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
