// xai9ae060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ae060e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9ae060e {
namespace {
// 9AE060
void BotStateDropKamikazeFollow_ArmRelease(BotStateDropKamikazeFollow* self) {
    self->field_98 = 3.0f;
    const float result = callVirtualFloat(self->field_4->field_4.get(), 14);
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->field_4->planeClass_8);
    if (!(levelFlightSpeed > result)) {
        self->field_9C = result;
        return;
    }
    self->field_9C = levelFlightSpeed;
}

// 9AE140
s32 BotTaskDropKamikaze_CommandStillValid(BotTaskDropKamikaze* self) {
    auto* pilotControl_C = self->field_3F8.pilotControl_C.get();
    if (!pilotControl_C) return 2;
    auto* result = callVirtual<WeaponDirector*>(pilotControl_C, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::cmdBombKamikaze || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        auto* resolveObject = as<Object_9>(::weapons::director::activeTarget(result).resolve());
        auto* child_48 = self->field_3F8.field_48.get();
        if (!child_48 || resolveObject == child_48) return 1;
    }
    return 0;
}

// 9AE1B0
bool BotTaskDropKamikaze_ShouldBreakOff(BotTaskDropKamikaze* self) {
    if (exe::BotTask_BreakOffAllowedForUnit(self)) {
        auto* child_48 = self->field_3F8.field_48.get();
        if (!child_48 || child_48->field_5D != 0 || (self->field_3F8.pilotControl_C->field_369 == 0 || g_E17BF2 == 0) && (!exe::BotTaskDropKamikaze_IsAttackState(self, self->botStateDropKamikazeFollow_310) || self->field_3F8.field_C1 == 0)) {
            return true;
        }
    }
    return false;
}

// 9AE210
// to polish: 3 places without a name
bool BotTaskDropKamikaze_ManualRelease(BotTaskDropKamikaze* self) {
    if (self->field_3F8.field_C1 != 0) {
        auto* roundsPending2c = self->field_3F8.roundsPending2c.get();
        if (roundsPending2c && callVirtual<bool>(advance(roundsPending2c, 1836), 14)) {
            ++self->field_3F8.field_2C;
            auto* botStateDropKamikazeFollow = &self->field_5C0;
            if (self->botStateDropKamikazeFollow_310.get() == botStateDropKamikazeFollow) {
                exe::BotStateDropKamikazeFollow_ArmRelease(botStateDropKamikazeFollow);
            }
        }
    }
    return true;
}

// 9AE260
float BotTaskDropKamikaze_WaitValue(BotTaskDropKamikaze* self) {
    auto* botStateDropKamikazeFollow_310 = self->botStateDropKamikazeFollow_310.get();
    auto* botStateDropKamikazeFollow = &self->field_50C;
    if (botStateDropKamikazeFollow_310 == botStateDropKamikazeFollow) {
        return exe::BotStateFollow_WaitValue(botStateDropKamikazeFollow);
    }
    auto* botStateDropKamikazeFollow2 = &self->field_5C0;
    if (botStateDropKamikazeFollow_310 != botStateDropKamikazeFollow2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateDropKamikazeFollow2);
}

// 9AE2D0
void BotApproachDropKamikaze_Save(BotApproachDropKamikaze* self, ArchiveWriterRef* archiveWriterRef) {
    Object_13 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_Save(&self->field_30, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_startDist, 2, self->field_AC});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_attackDist, 2, self->field_B0});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetDist, 2, self->field_B4});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_insideAttackRange, 3, self->field_C0});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_targetHdg, 2, self->field_B8});
    callVirtual(archiveWriterRef, 3 /* ForwardSlot0C */, {0, kText_currentAvoidFlag, 1, self->field_BC});
}

// 9AE4C0
void BotTaskDropKamikaze_Save(BotTaskDropKamikaze* self, ArchiveWriterRef* archiveWriterRef) {
    exe::BotTask_SaveBase(self, archiveWriterRef);
    auto* botApproachDropKamikaze = &self->field_3F8;
    exe::BotApproachDropKamikaze_Save(botApproachDropKamikaze, archiveWriterRef);
    Object_13 local{};
    exe::ArchiveWriterRef_Open(archiveWriterRef, &local, 0, kText_state_moveTo);
    exe::BotApproach_SaveAltitudeLeg(&botApproachDropKamikaze->field_D8, local.field_0, local.field_4, local.field_8);
    exe::BotStateRegistry_WriteCurrent(advance(&self->field_3F8, 196), &self->field_30C, archiveWriterRef);
}

