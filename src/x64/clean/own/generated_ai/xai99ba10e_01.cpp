// xai99ba10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai99ba10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai99ba10e {
namespace {
// 99BA10
Math* Math_NormalizeAngleToPiByRef(Math* self, float* in) {
    const float x = std::fmod(*in, 6.2831855f);
    if (-3.1415927f >= x) {
        self->field_0 = x + 6.2831855f;
        return self;
    }
    if (!(x > 3.1415927f)) {
        self->field_0 = x;
        return self;
    }
    self->field_0 = x - 6.2831855f;
    return self;
}

// 99BB40
float PilotBot_SlewSlot(PilotBot* self, float rate, float dt) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    const float x = x_4 - x_0;
    const float x2 = rate * dt;
    if (x2 > std::fabs(x)) return x_4;
    if (0.0f > x) return x2 * -1.0f + x_0;
    const bool yes = x > 0.0f;
    return x2 * float(yes) + x_0;
}

// 99BC00
// to polish: 4 places without a name
void PilotBot_EvaluatePlanSlotAxes(PilotBot* self, Object_4* object, float x2, float x3) {
    float slewSlot = exe::PilotBot_SlewSlot(self, x2, x3);
    if (0.0f > slewSlot) {
        slewSlot = 0.0f;
    }
    else if (slewSlot > 1.0f) slewSlot = 1.0f;
    object->field_C = slewSlot;
    float slewSlot2 = exe::PilotBot_SlewSlot(advance(self, 12), x2, x3);
    if (-1.0f > slewSlot2) {
        slewSlot2 = -1.0f;
    }
    else if (slewSlot2 > 1.0f) slewSlot2 = 1.0f;
    object->field_0 = slewSlot2;
    float slewSlot3 = exe::PilotBot_SlewSlot(advance(self, 24), x2, x3);
    if (-1.0f > slewSlot3) {
        slewSlot3 = -1.0f;
    }
    else if (slewSlot3 > 1.0f) slewSlot3 = 1.0f;
    object->field_8 = slewSlot3;
    float slewSlot4 = exe::PilotBot_SlewSlot(advance(self, 36), x2, x3);
    if (-1.0f > slewSlot4) {
        slewSlot4 = -1.0f;
    }
    else if (slewSlot4 > 1.0f) slewSlot4 = 1.0f;
    object->field_4 = slewSlot4;
    float slewSlot5 = exe::PilotBot_SlewSlot(advance(self, 48), x2, x3);
    if (0.0f > slewSlot5) {
        object->field_10 = 0.0f;
        return;
    }
    if (slewSlot5 > 1.0f) slewSlot5 = 1.0f;
    object->field_10 = slewSlot5;
}

// 99BDB0
PilotPlan* PilotPlan_Construct_99BDB0(PilotPlan* self) {
    self->owner25c = kTable_PilotPlanElement;
    auto* object = &self->pitchTarget2bc;
    s32 value = 23;
    for (;;) {
        object->field_4 = 0.0f;
        object->field_0 = 0.0f;
        object = advance(object, 8);
        const s32 value2 = value - 1;
        if (value - 1 < 0) {
            self->field_C4 = 0;
            return self;
        }
        value = value2;
    }
}

// 99BE30
PilotPlan* PilotPlan_Construct_99BE30(PilotPlan* self, Object_7* object) {
    exe::function_BF7CD1(self, 200, 3, kFunction_PilotPlan_Construct, kFunction_PilotPlanElement_Destruct);
    self->field_258 = 1.0f;
    self->field_25C = 0;
    self->field_2F0.address = addressOf(object);
    self->field_2F4 = object->field_538;
    auto* child_9D4 = object->field_9D4.get();
    self->field_268 = 0;
    self->field_2F8.address = addressOf(child_9D4);
    self->field_2E0 = 7;
    const float global_E0E2EC = g_E0E2EC;
    self->field_2B8 = 1.0f;
    self->field_260 = 0.12f;
    self->field_2EC = global_E0E2EC;
    self->field_264 = 0.0f;
    exe::PilotBot_SeedPlanSlots(self);
    return self;
}

