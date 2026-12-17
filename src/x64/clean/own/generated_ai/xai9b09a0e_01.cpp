// xai9b09a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b09a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b09a0e {
namespace {
// 9B09A0
void BotStateLandAbort_Exit(BotApproachLand* self) {
    auto* botApproachLand_0 = self->field_4.botApproachLand_0.get();
    if (botApproachLand_0->airOpsBlock_2C) {
        exe::AirOpsBlock_ReleaseLandingRecord(botApproachLand_0->airOpsBlock_2C, botApproachLand_0->field_4.botApproachLand_0);
    }
}

// 9B09C0
// to polish: block left with break, long
void BotStateLandAbort_Tick(BotApproachLand* self, u32) {
    auto* child_18 = self->field_4.botApproachLand_0->field_18.get();
    child_18->field_2C4 = 0.0f;
    auto* pilotBot = &self->field_4;
    child_18->field_2CC = 1;
    auto* child_182 = pilotBot->botApproachLand_0->field_18.get();
    child_182->field_278 = 1.0f;
    child_182->field_27C = 1;
    child_182->field_2A8 = 0.0f;
    child_182->field_2AC = 1;
    child_182->field_2D8 = 0;
    auto* botApproachLand_0 = pilotBot->botApproachLand_0.get();
    Object_7 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 1.0f;
    local2.field_8 = 0.0f;
    exe::Plane_ArmDirectionHoldHeadingScaled(botApproachLand_0->field_4.botApproachLand_0, &local2, 0);
    auto* botApproachLand_02 = pilotBot->botApproachLand_0.get();
    self->field_20 = 0;
    auto* botApproachLand_03 = as<Plane>(botApproachLand_02->field_4.botApproachLand_0.get());
    const s32 result = call<s32>(u32(botApproachLand_03->wheels->field_38), &botApproachLand_03->wheels);
    Math math{};
    if (u8(result) == 0) {
        auto* botApproachLand_04 = pilotBot->botApproachLand_0.get();
        self->field_21 = 1;
        auto* child_183 = botApproachLand_04->field_18.get();
        const float x = botApproachLand_04->planeClass_8->field_1EC * 0.5f;
        child_183->field_2D0 = 1;
        child_183->field_2BC = x;
        const float result2 = callVirtualFloat(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get(), 20);
        math.field_0 = pilotBot->botApproachLand_0->airOpsHolder_34->field_88;
        float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(result2, math.field_0);
        math.field_0 = subtractWrappedAngle;
        math.field_0 = floatOf(bitsOf(math.field_0) & 0x7FFFFFFFu);
        if (math.field_0 > 1.5707964f) {
            subtractWrappedAngle = !(subtractWrappedAngle > 0.0f) ? subtractWrappedAngle + 3.1415927f : subtractWrappedAngle - 3.1415927f;
        }
        auto* botApproachLand_05 = pilotBot->botApproachLand_0.get();
        math.field_0 = botApproachLand_05->planeClass_8->yawRate;
        auto* child_184 = botApproachLand_05->field_18.get();
        const float x_0 = math.field_0;
        math.field_0 = x_0 * 0.5f;
        const u32 value_0 = bitsOf(math.field_0);
        math.field_0 = 0.5f * -x_0;
        const float interpolateClamped = exe::Math_InterpolateClamped(math.field_0, -0x40733333, value_0, s32(floatBits(1.1f)), subtractWrappedAngle);
        child_184->field_288 = 1;
        child_184->field_284 = interpolateClamped;
        child_184->field_2D4 = 0;
        return;
    }
    auto* botApproachLand_06 = as<Plane>(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get());
    if (botApproachLand_06->poseIsFresh == 0) exe::EntityPose_RefreshWorld(botApproachLand_06, result);
    Math math2{};
    Object_7 local{};
    do {
        exe::AirOpsHolder_LocalLessT(pilotBot->botApproachLand_0->airOpsHolder_34, &local, &botApproachLand_06->worldPosition);
        if (!(5.0f > local.field_4)) {
            if (!(25.0f > local.field_4)) {
                float result3{};
                do {
                    result3 = callVirtualFloat(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get(), 20);
                    math.field_0 = pilotBot->botApproachLand_0->airOpsHolder_34->field_88;
                    math.field_0 = exe::Math_SubtractWrappedAngle(result3, math.field_0);
                    if (local.field_4 > 4e+01f) {
                        float x_02 = math.field_0;
                        if (!(x_02 > 0.0f)) x_02 = -0.0f - x_02;
                        if (!(x_02 > 1.5707964f)) {
                            const float x_8 = local.field_8;
                            if (!(x_8 > 1e+01f) && !(-1.2e+03f > x_8)) break;
                        }
                        self->field_20 = 1;
                    }
                } while (false);
                const s32 headingToDirectionXZ = exe::Math_HeadingToDirectionXZ(&math2, result3);
                auto* botApproachLand_07 = as<Plane>(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get());
                const s32 poseIsFresh = botApproachLand_07->poseIsFresh;
                local2.field_0 = math2.field_0 * 1e+02f;
                local2.field_4 = math2.field_4 * 1e+02f;
                local2.field_8 = 1e+02f * math2.field_8;
                if (poseIsFresh == 0) exe::EntityPose_RefreshWorld(botApproachLand_07, headingToDirectionXZ);
                auto* botApproachLand_08 = pilotBot->botApproachLand_0.get();
                local.field_C = botApproachLand_07->worldPosition.field_0 + local2.field_0;
                local.field_10 = botApproachLand_07->worldPosition.field_4 + local2.field_4;
                local.field_14 = botApproachLand_07->worldPosition.field_8 + local2.field_8;
                math2.field_0 = local.field_C;
                math2.field_4 = local.field_10;
                math2.field_8 = local.field_14;
                auto* localLessT = exe::AirOpsHolder_LocalLessT(botApproachLand_08->airOpsHolder_34, &local2, &math2);
                const float x2 = localLessT->x;
                math2.field_0 = x2;
                math2.field_4 = localLessT->y;
                math2.field_8 = localLessT->z;
                float x3{};
                Object_8* child_185{};
                if (x2 >= 0.0f) {
                    x3 = result3 + 0.5f;
                    child_185 = pilotBot->botApproachLand_0->field_18.get();
                }
                else {
                    x3 = result3 - 0.5f;
                    child_185 = pilotBot->botApproachLand_0->field_18.get();
                }
                child_185->field_2CC = 2;
                child_185->field_2C0 = x3;
                exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->botApproachLand_0->field_3C, 1.0f);
                return;
            }
            const float result4 = callVirtualFloat(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get(), 20);
            const float x_88 = pilotBot->botApproachLand_0->airOpsHolder_34->field_88;
            math.field_0 = exe::Math_SubtractWrappedAngle(result4, x_88);
            Object_8* child_186{};
            if (2e+02f > local.field_8) {
                float x_03 = local.field_0;
                if (!(x_03 > 0.0f)) x_03 = -0.0f - x_03;
                auto* botApproachLand_09 = pilotBot->botApproachLand_0.get();
                if (botApproachLand_09->airOpsHolder_34->field_B0 > x_03 && 0.5235988f > exe::Math_AbsFloatByRef_Provisional(&math)) {
                    child_186 = botApproachLand_09->field_18.get();
                    child_186->field_2C0 = x_88;
                    child_186->field_2CC = 2;
                    break;
                }
            }
            const s32 headingToDirectionXZ2 = exe::Math_HeadingToDirectionXZ(&math2, result4);
            auto* botApproachLand_010 = as<Plane>(pilotBot->botApproachLand_0->field_4.botApproachLand_0.get());
            const s32 poseIsFresh2 = botApproachLand_010->poseIsFresh;
            local.field_C = math2.field_0 * 1e+02f;
            local.field_10 = math2.field_4 * 1e+02f;
            local.field_14 = 1e+02f * math2.field_8;
            if (poseIsFresh2 == 0) exe::EntityPose_RefreshWorld(botApproachLand_010, headingToDirectionXZ2);
            auto* botApproachLand_011 = pilotBot->botApproachLand_0.get();
            local2.field_0 = local.field_C + botApproachLand_010->worldPosition.field_0;
            local2.field_4 = botApproachLand_010->worldPosition.field_4 + local.field_10;
            local2.field_8 = botApproachLand_010->worldPosition.field_8 + local.field_14;
            math2.field_0 = local2.field_0;
            math2.field_4 = local2.field_4;
            math2.field_8 = local2.field_8;
            auto* localLessT2 = exe::AirOpsHolder_LocalLessT(botApproachLand_011->airOpsHolder_34, &local2, &math2);
            const float x4 = localLessT2->x;
            math2.field_0 = x4;
            math2.field_4 = localLessT2->y;
            math2.field_8 = localLessT2->z;
            float x5{};
            if (x4 >= 0.0f) {
                x5 = result4 + 0.5f;
                child_186 = pilotBot->botApproachLand_0->field_18.get();
            }
            else {
                x5 = result4 - 0.5f;
                child_186 = pilotBot->botApproachLand_0->field_18.get();
            }
            child_186->field_2C0 = x5;
            child_186->field_2CC = 2;
        }
    } while (false);
    auto* botApproachLand_012 = pilotBot->botApproachLand_0.get();
    auto* planeClass_8 = botApproachLand_012->planeClass_8.get();
    auto* child_187 = botApproachLand_012->field_18.get();
    const float forwardSpeed = exe::PlaneFlight_ForwardSpeed(advance(botApproachLand_012->field_4.botApproachLand_0.get(), 2736));
    const s32 value_1EC = bitsOf(planeClass_8->field_1EC);
    const u32 cruiseSpeed = planeClass_8->cruiseSpeed;
    child_187->field_2BC = exe::Math_InterpolateClamped(exe::PlaneClass_LevelFlightSpeed(planeClass_8), s32(floatBits(0.05235988f)), cruiseSpeed, value_1EC, forwardSpeed);
    child_187->field_2D0 = 1;
}