// 9AE530
void BotTaskDropKamikaze_EnterEngagedState(BotTaskDropKamikaze* self) {
    auto* roundsPending2c = self->field_3F8.roundsPending2c.get();
    if (roundsPending2c->field_C25 == 0) {
        if (self->field_3F8.pilotControl_C->field_370 == 0) {
            auto* botStateDropKamikazeFollow_310 = self->botStateDropKamikazeFollow_310.get();
            auto* botStateDropKamikazeFollow = &self->field_5C0;
            if (botStateDropKamikazeFollow != botStateDropKamikazeFollow_310) {
                if (botStateDropKamikazeFollow_310) callVirtual(botStateDropKamikazeFollow_310, 2);
                self->botStateDropKamikazeFollow_310.address = addressOf(botStateDropKamikazeFollow);
                callVirtual(botStateDropKamikazeFollow, 1);
            }
        }
        else if (self->field_3F8.field_C1 == 0) {
            if (!exe::Unit_IsSquadronFlightLeader(roundsPending2c)) {
                exe::BotTaskDropKamikaze_SetState(self, &self->field_664);
            }
            else {
                exe::BotTaskDropKamikaze_SetState(self, advance(&self->field_708, 36));
            }
        }
        else if (self->field_3F8.field_C0 == 0) {
            exe::BotTaskDropKamikaze_SetState(self, &self->field_50C.field_98);
        }
        else {
            exe::BotTaskDropKamikaze_SetState(self, &self->field_708);
        }
    }
    else {
        auto* botStateDropKamikazeFollow_3102 = self->botStateDropKamikazeFollow_310.get();
        auto* botStateDropKamikazeFollow2 = &self->field_708;
        if (botStateDropKamikazeFollow2 != botStateDropKamikazeFollow_3102) {
            if (botStateDropKamikazeFollow_3102) callVirtual(botStateDropKamikazeFollow_3102, 2);
            self->botStateDropKamikazeFollow_310.address = addressOf(botStateDropKamikazeFollow2);
            callVirtual(botStateDropKamikazeFollow2, 1);
        }
    }
}