// 99BF30
void PilotBot_RepairCommandBands(PilotBot* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    auto* child_2F0 = self->field_2F0.get();
    float x_1B8 = child_2F0->field_AB0.field_1B8;
    if (!(x_1B8 > 0.0f)) x_1B8 = -0.0f - x_1B8;
    const s32 local2 = bitsOf(local);
    const s32 value = at<s32>(pointer<u8>(child_2F0->field_72C.table), 56);
    local = pointer<Object_10>(local2)->field_4;
    if (call<bool>(u32(value), &child_2F0->field_72C)) {
        float local3{};
        if (!exe::PilotAvoidBands_Search(&self->field_C8, &local)) {
            if (x_1B8 > 1.5707964f) {
                local = -1.1f;
                local3 = -1.1f;
            }
            else {
                local = 1.1f;
                local3 = 1.1f;
            }
        }
        else {
            local3 = local;
        }
        if (pointer<Object_10>(local2)->field_4 != local) {
            if (-1.0f > local3) {
                local3 = -1.0f;
            }
            else if (local3 > 1.0f) local3 = 1.0f;
            pointer<Object_10>(local2)->field_4 = local3;
            auto* child_2F02 = self->field_2F0.get();
            if (call<bool>(u32(at<s32>(pointer<u8>(child_2F02->field_72C.table), 56)), &child_2F02->field_72C)) {
                exe::PilotPlan_ResetCommandTimer(&child_2F02->field_AB0);
            }
        }
    }
    const float x_0 = pointer<Object_10>(local2)->field_0;
    local = x_0;
    float local4{};
    if (!exe::PilotAvoidBands_Search(self, &local)) {
        if (self->field_2F0->field_AB0.field_1B8 > 0.0f) {
            local = 1.1f;
            local4 = 1.1f;
        }
        else {
            local = -1.1f;
            local4 = -1.1f;
        }
    }
    else {
        local4 = local;
    }
    if (x_0 != local) {
        if (-1.0f > local4) {
            local4 = -1.0f;
        }
        else if (local4 > 1.0f) local4 = 1.0f;
        pointer<Object_10>(local2)->field_0 = local4;
        auto* child_2F03 = self->field_2F0.get();
        if (call<bool>(u32(at<s32>(pointer<u8>(child_2F03->field_72C.table), 56)), &child_2F03->field_72C)) {
            exe::PilotPlan_ResetCommandTimer(&child_2F03->field_AB0);
        }
    }
    if (callVirtual<bool>(&self->field_2F0->field_72C, 14)) {
        const float x_8 = pointer<Object_10>(local2)->field_8;
        local = x_8;
        float local5{};
        if (!exe::PilotAvoidBands_Search(&self->field_190, &local)) {
            local5 = !(x_8 >= 0.0f) ? -1.0f : 1.0f;
        }
        else {
            local5 = local;
        }
        pointer<Object_10>(local2)->field_8 = local5;
    }
    const float x_258 = self->field_258;
    if (!(1.0f > x_258)) return;
    if (!(0.0f >= x_258)) {
        local = pointer<Object_10>(local2)->field_C;
        const float x_2582 = self->field_258;
        if (!(x_2582 > local)) {
            pointer<Object_10>(local2)->field_C = x_2582;
            return;
        }
        pointer<Object_10>(local2)->field_C = local;
        return;
    }
    pointer<Object_10>(local2)->field_C = 0.01f;
    const float x = -self->field_258;
    local = pointer<Object_10>(local2)->field_10;
    if (!(local > x)) {
        pointer<Object_10>(local2)->field_10 = x;
        return;
    }
    pointer<Object_10>(local2)->field_10 = local;
}

// 99C210
s32 BotTask_PilotRobotsRow(BotTask* self) {
    const s32 value = self->field_38C.field_68->field_34 * 584 + g_F8A30C + 12;
    return value;
}

// 99C230
bool BotTask_BreakOffAllowedForUnit(BotTask* self) {
    auto* object_14 = g_E198C4.get();
    if (object_14 && object_14->field_8C) {
        auto* child_8C = object_14->field_8C.get();
        if (child_8C->field_4 != 0) {
            auto* child_34 = child_8C->field_34.get();
            if (child_34 == self->ownerBot.field_2F0.get() || child_34 == self->ownerBot.field_2F8.get()) return false;
        }
    }
    return true;
}

