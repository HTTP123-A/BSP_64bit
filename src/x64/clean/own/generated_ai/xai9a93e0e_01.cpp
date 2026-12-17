// xai9a93e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a93e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9a93e0e {
namespace {
// 9A93E0
void BotTaskDogfight_DestructApproachBlock(BotTaskDogfight* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_338, extra);
    exe::LandSharedState_Destroy(&self->field_310, extra);
    exe::LandSharedState_Destroy(&self->field_2EC, extra);
    exe::LandSharedState_Destroy(&self->field_2AC, extra);
    exe::LandSharedState_Destroy(&self->field_284, extra);
    auto* landSharedState = &self->field_1EC;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    auto* landSharedState2 = &self->field_154;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    exe::LandMoveToState_Destroy(&self->field_118);
    auto* botStateRegistry = !self ? nullptr : &self->field_104;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::BotApproachDogfight_DestructBody(self);
}

// 9A94E0
BotTaskDogfight* BotTaskDogfight_ConstructApproachBlock(BotTaskDogfight* self, s32 arg1, s32 arg2) {
    exe::BotApproachDogfight_Construct(self, arg1, arg2);
    auto* botStateRegistry = &self->field_104;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->field_0 = kTable_BotTaskDogfight;
    botStateRegistry->profileWord00 = kTable_BotTaskDogfight_;
    exe::BotStateDogfightMoveTo_Construct(&self->field_118, self, arg2, 5e+02f, 1e+02f, 1e+03f);
    exe::BotStateFollow_Construct(&self->field_154, self, 1e+02f);
    exe::BotStateFollow_Construct(&self->field_1EC, self, 1e+02f);
    self->field_284.botTaskDogfight_4.address = addressOf(self);
    self->field_284.field_C = 0;
    self->field_284.field_10 = 0;
    self->field_284.field_14 = 0;
    self->field_284.field_8 = 0;
    self->field_284.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight__));
    exe::BotStateDogfightManeuver_Construct(&self->field_2AC, self);
    exe::BotStateDogfightAttackRun_Construct(&self->field_2EC, self);
    self->field_310.botTaskDogfight_4.address = addressOf(self);
    self->field_310.field_C = 0;
    self->field_310.field_10 = 0;
    self->field_310.field_14 = 0;
    self->field_310.field_8 = 0;
    self->field_310.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight___));
    self->field_338.botTaskDogfight_4.address = addressOf(self);
    self->field_338.field_C = 0;
    self->field_338.field_10 = 0;
    self->field_338.field_14 = 0;
    self->field_338.field_8 = 0;
    self->field_338.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight____));
    exe::BotTaskDogfight_RegisterStateNames(self);
    return self;
}

// 9A9670
BotTaskDogfight* BotTaskDogfight_ConstructApproachBlockFromStream(BotTaskDogfight* self, s32 arg1, ArchiveReaderRef* archiveReaderRef) {
    exe::BotApproachDogfight_ConstructFromStream(self, arg1, archiveReaderRef);
    auto* botStateRegistry = &self->field_104;
    exe::BotStateRegistry_Construct(botStateRegistry);
    self->field_0 = kTable_BotTaskDogfight;
    botStateRegistry->profileWord00 = kTable_BotTaskDogfight_;
    Object_8 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_state_moveTo);
    exe::BotStateMoveTo_ConstructFromStream(&self->field_118, self, local.field_0, local.field_4, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_154, self, local.field_8);
    local.field_8 = bitsOf(1e+02f);
    exe::BotStateFollow_Construct(&self->field_1EC, self, local.field_8);
    self->field_284.botTaskDogfight_4.address = addressOf(self);
    self->field_284.field_C = 0;
    self->field_284.field_10 = 0;
    self->field_284.field_14 = 0;
    self->field_284.field_8 = 0;
    self->field_284.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight__));
    exe::BotStateDogfightManeuver_Construct(&self->field_2AC, self);
    exe::BotStateDogfightAttackRun_Construct(&self->field_2EC, self);
    self->field_310.botTaskDogfight_4.address = addressOf(self);
    self->field_310.field_C = 0;
    self->field_310.field_10 = 0;
    self->field_310.field_14 = 0;
    self->field_310.field_8 = 0;
    self->field_310.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight___));
    self->field_338.botTaskDogfight_4.address = addressOf(self);
    self->field_338.field_C = 0;
    self->field_338.field_10 = 0;
    self->field_338.field_14 = 0;
    self->field_338.field_8 = 0;
    self->field_338.botStateFollow_0.address = addressOf(pointer<BotStateFollow>(kTable_BotTaskDogfight____));
    exe::BotTaskDogfight_RegisterStateNames(self);
    return self;
}

// 9A9810
BotTaskDogfight* BotTaskDogfight_Construct(BotTaskDogfight* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 2);
    auto* botTaskDogfight = advance(self, 1016);
    exe::BotTaskDogfight_ConstructApproachBlock(botTaskDogfight, arg1, arg2);
    self->field_0 = kTable_BotTaskDogfight_____;
    botTaskDogfight->field_0 = kTable_BotTaskDogfight______;
    self->field_4FC = kTable_BotTaskDogfight_______;
    exe::BotApproach_BindToTask(botTaskDogfight, self);
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->unit_3FC);
    auto* botStateFollow = &self->field_510;
    if (!isSquadronFlightLeader) botStateFollow = &self->field_54C;
    self->field_310.botStateFollow_0.address = addressOf(botStateFollow);
    callVirtual(botStateFollow, 1 /* Provisional */);
    return self;
}

// 9A98F0
bool BotStateDogfightAim_IsBored(BotStateDogfightAim* self) {
    if (!(self->field_18 > self->field_1C)) return false;
    return true;
}