// 9B1300
float BotApproachLand_MinSpeed(BotApproachLand* self) {
    struct { Vector3 part; u8 rest[8]; } vector3_{};
    Vector3& vector3 = vector3_.part;
    float x{};
    if (!self->field_30) {
        x = 0.0f;
    }
    else {
        callVirtual(self->field_4.botApproachLand_0.get(), 13, {&vector3});
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        auto* child_30 = self->field_30.get();
        vector3.field_0 /= lengthFloatThreshold;
        vector3.field_4 /= lengthFloatThreshold;
        vector3.field_8 /= lengthFloatThreshold;
        auto* result = callVirtual<Vec3*>(child_30, 13, {&vector3.field_C});
        x = result->y * vector3.field_4 + result->x * vector3.field_0 + result->z * vector3.field_8;
    }
    const float x2 = exe::PlaneClass_LevelFlightSpeed(self->field_4.botApproachLand_0->planeClass_538) + x;
    const float minControlSpeed = exe::PlaneClass_MinControlSpeed(self->field_4.botApproachLand_0->planeClass_538);
    if (!(minControlSpeed > x2)) return x2;
    return minControlSpeed;
}

// 9B13E0
void BotStateLandBegin_Enter(BotApproachLand* self) {
    part<u8>(self->field_18, 0) = 0;
    self->field_1C = 0.0f;
    exe::BotApproachLand_Geometry(self->field_4.botApproachLand_0, 0);
}

