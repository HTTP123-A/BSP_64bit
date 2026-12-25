// xai9c8200e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "xai9c8200e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9c8200e {
namespace {
// 9C8200
bool BotTask_AccumulateManualReleaseRequest(BotTaskDiveBomb* self) {
    if (self->field_4C9 != 0) {
        const s32 value_3FC = self->field_3FC;
        if (value_3FC != 0 && callVirtual<bool>(pointer<void>(value_3FC + 1836), 14)) {
            ++self->field_424;
            if (self->botStateFollow_310.get() == &self->field_5C4) self->field_65C = 5.0f;
        }
    }
    return true;
}

// 9C8260
float BotTaskDiveBomb_MemberPlacementValue(BotTaskDiveBomb* self) {
    auto* botStateFollow_310 = self->botStateFollow_310.get();
    auto* botStateFollow = &self->field_52C;
    if (botStateFollow_310 == botStateFollow) return exe::BotStateFollow_WaitValue(botStateFollow);
    auto* botStateFollow2 = &self->field_5C4;
    if (botStateFollow_310 != botStateFollow2) return -1.0f;
    return exe::BotStateFollow_WaitValue(botStateFollow2);
}

// 9C8310
void BotTaskDiveBomb_ChooseEntryState(BotTaskDiveBomb* self) {
    auto* child_404 = self->field_404.get();
    if (child_404->field_370 == 0) {
        auto* botStateFollow_310 = self->botStateFollow_310.get();
        auto* botStateFollow = &self->field_5C4;
        if (botStateFollow != botStateFollow_310) {
            if (botStateFollow_310) callVirtual(botStateFollow_310, 2 /* Exit */);
            self->botStateFollow_310.address = addressOf(botStateFollow);
            callVirtual(botStateFollow, 1 /* Provisional */);
        }
    }
    else if (self->field_4C9 == 0 && (child_404->field_369 == 0 || g_E17BF2 == 0)) {
        exe::BotTaskDiveBomb_SetState(self, &self->field_664);
    }
    else {
        auto* botStateFollow_3102 = self->botStateFollow_310.get();
        if (self->field_4C8 == 0) {
            auto* botStateFollow2 = &self->field_7BC;
            if (botStateFollow2 != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow2);
                callVirtual(botStateFollow2, 1 /* Provisional */);
            }
        }
        else {
            auto* botStateFollow3 = &self->field_778;
            if (botStateFollow3 != botStateFollow_3102) {
                if (botStateFollow_3102) callVirtual(botStateFollow_3102, 2 /* Exit */);
                self->botStateFollow_310.address = addressOf(botStateFollow3);
                callVirtual(botStateFollow3, 1 /* Provisional */);
            }
        }
    }
}

// 9C8B60
void BotTaskDiveBomb_DestructBody(BotTaskDiveBomb* self) {
    auto* botTaskDiveBomb = !self ? nullptr : advance(self, 1016);
    exe::BotTaskDiveBomb_DestructApproachBlock(botTaskDiveBomb);
    exe::BotTask_DestructBase(self);
}

// 9C8BC0
s32 BotTaskDiveBomb_Describe(BotTaskDiveBomb* self, s32 arg1) {
    Object_5 local{};
    const s32 describeAvoidFlags = exe::BotTask_DescribeAvoidFlags(self, &local);
    exe::BotTask_BuildDebugString(arg1, describeAvoidFlags, exe::BotStateRegistry_NameOrUndefined(&self->field_4DC, self->botStateFollow_310));
    if (local.field_18 >= 16u) exe::free(local.field_4);
    return arg1;
}

// 9C8CE0
void Vt00D20E84_Destruct(Vt00D20E84* self) {
    self->field_0 = kTable_Vt00D20E84;
}

