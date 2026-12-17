// xplanes99a980e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes99a980e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes99a980e {
namespace {
// 99A980
s32 PilotParkPredicate_WritePlaneID(PilotBot* self, Object_2* object) {
    return callVirtual<s32>(object, 3, {0, kText_planeID, 4, self->field_4});
}

// 99BB00
void Plane_LatchYawRateMultiplier(Plane* self, float v) {
    const float x_BC4 = self->field_BC4;
    if (!(x_BC4 > v)) {
        self->field_BC4 = v;
        return;
    }
    self->field_BC4 = x_BC4;
}

// 9A19B0
float PilotCommand_HeadingDiffFromLivePlane(PilotCommand* self) {
    auto* child_2F0 = self->field_2F0.get();
    if (child_2F0) return exe::PilotBot_HeadingDiffCalc(self, child_2F0->field_C68);
    return 0.0f;
}

// 9B33F0
void LandTask_EndRetainedSquadronLanding(BotTaskLand* self) {
    auto* planeSquadron_404 = self->planeSquadron_404.get();
    if (!planeSquadron_404 || callVirtual<s32>(planeSquadron_404, 93) == 0 || callVirtual<s32>(self->planeSquadron_404.get(), 93) != game::exe::var::ship::moveCommand) {
        auto* planeSquadron_4042 = self->planeSquadron_404.get();
        if (planeSquadron_4042) exe::PlaneSquadron_EndLandingAndRequestLeader(planeSquadron_4042);
    }
}

// 9B3EB0
// to polish: block left with break
void SquadronLandTask_Tick(BotTaskLand* self, float x1) {
    BotTaskLand* botTaskLand{};
    do {
        auto* child_310 = self->field_310.get();
        self->field_4AC = 255;
        if (child_310 != &self->field_5D8 && child_310 != &self->field_5F8 && child_310 != &self->field_620) {
            botTaskLand = pointer<BotTaskLand>(addressOf(self) & 0xFFFFFF00u);
            if (child_310 != &self->field_64C) break;
        }
        else {
            botTaskLand = self;
        }
        botTaskLand = pointer<BotTaskLand>((addressOf(botTaskLand) & 0xFFFFFF00u) | 1);
    } while (false);
    exe::BotApproachLand_Update(&self->field_3F8, botTaskLand, x1);
    if (self->field_424 != 0) {
        exe::BotTaskLand_StateRule(self, x1);
        callVirtual(self->field_310.get(), 3, {x1});
        self->field_2E4 = self->field_4AC;
    }
}

// 9BE050
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_9BE050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = arg1;
    fpu.push(memory<float>(eax));
    ecx += 0xAB0u;
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 0x20) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x2C) = x0.u[0];
    enter(c, entry, game::exe::fn::planes::refreshLocal, game::exe::fn::planes::BSP_PlaneUnit_CopyLeaderVelocity_Provisional + 0x47);  // PlaneFlightController_RefreshBodyFrame
    c.esp = entry + 8; return;
}

// 9CD390
void Vt00D21148_Destruct(Vt00D21148* self) {
    self->field_0 = kTable_Vt00D21148;
}

// 9CD3A0
Vt00D21148* function_9CD3A0(Vt00D21148* self, u32 arg1) {
    self->field_0 = kTable_Vt00D21148;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9CF710
// to polish: 4 places without a name
TakeoffTask* TakeoffTask_ConstructStates(TakeoffTask* self, s32 arg1) {
    exe::BotApproachTakeoff_Construct(self, arg1);
    auto* botStateRegistry = &self->field_3C;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* object = &self->field_50;
    self->field_0 = kTable_TakeoffTask;
    botStateRegistry->profileWord00 = kTable_TakeoffTask_;
    object->takeoffTask_4.address = addressOf(self);
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_8 = 0;
    object->field_0 = kTable_TakeoffTask__;
    object->field_18 = 0;
    object->field_19 = 0;
    object->field_1C = 0.0f;
    object->field_20 = 0.0f;
    object->field_24 = 0.0f;
    auto* object2 = &self->field_78;
    object2->takeoffTask_4.address = addressOf(self);
    object2->field_C = 0;
    object2->field_10 = 0;
    object2->field_14 = 0;
    object2->field_8 = 0;
    object2->field_0 = kTable_TakeoffTask___;
    self->field_78.field_24 = floatOf(addressOf(self));
    at<s32>(self, 164) = 0;
    at<s32>(self, 168) = 0;
    at<s32>(self, 172) = 0;
    at<s32>(self, 160) = 0;
    self->field_78.field_20 = 1.9291743e-38f;
    auto* object3 = &self->field_C0;
    object3->takeoffTask_4.address = addressOf(self);
    object3->field_C = 0;
    object3->field_10 = 0;
    object3->field_14 = 0;
    object3->field_8 = 0;
    object3->field_0 = kTable_TakeoffTask____;
    object3->field_18 = 0;
    auto* botStateRegistry2 = &self->field_3C;
    exe::BotStateRegistry_Add(botStateRegistry2, kText_takeoff_prepare, object);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_takeoff_Takeoff, object2);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_takeoff_SlowTakeoff, &self->field_78.field_20);
    exe::BotStateRegistry_Add(botStateRegistry2, kText_takeoff_parking, object3);
    return self;
}

