// xai9ab500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ab500e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ab500e {
namespace {
// 9AB500
s32 BotTaskDogfight_Create(BotTaskDogfight* self, Object_2* object) {
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_Construct(allocate2, self, object);
}

// 9AB570
s32 BotTask_MakeDogfight(BotTask* self, Object_2* object) {
    if (object) {
        if (callVirtual<bool>(object, 23, {15})) return exe::BotTaskDogfight_CreateForSquadron(self, object);
        if (callVirtual<bool>(object, 23, {24})) return exe::BotTaskDogfight_Create(self, object);
    }
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_Construct(allocate2, self, 0);
}

// 9AB630
s32 BotTaskDogfightFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_ConstructFromStream(allocate2, arg1, arg2);
}

// 9AB740
void BotTaskDropKamikaze_RegisterStateNames(BotTaskDropKamikaze* self) {
    auto* botStateRegistry = &self->field_C4;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_DropKamikaze, &self->field_D8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_DropKamikaze, &self->field_114);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_done, &self->field_26C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_goAway, &self->field_334);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_attackrun, &self->field_1AC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_prepare, &self->field_1C8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_release, &self->field_310);
}

// 9AB850
void BotApproachKamikaze_RedrawAltitudes(BotApproachKamikaze* self) {
    self->field_48 = self->inRange5c * self->climbAlt4c;
    const float x_398 = self->precisionMul24->field_398;
    float x = exe::Random_UniformFloatRange(1, -4e+01f, 8e+01f) + x_398;
    if (15.0f > x) x = 15.0f;
    self->field_4C = x;
    const float x_394 = self->precisionMul24->field_394;
    const float x2 = exe::Random_UniformFloatRange(1, -8e+01f, 8e+01f) + x_394;
    if (!(2e+01f > x2)) {
        self->field_50 = x2;
        return;
    }
    self->field_50 = 2e+01f;
}

// 9AB920
BotApproachKamikaze* BotApproachKamikaze_ConstructBase(BotApproachKamikaze* self, Object_9* object, s32 arg2) {
    float x_474{};
    if (callVirtual<bool>(object, 23, {23}) && object->field_C24 == 0) {
        auto* singleton = exe::GameTuning_GetSingleton(0);
        x_474 = singleton->field_474;
    }
    else {
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        x_474 = singleton2->field_490;
    }
    exe::BotApproach_ConstructSpeedReference(self, object, x_474);
    self->field_48 = self->climbAlt4c * 1.2e+03f;
    self->table = kTable_BotApproachKamikaze;
    self->field_5C = 0;
    exe::BotApproachTargetRef_Construct(&self->field_68, arg2);
    self->field_64 = 0.0f;
    s32 value{};
    if (callVirtual<bool>(object, 23, {23}) && object->field_C24 == 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_5D = u8(value);
    void* p{};
    if (u8(value) == 0) {
        p = &exe::GameTuning_GetSingleton(0)->field_478;
    }
    else {
        p = &exe::GameTuning_GetSingleton(0)->field_45C;
    }
    std::memcpy(&self->planarDist54, p, 28u);
    exe::BotApproachKamikaze_RedrawAltitudes(self);
    return self;
}

// 9ABAB0
BotApproachDropKamikaze* BotApproachDropKamikaze_ConstructBase(BotApproachDropKamikaze* self, Object_9* object, s32 arg2) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object, singleton->field_458);
    auto* botApproachTargetRef = &self->field_30;
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    self->field_2C = 0;
    exe::BotApproachTargetRef_Construct(botApproachTargetRef, arg2);
    self->field_A4 = self->ref->field_18C;
    self->field_A8 = 1.2e+03f;
    self->field_C0.field_0 = 0;
    self->field_B4 = 99999.0f;
    const float x = self->field_24 * 2e+03f;
    self->field_AC = x;
    self->field_B8 = 0.0f;
    self->field_BC = 255;
    self->field_B0 = x * 1.4f;
    self->field_C0.field_1 = 1;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &g_F87574);
    botApproachTargetRef->field_41 = 1;
    botApproachTargetRef->field_50 = 0.5f;
    botApproachTargetRef->field_4C = 0.5f;
    botApproachTargetRef->field_48 = 0.5f;
    return self;
}

