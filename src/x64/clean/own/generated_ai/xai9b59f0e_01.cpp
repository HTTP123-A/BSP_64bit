// xai9b59f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b59f0e_calls.h"
#include "own/shared/attack_trace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b59f0e {
namespace {
// 9B59F0
s32 BotStateLevelBombRelease_Tick(BotApproachLevelBomb* self, float x1) {
    if (attack_trace::listener) attack_trace::listener->event(self->rounds2c->rounds2c.address,
        "event=gate gate=level_release delay1C=%.9g test.first_tick=%d", self->attackDistB4, part<u8>(self->dropAltB0.field_0, 0) == 0);
    self->rounds2c->field_CC = 1;
    self->rounds2c->field_C8 = 1;
    if (part<u8>(self->dropAltB0.field_0, 0) == 0) {
        part<u8>(self->dropAltB0.field_0, 0) = 1;
        exe::Unit_RequestOrdnanceRelease(self->rounds2c->rounds2c);
        auto* rounds2c = self->rounds2c.get();
        --rounds2c->timeErrorC4;
    }
    if (part<u8>(self->dropAltB0.field_0, 1) == 0) {
        const s32 value_0 = self->rounds2c->dropAltB0.field_0;
        pointer<Unit>(value_0)->field_290 = 0.0f;
        pointer<Unit>(value_0)->field_294 = 1;
        pointer<Unit>(value_0)->field_2CC = 0;
    }
    else {
        const s32 value_02 = self->rounds2c->dropAltB0.field_0;
        pointer<Unit>(value_02)->lastHit = 0.0f;
        pointer<Unit>(value_02)->field_2CC = 1;
    }
    if (part<u8>(self->dropAltB0.field_0, 2) == 0) {
        const s32 value_03 = self->rounds2c->dropAltB0.field_0;
        pointer<Unit>(value_03)->field_29C = 0.0f;
        pointer<Unit>(value_03)->field_2A0 = 1;
        pointer<Unit>(value_03)->field_2D0 = 0;
    }
    else {
        const s32 value_04 = self->rounds2c->dropAltB0.field_0;
        pointer<Unit>(value_04)->field_2BC = 0.0f;
        pointer<Unit>(value_04)->field_2D0 = 2;
    }
    s32 value_05 = self->rounds2c->dropAltB0.field_0;
    pointer<Unit>(value_05)->field_2B4 = self->inRangeB8;
    pointer<Unit>(value_05)->field_2B0 = 0;
    pointer<Unit>(value_05)->field_2D8 = 1;
    if (part<u8>(self->dropAltB0.field_0, 0) != 0) {
        value_05 = self->rounds2c->rounds2c.address;
        if (pointer<Unit>(value_05)->field_C25 == 0) {
            self->attackDistB4 -= x1;
            return value_05;
        }
    }
    self->attackDistB4 = 5.0f;
    return value_05;
}

// 9B5B00
// to polish: 3 places without a name
s32 BotStateLevelBombRelease_Enter(BotApproachLevelBomb* self) {
    auto* rounds2c = self->rounds2c.get();
    part<u8>(self->dropAltB0.field_0, 0) = at<u8>(rounds2c->rounds2c, 3109);
    self->attackDistB4 = 5.0f;
    float result = callVirtualFloat(rounds2c->rounds2c.get(), 14);
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->rounds2c->projtime74);
    if (levelFlightSpeed > result) result = levelFlightSpeed;
    auto* rounds2c2 = self->rounds2c.get();
    self->inRangeB8 = result;
    float x = at<float>(rounds2c2->rounds2c, 3176);
    if (!(x > 0.0f)) x = -0.0f - x;
    const bool yes = x > 0.2617994f;
    part<u8>(self->dropAltB0.field_0, 1) = yes;
    float x_C64 = rounds2c2->rounds2c->field_C64;
    if (!(x_C64 > 0.0f)) x_C64 = -0.0f - x_C64;
    if (!(x_C64 > 0.2617994f)) {
        part<u8>(self->dropAltB0.field_0, 2) = 0;
        return 0;
    }
    part<u8>(self->dropAltB0.field_0, 2) = 1;
    return 1;
}