// 9C8D00
Vt00D20E84* function_9C8D00(Vt00D20E84* self, u32 arg1) {
    self->field_0 = kTable_Vt00D20E84;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9C8D40
void BotApproachZone_RefreshZone(BotApproachZone* self, World* world) {
    auto* entityPose_4 = self->entityPose_4.get();
    const s32 value_54 = entityPose_4->field_54;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, world);
    auto* closestBorderZone = exe::World_FindClosestBorderZone(g_E188A8, &entityPose_4->field_FC, value_54, 0, 0);
    self->field_3C.address = addressOf(closestBorderZone);
    if (!closestBorderZone) {                                                // memreview: a map without a way out: it stays where it is
        x32::glog("ai: the map has no border zone, the unit has no way out");
        self->field_40 = self->field_48 = self->field_50 = entityPose_4->field_FC;
        self->field_44 = self->field_4C = self->field_54 = entityPose_4->field_104;
        self->field_58 = 0.0f;
        self->field_5C = 1.0f;
        return;
    }
    const float x_24 = closestBorderZone->field_24;
    self->field_40 = closestBorderZone->field_1C;
    self->field_44 = x_24;
    const float x_30 = closestBorderZone->field_30;
    self->field_48 = closestBorderZone->field_28;
    self->field_4C = x_30;
    const float x = (closestBorderZone->field_34 + closestBorderZone->field_28 + closestBorderZone->field_1C + closestBorderZone->field_10 + 0.0f) * 0.25f;
    const float x2 = 0.25f * (closestBorderZone->field_3C + closestBorderZone->field_30 + closestBorderZone->field_24 + 0.0f + closestBorderZone->field_18);
    Vector2f vector2f{};
    vector2f.field_0 = self->field_40 + self->field_48;
    vector2f.field_4 = self->field_4C + self->field_44;
    const float x3 = vector2f.field_0 * 0.5f;
    const float x4 = 0.5f * vector2f.field_4;
    vector2f.field_0 = x - x3;
    vector2f.field_4 = x2 - x4;
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    const float x5 = reciprocalLength * vector2f.field_4;
    self->field_58 = vector2f.field_0 * reciprocalLength;
    self->field_5C = x5;
    const float x_268 = self->field_8->field_268;
    vector2f.field_0 = self->field_58 * x_268;
    vector2f.field_4 = x_268 * self->field_5C;
    vector2f.field_0 = vector2f.field_0 * 3.0f + x3;
    vector2f.field_4 = 3.0f * vector2f.field_4 + x4;
    self->field_50 = vector2f.field_0;
    self->field_54 = vector2f.field_4;
}

// 9C8F40
// to polish: block left with break
void BotApproachZone_RefreshTarget(BotApproachZone* self, World* world) {
    auto* entityPose_4 = self->entityPose_4.get();
    const float x_30 = self->field_30;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, world);
    bool yes{};
    float x_FC{};
    float x_104{};
    do {
        x_FC = entityPose_4->field_FC;
        x_104 = entityPose_4->field_104;
        const float x_40 = self->field_40;
        float x_4C{};
        float x{};
        if (x_40 == self->field_48) {
            const float x_44 = self->field_44;
            float x_4C2 = self->field_4C;
            if (x_4C2 > x_44) x_4C2 = x_44;
            const float x_442 = self->field_44;
            x_4C = self->field_4C;
            if (x_442 > x_4C) x_4C = x_442;
            self->field_64 = x_40;
            if (x_4C2 > x_104) {
                self->field_68 = x_4C2;
            }
            else if (x_104 > x_4C) {
                self->field_68 = x_4C;
            }
            else {
                self->field_68 = x_104;
            }
            if (!(x_104 > x_4C2 - x_30)) {
                yes = false;
                break;
            }
            x = x_104;
        }
        else {
            const float x_402 = self->field_40;
            float x_48 = self->field_48;
            if (x_48 > x_402) x_48 = x_402;
            const float x2 = x_30 + x_30;
            const float x3 = x_48 + x2;
            const float x_403 = self->field_40;
            float x_482 = self->field_48;
            if (x_403 > x_482) x_482 = x_403;
            self->field_68 = self->field_44;
            x_4C = x_482 - x2;
            if (x3 > x_FC) {
                self->field_64 = x3;
            }
            else if (x_FC > x_4C) {
                self->field_64 = x_4C;
            }
            else {
                self->field_64 = x_FC;
            }
            if (!(x_FC > x3 - x_30)) {
                yes = false;
                break;
            }
            x = x_FC;
        }
        yes = x_30 + x_4C > x;
    } while (false);
    self->field_61 = yes;
    self->field_60 = 0;
    auto* world2 = g_E188A8.get();
    Vec3 place{};
    place.x = x_FC;
    place.y = 0.0f;
    place.z = x_104;
    if (exe::Game_PointOutsideMapBounds(world2, &place)) {
        place.x = x_FC;
        place.y = 0.0f;
        place.z = x_104;
        auto* result = exe::function_489C40(world2, &place);
        if (result == self->field_3C.get()) self->field_60 = 1;
    }
}

