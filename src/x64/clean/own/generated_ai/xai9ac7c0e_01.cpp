// xai9ac7c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ac7c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ac7c0e {
namespace {
// 9AC7C0
void BotStateKamikazeGoTowards_DebugDraw(BotApproachKamikaze* self) {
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

// 9AC8D0
bool BotStateKamikazeAim_Enter(BotApproachKamikaze* self) {
    part<u8>(self->field_18, 0) = 0;
    self->field_1C = 0.0f;
    const bool yes = 0.0f > at<float>(self->profile->profile, 3176);
    self->attackRange48 = 0.0f;
    part<u8>(self->field_18, 1) = yes;
    self->climbAlt4c = 1.0f;
    return yes;
}

// 9AC910
void BotStateKamikazeAim_Tick(BotApproachKamikaze* self, float x1) {
    auto* profile = self->profile.get();
    auto* profile2 = as<EntityPose>(profile->profile.get());
    if (profile2->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(profile2, profile);
        profile2->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&profile2->field_110, &profile2->world);
    }
    Vector3f vector3f{};
    callVirtual(self->profile.get(), 0, {&vector3f});
    exe::Vector3f_TransformAffinePoint(&vector3f, &vector3f.field_C, &profile2->field_110);
    const float x_14 = vector3f.field_14;
    const float x_142 = vector3f.field_14;
    self->profile->field_58 = 0;
    auto* profile3 = self->profile.get();
    const s32 value = at<u8>(profile3->profile, 3108);
    vector3f.field_8 = x_142;
    s32 value2 = value == 0;
    const u32 value3 = u8(value2) * 0x1000000;
    if (3e+01f > x_14) vector3f.field_8 = 3e+01f;
    const float x_8 = vector3f.field_8;
    vector3f.field_0 = vector3f.field_C / x_8;
    vector3f.field_4 = vector3f.field_10 / x_8;
    const float x = self->attackRange48 - x1;
    self->attackRange48 = x;
    if (0.0f > x) {
        auto* child_14 = profile3->field_14.get();
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), 1.25f);
        self->attackRange48 = uniformFloatRange * child_14->field_A8;
        auto* child_142 = self->profile->field_14.get();
        const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, child_142->field_A0, child_142->field_A4);
        value2 = value3 >> 24;
        self->climbAlt4c = uniformFloatRange2;
    }
    const float x_0 = vector3f.field_0;
    Object_8* child_18{};
    if (part<u8>(self->field_18, 0) == 0) {
        float x2 = x_0 * 2e+01f * self->climbAlt4c;
        if (-1.0f > x2) {
            x2 = -1.0f;
        }
        else if (x2 > 1.0f) x2 = 1.0f;
        const float x3 = vector3f.field_4 * 15.0f;
        auto* child_182 = self->profile->field_18.get();
        child_182->field_284 = x2;
        child_182->field_288 = 1;
        child_182->field_2D4 = 0;
        float x4 = x3 * self->climbAlt4c;
        if (-1.0f > x4) {
            x4 = -1.0f;
        }
        else if (x4 > 1.0f) x4 = 1.0f;
        auto* child_183 = self->profile->field_18.get();
        child_183->field_29C = x4;
        child_183->field_2A0 = 1;
        child_183->field_2D0 = 0;
        child_18 = self->profile->field_18.get();
        child_18->field_2C4 = 0.0f;
    }
    else {
        float x5 = x_0 * 36.0f * self->climbAlt4c;
        if (-1.0f > x5) {
            x5 = -1.0f;
        }
        else if (x5 > 1.0f) x5 = 1.0f;
        const float x6 = vector3f.field_4 * 24.0f;
        auto* child_184 = self->profile->field_18.get();
        child_184->field_284 = x5;
        child_184->field_288 = 1;
        child_184->field_2D4 = 0;
        float x7 = x6 * self->climbAlt4c;
        if (-1.0f > x7) {
            x7 = -1.0f;
        }
        else if (x7 > 1.0f) x7 = 1.0f;
        auto* child_185 = self->profile->field_18.get();
        child_185->field_29C = x7;
        child_185->field_2A0 = 1;
        child_185->field_2D0 = 0;
        const float x8 = u8(value2) == 0 ? 5.0f : 12.0f;
        auto* profile4 = self->profile.get();
        float x9 = x8 - profile4->field_60;
        const float x10 = part<u8>(self->field_18, 1) == 0 ? -1.0f : 1.0f;
        if (1.0f > x9) x9 = 1.0f;
        child_18 = profile4->field_18.get();
        child_18->field_2C4 = x9 * x10 * 0.06f;
    }
    child_18->field_2CC = 1;
    if (part<u8>(self->field_18, 1) == 0) {
        if (-0.34906587f > at<float>(self->profile->profile, 3176)) part<u8>(self->field_18, 1) = 1;
    }
    else if (at<float>(self->profile->profile, 3176) > 0.34906587f) part<u8>(self->field_18, 1) = 0;
    auto* child_186 = self->profile->field_18.get();
    child_186->field_278 = 1.0f;
    child_186->field_27C = 1;
    child_186->field_2A8 = 0.0f;
    child_186->field_2AC = 1;
    child_186->field_2D8 = 0;
    float x11 = u8(value2) == 0 ? 0.035f : 0.025f;
    const float distanceToAimPoint = exe::BotApproachKamikaze_DistanceToAimPoint(self->profile);
    if (1e+03f > distanceToAimPoint) x11 = !(2e+02f > distanceToAimPoint) ? 1e+03f / distanceToAimPoint * x11 : 1e+03f / 2e+02f * x11;
    auto* profile5 = self->profile.get();
    if (profile5->projTimeError64 > distanceToAimPoint) {
        const float x_02 = vector3f.field_0;
        if (x11 > x_02) {
            const float x12 = -x11;
            if (x_02 > x12) {
                const float x_4 = vector3f.field_4;
                if (x11 > x_4 && x_4 > x12) {
                    if (part<u8>(self->field_18, 0) == 0) {
                        const float x13 = self->field_1C + x1;
                        self->field_1C = x13;
                        if (x13 > 3.0f) part<u8>(self->field_18, 0) = 1;
                        if (part<u8>(self->field_18, 0) == 0) return;
                    }
                    profile5->field_18->field_2E4 = 1;
                    return;
                }
            }
        }
    }
    self->field_1C = 0.0f;
}