// 9B1E60
BotApproachLand* BotStateLandFinal_Enter(BotApproachLand* self) {
    auto* botApproachLand_0 = self->field_4.botApproachLand_0.get();
    part<u8>(self->field_18, 0) = 0;
    self->field_1C = 0.0f;
    self->field_20 = 0;
    self->field_24 = botApproachLand_0->field_4.botApproachLand_0->field_9F0;
    auto* botApproachLand_02 = botApproachLand_0->field_4.botApproachLand_0.get();
    botApproachLand_02->field_844 = 0;
    return botApproachLand_02;
}

// 9B1E90
BotApproachLand* BotStateLandFinal_Exit(BotApproachLand* self) {
    auto* botApproachLand_0 = self->field_4.botApproachLand_0.get();
    botApproachLand_0->field_4.botApproachLand_0->field_844 = 1;
    return botApproachLand_0;
}

// 9B21A0
void BotStateLandPark_Enter(BotApproachLand* self) {
    self->field_1C = 0.0f;
    part<u8>(self->field_18, 0) = 0;
    self->field_28 = 3.0f;
}

// 9B21D0
// to polish: block left with break
void BotApproachLand_DoneTest(BotApproachLand* self, Object_16* object) {
    if (part<u8>(self->field_18, 0) == 0) {
        auto* botApproachLand_0 = self->field_4.botApproachLand_0.get();
        auto* botApproachLand_02 = botApproachLand_0->field_4.botApproachLand_0.get();
        if (botApproachLand_02->field_900 != 5) {
            if (!(0.0f > self->field_28) && botApproachLand_02->field_BF8 != 0 && botApproachLand_02->field_BF4 != 0) {
                do {
                    if (object->field_4 > self->field_24) {
                        if (exe::LandTarget_IsKind9(botApproachLand_0)) {
                            auto* botApproachLand_03 = self->field_4.botApproachLand_0.get();
                            if (callVirtual<bool>(botApproachLand_03->airOpsBlock_2C->field_3C.get(), 15, {botApproachLand_03->field_4.botApproachLand_0})) {
                                break;
                            }
                        }
                        part<u8>(self->field_18, 0) = 1;
                    }
                } while (false);
                if (part<u8>(self->field_18, 0) != 0) return;
                const float result = callVirtualFloat(self->field_4.botApproachLand_0->field_4.botApproachLand_0.get(), 20);
                if (!(std::fabs(exe::Math_SubtractWrappedAngle(result, self->field_4.botApproachLand_0->airOpsHolder_34->field_88)) > 1.5707964f)) {
                    return;
                }
            }
            part<u8>(self->field_18, 0) = 1;
        }
    }
}

