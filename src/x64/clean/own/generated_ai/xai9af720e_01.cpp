// xai9af720e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9af720e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9af720e {
namespace {
// 9AF720
s32 BotTask_MakeKamikaze(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskKamikaze>(allocate(1696u));
    if (!allocate2) return 0;
    return exe::BotTaskKamikaze_Construct(allocate2, self, extra);
}

// 9AF7D0
BotApproachDropKamikaze* function_9AF7D0(BotApproachDropKamikaze* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9AF890
s32 BotTaskDropKamikaze_Describe(BotTaskDropKamikaze* self, s32 arg1) {
    Object_7 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4BC, self->field_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9AF980
BotApproachLand* function_9AF980(BotApproachLand* self, u32 arg1) {
    self->field_0 = kTable_BotApproachLand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9AF9A0
void LandApproach_RegisterStates(LandApproach* self) {
    auto* botStateRegistry = &self->field_B8;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_land, &self->field_CC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_land, &self->field_108);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_line, &self->field_1A0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_standby, &self->field_1C0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_begin, &self->field_1E0);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_final, &self->field_200);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_park, &self->field_228);
    exe::BotStateRegistry_Add(botStateRegistry, kText_land_abort, &self->field_254);
}

// 9AFA50
// to polish: 3 places without a name
void* BotTaskLand_PickCruiseState(BotTaskLand* self) {
    if (!callVirtual<bool>(advance(self->unit_3FC.get(), 1836), 14)) return &self->field_620;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(self->unit_3FC);
    void* p = &self->field_4C4;
    if (isSquadronFlightLeader) return p;
    void* p2 = &self->field_500;
    return p2;
}

// 9AFAD0
Vec3* LandApproach_CopyReferencePoint(BotApproachLand* self, Vec3* to) {
    to->x = self->field_38;
    to->y = self->field_3C;
    to->z = self->field_40;
    return to;
}

// 9AFAF0
// to be polished: plain form, because: plain form asked for
void enter_9AFAF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word2C = ebx;
    word30 = esi;
    esi = ecx;
    ebx = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word34 = edi;
    if (!zero) goto at9AFB0B;
    ecx = ebx;
    enter(c, entry - 0x34, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x1B);  // EntityPose_RefreshWorld
at9AFB0B:
    fpu.push(memory<float>(ebx + 0xFC));
    edi = esi + 0x68;
    memory<float>(edi) = float(fpu.pop());
    word38 = ecx;
    fpu.push(memory<float>(ebx + 0x100));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x104));
    ebx = esi + 0x98;
    memory<float>(edi + 8) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0xA4); x0 = {}; x0.u[0] = bits; }
    fpu.push(0.0);
    ecx = memory<u32>(esi + 0x34);
    part<float>(word38, 0) = float(fpu.pop());
    word24 = x0.u[0];
    word3C = ebx;
    enter(c, entry - 0x3C, game::exe::fn::planes::foresee, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x5B);  // AirOpsHolder_PathPoint
    ecx = memory<u32>(esi + 0x34);
    word38 = edi;
    eax = entry - 0xC;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::planes::fromTouchdown, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x69);  // AirOpsHolder_LocalLessT
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x0.f[0] > x1.f[0])) goto at9AFBC5;
    fpu.push(part<float>(word4, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AFB7E;
    x0 = x1;
at9AFB7E:
    { const u32 bits = wordC; x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x8C) = x2.u[0];
    { const u32 bits = word8; x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x90) = x2.u[0];
    memory<u32>(esi + 0x94) = x0.u[0];
    fpu.push(memory<float>(esi + 0x94));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A250));
    edi = word34;
    memory<u32>(esi + 0xA8) = x1.u[0];
    memory<float>(esi + 0x94) = float(fpu.pop());
    esi = word30;
    ebx = word2C;
    c.esp = entry + 8; return;