// 9ACE50
void BotTaskKamikaze_DestructApproachBlock(BotTaskKamikaze* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_280, extra);
    exe::LandSharedState_Destroy(&self->field_25C, extra);
    auto* landSharedState = &self->field_1C4;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    auto* landSharedState2 = &self->field_12C;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    exe::LandMoveToState_Destroy(&self->field_F0);
    auto* botStateRegistry = !self ? nullptr : &self->field_DC;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_68);
}

// 9ACFB0
void BotStateDropKamikazeAttackRun_Enter(BotApproachDropKamikaze* self) {
    self->field_18 = 0.0f;
}

// 9AD180
void BotStateDropKamikazeFollow_Enter(BotApproachDropKamikaze* self) {
    self->field_A0 = 0;
    self->field_98.field_0 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* planeSquadron_C = self->roundsPending2c.field_0->planeSquadron_C.get();
    planeSquadron_C->field_3E4 = 3;
    exe::PlaneSquadron_AssignFormationIndices(planeSquadron_C);
    self->field_8C = 1.0f;
    self->field_9C = exe::PlaneClass_LevelFlightSpeed(self->roundsPending2c.field_0->planeClass_8);
}

// 9AD1E0
s32 thunk_BSP_BotStateFollow_Exit(BotApproachDropKamikaze* self) {
    return exe::BotStateFollow_Exit(self);
}

// 9AD1F0
// to polish: block left with break
void BotStateDropKamikazeFollow_Tick(BotApproachDropKamikaze* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    if (self->field_A0 != 0) return;
    auto* child_0 = self->roundsPending2c.field_0.get();
    auto* math = &self->field_98;
    if (!(self->field_98.field_0 > 0.0f)) {
        if (child_0->planeSquadron_C->carrier != 0) child_0->field_BC = 3;
        const s32 local2 = bitsOf(local);
        self->field_8C = 1.0f;
        exe::BotStateFollow_Tick(self, local2);
        self->roundsPending2c.field_0->field_1C->field_40 = 0.0f;
        return;
    }
    bool leave{};
    do {
        child_0->field_BC = 1;
        local = math->field_0 - local;
        const float local3 = local;
        math->field_0 = local3;
        leave = false;
        if (!(0.0f >= local3)) {
            auto* child_18 = self->roundsPending2c.field_0->field_18.get();
            child_18->field_2C4 = 0.0f;
            child_18->field_2CC = 1;
            auto* child_182 = self->roundsPending2c.field_0->field_18.get();
            child_182->field_2BC = 0.08726647f;
            child_182->field_2D0 = 2;
            auto* unit_4 = self->roundsPending2c.field_0->unit_4.get();
            float x_C68 = unit_4->field_C68;
            if (!(x_C68 > 0.0f)) x_C68 = -0.0f - x_C68;
            if (0.2617994f > x_C68) {
                float x_C64 = unit_4->field_C64;
                if (!(x_C64 > 0.0f)) x_C64 = -0.0f - x_C64;
                if (0.2617994f > x_C64) break;
            }
            local = 1.0f;
            math->field_0 = exe::Math_MaxFloatByRef(math, &local);
            leave = true;
        }
    } while (false);
    if (!leave) {
        self->field_A0 = 1;
        exe::Unit_RequestOrdnanceRelease(self->roundsPending2c.field_0->unit_4);
        auto* child_02 = self->roundsPending2c.field_0.get();
        --child_02->field_2C;
    }
    auto* child_183 = self->roundsPending2c.field_0->field_18.get();
    child_183->field_2B4 = self->field_9C;
    child_183->field_2D8 = 1;
    child_183->field_2B0 = 0;
    auto* child_184 = self->roundsPending2c.field_0->field_18.get();
    child_184->field_2BC = 0.08726647f;
    child_184->field_2D0 = 2;
}

