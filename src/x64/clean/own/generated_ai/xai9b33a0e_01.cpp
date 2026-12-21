// xai9b33a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b33a0e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9b33a0e {
namespace {
// 9B33A0
s32 BotTaskLand_Slot5C() {
    return s32(game::exe::var::data::data_F8A438);
}

// 9B34D0
void BotApproachLand_ValidateSite(BotApproachLand* self) {
    auto* child_C = self->field_C.get();
    if (child_C && callVirtual<s32>(child_C, 93) != 0 && callVirtual<s32>(self->field_C.get(), 93) == game::exe::var::ship::moveCommand) {
        u32 local[6]{};
        auto* resolveObject = exe::CommandTarget_ResolveObject(callVirtual<CommandTarget*>(self->field_C.get(), 94, {local}));
        if (resolveObject == self->field_30.get()) {
            auto* airOps_2C = self->airOps_2C.get();
            if (airOps_2C) {
                auto* child_7C = airOps_2C->field_7C.get();
                if (child_7C && child_7C->field_5D == 0 && exe::AirOps_SquadronNotExcluded(airOps_2C, self->field_C)) return;
            }
            self->airOps_2C.address = 0;
        }
    }
    self->airOps_2C.address = 0;
    self->field_30.address = 0;
    self->airOps_34.address = 0;
}

// 9B3560
s32 BotTaskLand_IsCommandCurrent(BotTaskLand* self) {
    auto* child_C = self->field_3F8.field_C.get();
    if (!child_C || callVirtual<s32>(child_C, 93) == 0) return 2;
    if (callVirtual<s32>(self->field_3F8.field_C.get(), 93) == game::exe::var::ship::moveCommand && self->field_3F8.airOps_2C) {
        u32 local[6]{};
        auto* resolveObject = exe::CommandTarget_ResolveObject(callVirtual<CommandTarget*>(self->field_3F8.field_C.get(), 94, {local}));
        if (resolveObject == self->field_3F8.field_30.get()) return 1;
    }
    return 0;
}

// 9B35E0
void BotTaskLand_DebugDraw(BotTaskLand* self) {
    exe::function_99B6E0();
    const float x_38 = self->field_3F8.field_38;
    DebugDraw debugDraw{};
    debugDraw.field_4 = self->field_3F8.field_3C;
    const float x_60 = self->field_3F8.field_60;
    debugDraw.field_0 = x_38;
    const float x_40 = self->field_3F8.field_40;
    debugDraw.field_4 = x_60 + debugDraw.field_4;
    debugDraw.field_8 = x_40;
    const s32 value_48 = self->field_3F8.field_48;
    exe::DebugDraw_CircleWithHeading(&debugDraw, value_48, self->field_3F8.field_68, self->field_3F8.field_6C, self->field_3F8.field_70);
    exe::AirOpsHolder_DebugDrawRunwayDistances(self->field_3F8.airOps_34);
}

// 9B36C0
bool BotTaskLand_InLandingStates(BotTaskLand* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    if (botStateFollow_310 != as<BotStateFollow>(self->items_5D8) && botStateFollow_310 != as<BotStateFollow>(self->items_5F8) && botStateFollow_310 != as<BotStateFollow>(self->items_620)) {
        return false;
    }
    return true;
}

// 9B3730
bool BotTaskLand_Slot30(BotTaskLand* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    if (botStateFollow_310 != as<BotStateFollow>(self->items_620) && botStateFollow_310 != as<BotStateFollow>(self->items_5F8)) {
        return true;
    }
    return false;
}

// 9B3750
float BotTaskLand_FollowWaitValue(BotTaskLand* self) {
    auto* botStateFollow = as<BotStateFollow>(self->items_500);
    if (self->botStateFollow_310.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// 9B3770
void BotTaskLand_StateRuleParkEdge(BotTaskLand* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    if (addressOf(botStateFollow_310) != addressOf(&self->field_3F8.field_CC) && botStateFollow_310 != as<BotStateFollow>(self->items_500)) {
        if (botStateFollow_310 != as<BotStateFollow>(self->items_5B8) && botStateFollow_310 != as<BotStateFollow>(self->items_598)) {
            if (botStateFollow_310->field_18 != 0) exe::BotTaskLand_SwitchState(self, &self->field_64C);
        }
        else if (botStateFollow_310->field_18 != 0) {
            auto* pickCruiseState = exe::BotTaskLand_PickCruiseState(self);
            auto* botStateFollow_3102 = self->botStateFollow_310.get();
            if (pickCruiseState != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(pickCruiseState);
                callVirtual(pickCruiseState, 1 /* Provisional */);
            }
        }
    }
}

// 9B37F0
void BotApproachLand_Save(BotApproachLand* self, ArchiveWriterRef* archiveWriterRef) {
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_airBaseEntity, 4, self->field_30});
    Object_13 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_updateLandQueueTimer);
    exe::TimeFreqPair_Write(&self->field_AC, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_approachAngle, 2, self->field_54});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_approachPitch, 2, self->field_58});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_standbyheightadd, 2, self->field_60});
}

