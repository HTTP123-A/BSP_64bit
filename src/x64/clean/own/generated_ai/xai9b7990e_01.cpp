// xai9b7990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b7990e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b7990e {
namespace {
// 9B7990
BotTaskLevelBomb* BotTaskLevelBomb_Construct(BotTaskLevelBomb* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 4);
    auto* botApproachLevelBomb = &self->field_3F8;
    exe::BotApproachLevelBomb_Construct(botApproachLevelBomb, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->field_0 = 0xd20210;
    botApproachLevelBomb->speedRatio24.address = addressOf(pointer<s32>(kTable_BotTaskLevelBomb));
    self->field_4D4 = kTable_BotTaskLevelBomb_;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(unit_3FC);
    auto* botStateLevelBombPrepare = &self->field_4E8;
    if (!isSquadronFlightLeader) botStateLevelBombPrepare = advance(&self->field_4E8, 76);
    self->botStateLevelBombPrepare_310.address = addressOf(botStateLevelBombPrepare);
    callVirtual(botStateLevelBombPrepare, 1);
    exe::BotApproach_BindToTask(botApproachLevelBomb, self);
    return self;
}

// 9B7AB0
bool BotStateLevelBombGoAway_IsClear(BotStateLevelBombGoAway* self) {
    auto* child_4 = self->field_4.get();
    if ((child_4->field_C->field_369 == 0 || g_E17BF2 == 0 || child_4->field_CE != 0) && child_4->field_BC > self->field_18) {
        return true;
    }
    return false;
}

// 9B7B10
bool BotStateLevelBombAim_ShouldRelease(BotStateLevelBombAim* self) {
    if (self->field_18 == 0 && (self->field_19 == 0 || self->field_4->field_C->field_3AE == 0)) return false;
    return true;
}

// 9B7B40
bool BotStateLevelBombAim_ShouldAbort(BotStateLevelBombAim* self) {
    if (self->field_19 != 0 && self->field_4->field_C->field_3AE == 0) return true;
    return false;
}

// 9B7B60
s32 Static00F8A474_Get() {
    return 0xf8a474;
}

// 9B7B70
// to polish: 3 places without a name
bool BotTaskLevelBomb_IsAttackState(BotTaskLevelBomb* self, BotStateLevelBombPrepare* botStateLevelBombPrepare) {
    if (botStateLevelBombPrepare != &self->field_5CC && botStateLevelBombPrepare != advance(&self->field_5CC, 40) && botStateLevelBombPrepare != advance(&self->field_5CC, 68) && botStateLevelBombPrepare != &self->field_6B4 && botStateLevelBombPrepare != advance(&self->field_6B4, 36)) {
        return false;
    }
    return true;
}

// 9B7BB0
s32 BotTaskLevelBomb_CommandClass() {
    return 0xe08f28;
}

// 9B7BD0
s32 BotTaskLevelBomb_GetName() {
    return kText_LevelBomb;
}

// 9B8100
void BotStateLevelBombPrepare_ArmReleaseTimer(BotStateLevelBombPrepare* self) {
    self->field_98 = 5.0f;
    float result = callVirtualFloat(self->field_4->unit_4.get(), 14);
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->field_4->planeClass_8);
    if (levelFlightSpeed > result) result = levelFlightSpeed;
    self->field_9C = result;
    auto* child_4 = self->field_4.get();
    child_4->field_A8 = exe::Unit_LongestRackStickTime(child_4->unit_4) * 0.85f;
}

// 9B81F0
s32 BotTaskLevelBomb_IsCommandStillValid(BotTaskLevelBomb* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_404, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == 0xe08f28 || exe::WeaponDirector_CurrentCommand(result) == 0xe08f78)) {
        const s32 resolveObject = exe::CommandTarget_ResolveObject(exe::EntityCommand_ActiveTargetDescriptor(result));
        const s32 value_440 = self->field_440;
        if (value_440 == 0 || resolveObject == value_440) return 1;
    }
    return 0;
}