// 9AE610
// to polish: 4 places without a name
void BotTaskDropKamikaze_UpdateState(BotTaskDropKamikaze* self, u32) {
    auto* botStateDropKamikazeFollow_310 = self->botStateDropKamikazeFollow_310.get();
    auto* botStateDropKamikazeFollow = &self->field_664;
    if (botStateDropKamikazeFollow_310 != botStateDropKamikazeFollow && botStateDropKamikazeFollow_310 != advance(&self->field_708, 36) && addressOf(botStateDropKamikazeFollow_310) != addressOf(&self->field_50C.field_98) && botStateDropKamikazeFollow_310 != &self->field_5C0 && botStateDropKamikazeFollow_310 != &self->field_708) {
        if (self->field_3F8.field_C0 != 0 || (self->field_3F8.pilotControl_C->field_370 == 2 && self->field_3F8.field_48)) {
            exe::BotTaskDropKamikaze_EnterEngagedState(self);
            return;
        }
        const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->field_3F8.roundsPending2c);
        auto* botStateDropKamikazeFollow2 = as<BotStateDropKamikazeFollow>(&self->field_3F8.field_D8);
        if (!isSquadronFlightLeader) botStateDropKamikazeFollow2 = &self->field_50C;
        auto* botStateDropKamikazeFollow_3102 = self->botStateDropKamikazeFollow_310.get();
        if (botStateDropKamikazeFollow2 != botStateDropKamikazeFollow_3102) {
            if (botStateDropKamikazeFollow_3102) callVirtual(botStateDropKamikazeFollow_3102, 2);
            self->botStateDropKamikazeFollow_310.address = addressOf(botStateDropKamikazeFollow2);
            callVirtual(botStateDropKamikazeFollow2, 1);
        }
        return;
    }
    if (self->field_3F8.field_C0 == 0 && (self->field_3F8.pilotControl_C->field_370 != 2 || !self->field_3F8.field_48)) {
        const bool isSquadronFlightLeader2 = exe::Unit_IsSquadronFlightLeader(self->field_3F8.roundsPending2c);
        auto* botStateDropKamikazeFollow3 = as<BotStateDropKamikazeFollow>(&self->field_3F8.field_D8);
        if (!isSquadronFlightLeader2) botStateDropKamikazeFollow3 = &self->field_50C;
        auto* botStateDropKamikazeFollow_3103 = self->botStateDropKamikazeFollow_310.get();
        if (botStateDropKamikazeFollow3 != botStateDropKamikazeFollow_3103) {
            if (botStateDropKamikazeFollow_3103) callVirtual(botStateDropKamikazeFollow_3103, 2);
            self->botStateDropKamikazeFollow_310.address = addressOf(botStateDropKamikazeFollow3);
            callVirtual(botStateDropKamikazeFollow3, 1);
        }
        return;
    }
    if (self->field_3F8.pilotControl_C->field_370 == 0) {
        exe::BotTaskDropKamikaze_SetState(self, &self->field_5C0);
        return;
    }
    if (botStateDropKamikazeFollow_310 == botStateDropKamikazeFollow) {
        if (exe::Unit_IsSquadronFlightLeader(self->field_3F8.roundsPending2c)) {
            exe::BotTaskDropKamikaze_SetState(self, advance(&self->field_708, 36));
            return;
        }
        if (exe::PilotControl_AltLoadoutActive(self->field_3F8.pilotControl_C) && self->field_3F8.field_C1 != 0) {
            exe::BotTaskDropKamikaze_EnterEngagedState(self);
        }
        return;
    }
    auto* botStateDropKamikazeFollow4 = advance(&self->field_708, 36);
    if (botStateDropKamikazeFollow_310 == botStateDropKamikazeFollow4) {
        if (at<u8>(&self->field_708, 60) != 0) exe::BotTaskDropKamikaze_EnterEngagedState(self);
        return;
    }
    if (!exe::BotTaskDropKamikaze_IsAttackState(self, botStateDropKamikazeFollow_310) || !callVirtual<bool>(self, 7)) {
        auto* botStateDropKamikazeFollow_3104 = self->botStateDropKamikazeFollow_310.get();
        auto* botStateDropKamikazeFollow5 = &self->field_5C0;
        if (botStateDropKamikazeFollow_3104 == botStateDropKamikazeFollow5) {
            if (self->field_660 != 0) {
                exe::BotTaskDropKamikaze_SetState(self, &self->field_708);
                return;
            }
            if (!exe::BotStateDropKamikazeFollow_ReleasePending(botStateDropKamikazeFollow5)) {
                exe::BotTaskDropKamikaze_EnterEngagedState(self);
            }
            return;
        }
        if (addressOf(botStateDropKamikazeFollow_3104) == addressOf(&self->field_50C.field_98)) {
            if (self->field_3F8.field_C0 != 0) exe::BotTaskDropKamikaze_SetState(self, &self->field_708);
            return;
        }
        if (botStateDropKamikazeFollow_3104 != &self->field_708 || !(0.0f > self->field_708.field_1C)) return;
    }
    if (!exe::Unit_IsSquadronFlightLeader(self->field_3F8.roundsPending2c)) {
        exe::BotTaskDropKamikaze_SetState(self, botStateDropKamikazeFollow);
        return;
    }
    exe::BotTaskDropKamikaze_SetState(self, botStateDropKamikazeFollow4);
}

// 9AE8A0
// to be polished: plain form, because: plain form asked for
void enter_9AE8A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ecx);
    fpu.push(memory<float>(esp + 8));
    push(c, esi);
    esi = ecx;
    push(c, ecx);
    ecx = esi + 0x3F8;
    memory<float>(esp) = float(fpu.pop());
    memory<u32>(esi + 0x4B4) = 0xFFu;
    enter(c, esp, game::exe::fn::other::BSP_BotApproachDropKamikaze_Update, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0x21);  // BotApproachDropKamikaze_Update
    fpu.push(memory<float>(esi + 0x4A0));
    memory<float>(esp + 4) = float(fpu.pop());
    esp -= 0xCu;
    fpu.push(memory<float>(esi + 0x4A4));
    ecx = esi + 0x4D0;
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 4) = float(fpu[0]);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0x5C);  // BotStateMoveTo_SetRanges
    fpu.push(memory<float>(esp + 0xC));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTaskDropKamikaze_UpdateState, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0x6B);  // BotTaskDropKamikaze_UpdateState
    fpu.push(memory<float>(esp + 0xC));
    ecx = memory<u32>(esi + 0x310);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0x80);
    { const u32 left = memory<u32>(esi + 0x424), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(esi + 0x4B4);
    memory<u32>(esi + 0x2E4) = eax;
    if (less || zero) goto at9AE98A;
    eax = memory<u32>(esi + 0x3FC);
    if (eax == 0) goto at9AE98A;
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0xB0);
    if (u8(eax) == 0) goto at9AE98A;
    eax = memory<u32>(esi + 0x310);
    ecx = esi + 0x5A4;
    if (eax == ecx) goto at9AE98A;
    edx = esi + 0x708;
    if (eax == edx) goto at9AE98A;
    ecx = esi + 0x5C0;
    if (eax == ecx) goto at9AE98A;
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, esp, game::exe::fn::planes::releaseOrdnance, game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm + 0xE3);  // Unit_RequestOrdnanceRelease
    memory<u32>(esi + 0x424) += 0xFFFFFFFFu;