// 9B5C60
bool BotStateLevelBombAim_Enter(BotApproachLevelBomb* self) {
    exe::BotApproachLevelBomb_RedrawAimError(self->rounds2c);
    part<u8>(self->dropAltB0.field_0, 1) = 0;
    part<u8>(self->dropAltB0.field_0, 0) = 0;
    return false;
}

// 9B6480
// to polish: 3 places without a name
void BotTaskLevelBomb_DestructApproachBlock(BotTaskLevelBomb* self, s32 extra) {
    exe::LandSharedState_Destroy(advance(self, 736), extra);
    exe::LandSharedState_Destroy(as<LandSharedState>(self->items_2BC), extra);
    auto* landSharedState = as<LandSharedState>(advance(self, 536));
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    exe::LandSharedState_Destroy(as<LandSharedState>(self->items_1FC), extra);
    exe::LandSharedState_Destroy(advance(self, 468), extra);
    auto* landSharedState2 = as<LandSharedState>(self->items_13C);
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    exe::LandMoveToState_Destroy(&self->field_F0);
    auto* botStateRegistry = !self ? nullptr : &self->field_DC;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_30);
}

// 9B6600
void BotStateLevelBombPrepare_Enter(BotApproachLevelBomb* self) {
    self->field_A0 = 0;
    self->field_98.field_0 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* fallTimeA4 = self->rounds2c->fallTimeA4.get();
    fallTimeA4->field_3E4 = 3;
    exe::PlaneSquadron_AssignFormationIndices(fallTimeA4);
    self->field_8C = 1.0f;
    self->field_9C = self->rounds2c->projtime74->topSpeed * 0.9f;
}