at9AFBC5:
    fpu.push(memory<float>(ebx));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    part<float>(wordC, 0) = float(fpu[0]);
    fpu.push(part<float>(word14, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu[0]);
    part<float>(word14, 0) = float(fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu[0]);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word28, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9AFC38;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    part<float>(word28, 0) = float(fpu.pop());
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
    goto at9AFC3D;
at9AFC38:
     fpu.drop();
    x0 = x1;
at9AFC3D:
    { const u8 left = part<u8>(arg1, 0), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esi + 0xA8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    if (zero) goto at9AFDCC;
    ecx = memory<u32>(esi + 4);
    if (memory<u8>(ecx + 0xBF8) == 0) goto at9AFC71;
    if (memory<u32>(ecx + 0xBF4) != 0) goto at9AFDCC;
at9AFC71:
    edx = memory<u32>(ecx);
    fpu.push(part<float>(word24, 0));
    eax = memory<u32>(edx + 0x50);
    memory<double>(entry - 0x24) = fpu.pop();
    enter(c, entry - 0x34, eax, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x190);
    fpu[0] = fpu.sub(memory<double>(entry - 0x24), fpu[0]);
    ecx = entry + 4;
    part<float>(arg1, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x1A1);  // Math_WrapAngleInPlace_Provisional
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9AFCB1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(arg1, 0);
    arg1 = x0.u[0];
at9AFCB1:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 0x34, eax, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x1CB);
    part<float>(word24, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 8);
    fpu.push(memory<float>(ecx + 0x268));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA8));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D05AA0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word28, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AFCFC;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at9AFD02;
at9AFCFC:
    { const u32 bits = word28; x0 = {}; x0.u[0] = bits; }
at9AFD02:
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xA8));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<float>(esi + 0xA8) = float(fpu[0]);
    fpu[0] = fpu.div(fpu[0], part<float>(word24, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9AFD46;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    arg1 = x0.u[0];
at9AFD46:
    fpu.push(part<float>(arg1, 0));
    word38 = ecx;
    ecx = memory<u32>(esi + 0x34);
    part<float>(word38, 0) = float(fpu.pop());
    word3C = ebx;
    enter(c, entry - 0x3C, game::exe::fn::planes::foresee, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x267);  // AirOpsHolder_PathPoint
    fpu.push(memory<float>(ebx));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    ecx = entry - 0x18;
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    part<float>(wordC, 0) = float(fpu[0]);
    fpu.push(part<float>(word20, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    part<float>(word4, 0) = float(fpu[0]);
    part<float>(word14, 0) = float(fpu.pop());
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x34, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x2AC);  // Vector2f_LengthWithCutoff
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AFDB6;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at9AFDBC;
at9AFDB6:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at9AFDBC:
    memory<u32>(esi + 0xA8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
at9AFDCC:
    fpu.push(part<float>(word14, 0));
    x0.f[0] -= part<float>(word8, 0);
    fpu.push(part<float>(word18, 0));
    memory<u32>(esi + 0x90) = x0.u[0];
    fpu[1] = std::atan2(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9AFE11;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
at9AFE11:
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA4));
    part<float>(word3C, 0) = float(fpu.pop());
    enter(c, entry - 0x3C, game::exe::fn::math::turnBetween, game::exe::fn::other::BSP_BotApproachLand_Geometry + 0x336);  // Math_SubtractWrappedAngle
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA8));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x8C) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA8));
    edi = word34;
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    memory<float>(esi + 0x94) = float(fpu.pop());
    esi = word30;
    ebx = word2C;
    c.esp = entry + 8; return;
}

// 9AFE70
BotApproachLand* BotApproachLand_ConstructLower(BotApproachLand* self, Object_12* object, AirOps* airOps) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object, singleton->field_52C);
    self->field_0 = kTable_BotApproachLand;
    self->airOps_2C.address = addressOf(airOps);
    self->entityPose_30.address = airOps->entityPose_7C.address;
    self->field_34 = exe::AirOps_QueueIncoming(airOps, object->field_9D4);
    self->field_44 = 0;
    self->field_4C = 1.0f;
    self->field_48 = 1.0f;
    self->field_50 = 1;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.9f)), s32(floatBits(1.1f)));
    self->field_54 = uniformFloatRange * singleton2->field_4E4;
    auto* singleton3 = exe::GameTuning_GetSingleton(0);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, s32(floatBits(0.9f)), s32(floatBits(1.1f)));
    self->field_58 = uniformFloatRange2 * singleton3->field_4E0;
    const float x_18C = self->field_8->field_18C;
    self->field_60 = 0.0f;
    self->field_64 = 1e+01f;
    self->field_5C = x_18C * 0.75f;
    self->field_A4 = 0.0f;
    self->field_AC = 0.5f;
    self->field_B0 = -exe::Random_UniformFloatRange(1, 0, 0.5f);
    auto* entityPose_30 = self->entityPose_30.get();
    s32 refreshWorld{};
    if (entityPose_30->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_30, 0);
    self->field_38 = entityPose_30->field_FC;
    self->field_3C = entityPose_30->field_100;
    self->field_40 = entityPose_30->field_104;
    auto* entityPose_4 = self->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, refreshWorld);
    self->field_3C = entityPose_4->field_100;
    exe::BotApproachLand_Geometry(self, 0);
    return self;
}