// 9B2E50
BotApproachLand* BotApproachLand_ConstructComposite(BotApproachLand* self, s32 arg1, s32 arg2) {
    exe::BotApproachLand_ConstructLower(self, arg1, arg2);
    auto* botStateRegistry = &self->field_B8;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* child_30 = self->field_30.get();
    self->table = kTable_BotApproachLand;
    botStateRegistry->profileWord00 = kTable_BotApproachLand_;
    exe::BotStateMoveTo_Construct(&self->field_CC, self, child_30, 1e+02f, 1e+02f, 8e+02f);
    exe::BotStateFollow_Construct(&self->field_108, self, 1e+02f);
    self->botApproachLand_1A4.address = addressOf(self);
    self->field_1AC = 0;
    self->field_1B0 = 0;
    self->field_1B4 = 0;
    self->field_1A8 = 0;
    self->field_1B8 = 0;
    self->field_1A0 = kTable_BotApproachLand__;
    self->botApproachLand_1C4.address = addressOf(self);
    self->field_1CC = 0;
    self->field_1D0 = 0;
    self->field_1D4 = 0;
    self->field_1C8 = 0;
    self->field_1D8 = 0;
    self->field_1C0 = kTable_BotApproachLand___;
    self->botApproachLand_1E4.address = addressOf(self);
    self->field_1EC = 0;
    self->field_1F0 = 0;
    self->field_1F4 = 0;
    self->field_1E8 = 0;
    self->field_1F8 = 0;
    self->field_1E0 = kTable_BotApproachLand____;
    self->botApproachLand_204.address = addressOf(self);
    self->field_20C = 0;
    self->field_210 = 0;
    self->field_214 = 0;
    self->field_208 = 0;
    self->field_218 = 0;
    self->field_200 = kTable_BotApproachLand_____;
    self->botApproachLand_22C.address = addressOf(self);
    self->field_234 = 0;
    self->field_238 = 0;
    self->field_23C = 0;
    self->field_230 = 0;
    self->field_240 = 0;
    self->field_228 = kTable_BotApproachLand______;
    self->botApproachLand_258.address = addressOf(self);
    self->field_260 = 0;
    self->field_264 = 0;
    self->field_268 = 0;
    self->field_25C = 0;
    self->field_26C = 0;
    self->field_254 = kTable_BotApproachLand_______;
    self->field_274 = 0;
    self->field_275 = 0;
    exe::LandApproach_RegisterStates(self);
    return self;
}