at9AE98A:
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 9AEAE0
BotTaskDropKamikaze* BotTaskDropKamikaze_ConstructFromBag(BotTaskDropKamikaze* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBaseFromStream(self, arg1, arg2, 5);
    auto* botApproachDropKamikaze = &self->field_3F8;
    exe::BotApproachDropKamikaze_ConstructFromBag(botApproachDropKamikaze, arg1, arg2);
    auto* botStateRegistry = as<BotStateRegistry>(advance(&self->field_3F8, 196));
    self->table = game::exe::var::rdata::rdata_D1FC70;
    botApproachDropKamikaze->speedRatio24 = kTable_BotTaskDropKamikaze;
    botStateRegistry->profileWord00 = kTable_BotTaskDropKamikaze_;
    exe::BotApproach_BindToTask(botApproachDropKamikaze, self);
    exe::BotStateRegistry_ReadCurrent(botStateRegistry, &self->field_30C, arg2);
    return self;
}

// 9AEBE0
s32 BotTask_MakeDropKamikaze(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskDropKamikaze>(allocate(1868u));
    if (!allocate2) return 0;
    return exe::BotTaskDropKamikaze_Construct(allocate2, self, extra);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateDropKamikazeFollow_ArmRelease), "auto_ai", "BotStateDropKamikazeFollow_ArmRelease", GAME_MEMBER(BotStateDropKamikazeFollow_ArmRelease)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_CommandStillValid), "auto_ai", "BotTaskDropKamikaze_CommandStillValid", GAME_MEMBER(BotTaskDropKamikaze_CommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_ShouldBreakOff), "auto_ai", "BotTaskDropKamikaze_ShouldBreakOff", GAME_MEMBER(BotTaskDropKamikaze_ShouldBreakOff)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_ManualRelease), "auto_ai", "BotTaskDropKamikaze_ManualRelease", GAME_MEMBER(BotTaskDropKamikaze_ManualRelease)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_WaitValue), "auto_ai", "BotTaskDropKamikaze_WaitValue", GAME_MEMBER(BotTaskDropKamikaze_WaitValue)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_Save), "auto_ai", "BotApproachDropKamikaze_Save", GAME_MEMBER(BotApproachDropKamikaze_Save)},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_Save), "auto_ai", "BotTaskDropKamikaze_Save", GAME_MEMBER(BotTaskDropKamikaze_Save)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_EnterEngagedState), "auto_ai", "BotTaskDropKamikaze_EnterEngagedState", GAME_MEMBER(BotTaskDropKamikaze_EnterEngagedState)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_UpdateState), "auto_ai", "BotTaskDropKamikaze_UpdateState", GAME_MEMBER(BotTaskDropKamikaze_UpdateState)},
    {s32(game::exe::fn::ai::BSP_BotTaskDropKamikaze_Arm), "auto_ai", "BotTaskDropKamikaze_Arm", enter_9AE8A0},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_ConstructFromBag), "auto_ai", "BotTaskDropKamikaze_ConstructFromBag", GAME_MEMBER(BotTaskDropKamikaze_ConstructFromBag)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeDropKamikaze), "auto_ai", "BotTask_MakeDropKamikaze", GAME_REGISTERS(BotTask_MakeDropKamikaze)},
};
extern "C" const x32::Fn k3a_009AE060 = GAME_MEMBER(BotStateDropKamikazeFollow_ArmRelease); extern "C" void k3_009AE060(x32::Cpu& c) { k3a_009AE060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AE2D0 = GAME_MEMBER(BotApproachDropKamikaze_Save); extern "C" void k3_009AE2D0(x32::Cpu& c) { k3a_009AE2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AE530 = GAME_MEMBER(BotTaskDropKamikaze_EnterEngagedState); extern "C" void k3_009AE530(x32::Cpu& c) { k3a_009AE530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AEAE0 = GAME_MEMBER(BotTaskDropKamikaze_ConstructFromBag); extern "C" void k3_009AEAE0(x32::Cpu& c) { k3a_009AEAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AEBE0 = GAME_REGISTERS(BotTask_MakeDropKamikaze); extern "C" void k3_009AEBE0(x32::Cpu& c) { k3a_009AEBE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