// 9B8260
void BotTaskLevelBomb_DebugDraw(BotTaskLevelBomb* self) {
    exe::function_99B6E0();
    const u32 global_F8A46C = g_F8A46C;
    if (!(global_F8A46C & 1)) {
        const u32 value = global_F8A46C | 1;
        g_F8A46C = value;
        g_F8A45C = 1.0f;
        g_F8A460 = 0.0f;
        g_F8A464 = 0.0f;
        g_F8A468 = 1.0f;
        if (!(value & 1)) {
            g_F8A46C = value | 1;
            g_F8A45C = 1.0f;
            g_F8A460 = 0.0f;
            g_F8A464 = 0.0f;
            g_F8A468 = 1.0f;
        }
    }
    exe::DebugDraw_WireSphereMarker(&self->field_4C8, 0xF8A45Cu, 1e+01f, 0xF8A45Cu, 0);
    const u32 global_F8A458 = g_F8A458;
    if (!(global_F8A458 & 1)) {
        const u32 value2 = global_F8A458 | 1;
        g_F8A458 = value2;
        g_F8A448 = 1.0f;
        g_F8A44C = 1.0f;
        g_F8A450 = 1.0f;
        g_F8A454 = 1.0f;
        if (!(value2 & 1)) {
            g_F8A458 = value2 | 1;
            g_F8A448 = 1.0f;
            g_F8A44C = 1.0f;
            g_F8A450 = 1.0f;
            g_F8A454 = 1.0f;
        }
    }
    u32 local[3]{};
    exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(*self->field_3F8.speedRatio24.get()), &self->field_3F8, {local}), 0xF8A448u, 1e+01f, 0xF8A448u, 0);
}

// 9B83D0
bool BotTaskLevelBomb_OfferReleaseOrder(BotTaskLevelBomb* self) {
    if (self->field_4C6 != 0) {
        auto* unit_3FC = self->unit_3FC.get();
        if (unit_3FC && callVirtual<bool>(&unit_3FC->field_72C, 14)) {
            ++self->field_424;
            auto* botStateLevelBombPrepare = advance(&self->field_5CC, 68);
            if (self->botStateLevelBombPrepare_310.get() == botStateLevelBombPrepare) {
                exe::BotStateLevelBombPrepare_ArmReleaseTimer(botStateLevelBombPrepare);
            }
        }
    }
    return true;
}

x32::Rep rows[] = {
    {0x9B7990, "auto_ai", "BotTaskLevelBomb_Construct", GAME_MEMBER(BotTaskLevelBomb_Construct)},
    {0x9B7AB0, "auto_ai", "BotStateLevelBombGoAway_IsClear", GAME_MEMBER(BotStateLevelBombGoAway_IsClear)},
    {0x9B7B10, "auto_ai", "BotStateLevelBombAim_ShouldRelease", GAME_MEMBER(BotStateLevelBombAim_ShouldRelease)},
    {0x9B7B40, "auto_ai", "BotStateLevelBombAim_ShouldAbort", GAME_MEMBER(BotStateLevelBombAim_ShouldAbort)},
    {0x9B7B60, "auto_ai", "Static00F8A474_Get", GAME_STDCALL(Static00F8A474_Get)},
    {0x9B7B70, "auto_ai", "BotTaskLevelBomb_IsAttackState", GAME_MEMBER(BotTaskLevelBomb_IsAttackState)},
    {0x9B7BB0, "auto_ai", "BotTaskLevelBomb_CommandClass", GAME_STDCALL(BotTaskLevelBomb_CommandClass)},
    {0x9B7BD0, "auto_ai", "BotTaskLevelBomb_GetName", GAME_STDCALL(BotTaskLevelBomb_GetName)},
    {0x9B8100, "auto_ai", "BotStateLevelBombPrepare_ArmReleaseTimer", GAME_MEMBER(BotStateLevelBombPrepare_ArmReleaseTimer)},
    {0x9B81F0, "auto_ai", "BotTaskLevelBomb_IsCommandStillValid", GAME_MEMBER(BotTaskLevelBomb_IsCommandStillValid)},
    {0x9B8260, "auto_ai", "BotTaskLevelBomb_DebugDraw", GAME_MEMBER(BotTaskLevelBomb_DebugDraw)},
    {0x9B83D0, "auto_ai", "BotTaskLevelBomb_OfferReleaseOrder", GAME_MEMBER(BotTaskLevelBomb_OfferReleaseOrder)},
};
extern "C" const x32::Fn k3a_009B7990 = GAME_MEMBER(BotTaskLevelBomb_Construct); extern "C" void k3_009B7990(x32::Cpu& c) { k3a_009B7990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B8100 = GAME_MEMBER(BotStateLevelBombPrepare_ArmReleaseTimer); extern "C" void k3_009B8100(x32::Cpu& c) { k3a_009B8100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7AB0 = GAME_MEMBER(BotStateLevelBombGoAway_IsClear); extern "C" void k3_009B7AB0(x32::Cpu& c) { k3a_009B7AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7B10 = GAME_MEMBER(BotStateLevelBombAim_ShouldRelease); extern "C" void k3_009B7B10(x32::Cpu& c) { k3a_009B7B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7B40 = GAME_MEMBER(BotStateLevelBombAim_ShouldAbort); extern "C" void k3_009B7B40(x32::Cpu& c) { k3a_009B7B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B7B70 = GAME_MEMBER(BotTaskLevelBomb_IsAttackState); extern "C" void k3_009B7B70(x32::Cpu& c) { k3a_009B7B70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