// 9B3040
BotTaskLand* BotTaskLand_ConstructApproachBlockFromStream(BotTaskLand* self, s32 arg1, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachLand_ConstructFromStream(self, arg1, archiveReaderRef);
    auto* botStateRegistry = &self->field_B8;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->field_0 = kTable_BotApproachLand;
    botStateRegistry->profileWord00 = kTable_BotApproachLand_;
    Object_21 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotState_ConstructBase(&self->field_CC, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_108, self, local.field_8);
    self->botTaskLand_1A4.address = addressOf(self);
    self->field_1AC = 0;
    self->field_1B0 = 0;
    self->field_1B4 = 0;
    self->field_1A8 = 0;
    self->field_1B8 = 0;
    self->field_1A0 = kTable_BotApproachLand__;
    self->botTaskLand_1C4.address = addressOf(self);
    self->field_1CC = 0;
    self->field_1D0 = 0;
    self->field_1D4 = 0;
    self->field_1C8 = 0;
    self->field_1D8 = 0;
    self->field_1C0 = kTable_BotApproachLand___;
    self->botTaskLand_1E4.address = addressOf(self);
    self->field_1EC = 0;
    self->field_1F0 = 0;
    self->field_1F4 = 0;
    self->field_1E8 = 0;
    self->field_1F8 = 0;
    self->field_1E0 = kTable_BotApproachLand____;
    self->botTaskLand_204.address = addressOf(self);
    self->field_20C = 0;
    self->field_210 = 0;
    self->field_214 = 0;
    self->field_208 = 0;
    self->field_218 = 0;
    self->field_200 = kTable_BotApproachLand_____;
    self->botTaskLand_22C.address = addressOf(self);
    self->field_234 = 0;
    self->field_238 = 0;
    self->field_23C = 0;
    self->field_230 = 0;
    self->field_240 = 0;
    self->field_228 = kTable_BotApproachLand______;
    self->botTaskLand_258.address = addressOf(self);
    self->field_260 = 0;
    self->field_264 = 0;
    self->field_268 = 0;
    self->field_25C = 0;
    self->field_26C = 0;
    self->field_254 = kTable_BotApproachLand_______;
    self->field_274 = 0;
    self->field_275 = 0;
    exe::LandApproach_RegisterStates(self);
    return self;
}

// 9B3240
// to polish: 4 places without a name
BotTaskLand* BotTaskLand_Construct(BotTaskLand* self, Object_22* object, s32 arg2) {
    exe::BotTask_ConstructBase(self, object, 3);
    auto* botApproachLand = as<BotApproachLand>(self->items_3F8);
    exe::BotApproachLand_ConstructComposite(botApproachLand, object->field_50, arg2);
    Object_23* object2 = pointer<Object_23>(part<s32>(self->items_3F8, 4) + 1836);
    self->field_0 = kTable_BotTaskLand;
    botApproachLand->table = kTable_BotTaskLand_;
    part<s32>(self->items_3F8, 184) = kTable_BotTaskLand__;
    Object_24* object3{};
    if (!callVirtual<bool>(object2, 14)) {
        object3 = as<Object_24>(advance(self, 1568));
    }
    else {
        const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(part<s32>(self->items_3F8, 4));
        object3 = as<Object_24>(advance(self, 1220));
        if (!isSquadronFlightLeader) object3 = as<Object_24>(advance(self, 1280));
    }
    self->field_310.address = addressOf(object3);
    callVirtual(object3, 1);
    exe::BotApproach_BindToTask(botApproachLand, self);
    return self;
}