// 9C91B0
BotApproachZone* BotApproachZone_Construct(BotApproachZone* self, s32 arg1) {
    exe::BotApproach_ConstructSpeedReference(self, arg1, s32(floatBits(9999.0f)));
    self->field_0 = kTable_Vt00D20E84;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -5e+01f, 1e+02f);
    self->field_2C = uniformFloatRange + singleton->field_53C;
    self->field_30 = exe::Random_UniformFloatRange(1, 5e+02f, 8e+02f);
    self->field_34 = 1.0f;
    self->field_38 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_60 = 0;
    self->field_61 = 0;
    exe::BotApproachZone_RefreshZone(self);
    exe::BotApproachZone_RefreshTarget(self);
    return self;
}

// 9C92F0
Object_18* BotStateRetreatMoveTo_Enter(BotApproachRetreat* self) {
    auto* moveDetailLodError = as<Object_18>(self->field_4.gameTuning_0->moveDetailLodError.get());
    self->field_18 = moveDetailLodError->field_268 / moveDetailLodError->field_18C;
    return moveDetailLodError;
}

// 9C9310
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9C9310(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    eax = memory<u32>(ecx + 4);
    word7C = ebp;
    word80 = esi;
    esi = ecx + 4;
    word84 = edi;
    edi = memory<u32>(eax + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word6C = ecx;
    if (!zero) goto at9C9333;
    ecx = edi;
    enter(c, entry - 0x84, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x23);  // EntityPose_RefreshWorld
at9C9333:
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(edi + 0x104));
    ecx = memory<u32>(esi);
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(::map::edgeOf(eax).north);
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x30));
    word60 = x0.u[0];
    part<float>(word78, 0) = float(fpu.pop());
    { const u32 bits = bitsOf(::map::edgeOf(eax).west); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word5C, 0));
    word58 = x0.u[0];
    { const u32 bits = bitsOf(::map::edgeOf(eax).east); x0 = {}; x0.u[0] = bits; }
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(0.0);
    word68 = x0.u[0];
    { const u32 bits = bitsOf(::map::edgeOf(eax).south); x0 = {}; x0.u[0] = bits; }
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    word64 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word78, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0xB2);  // Math_InterpolateClamped
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word64, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word78, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0xEB);  // Math_InterpolateClamped
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word68, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word78, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x124);  // Math_InterpolateClamped
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word78, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x15D);  // Math_InterpolateClamped
    { const u8 result = u8(memory<u8>(game::exe::var::data::data_F8A5DC) & 1); zero = result == 0; }
    part<float>(word44, 0) = float(fpu.pop());
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x2 = {}; x2.u[0] = bits; }
    if (!zero) goto at9C94D4;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8A5DC) |= 1;
    memory<u32>(game::exe::var::data::data_F8A5BC) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A5C0) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F8A5C4) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A5C8) = x2.u[0];
    memory<u32>(game::exe::var::data::data_F8A5CC) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F8A5D0) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A5D4) = x2.u[0];
    memory<u32>(game::exe::var::data::data_F8A5D8) = x0.u[0];