// 9ABBC0
Vec3* BotPointAt4C_Get(BotApproachDropKamikaze* self, Vec3* out) {
    out->x = self->field_30.field_1C;
    out->y = self->field_30.field_20;
    out->z = self->field_30.field_24;
    return out;
}

// 9ABBE0
BotApproachDropKamikaze* BotApproachDropKamikaze_ConstructBaseFromBag(BotApproachDropKamikaze* self, Object_9* object, ArchiveReaderRef* archiveReaderRef) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object, singleton->field_458);
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    self->field_2C = 0;
    Object_15 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_ConstructFromStream(&self->field_30, local.field_0, local.field_4, local.field_8);
    self->field_A4 = self->ref->field_18C;
    self->field_A8 = 1.2e+03f;
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_startDist, 2, &self->field_AC});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_attackDist, 2, &self->field_B0});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetDist, 2, &self->field_B4});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_insideAttackRange, 3, &self->field_C0});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetHdg, 2, &self->field_B8});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_currentAvoidFlag, 1, &self->field_BC});
    return self;
}

// 9ABF60
void BotApproachKamikaze_RedrawAimError(BotApproachKamikaze* self) {
    const float x_90 = self->field_14->field_90;
    auto* botApproachTargetRef = &self->field_68;
    botApproachTargetRef->field_50 = x_90;
    botApproachTargetRef->field_4C = x_90;
    botApproachTargetRef->field_48 = x_90;
    botApproachTargetRef->field_41 = 1;
    auto* child_14 = self->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_94, child_14->field_94);
    auto* child_142 = self->field_14.get();
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - child_142->field_98, child_142->field_98);
    auto* child_143 = self->field_14.get();
    self->field_64 = exe::Random_UniformFloatRange(1, -0.0f - child_143->field_9C, child_143->field_9C);
    botApproachTargetRef->field_54 = uniformFloatRange2;
    botApproachTargetRef->field_58 = 0.0f;
    botApproachTargetRef->field_5C = uniformFloatRange;
    botApproachTargetRef->field_41 = 1;
    auto* child_144 = self->field_14.get();
    const float x_84 = child_144->field_84;
    const float x_88 = child_144->field_88;
    const float x_8C = child_144->field_8C;
    botApproachTargetRef->field_64 = child_144->field_80;
    botApproachTargetRef->field_68 = x_84;
    Vec3 place{};
    place.y = 0.0f;
    botApproachTargetRef->field_6C = x_88;
    botApproachTargetRef->field_70 = x_8C;
    place.x = uniformFloatRange;
    place.z = uniformFloatRange2;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
}

// 9AC160
s32 BotStateKamikazeGoTowards_Enter(BotApproachKamikaze* self) {
    self->field_1D = 0;
    self->field_1C = 0;
    self->attackRange48 = 0.0f;
    exe::BotApproachKamikaze_RedrawAltitudes(self->profile);
    return exe::BotApproachKamikaze_RedrawAimError(self->profile);
}