// 9B3370
bool BotStateLandFinal_ParkRule(BotStateLandFinal* self) {
    if (self->field_20 != 0) {
        auto* child_4 = self->field_4->field_4.get();
        if (!call<bool>(u32(child_4->field_72C->field_38), &child_4->field_72C)) return true;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLandAbort_Exit), "auto_ai", "BotStateLandAbort_Exit", GAME_MEMBER(BotStateLandAbort_Exit)},
    {EXE_ROW(fn::ai::BotStateLandAbort_Tick), "auto_ai", "BotStateLandAbort_Tick", GAME_MEMBER(BotStateLandAbort_Tick)},
    {EXE_ROW(fn::other::BSP_BotApproachLand_MinSpeed), "auto_ai", "BotApproachLand_MinSpeed", GAME_MEMBER(BotApproachLand_MinSpeed)},
    {EXE_ROW(fn::ai::BotStateLandBegin_Enter), "auto_ai", "BotStateLandBegin_Enter", GAME_MEMBER(BotStateLandBegin_Enter)},
    {EXE_ROW(fn::ai::BotStateLandFinal_Enter), "auto_ai", "BotStateLandFinal_Enter", GAME_MEMBER(BotStateLandFinal_Enter)},
    {EXE_ROW(fn::ai::BotStateLandFinal_Exit), "auto_ai", "BotStateLandFinal_Exit", GAME_MEMBER(BotStateLandFinal_Exit)},
    {EXE_ROW(fn::ai::BotStateLandPark_Enter), "auto_ai", "BotStateLandPark_Enter", GAME_MEMBER(BotStateLandPark_Enter)},
    {EXE_ROW(fn::ai::BotApproachLand_DoneTest), "auto_ai", "BotApproachLand_DoneTest", GAME_MEMBER(BotApproachLand_DoneTest)},
    {EXE_ROW(fn::other::BSP_BotApproachLand_ConstructComposite), "auto_ai", "BotApproachLand_ConstructComposite", GAME_MEMBER(BotApproachLand_ConstructComposite)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_ConstructApproachBlockFromStream), "auto_ai", "BotTaskLand_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskLand_ConstructApproachBlockFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_Construct), "auto_ai", "BotTaskLand_Construct", GAME_MEMBER(BotTaskLand_Construct)},
    {EXE_ROW(fn::other::BSP_BotStateLandFinal_ParkRule), "auto_ai", "BotStateLandFinal_ParkRule", GAME_MEMBER(BotStateLandFinal_ParkRule)},
};
extern "C" const x32::Fn k3a_009B2E50 = GAME_MEMBER(BotApproachLand_ConstructComposite); extern "C" void k3_009B2E50(x32::Cpu& c) { k3a_009B2E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B1300 = GAME_MEMBER(BotApproachLand_MinSpeed); extern "C" void k3_009B1300(x32::Cpu& c) { k3a_009B1300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B3040 = GAME_MEMBER(BotTaskLand_ConstructApproachBlockFromStream); extern "C" void k3_009B3040(x32::Cpu& c) { k3a_009B3040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B3240 = GAME_MEMBER(BotTaskLand_Construct); extern "C" void k3_009B3240(x32::Cpu& c) { k3a_009B3240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B3370 = GAME_MEMBER(BotStateLandFinal_ParkRule); extern "C" void k3_009B3370(x32::Cpu& c) { k3a_009B3370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