at9C94D4:
    fpu.push(memory<float>(game::exe::var::data::data_F8A5BC));
    fpu.push(part<float>(word50, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5C0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu.push(0.0);
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5C4));
    fpu.push(part<float>(word4C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5C8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word64, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5CC));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5D0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word64, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5D4));
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::data_F8A5D8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word64, 0));
    part<float>(word64, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[4]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word74, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word74, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word74, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word78, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C962D;
    ecx = entry - 0x68;
    enter(c, entry - 0x84, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x2DB);  // Vector2f_ReciprocalLength
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = part<float>(word78, 0); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word68, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word64, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word64, 0) = float(fpu.pop());
    if (!carry && !zero) goto at9C962A;
    word78 = x0.u[0];
at9C962A:
    x0 = {};
at9C962D:
    ebp = memory<u32>(esi);
    edi = memory<u32>(ebp + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9C9683;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at9C9647;
    enter(c, entry - 0x84, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x337);  // EntityPose_RefreshWorld
at9C9647:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at9C9663;
    eax += 0xCCu;
    word88 = eax;
    edx = entry - 0x40;
    word8C = edx;
    ecx = edi + 0x74;
    enter(c, entry - 0x8C, game::exe::fn::ship::multiplied, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x351);  // Matrix_Multiply4x4
    goto at9C9666;
at9C9663:
    eax = edi + 0x74;
at9C9666:
    word88 = eax;
    ecx = edi + 0xCC;
    enter(c, entry - 0x88, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x362);  // Matrix_Copy4x4X87
    x0 = {};
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at9C9683:
    fpu.push(memory<float>(edi + 0xFC));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x64));
    fpu[0] = fpu.sub(fpu[0], part<float>(word58, 0));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x68));
    fpu[0] = fpu.sub(fpu[0], part<float>(word54, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    fpu.push(part<float>(word60, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word74, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9C96E4;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    part<float>(word74, 0) = float(fpu.pop());
    goto at9C96EC;
at9C96E4:
     fpu.drop();
    word74 = x0.u[0];
at9C96EC:
    ebp = memory<u32>(esi);
    fpu.push(part<float>(word74, 0));
    eax = memory<u32>(ebp + 8);
    fpu.push(memory<float>(eax + 0x268));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C9712;
    eax = word6C;
    fpu.push(memory<float>(eax + 0x18));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    memory<float>(eax + 0x18) = float(fpu.pop());
at9C9712:
    ecx = entry - 0x60;
    enter(c, entry - 0x84, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x40B);  // Vector2f_ReciprocalLength
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word6C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word60, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word5C, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word6C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word54, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word68, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word58, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word64, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word5C, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word6C, 0));
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word60, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word6C, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word6C, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9C97BE;
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word74, 0) = float(fpu.pop());
    goto at9C97C0;
at9C97BE:
    fpu[1] = fpu[0]; fpu.drop();
at9C97C0:
    fpu.push(part<float>(word78, 0));
    ecx = memory<u32>(ebp + 8);
    edx = memory<u32>(ebp + 0xC);
    edi = memory<u32>(ebp + 0x18);
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x188));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x3A0));
    part<float>(word94, 0) = float(fpu.pop());
    part<float>(word98, 0) = float(fpu.pop());
    enter(c, entry - 0x98, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x4E6);  // Math_InterpolateClamped
    memory<float>(edi + 0x2B4) = float(fpu.pop());
    memory<u8>(edi + 0x2B0) = u8(0);
    fpu.push(1.0);
    memory<u32>(edi + 0x2D8) = 1;
    eax = memory<u32>(esi);
    part<float>(word88, 0) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(eax + 0x2C));
    part<float>(word8C, 0) = float(fpu.pop());
    enter(c, entry - 0x8C, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x515);  // PilotBot_CommandPitchFromAltitude
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    { const u32 bits = word74; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C0) = x0.u[0];
    memory<u32>(eax + 0x2CC) = 2;
    enter(c, entry - 0x84, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x537);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x670));
    edx = memory<u32>(esi);
    ecx = memory<u32>(edx + 0x1C);
    memory<float>(ecx + 0x40) = float(fpu.pop());
    esi = memory<u32>(esi);
    ecx = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    enter(c, entry - 0x84, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x552);  // PilotCommand_GetPitchTargetOrLive
    part<float>(word88, 0) = float(fpu.pop());
    ecx = esi;
    fpu.push(part<float>(word74, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    enter(c, entry - 0x8C, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateRetreatMoveTo_Tick + 0x567);  // Bot_SetDirectionFromHeadingPitch
    edi = word84;
    esi = word80;
    ebp = word7C;
    c.esp = entry + 8; return;
}


// ---- functions whose arguments come in registers
void enter_9C8D40(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachZone_RefreshZone(incoming<BotApproachZone*>(c.ecx), incoming<World*>(c.eax)); }); }
void enter_9C8F40(Cpu& c) { enterPrivate(c, 0, [&] { return BotApproachZone_RefreshTarget(incoming<BotApproachZone*>(c.ecx), incoming<World*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTask_AccumulateManualReleaseRequest), "auto_ai", "BotTask_AccumulateManualReleaseRequest", GAME_MEMBER(BotTask_AccumulateManualReleaseRequest)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_MemberPlacementValue), "auto_ai", "BotTaskDiveBomb_MemberPlacementValue", GAME_MEMBER(BotTaskDiveBomb_MemberPlacementValue)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_ChooseEntryState), "auto_ai", "BotTaskDiveBomb_ChooseEntryState", GAME_MEMBER(BotTaskDiveBomb_ChooseEntryState)},
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_DestructBody), "auto_ai", "BotTaskDiveBomb_DestructBody", GAME_MEMBER(BotTaskDiveBomb_DestructBody)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_Describe), "auto_ai", "BotTaskDiveBomb_Describe", GAME_MEMBER(BotTaskDiveBomb_Describe)},
    {EXE_ROW(fn::ai::Vt00D20E84_Destruct), "auto_ai", "Vt00D20E84_Destruct", GAME_MEMBER(Vt00D20E84_Destruct)},
    {EXE_ROW(fn::ai::function_9C8D00), "auto_ai", "function_9C8D00", GAME_MEMBER(function_9C8D00)},
    {s32(game::exe::fn::other::BSP_BotApproachZone_RefreshZone), "auto_ai", "BotApproachZone_RefreshZone", enter_9C8D40},
    {s32(game::exe::fn::ai::BSP_BotApproachZone_RefreshTarget), "auto_ai", "BotApproachZone_RefreshTarget", enter_9C8F40},
    {EXE_ROW(fn::other::BSP_BotApproachZone_Construct), "auto_ai", "BotApproachZone_Construct", GAME_MEMBER(BotApproachZone_Construct)},
    {EXE_ROW(fn::ai::BotStateRetreatMoveTo_Enter), "auto_ai", "BotStateRetreatMoveTo_Enter", GAME_MEMBER(BotStateRetreatMoveTo_Enter)},
    {EXE_ROW(fn::ai::BotStateRetreatMoveTo_Tick), "auto_ai", "BotStateRetreatMoveTo_Tick", enter_9C9310},
};
extern "C" const x32::Fn k3a_009C8B60 = GAME_MEMBER(BotTaskDiveBomb_DestructBody); extern "C" void k3_009C8B60(x32::Cpu& c) { k3a_009C8B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009C91B0 = GAME_MEMBER(BotApproachZone_Construct); extern "C" void k3_009C91B0(x32::Cpu& c) { k3a_009C91B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009C8D40 = &::game::xai9c8200e::enter_9C8D40; extern "C" void k3_009C8D40(x32::Cpu& c) { k3a_009C8D40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009C8F40 = &::game::xai9c8200e::enter_9C8F40; extern "C" void k3_009C8F40(x32::Cpu& c) { k3a_009C8F40(c); }   // K3 direct target (batch 6: adapter of this module)