// 99C270
bool BotTask_TickGatePasses(BotTask* self) {
    auto* child_2F0 = self->ownerBot.field_2F0.get();
    if (child_2F0 && at<u8>(child_2F0, g_F876B8 * 8 + 2498) != 0) return true;
    return false;
}

// 99C2A0
s32 BotTask_CurrentStateQuery18(BotTask* self) {
    auto* child_310 = self->field_310.get();
    if (child_310 && callVirtual<bool>(child_310, 6)) return 1;
    return 0;
}

// 99C2C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_99C2C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x28u;
    push(c, esi);
    push(c, edi);
    edi = ecx;
    if (memory<u32>(edi + 0x2FC) == 0) goto at99C3A9;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x3C);
    enter(c, esp, edx, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x1B);
    esi = eax;
    if (esi == 0) goto at99C3A9;
    ecx = memory<u32>(edi + 0x2FC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x114);
    push(c, ebx);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x37);
    ebp = eax;
    ecx = ebp;
    setLow(ebx, 0);
    enter(c, esp, game::exe::fn::director::currentOrder, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x42);  // WeaponDirector_CurrentCommand
    if (eax != esi) goto at99C308;
    setLow(ebx, 1);
at99C308:
    ecx = ebp;
    enter(c, esp, game::exe::fn::director::currentOrder, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x4F);  // WeaponDirector_CurrentCommand
    if (eax != game::exe::var::attackMoveOrder) goto at99C329;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x5F);
    if (eax == 1) goto at99C32D;
    if (eax == 2) goto at99C32D;
at99C329:
    if (u8(ebx) == 0) goto at99C39F;
at99C32D:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0xC);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x7B);
    setLow(eax, memory<u8>(esp + 0x34));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 16282324u) == 0) goto at99C392;
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::planes::orderedTarget, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x96);  // EntityCommand_ActiveTargetDescriptor
    ecx = eax;
    enter(c, esp, game::exe::fn::orderTarget::position, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0x9D);  // TargetDescriptor_ResolvePosition
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x28));
    ecx = esp + 0x10;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::ai::BotTask_IsCommandStillValidBase + 0xC6);  // Vector3_LengthFloatThreshold
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99C39F;
at99C392:
    ebp = pop(c);
    ebx = pop(c);
    edi = pop(c);
    eax = 1;
    esi = pop(c);
    esp += 0x28u;
    c.esp = esp + 4; return;
at99C39F:
    ebp = pop(c);
    ebx = pop(c);
    edi = pop(c);
    eax = 0;
    esi = pop(c);
    esp += 0x28u;
    c.esp = esp + 4; return;
at99C3A9:
    edi = pop(c);
    eax = 2;
    esi = pop(c);
    esp += 0x28u;
    c.esp = esp + 4; return;
}