// 9AD390
void BotStateFollow_DestructBody2(BotStateFollow* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// 9AD430
s32 BotStateDropKamikazeGoAway_Enter(BotApproachDropKamikaze* self) {
    s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) {
        value = ((value - 1) | 0xFFFFFFFEu) + 1;
        yes = value == 0;
    }
    if (yes) {
        self->field_1C = -1.0f;
        return value;
    }
    self->field_1C = 1.0f;
    return value;
}

// 9AD460
Object_18* BotStateDropKamikazeGoAway_Exit(BotApproachDropKamikaze* self) {
    auto* child_0 = self->roundsPending2c.field_0.get();
    child_0->field_18->field_2E8 = 1.0f;
    return child_0;
}

// 9AD480
Object_21* BotStateDropKamikazeGoAway_Tick(BotApproachDropKamikaze* self, u32) {
    auto* child_0 = self->roundsPending2c.field_0.get();
    auto* pilotBot = &self->roundsPending2c;
    s32 value{};
    if (child_0->planeSquadron_C->field_369 != 0 && g_E17BF2 != 0 && child_0->field_C1 != 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    part<u8>(self->field_18, 0) = u8(value);
    auto* child_18 = child_0->field_18.get();
    child_18->field_278 = 1.0f;
    child_18->field_27C = 1;
    child_18->field_2A8 = 0.0f;
    child_18->field_2AC = 1;
    child_18->field_2D8 = 0;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->field_0->field_A8, 1.0f);
    auto* child_02 = pilotBot->field_0.get();
    auto* unit_4 = child_02->unit_4.get();
    const s32 value_B4 = child_02->field_B4;
    const s32 value_AC = child_02->field_AC;
    u32 local[3]{};
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_02, 0, {local}), unit_4, value_AC, &self->field_1C, value_B4, 1.0f);
    auto* child_182 = pilotBot->field_0->field_18.get();
    child_182->field_2C0 = flyToPointHeading;
    child_182->field_2CC = 2;
    auto* child_183 = pilotBot->field_0->field_18.get();
    child_183->field_2E8 = 0.5f;
    pilotBot->field_0->field_1C->field_40 = 0.0f;
    return child_183;
}

// ---- functions whose arguments come in registers
void enter_9ACE50(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskKamikaze_DestructApproachBlock(incoming<BotTaskKamikaze*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9AD390(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateFollow_DestructBody2(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_DebugDraw), "auto_ai", "BotStateKamikazeGoTowards_DebugDraw", GAME_MEMBER(BotStateKamikazeGoTowards_DebugDraw)},
    {EXE_ROW(fn::ai::BotStateKamikazeAim_Enter), "auto_ai", "BotStateKamikazeAim_Enter", GAME_MEMBER(BotStateKamikazeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateKamikazeAim_Tick), "auto_ai", "BotStateKamikazeAim_Tick", GAME_MEMBER(BotStateKamikazeAim_Tick)},
    {s32(game::exe::fn::ai::BSP_BotTaskKamikaze_DestructApproachBlock), "auto_ai", "BotTaskKamikaze_DestructApproachBlock", enter_9ACE50},
    {EXE_ROW(fn::ai::BotStateDropKamikazeAttackRun_Enter), "auto_ai", "BotStateDropKamikazeAttackRun_Enter", GAME_MEMBER(BotStateDropKamikazeAttackRun_Enter)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeFollow_Enter), "auto_ai", "BotStateDropKamikazeFollow_Enter", GAME_MEMBER(BotStateDropKamikazeFollow_Enter)},
    {EXE_ROW(fn::ai::thunk_BSP_BotStateFollow_Exit), "auto_ai", "thunk_BSP_BotStateFollow_Exit", GAME_MEMBER(thunk_BSP_BotStateFollow_Exit)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeFollow_Tick), "auto_ai", "BotStateDropKamikazeFollow_Tick", GAME_MEMBER(BotStateDropKamikazeFollow_Tick)},
    {s32(game::exe::fn::other::BSP_BotStateFollow_DestructBody2), "auto_ai", "BotStateFollow_DestructBody2", enter_9AD390},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Enter), "auto_ai", "BotStateDropKamikazeGoAway_Enter", GAME_MEMBER(BotStateDropKamikazeGoAway_Enter)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Exit), "auto_ai", "BotStateDropKamikazeGoAway_Exit", GAME_MEMBER(BotStateDropKamikazeGoAway_Exit)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Tick), "auto_ai", "BotStateDropKamikazeGoAway_Tick", GAME_MEMBER(BotStateDropKamikazeGoAway_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009ACE50 = &::game::xai9ac7c0e::enter_9ACE50; extern "C" void k3_009ACE50(x32::Cpu& c) { k3a_009ACE50(c); }   // K3 direct target (batch 6: adapter of this module)