// 9B3900
void BotApproachLand_Update(BotApproachLand* self, s32 arg1, float x2) {
    auto* validateSite = exe::BotApproachLand_ValidateSite(self);
    struct { CommandTarget part; u8 rest[20]; } commandTarget_{};
    CommandTarget& commandTarget = commandTarget_.part;
    if (self->airOps_2C) {
        auto* child_C = self->field_C.get();
        if (child_C) {
            validateSite = callVirtual<Object_5*>(child_C, 69);
            if (validateSite) {
                auto* resolveObject = as<Object_5>(::weapons::director::ordersOf(callVirtual<WeaponDirector*>(self->field_C.get(), 69)).slots[0].target.resolve());
                if (!resolveObject) {
                    validateSite = resolveObject;
                }
                else {
                    validateSite = self->field_30.get();
                    if (validateSite && resolveObject != validateSite) {
                        validateSite = self->field_C->field_3D0.get();
                        if (validateSite) {
                            validateSite = call<Object_5*>(u32(validateSite->field_72C->field_38), &validateSite->field_72C);
                            if (u8(addressOf(validateSite)) != 0) {
                                auto* result = callVirtual<WeaponDirector*>(self->field_C.get(), 69);
                                exe::WeaponDirector_RaiseCommandStage(result, 1);
                                validateSite = exe::WeaponDirector_IssueCommand(result, game::exe::var::ship::moveCommand, exe::CommandTarget_FromEntity(&commandTarget, resolveObject, 0));
                            }
                        }
                    }
                }
            }
        }
        auto* entityPose_4 = self->entityPose_4.get();
        if (entityPose_4->worldValid == 0) validateSite = exe::EntityPose_RefreshWorld(entityPose_4, validateSite);
        self->field_68 = entityPose_4->field_FC;
        self->field_6C = entityPose_4->field_100;
        self->field_70 = entityPose_4->field_104;
        if (!(self->botTask_18->field_268 & 1)) {
            const float x = self->field_64 + x2;
            self->field_64 = x;
            if (x > 6.0f) {
                const float x_60 = self->field_60;
                if (x_60 > 0.0f) {
                    const float x3 = x_60 - x2 * 6e+01f;
                    self->field_60 = x3;
                    if (0.0f > x3) self->field_60 = 0.0f;
                }
            }
        }
        else {
            auto* entityPose_42 = self->entityPose_4.get();
            self->field_60 = 5e+01f * x2 + self->field_60;
            if (entityPose_42->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_42, validateSite);
            float x4 = entityPose_42->field_100 + 5e+01f - self->field_3C;
            const float x_602 = self->field_60;
            if (x4 > x_602) x4 = x_602;
            self->field_60 = x4;
            self->field_64 = 0.0f;
        }
        if (self->entityPose_4->field_904 == 0) {
            if (u8(arg1) != 0) {
                exe::BotApproachLand_Geometry(self, 1);
                exe::BotTask_SetOwner25C(self->botTask_18, self->field_30);
            }
            const float x_B0 = self->field_B0;
            if (x2 >= x_B0) {
                self->field_B0 = x_B0 + self->field_AC.field_0 - x2;
                exe::AirOps_RequestLanding(self->airOps_34, self->entityPose_4, &self->field_38);
            }
            else {
                self->field_B0 = x_B0 - x2;
            }
        }
    }
}