// 9B0230
void BotStateLandStandby_Enter(BotApproachLand* self) {
    self->field_18 = 0;
    self->field_1C = 0.0f;
}

// 9B0980
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9B0980(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    setLow(eax, 0);
    memory<u8>(ecx + 0x20) = u8(u8(eax));
    memory<u8>(ecx + 0x21) = u8(u8(eax));
    ecx = memory<u32>(ecx + 4);
    eax = memory<u32>(ecx + 4);
    ecx = memory<u32>(ecx + 0x2C);
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::planes::BSP_AirOpsBlock_HoldLandingRecord, game::exe::fn::ai::BotStateLandAbort_Enter + 0x17);  // AirOpsBlock_HoldLandingRecord
    c.esp = entry + 4; return;
}


// ---- functions whose arguments come in registers
void enter_9AF7D0(Cpu& c) { enterPrivate(c, 1, [&] { return function_9AF7D0(incoming<BotApproachDropKamikaze*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTask_MakeKamikaze), "auto_ai", "BotTask_MakeKamikaze", GAME_REGISTERS(BotTask_MakeKamikaze)},
    {s32(game::exe::fn::AI::fn_9AF7D0), "auto_ai", "function_9AF7D0", enter_9AF7D0},
    {EXE_ROW(fn::ai::BotTaskDropKamikaze_Describe), "auto_ai", "BotTaskDropKamikaze_Describe", GAME_MEMBER(BotTaskDropKamikaze_Describe)},
    {EXE_ROW(fn::ai::function_9AF980), "auto_ai", "function_9AF980", GAME_MEMBER(function_9AF980)},
    {EXE_ROW(fn::other::BSP_LandApproach_RegisterStates), "auto_ai", "LandApproach_RegisterStates", GAME_MEMBER(LandApproach_RegisterStates)},
    {EXE_ROW(fn::ai::BSP_BotTaskLand_PickCruiseState), "auto_ai", "BotTaskLand_PickCruiseState", GAME_MEMBER(BotTaskLand_PickCruiseState)},
    {EXE_ROW(fn::ai::LandApproach_CopyReferencePoint), "auto_ai", "LandApproach_CopyReferencePoint", GAME_MEMBER(LandApproach_CopyReferencePoint)},
    {s32(game::exe::fn::other::BSP_BotApproachLand_Geometry), "auto_ai", "BotApproachLand_Geometry", enter_9AFAF0},
    {EXE_ROW(fn::other::BSP_BotApproachLand_ConstructLower), "auto_ai", "BotApproachLand_ConstructLower", GAME_MEMBER(BotApproachLand_ConstructLower)},
    {EXE_ROW(fn::ai::BotStateLandStandby_Enter), "auto_ai", "BotStateLandStandby_Enter", GAME_MEMBER(BotStateLandStandby_Enter)},
    {EXE_ROW(fn::ai::BotStateLandAbort_Enter), "auto_ai", "BotStateLandAbort_Enter", enter_9B0980},
};
extern "C" const x32::Fn k3a_009AF720 = GAME_REGISTERS(BotTask_MakeKamikaze); extern "C" void k3_009AF720(x32::Cpu& c) { k3a_009AF720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AF9A0 = GAME_MEMBER(LandApproach_RegisterStates); extern "C" void k3_009AF9A0(x32::Cpu& c) { k3a_009AF9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AFA50 = GAME_MEMBER(BotTaskLand_PickCruiseState); extern "C" void k3_009AFA50(x32::Cpu& c) { k3a_009AFA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AFE70 = GAME_MEMBER(BotApproachLand_ConstructLower); extern "C" void k3_009AFE70(x32::Cpu& c) { k3a_009AFE70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009AFAF0 = &::game::xai9af720e::enter_9AFAF0; extern "C" void k3_009AFAF0(x32::Cpu& c) { k3a_009AFAF0(c); }   // K3 direct target (batch 6: adapter of this module)