// 9AC190
// to polish: block left with break, long
s32 BotStateKamikazeGoTowards_Tick(BotApproachKamikaze* self, u32) {
    auto* profile = self->profile->profile.get();
    s32 value{};
    if (callVirtual<bool>(profile, 23, {23}) && profile->field_C24 == 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    struct { Object_21 part; u8 rest[8]; } local4_{};
    Object_21& local4 = local4_.part;
    callVirtual(self->profile.get(), 0, {&local4});
    auto* profile2 = self->profile.get();
    auto* profile3 = profile2->profile.get();
    if (profile3->field_68.field_60 == 0) exe::EntityPose_RefreshWorld(profile3, profile2);
    auto* profile4 = self->profile.get();
    Object_20 local3{};
    local3.field_0 = float(double(local4.field_0) - profile3->field_FC);
    local3.field_8 = float(double(local4.field_8) - profile3->field_104);
    Object_18 local{};
    local.field_8 = exe::BotApproachKamikaze_DistanceToAimPoint(profile4);
    const double value2 = !(10.0 > local.field_8) ? local.field_8 : 10.0;
    const double value_8 = local3.field_8;
    self->field_18 = float(value2);
    struct { Object_19 part; u8 rest[4]; } local2_{};
    Object_19& local2 = local2_.part;
    local2.field_0 = float(std::atan2(value_8, local3.field_0));
    Math math{};
    math.field_0 = float(1.5707963705062866 - local2.field_0);
    const double value_0 = math.field_0;
    if (0.0 > value_0) math.field_0 = float(value_0 + 6.2831854820251465);
    auto* profile5 = self->profile->profile.get();
    local.field_0 = math.field_0;
    const double result = callVirtualFloat(profile5, 20);
    math.field_8 = exe::Math_SubtractWrappedAngle(math.field_0, result);
    const double value3 = !(math.field_8 > 0.0) ? -0.0 - math.field_8 : math.field_8;
    auto* profile6 = self->profile.get();
    auto* profile7 = profile6->profile.get();
    const s32 value_60 = profile7->field_68.field_60;
    local3.field_0 = float(self->field_18 * 0.20000000298023224);
    local.field_8 = float(value3);
    if (value_60 == 0) exe::EntityPose_RefreshWorld(profile7, 0);
    at<double>(&local2, 0) = profile7->field_100;
    auto* result2 = callVirtual<Object_22*>(profile6, 0, {&local4.field_C});
    math.field_8 = float(at<double>(&local2, 0) - result2->field_4);
    const double value4 = u8(value) == 0 ? 0.800000011920929 : 1.2000000476837158;
    do {
        const s32 value_1D = self->field_1D;
        auto* pitch20 = self->profile->pitch20.get();
        math.field_4 = float(value4);
        math.field_4 = float((double(math.field_4) * local.field_8 + 3.0) * pitch20->topSpeed);
        const double value_82 = math.field_8;
        if (value_1D == 0) {
            const double value5 = u8(value) == 0 ? 1.0 : 1.5;
            local2.field_0 = float(value5);
            local2.field_0 = float((value_82 - 100.0) * local2.field_0);
            const double value6 = !(local2.field_0 > math.field_4) ? local2.field_0 : math.field_4;
            const double value_18 = self->field_18;
            local2.field_0 = float(value6);
            if (!(local2.field_0 > value_18) || (u8(value) != 0 && local3.field_0 > value_82)) break;
            self->field_1D = 1;
        }
        else if (self->field_18 > math.field_4 + 50.0) {
            self->field_1D = 0;
            break;
        }
        local.field_0 = exe::Math_AddWrappedAngle(math.field_0, 0x40490fdb);
    } while (false);
    BotApproachKamikaze* profile8{};
    do {
        const s32 value_182 = bitsOf(self->profile->field_18);
        const double value7 = -math.field_8;
        pointer<Object_24>(value_182)->field_2C0 = local.field_0;
        pointer<Object_24>(value_182)->field_2CC = 2;
        at<float>(pointer<u8>(bitsOf(self->profile->field_18)), 744) = float(1.2000000476837158);
        math.field_4 = self->field_18;
        local.field_0 = float(std::atan2(value7, math.field_4));
        const s32 value_1D2 = self->field_1D;
        const double value_02 = local.field_0;
        profile8 = self->profile.get();
        self->attackRange48 = float(value_02);
        math.field_0 = float(value_02);
        if (value_1D2 == 0) {
            local2.field_0 = profile8->projTimeError64;
            const double value_4 = math.field_4;
            if (value_4 > local2.field_0 + 10.0) {
                const double value_83 = math.field_8;
                local3.field_0 = float(value_4 / profile8->field_48 * profile8->field_4C);
                local3.field_0 = float(value_83 - local3.field_0);
                const double value_03 = local3.field_0;
                double value_04{};
                if (0.0 > value_03) {
                    local3.field_0 = float(-(value_83 + value_03 * 0.800000011920929));
                    local3.field_0 = float(std::atan2(local3.field_0, value_4));
                    value_04 = local3.field_0;
                }
                else {
                    local3.field_0 = float(-(value_83 + value_03 * 0.6000000238418579));
                    local3.field_0 = float(std::atan2(local3.field_0, value_4));
                    value_04 = local3.field_0;
                }
                math.field_0 = float(value_04);
                local2.field_0 = float(double(math.field_4) / local2.field_0);
                const double interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.8f)), 0, 1.5f, s32(floatBits(0.2617994f)), local2.field_0);
                const double value_05 = local.field_0;
                local3.field_0 = float(interpolateClamped + value_05);
                at<double>(&local, 0) = value_05;
                const double interpolateClamped2 = exe::Math_InterpolateClamped(1.0f, 0, 2.0f, 0x3eb2b8c3, local2.field_0);
                local2.field_0 = float(at<double>(&local, 0) - interpolateClamped2);
                exe::Math_ClampInPlace(&math, &local2, &local3);
            }
        }
        else {
            local3.field_0 = float(double(profile8->field_4C) - math.field_8);
            local3.field_0 = float(std::atan2(local3.field_0, profile8->field_48));
            local2.field_0 = local3.field_0;
            double value_06{};
            if (-0.5235987901687622 > local2.field_0) {
                value_06 = -0.5235987901687622;
            }
            else {
                value_06 = local2.field_0;
                if (value_06 > 0.3490658700466156) {
                    math.field_0 = float(0.3490658700466156);
                    break;
                }
            }
            math.field_0 = float(value_06);
        }
    } while (false);
    if (u8(value) != 0) {
        auto* pitch202 = profile8->pitch20.get();
        at<double>(&local3, 0) = callVirtualFloat(profile8->profile.get(), 14);
        const double levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(pitch202);
        local3.field_0 = float(at<double>(&local3, 0) / levelFlightSpeed);
        local2.field_0 = exe::Math_InterpolateClamped(0.5f, -0x4120990D, s32(floatBits(1.1f)), s32(floatBits(0.08726647f)), local3.field_0);
        if (!(local2.field_0 > math.field_0)) math.field_0 = local2.field_0;
    }
    s32 value8{};
    do {
        const s32 value_183 = bitsOf(self->profile->field_18);
        pointer<Object_24>(value_183)->field_2BC = math.field_0;
        pointer<Object_24>(value_183)->field_2D0 = 1;
        if (self->field_1D == 0 && 0.4363323152065277 > local.field_8) {
            local3.field_0 = self->profile->profile->field_C64;
            s32 value9{};
            if (0.3490658700466156 > exe::Math_SubtractWrappedAngle(math.field_0, local3.field_0)) {
                value9 = 1;
            }
            else {
                value9 = 0;
            }
            local3.field_0 = float(double(value9));
            local3.field_0 = floatOf(bitsOf(local3.field_0) & 0x7FFFFFFFu);
            if (local3.field_0 != 0.0) {
                value8 = 1;
                break;
            }
        }
        value8 = 0;
    } while (false);
    self->field_1C = u8(value8);
    s32 value_184 = bitsOf(self->profile->field_18);
    pointer<Object_24>(value_184)->field_278 = float(1.0);
    pointer<Object_24>(value_184)->field_27C = 1;
    pointer<Object_24>(value_184)->field_2A8 = float(0.0);
    pointer<Object_24>(value_184)->field_2AC = 1;
    pointer<Object_24>(value_184)->field_2D8 = 0;
    if (u8(value) == 0 && self->field_1D != u8(value)) {
        value_184 = bitsOf(self->profile->field_18);
        pointer<Object_24>(value_184)->field_2E4 = 1;
    }
    auto* profile9 = self->profile.get();
    math.field_4 = self->field_18;
    const double value_42 = math.field_4;
    if (profile9->field_48 > value_42) {
        profile9->field_58 = 1;
        return value_184;
    }
    const double value10 = u8(value) == 0 ? 2000.0 : 3000.0;
    local2.field_0 = float(value10);
    if (!(local2.field_0 > value_42)) {
        profile9->field_58 = 255;
        return value_184;
    }
    profile9->field_58 = 3;
    return value_184;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_Create), "auto_ai", "BotTaskDogfight_Create", GAME_REGISTERS(BotTaskDogfight_Create)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeDogfight), "auto_ai", "BotTask_MakeDogfight", GAME_REGISTERS(BotTask_MakeDogfight)},
    {EXE_ROW(fn::ai::BotTaskDogfightFactory_Create), "auto_ai", "BotTaskDogfightFactory_Create", GAME_STDCALL(BotTaskDogfightFactory_Create)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_RegisterStateNames), "auto_ai", "BotTaskDropKamikaze_RegisterStateNames", GAME_MEMBER(BotTaskDropKamikaze_RegisterStateNames)},
    {EXE_ROW(fn::render::BSP_BotApproachKamikaze_RedrawAltitudes), "auto_ai", "BotApproachKamikaze_RedrawAltitudes", GAME_MEMBER(BotApproachKamikaze_RedrawAltitudes)},
    {EXE_ROW(fn::other::BSP_BotApproachKamikaze_ConstructBase), "auto_ai", "BotApproachKamikaze_ConstructBase", GAME_MEMBER(BotApproachKamikaze_ConstructBase)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_ConstructBase), "auto_ai", "BotApproachDropKamikaze_ConstructBase", GAME_MEMBER(BotApproachDropKamikaze_ConstructBase)},
    {EXE_ROW(fn::ai::BotPointAt4C_Get), "auto_ai", "BotPointAt4C_Get", GAME_MEMBER(BotPointAt4C_Get)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_ConstructBaseFromBag), "auto_ai", "BotApproachDropKamikaze_ConstructBaseFromBag", GAME_MEMBER(BotApproachDropKamikaze_ConstructBaseFromBag)},
    {EXE_ROW(fn::render::BSP_BotApproachKamikaze_RedrawAimError), "auto_ai", "BotApproachKamikaze_RedrawAimError", GAME_MEMBER(BotApproachKamikaze_RedrawAimError)},
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_Enter), "auto_ai", "BotStateKamikazeGoTowards_Enter", GAME_MEMBER(BotStateKamikazeGoTowards_Enter)},
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_Tick), "auto_ai", "BotStateKamikazeGoTowards_Tick", GAME_MEMBER(BotStateKamikazeGoTowards_Tick)},
};
extern "C" const x32::Fn k3a_009ABF60 = GAME_MEMBER(BotApproachKamikaze_RedrawAimError); extern "C" void k3_009ABF60(x32::Cpu& c) { k3a_009ABF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB500 = GAME_REGISTERS(BotTaskDogfight_Create); extern "C" void k3_009AB500(x32::Cpu& c) { k3a_009AB500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB570 = GAME_REGISTERS(BotTask_MakeDogfight); extern "C" void k3_009AB570(x32::Cpu& c) { k3a_009AB570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB740 = GAME_MEMBER(BotTaskDropKamikaze_RegisterStateNames); extern "C" void k3_009AB740(x32::Cpu& c) { k3a_009AB740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB850 = GAME_MEMBER(BotApproachKamikaze_RedrawAltitudes); extern "C" void k3_009AB850(x32::Cpu& c) { k3a_009AB850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB920 = GAME_MEMBER(BotApproachKamikaze_ConstructBase); extern "C" void k3_009AB920(x32::Cpu& c) { k3a_009AB920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ABAB0 = GAME_MEMBER(BotApproachDropKamikaze_ConstructBase); extern "C" void k3_009ABAB0(x32::Cpu& c) { k3a_009ABAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ABBE0 = GAME_MEMBER(BotApproachDropKamikaze_ConstructBaseFromBag); extern "C" void k3_009ABBE0(x32::Cpu& c) { k3a_009ABBE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