// 9B3B90
void BotTaskLand_Save(BotTaskLand* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    auto* botApproachLand = &self->field_3F8;
    exe::BotApproachLand_Save(botApproachLand, archiveWriterRef);
    Object_13 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_state_moveTo);
    exe::BotApproach_SaveAltitudeLeg(&botApproachLand->field_CC, local.field_0, local.field_4, local.field_8);
    exe::BotStateRegistry_WriteCurrent(advance(&self->field_3F8, 184), &self->field_30C, archiveWriterRef);
}

// 9B3C00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9B3C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ecx;
    word8 = esi;
    esi = ecx;
    enter(c, entry - 8, game::exe::fn::settings::tuning, game::exe::fn::other::BSP_BotStateLandBegin_FinalRule + 0x9);  // GameTuning_GetSingleton
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(ecx + 0xA8));
    fpu.push(memory<float>(ecx + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x4F0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9B3C4E;
    eax = ecx;
    eax = memory<u32>(eax + 4);
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 8, eax, game::exe::fn::other::BSP_BotStateLandBegin_FinalRule + 0x45);
    if (u8(eax) == 0) goto at9B3C4E;
    eax = 0;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
at9B3C4E:
    eax = 1;
    esi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskLand_Slot5C), "auto_ai", "BotTaskLand_Slot5C", GAME_STDCALL(BotTaskLand_Slot5C)},
    {EXE_ROW(fn::other::BSP_BotApproachLand_ValidateSite), "auto_ai", "BotApproachLand_ValidateSite", GAME_MEMBER(BotApproachLand_ValidateSite)},
    {EXE_ROW(fn::ai::BotTaskLand_IsCommandCurrent), "auto_ai", "BotTaskLand_IsCommandCurrent", GAME_MEMBER(BotTaskLand_IsCommandCurrent)},
    {EXE_ROW(fn::ai::BotTaskLand_DebugDraw), "auto_ai", "BotTaskLand_DebugDraw", GAME_MEMBER(BotTaskLand_DebugDraw)},
    {EXE_ROW(fn::ai::BotTaskLand_InLandingStates), "auto_ai", "BotTaskLand_InLandingStates", GAME_MEMBER(BotTaskLand_InLandingStates)},
    {EXE_ROW(fn::ai::BotTaskLand_Slot30), "auto_ai", "BotTaskLand_Slot30", GAME_MEMBER(BotTaskLand_Slot30)},
    {EXE_ROW(fn::ai::BotTaskLand_FollowWaitValue), "auto_ai", "BotTaskLand_FollowWaitValue", GAME_MEMBER(BotTaskLand_FollowWaitValue)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_StateRuleParkEdge), "auto_ai", "BotTaskLand_StateRuleParkEdge", GAME_MEMBER(BotTaskLand_StateRuleParkEdge)},
    {EXE_ROW(fn::other::BSP_BotApproachLand_Save), "auto_ai", "BotApproachLand_Save", GAME_MEMBER(BotApproachLand_Save)},
    {EXE_ROW(fn::other::BSP_BotApproachLand_Update), "auto_ai", "BotApproachLand_Update", GAME_MEMBER(BotApproachLand_Update)},
    {EXE_ROW(fn::ai::BotTaskLand_Save), "auto_ai", "BotTaskLand_Save", GAME_MEMBER(BotTaskLand_Save)},
    {EXE_ROW(fn::other::BSP_BotStateLandBegin_FinalRule), "auto_ai", "BotStateLandBegin_FinalRule", enter_9B3C00},
};
extern "C" const x32::Fn k3a_009B3770 = GAME_MEMBER(BotTaskLand_StateRuleParkEdge); extern "C" void k3_009B3770(x32::Cpu& c) { k3a_009B3770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B34D0 = GAME_MEMBER(BotApproachLand_ValidateSite); extern "C" void k3_009B34D0(x32::Cpu& c) { k3a_009B34D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B37F0 = GAME_MEMBER(BotApproachLand_Save); extern "C" void k3_009B37F0(x32::Cpu& c) { k3a_009B37F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B3900 = GAME_MEMBER(BotApproachLand_Update); extern "C" void k3_009B3900(x32::Cpu& c) { k3a_009B3900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B3C00 = enter_9B3C00; extern "C" void k3_009B3C00(x32::Cpu& c) { k3a_009B3C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