// 9B6670
// to polish: block left with break
void BotStateLevelBombPrepare_Tick(BotApproachLevelBomb* self, s32 arg1) {
    Geometry geometry{};
    geometry.field_0 = floatOf(arg1);
    auto* rounds2c = self->rounds2c.get();
    auto* carrier = rounds2c->fallTimeA4->carrier.get();
    if (self->field_A0 == 0) {
        auto* math = &self->field_98;
        struct { Vector2f part; u8 rest[4]; } vector2f_{};
        Vector2f& vector2f = vector2f_.part;
        if (self->field_98.field_0 > 0.0) {
            do {
                rounds2c->field_C8 = 1;
                geometry.field_0 = float(double(math->field_0) - geometry.field_0);
                const double value_0 = geometry.field_0;
                math->field_0 = float(value_0);
                if (!(0.0 >= value_0)) {
                    const s32 value_02 = self->rounds2c->dropAltB0.field_0;
                    pointer<Unit>(value_02)->lastHit = float(0.0);
                    pointer<Unit>(value_02)->field_2CC = 1;
                    const s32 value_03 = self->rounds2c->dropAltB0.field_0;
                    pointer<Unit>(value_03)->field_2BC = float(0.0);
                    pointer<Unit>(value_03)->field_2D0 = 2;
                    auto* rounds2c2 = self->rounds2c.get();
                    vector2f.field_C.field_0 = rounds2c2->field_D0;
                    vector2f.field_10 = rounds2c2->field_D8;
                    auto* result = callVirtual<Vec3*>(rounds2c2, 0, {&vector2f});
                    vector2f.field_14 = result->x;
                    vector2f.field_18 = result->z;
                    vector2f.field_0 = float(double(vector2f.field_14) - vector2f.field_C.field_0);
                    vector2f.field_4 = float(double(vector2f.field_18) - vector2f.field_10);
                    const double lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
                    auto* rounds2c3 = self->rounds2c.get();
                    vector2f.field_14 = float(lengthWithCutoff);
                    const double result2 = callVirtualFloat(rounds2c3->rounds2c.get(), 20);
                    geometry.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&vector2f), result2);
                    const double value = !(geometry.field_0 > 0.0) ? -0.0 - geometry.field_0 : geometry.field_0;
                    if (attack_trace::listener) attack_trace::listener->event(rounds2c3->rounds2c.address,
                        "event=gate gate=level_prepare timer98=%.9g distance=%.9g error=%.9g reset_range=200 limit=1.22173059 test.expired_or_off_course=%d",
                        math->field_0, vector2f.field_14, value, value > 1.2217305898666382);
                    if (200.0 > vector2f.field_14) {
                        if (!(value > 1.2217305898666382)) {
                            geometry.field_0 = float(1.0);
                            math->field_0 = exe::Math_MaxFloatByRef(math, &geometry);
                            break;
                        }
                    }
                    else if (!(value > 1.2217305898666382)) break;
                }
                else if (attack_trace::listener) attack_trace::listener->event(self->rounds2c->rounds2c.address,
                    "event=gate gate=level_prepare timer98=%.9g test.expired_or_off_course=1", math->field_0);
                self->field_A0 = 1;
                exe::Unit_RequestOrdnanceRelease(self->rounds2c->rounds2c);
                auto* rounds2c4 = self->rounds2c.get();
                --rounds2c4->timeErrorC4;
            } while (false);
            const s32 value_04 = self->rounds2c->dropAltB0.field_0;
            pointer<Unit>(value_04)->field_2B4 = self->field_9C;
            pointer<Unit>(value_04)->field_2D8 = 1;
            pointer<Unit>(value_04)->field_2B0 = 0;
            auto* rounds2c5 = self->rounds2c.get();
            geometry.field_0 = rounds2c5->rounds2c->field_C64;
            double value2 = !(geometry.field_0 > 0.0) ? geometry.field_0 : 0.0;
            geometry.field_0 = float(value2);
            if (-0.30000001192092896 > geometry.field_0) value2 = -0.30000001192092896;
            const s32 value_05 = rounds2c5->dropAltB0.field_0;
            pointer<Unit>(value_05)->field_2D0 = 2;
            pointer<Unit>(value_05)->field_2BC = float(value2);
        }
        else {
            if (!carrier) {
                self->field_8C = float(1.0);
            }
            else {
                rounds2c->field_CC = at<u8>(carrier, g_F876B8 * 8 + 2497);
                auto* rounds2c6 = self->rounds2c.get();
                if (carrier->worldValid == 0) exe::EntityPose_RefreshWorld(carrier, rounds2c);
                auto* result3 = callVirtual<Vec3*>(rounds2c6, 0, {&vector2f.field_14});
                vector2f.field_0 = float(double(result3->x) - carrier->field_FC);
                vector2f.field_8 = float(double(result3->z) - carrier->field_104);
                vector2f.field_14 = vector2f.field_0;
                vector2f.field_18 = vector2f.field_8;
                const double lengthWithCutoff2 = exe::Vector2f_LengthWithCutoff(&vector2f.field_14);
                vector2f.field_14 = float(lengthWithCutoff2 / self->rounds2c->field_B4);
                vector2f.field_C.field_0 = vector2f.field_0;
                vector2f.field_10 = vector2f.field_8;
                const double result4 = callVirtualFloat(carrier, 20);
                vector2f.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&vector2f.field_C), result4);
                const double value3 = !(vector2f.field_0 > 0.0) ? -0.0 - vector2f.field_0 : vector2f.field_0;
                const double value_14 = vector2f.field_14;
                vector2f.field_0 = float(value3);
                s32 value4{};
                s32 value5{};
                s32 value6{};
                double value7{};
                if (0.800000011920929 > value_14) {
                    self->rounds2c->field_C8 = 3;
                    value7 = 0.20000000298023224;
                    value4 = 0x3fb2b8c3;
                    value5 = floatBits(0.8f);
                    value6 = floatBits(0.5235988f);
                }
                else {
                    value7 = 0.800000011920929;
                    value4 = floatBits(0.5235988f);
                    value5 = floatBits(1.4f);
                    value6 = 0x3e32b8c3;
                }
                vector2f.field_C.field_0 = exe::Math_InterpolateClamped(value7, value4, value5, value6, value_14);
                const double value8 = double(vector2f.field_0) / vector2f.field_C.field_0;
                vector2f.field_0 = float(0.0);
                vector2f.field_C.field_0 = float((1.2000000476837158 - value8) * 5.0);
                vector2f.field_C.field_0 = exe::Math_MaxFloatByRef(&vector2f, &vector2f.field_C);
                vector2f.field_0 = float(1.0);
                at<double>(&vector2f, 20) = exe::Math_InterpolateClamped(s32(floatBits(1.4f)), 1.0f, 0.5f, 0, vector2f.field_14) - 1.0;
                const double minFloatByRef = exe::Math_MinFloatByRef(&vector2f, &vector2f.field_C);
                self->field_8C = float(minFloatByRef * at<double>(&vector2f, 20) + 1.0);
            }
            exe::BotStateFollow_Tick(self, geometry.field_0);
            at<float>(pointer<u8>(bitsOf(self->rounds2c->attackDistB4)), 64) = float(0.0);
            auto* rounds2c7 = self->rounds2c.get();
            vector2f.field_C.field_0 = rounds2c7->field_D0;
            vector2f.field_10 = rounds2c7->field_D8;
            auto* result5 = callVirtual<Vec3*>(rounds2c7, 0, {&vector2f});
            vector2f.field_14 = result5->x;
            vector2f.field_18 = result5->z;
            vector2f.field_0 = float(double(vector2f.field_14) - vector2f.field_C.field_0);
            vector2f.field_4 = float(double(vector2f.field_18) - vector2f.field_10);
            if (300.0 > exe::Vector2f_LengthWithCutoff(&vector2f)) {
                auto* rounds2c8 = self->rounds2c.get();
                geometry.field_0 = rounds2c8->rounds2c->field_C64;
                double value9 = !(geometry.field_0 > 0.0) ? geometry.field_0 : 0.0;
                geometry.field_0 = float(value9);
                if (-0.30000001192092896 > geometry.field_0) value9 = -0.30000001192092896;
                const s32 value_06 = rounds2c8->dropAltB0.field_0;
                pointer<Unit>(value_06)->field_2BC = float(value9);
                pointer<Unit>(value_06)->field_2D0 = 2;
                auto* rounds2c9 = self->rounds2c.get();
                auto* rounds2c10 = rounds2c9->rounds2c.get();
                vector2f.field_14 = rounds2c9->field_AC;
                geometry.field_0 = callVirtualFloat(rounds2c10, 14);
                const double value10 = !(vector2f.field_14 > geometry.field_0) ? vector2f.field_14 : geometry.field_0;
                const s32 value_07 = self->rounds2c->dropAltB0.field_0;
                pointer<Unit>(value_07)->field_2B4 = float(value10);
                pointer<Unit>(value_07)->field_2B0 = 0;
                pointer<Unit>(value_07)->field_2D8 = 1;
            }
        }
    }
}