// 9A9950
s32 BotTaskDogfight_Slot5C() {
    return s32(game::exe::var::data::data_F8A3E8);
}

// 9A9960
bool BotTaskDogfight_HitNotice(BotTaskDogfight* self, u32) {
    self->field_4E0 = 0.0f;
    return true;
}

// 9A9970
// to be polished: plain form, because: plain form asked for
void enter_9A9970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false;
    esp -= 8;
    push(c, esi);
    push(c, edi);
    edi = ecx;
    eax = memory<u32>(edi + 0x708);
    edx = memory<u32>(eax + 0x1C);
    esi = edi + 0x708;
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState + 0x1A);
    memory<float>(esp + 8) = float(fpu.pop());
    eax = memory<u32>(edi + 0x730);
    edx = memory<u32>(eax + 0x1C);
    edi += 0x730u;
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState + 0x31);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    esp -= 8;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    ecx = 1;
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState + 0x5B);  // Random_UniformFloatRange
    fpu.push(memory<float>(esp + 8));
    eax = esi;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (!carry) goto at9A99D9;
    eax = edi;
at9A99D9:
    edi = pop(c);
    esi = pop(c);
    esp += 8;
    c.esp = esp + 4; return;
}

// 9A99E0
s32 BotTaskDogfight_CommandClass() {
    return s32(game::exe::var::ai::land);
}

// 9A9BC0
BotTaskDogfight* function_9A9BC0(BotTaskDogfight* self, u32 arg1) {
    auto* botTaskDogfight = advance(self, -1276);
    exe::BotTaskDogfight_DestructBody(botTaskDogfight);
    if (arg1 & 1) exe::free(botTaskDogfight);
    return botTaskDogfight;
}

// 9A9BD0
bool BotStateDogfightManeuver_TargetInCone(BotStateDogfightManeuver* self) {
    auto* child_4 = self->field_4.get();
    if (child_4->field_F4 > 1.0f) {
        const float x_F8 = child_4->field_F8;
        const float x_FC = child_4->field_FC;
        const float x = x_F8 * x_F8 + x_FC * x_FC;
        const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
        if (0.8f > x2) return true;
    }
    return false;
}

// 9A9C60
float BotTaskDogfight_WaitValue(BotTaskDogfight* self) {
    auto* botStateFollow = &self->field_54C;
    if (self->field_310.botStateFollow_0.get() != botStateFollow) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow);
}

// ---- functions whose arguments come in registers
void enter_9A93E0(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskDogfight_DestructApproachBlock(incoming<BotTaskDogfight*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_BotTaskDogfight_DestructApproachBlock), "auto_ai", "BotTaskDogfight_DestructApproachBlock", enter_9A93E0},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_ConstructApproachBlock), "auto_ai", "BotTaskDogfight_ConstructApproachBlock", GAME_MEMBER(BotTaskDogfight_ConstructApproachBlock)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_ConstructApproachBlockFromSt), "auto_ai", "BotTaskDogfight_ConstructApproachBlockFromStream", GAME_MEMBER(BotTaskDogfight_ConstructApproachBlockFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_Construct), "auto_ai", "BotTaskDogfight_Construct", GAME_MEMBER(BotTaskDogfight_Construct)},
    {EXE_ROW(fn::ai::BotStateDogfightAim_IsBored), "auto_ai", "BotStateDogfightAim_IsBored", GAME_MEMBER(BotStateDogfightAim_IsBored)},
    {EXE_ROW(fn::ai::BotTaskDogfight_Slot5C), "auto_ai", "BotTaskDogfight_Slot5C", GAME_STDCALL(BotTaskDogfight_Slot5C)},
    {EXE_ROW(fn::ai::BotTaskDogfight_HitNotice), "auto_ai", "BotTaskDogfight_HitNotice", GAME_MEMBER(BotTaskDogfight_HitNotice)},
    {s32(game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState), "auto_ai", "BotTaskDogfight_PickAvoidState", enter_9A9970},
    {EXE_ROW(fn::ai::BotTaskDogfight_CommandClass), "auto_ai", "BotTaskDogfight_CommandClass", GAME_STDCALL(BotTaskDogfight_CommandClass)},
    {EXE_ROW(fn::ai::function_9A9BC0), "auto_ai", "function_9A9BC0", GAME_MEMBER(function_9A9BC0)},
    {EXE_ROW(fn::ai::BotStateDogfightManeuver_TargetInCone), "auto_ai", "BotStateDogfightManeuver_TargetInCone", GAME_MEMBER(BotStateDogfightManeuver_TargetInCone)},
    {EXE_ROW(fn::ai::BotTaskDogfight_WaitValue), "auto_ai", "BotTaskDogfight_WaitValue", GAME_MEMBER(BotTaskDogfight_WaitValue)},
};
extern "C" const x32::Fn k3a_009A94E0 = GAME_MEMBER(BotTaskDogfight_ConstructApproachBlock); extern "C" void k3_009A94E0(x32::Cpu& c) { k3a_009A94E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A9670 = GAME_MEMBER(BotTaskDogfight_ConstructApproachBlockFromStream); extern "C" void k3_009A9670(x32::Cpu& c) { k3a_009A9670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A9810 = GAME_MEMBER(BotTaskDogfight_Construct); extern "C" void k3_009A9810(x32::Cpu& c) { k3a_009A9810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009A93E0 = &::game::xai9a93e0e::enter_9A93E0; extern "C" void k3_009A93E0(x32::Cpu& c) { k3a_009A93E0(c); }   // K3 direct target (batch 6: adapter of this module)