// 99C6F0
BotTask* BotTask_ConstructBase(BotTask* self, Object_13* object, s32 arg2) {
    const s32 value_4 = object->field_4;
    auto* object2 = value_4 == 0 ? nullptr : pointer<Object_7>(value_4 - 784);
    exe::PilotPlan_Construct(&self->ownerBot, object2);
    self->table = kTable_BotTask;
    self->field_300 = arg2;
    self->field_304 = 1.0f;
    self->field_308 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_30C = kText_x;
    self->field_310.address = 0;
    auto* botTaskGun = &self->field_314;
    exe::BotTaskGun_Construct(botTaskGun, self);
    exe::PilotBot_OpportunisticRocketConstruct(&self->field_38C, self);
    self->field_38C.field_5C = exe::Random_UniformFloatRange(0, -1.0f, 0);
    self->field_38C.field_68.address = addressOf(object);
    self->field_38C.field_60 = -1.0f;
    self->field_38C.field_64 = 1;
    Object_22* object3 = pointer<Object_22>(object->field_34 * 584 + g_F8A30C + 12);
    if (!object3) return self;
    const s32 value_228 = object3->field_228;
    exe::BotTaskGun_InitAimParameters(botTaskGun, value_228, object3->field_220, object3->field_224, object3->field_22C);
    float x = object3->field_220 * 3.0f;
    if (0.08f > x) x = 0.08f;
    const float x_230 = object3->field_230;
    botTaskGun->f38 = x;
    botTaskGun->f34 = x_230;
    const float x_2302 = object3->field_230;
    self->field_314.f2c = 0.4f;
    self->field_314.f30 = x_2302 + 6.5e+02f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_NormalizeAngleToPiByRef), "auto_ai", "Math_NormalizeAngleToPiByRef", GAME_REGISTERS(Math_NormalizeAngleToPiByRef)},
    {EXE_ROW(fn::planes::BSP_PilotBot_SlewSlot), "auto_ai", "PilotBot_SlewSlot", GAME_MEMBER(PilotBot_SlewSlot)},
    {EXE_ROW(fn::planes::BSP_PilotBot_EvaluatePlanSlotAxes), "auto_ai", "PilotBot_EvaluatePlanSlotAxes", GAME_MEMBER(PilotBot_EvaluatePlanSlotAxes)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_Construct), "auto_ai", "PilotPlan_Construct_99BDB0", GAME_MEMBER(PilotPlan_Construct_99BDB0)},
    {EXE_ROW(fn::planes::BSP_PilotPlan_Construct_0099be30), "auto_ai", "PilotPlan_Construct_99BE30", GAME_MEMBER(PilotPlan_Construct_99BE30)},
    {EXE_ROW(fn::planes::BSP_PilotBot_RepairCommandBands), "auto_ai", "PilotBot_RepairCommandBands", GAME_MEMBER(PilotBot_RepairCommandBands)},
    {EXE_ROW(fn::planes::BSP_BotTask_PilotRobotsRow), "auto_ai", "BotTask_PilotRobotsRow", GAME_MEMBER(BotTask_PilotRobotsRow)},
    {EXE_ROW(fn::ai::BSP_BotTask_BreakOffAllowedForUnit), "auto_ai", "BotTask_BreakOffAllowedForUnit", GAME_MEMBER(BotTask_BreakOffAllowedForUnit)},
    {EXE_ROW(fn::ai::BSP_BotTask_TickGatePasses), "auto_ai", "BotTask_TickGatePasses", GAME_MEMBER(BotTask_TickGatePasses)},
    {EXE_ROW(fn::ai::BotTask_CurrentStateQuery18), "auto_ai", "BotTask_CurrentStateQuery18", GAME_MEMBER(BotTask_CurrentStateQuery18)},
    {EXE_ROW(fn::ai::BotTask_IsCommandStillValidBase), "auto_ai", "BotTask_IsCommandStillValidBase", enter_99C2C0},
    {EXE_ROW(fn::ai::BSP_BotTask_ConstructBase), "auto_ai", "BotTask_ConstructBase", GAME_MEMBER(BotTask_ConstructBase)},
};
extern "C" const x32::Fn k3a_0099BF30 = GAME_MEMBER(PilotBot_RepairCommandBands); extern "C" void k3_0099BF30(x32::Cpu& c) { k3a_0099BF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099BC00 = GAME_MEMBER(PilotBot_EvaluatePlanSlotAxes); extern "C" void k3_0099BC00(x32::Cpu& c) { k3a_0099BC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099BE30 = GAME_MEMBER(PilotPlan_Construct_99BE30); extern "C" void k3_0099BE30(x32::Cpu& c) { k3a_0099BE30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099C6F0 = GAME_MEMBER(BotTask_ConstructBase); extern "C" void k3_0099C6F0(x32::Cpu& c) { k3a_0099C6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099BB40 = GAME_MEMBER(PilotBot_SlewSlot); extern "C" void k3_0099BB40(x32::Cpu& c) { k3a_0099BB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099C210 = GAME_MEMBER(BotTask_PilotRobotsRow); extern "C" void k3_0099C210(x32::Cpu& c) { k3a_0099C210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099C230 = GAME_MEMBER(BotTask_BreakOffAllowedForUnit); extern "C" void k3_0099C230(x32::Cpu& c) { k3a_0099C230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099C270 = GAME_MEMBER(BotTask_TickGatePasses); extern "C" void k3_0099C270(x32::Cpu& c) { k3a_0099C270(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