// 9B6BB0
BotApproachLevelBomb* function_9B6BB0(BotApproachLevelBomb* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->dropAltB0);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9B6C10
BotStateLevelBombMoveTo* BotStateLevelBombMoveTo_Construct(BotStateLevelBombMoveTo* self, s32 arg1, s32 arg2, float x3, float x4, float x5) {
    exe::BotStateMoveTo_Construct(self, arg1, arg2, x3, x4, x5);
    self->field_0 = kTable_BotStateLevelBombMoveTo;
    self->field_18 = kTable_BotStateLevelBombMoveTo_;
    self->field_44 = 1.0f;
    self->field_48 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_3C = 0.0f;
    self->field_40 = 1.0f;
    return self;
}

// 9B6CD0
LandMoveToState* function_9B6CD0(BotStateLevelBombMoveTo* self, u32 arg1) {
    auto* landMoveToState = as<LandMoveToState>(advance(self, -24));
    exe::LandMoveToState_Destroy(landMoveToState);
    if (arg1 & 1) exe::free(landMoveToState);
    return landMoveToState;
}

// 9B6CE0
void BotStateLevelBombMoveTo_Enter(BotStateLevelBombMoveTo* self) {
    self->field_3C = 0.0f;
    self->field_44 = exe::Random_UniformFloatRange(0, s32(floatBits(0.4f)), s32(floatBits(0.7f)));
    self->field_40 = 1.0f;
}