// 9CF8E0
TakeoffTask* TakeoffTask_Construct(TakeoffTask* self, Object_17* object, s32 arg2) {
    exe::BotTask_ConstructBase(self, object, 13);
    auto* takeoffTask = advance(self, 1016);
    exe::TakeoffTask_ConstructStates(takeoffTask, object->field_50);
    auto* child_3FC = self->field_3FC.get();
    self->field_0 = kTable_TakeoffTask_____;
    takeoffTask->field_0 = kTable_TakeoffTask______;
    self->field_434 = kTable_TakeoffTask_______;
    Object_16* object2{};
    if (child_3FC->field_904 != 0 && child_3FC->field_900 == 5) {
        object2 = &self->field_4B8;
    }
    else if (u8(arg2) == 0) {
        object2 = &self->field_490;
        if (!(child_3FC->field_AA0 > 0.0f)) object2 = &self->field_470;
    }
    else {
        object2 = &self->field_448;
    }
    self->field_310.address = addressOf(object2);
    callVirtual(object2, 1);
    exe::BotApproach_BindToTask(takeoffTask, self);
    return self;
}

// 9F8690
void function_9F8690(Object_19* self, u32, s32 arg2, u32 arg3, Object_20* object) {
    Object_21 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_4CF620();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_9F8660(self, value5, value_8, value_8);
            exe::function_9F7DD0(arg2, value5, value_8);
            exe::function_9F7A40(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_9F8660(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_9F80F0(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_9F7A40(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_4B89E0(bad_alloc_std);
    const s32 result2 = exe::function_9F80F0(self, exe::function_9F77E0(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_9F77E0(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PilotParkPredicate_WritePlaneID), "auto_planes", "PilotParkPredicate_WritePlaneID", GAME_MEMBER(PilotParkPredicate_WritePlaneID)},
    {EXE_ROW(fn::planes::BSP_Plane_LatchYawRateMultiplier), "auto_planes", "Plane_LatchYawRateMultiplier", GAME_MEMBER(Plane_LatchYawRateMultiplier)},
    {EXE_ROW(fn::planes::BSP_PilotCommand_HeadingDiffFromLivePlane), "auto_planes", "PilotCommand_HeadingDiffFromLivePlane", GAME_MEMBER(PilotCommand_HeadingDiffFromLivePlane)},
    {EXE_ROW(fn::planes::LandTask_EndRetainedSquadronLanding), "auto_planes", "LandTask_EndRetainedSquadronLanding", GAME_MEMBER(LandTask_EndRetainedSquadronLanding)},
    {EXE_ROW(fn::planes::SquadronLandTask_Tick), "auto_planes", "SquadronLandTask_Tick", GAME_MEMBER(SquadronLandTask_Tick)},
    {EXE_ROW(fn::planes::BSP_PlaneUnit_CopyLeaderVelocity_Provisional), "auto_planes", "PlaneUnit_CopyLeaderVelocity_Provisional", enter_9BE050},
    {EXE_ROW(fn::planes::Vt00D21148_Destruct), "auto_planes", "Vt00D21148_Destruct", GAME_MEMBER(Vt00D21148_Destruct)},
    {EXE_ROW(fn::planes::function_9CD3A0), "auto_planes", "function_9CD3A0", GAME_MEMBER(function_9CD3A0)},
    {EXE_ROW(fn::planes::BSP_TakeoffTask_ConstructStates), "auto_planes", "TakeoffTask_ConstructStates", GAME_MEMBER(TakeoffTask_ConstructStates)},
    {EXE_ROW(fn::planes::TakeoffTask_Construct), "auto_planes", "TakeoffTask_Construct", GAME_MEMBER(TakeoffTask_Construct)},
    {EXE_ROW(fn::planes::function_9F8690), "auto_planes", "function_9F8690", GAME_MEMBER(function_9F8690)},
};
extern "C" const x32::Fn k3a_009A19B0 = GAME_MEMBER(PilotCommand_HeadingDiffFromLivePlane); extern "C" void k3_009A19B0(x32::Cpu& c) { k3a_009A19B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009CF710 = GAME_MEMBER(TakeoffTask_ConstructStates); extern "C" void k3_009CF710(x32::Cpu& c) { k3a_009CF710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099BB00 = GAME_MEMBER(Plane_LatchYawRateMultiplier); extern "C" void k3_0099BB00(x32::Cpu& c) { k3a_0099BB00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