// 9B7480
BotStateLevelBombRun* BotStateLevelBombRun_ConstructFromStream(BotStateLevelBombRun* self, BotTaskLevelBomb* botTaskLevelBomb, s32 arg2, s32* to, s32 arg4) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(2);
    auto* child_4 = archiveReaderRef.field_4.get();
    const s32 value_8 = archiveReaderRef.field_8;
    ++*child_4;
    exe::BotState_ConstructBase(self, botTaskLevelBomb, kTable_ArchiveReaderRef, child_4, value_8);
    self->field_0 = kTable_BotStateLevelBombMoveTo;
    self->field_18 = kTable_BotStateLevelBombMoveTo_;
    self->field_44 = 1.0f;
    self->field_48 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_3C = 0.0f;
    self->field_40 = 1.0f;
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
    return self;
}

// 9B77C0
// to polish: 10 places without a name
BotTaskLevelBomb* BotTaskLevelBomb_ConstructApproachBlockFromStream(BotTaskLevelBomb* self, Object_18* object, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachLevelBomb_ConstructFromStream(self, object->field_50, archiveReaderRef);
    auto* botStateRegistry = &self->field_DC;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->field_0 = kTable_BotApproachLevelBomb;
    botStateRegistry->profileWord00 = kTable_BotApproachLevelBomb_;
    Object_19 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotStateLevelBombRun_ConstructFromStream(&self->field_F0, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(as<LandSharedState>(self->items_13C), self, local.field_8);
    exe::BotStateLevelBombAttackRun_Construct(advance(self, 468), self);
    part<s32>(self->items_1FC, 4) = addressOf(self);
    part<s32>(self->items_1FC, 12) = 0;
    part<s32>(self->items_1FC, 16) = 0;
    part<s32>(self->items_1FC, 20) = 0;
    part<s32>(self->items_1FC, 8) = 0;
    part<s32>(self->items_1FC, 0) = kTable_BotApproachLevelBomb__;
    self->items_1FC[25] = 0;
    self->items_1FC[24] = 0;
    local.field_8 = bitsOf(1e+02f);
    auto* landSharedState = as<LandSharedState>(advance(self, 536));
    exe::BotStateFollow_Construct(landSharedState, self, local.field_8);
    landSharedState->field_0 = kTable_BotApproachLevelBomb___;
    landSharedState->field_A0 = 0;
    landSharedState->field_98 = -1.0f;
    part<s32>(self->items_2BC, 4) = addressOf(self);
    part<s32>(self->items_2BC, 12) = 0;
    part<s32>(self->items_2BC, 16) = 0;
    part<s32>(self->items_2BC, 20) = 0;
    part<s32>(self->items_2BC, 8) = 0;
    part<s32>(self->items_2BC, 0) = kTable_BotApproachLevelBomb____;
    part<s32>(self->items_2BC, 40) = addressOf(self);
    part<s32>(self->items_2BC, 48) = 0;
    part<s32>(self->items_2BC, 52) = 0;
    part<s32>(self->items_2BC, 56) = 0;
    part<s32>(self->items_2BC, 44) = 0;
    part<s32>(self->items_2BC, 36) = kTable_BotApproachLevelBomb_____;
    const float x = at<float>(pointer<u8>(at<s32>(pointer<u8>(part<s32>(self->items_2BC, 40)), 8)), 616);
    part<float>(self->items_2BC, 60) = x + x;
    exe::BotTaskLevelBomb_RegisterStateNames(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9B6480(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskLevelBomb_DestructApproachBlock(incoming<BotTaskLevelBomb*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9B6BB0(Cpu& c) { enterPrivate(c, 1, [&] { return function_9B6BB0(incoming<BotApproachLevelBomb*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLevelBombRelease_Tick), "auto_ai", "BotStateLevelBombRelease_Tick", GAME_MEMBER(BotStateLevelBombRelease_Tick)},
    {EXE_ROW(fn::ai::BotStateLevelBombRelease_Enter), "auto_ai", "BotStateLevelBombRelease_Enter", GAME_MEMBER(BotStateLevelBombRelease_Enter)},
    {EXE_ROW(fn::ai::BotStateLevelBombAim_Enter), "auto_ai", "BotStateLevelBombAim_Enter", GAME_MEMBER(BotStateLevelBombAim_Enter)},
    {s32(game::exe::fn::weapons::BSP_BotTaskLevelBomb_DestructApproachBlock), "auto_ai", "BotTaskLevelBomb_DestructApproachBlock", enter_9B6480},
    {EXE_ROW(fn::ai::BotStateLevelBombPrepare_Enter), "auto_ai", "BotStateLevelBombPrepare_Enter", GAME_MEMBER(BotStateLevelBombPrepare_Enter)},
    {EXE_ROW(fn::ai::BotStateLevelBombPrepare_Tick), "auto_ai", "BotStateLevelBombPrepare_Tick", GAME_MEMBER(BotStateLevelBombPrepare_Tick)},
    {s32(game::exe::fn::AI::fn_9B6BB0), "auto_ai", "function_9B6BB0", enter_9B6BB0},
    {EXE_ROW(fn::weapons::BSP_BotStateLevelBombMoveTo_Construct), "auto_ai", "BotStateLevelBombMoveTo_Construct", GAME_MEMBER(BotStateLevelBombMoveTo_Construct)},
    {EXE_ROW(fn::ai::function_9B6CD0), "auto_ai", "function_9B6CD0", GAME_MEMBER(function_9B6CD0)},
    {EXE_ROW(fn::ai::BotStateLevelBombMoveTo_Enter), "auto_ai", "BotStateLevelBombMoveTo_Enter", GAME_MEMBER(BotStateLevelBombMoveTo_Enter)},
    {EXE_ROW(fn::weapons::BSP_BotStateLevelBombRun_ConstructFromStream), "auto_ai", "BotStateLevelBombRun_ConstructFromStream", GAME_MEMBER(BotStateLevelBombRun_ConstructFromStream)},
    {EXE_ROW(fn::weapons::BSP_BotTaskLevelBomb_ConstructApproachBlockFromS), "auto_ai", "BotTaskLevelBomb_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskLevelBomb_ConstructApproachBlockFromStream)},
};
extern "C" const x32::Fn k3a_009B6C10 = GAME_MEMBER(BotStateLevelBombMoveTo_Construct); extern "C" void k3_009B6C10(x32::Cpu& c) { k3a_009B6C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7480 = GAME_MEMBER(BotStateLevelBombRun_ConstructFromStream); extern "C" void k3_009B7480(x32::Cpu& c) { k3a_009B7480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B77C0 = GAME_MEMBER(BotTaskLevelBomb_ConstructApproachBlockFromStream); extern "C" void k3_009B77C0(x32::Cpu& c) { k3a_009B77C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009B6480 = &::game::xai9b59f0e::enter_9B6480; extern "C" void k3_009B6480(x32::Cpu& c) { k3a_009B6480(c); }   // K3 direct target (batch 6: adapter of this module)
