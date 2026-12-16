// xsave994eb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave994eb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave994eb0 {
namespace {
// 994EB0
void ContentPackageList_Slot7Noop() {

}

// 994EC0
void ContentPackageList_Slot8Noop() {

}

// 994ED0
void ContentPackageList_Slot9Noop() {

}

// 994EE0
void ContentPackageList_Slot10Noop(u32) {

}

// 9960E0
BotCondition* BotConditionSimpleTimed_ScalarDelete(BotCondition* self, u32 arg1) {
    self->field_0 = kTable_BotCondition;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 999610
float PilotBot_GetAimBulletThrowMul(PilotBot* self) {
    return at<float>(g_F8A30C, self->field_34 * 584 + 592);
}

// 9999F0
bool validate_PilotBot_parameters() {
    return true;
}

// 999A80
PilotBot* PilotParkPredicate_ScalarDelete(PilotBot* self, u32 arg1) {
    self->field_0 = kTable_BotCondition;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 99A010
void thunk_BSP_ObserverLink_DestroyBase(ObserverLink* self) {
    exe::ObserverLink_DestroyBase(self);
}

// 99B1B0
s32 Plane_CommandBandRepairIfControlled(Plane* self) {
    const s32 result = call<s32>(u32(self->wheels->field_38), &self->wheels);
    if (u8(result) == 0) return result;
    return exe::PilotPlan_ResetCommandTimer(&self->field_AB0);
}

// 99B6E0
void function_99B6E0() {

}

// 99B6F0
bool function_99B6F0() {
    return true;
}

// 99B700
bool function_99B700() {
    return false;
}

// 99B720
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_99B720(Cpu& c) {
    using namespace plain;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    c.esp = entry + 4; return;
}

// 99B730
s32 function_99B730() {
    return 0;
}

// 99C3C0
Vec3* Bot_LeadPointOnTarget(Bot* self, s32 refreshWorld, EntityPose* entityPose) {
    auto* entityPose_0 = self->entityPose_0.get();
    if (entityPose_0->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_0, refreshWorld);
    const float x_FC = entityPose_0->field_FC;
    const float x_100 = entityPose_0->field_100;
    const float x_104 = entityPose_0->field_104;
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, refreshWorld);
    const float x_FC2 = entityPose->field_FC;
    const float x_1002 = entityPose->field_100;
    const float x_1042 = entityPose->field_104;
    const float x = x_1002 - x_100;
    const float x2 = x_FC2 - x_FC;
    const float x3 = x_1042 - x_104;
    const float x4 = x * x + x2 * x2 + x3 * x3;
    const float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    const float x6 = x5 / self->field_4;
    Object_20 local{};
    float x_C{};
    float x_10{};
    float x_14{};
    if (self->field_8 == 0) {
        callVirtualFloat(entityPose, 14);
        auto* result = callVirtual<Vec3*>(entityPose, 13, {&local.field_C});
        local.field_0 = x6 * result->x;
        local.field_4 = result->y * x6;
        local.field_8 = x6 * result->z;
        local.field_C = local.field_0 + x_FC2;
        local.field_10 = local.field_4 + x_1002;
        local.field_14 = local.field_8 + x_1042;
        x_C = local.field_C;
        x_10 = local.field_10;
        x_14 = local.field_14;
    }
    else {
        auto* result2 = callVirtual<Vec3*>(entityPose, 13, {&local.field_C});
        const float x7 = result2->y * x6;
        const float x8 = x6 * result2->z;
        local.field_0 = result2->x * x6 + x_FC2;
        local.field_4 = x7 + x_1002;
        local.field_8 = x8 + x_1042;
        x_C = local.field_0;
        x_10 = local.field_4;
        x_14 = local.field_8;
    }
    local.field_C = x_C - x_FC;
    local.field_10 = x_10 - x_100;
    local.field_14 = x_14 - x_104;
    const float x_102 = local.field_10;
    const float x_C2 = local.field_C;
    const float x_142 = local.field_14;
    const float x9 = x_102 * x_102 + x_C2 * x_C2 + x_142 * x_142;
    const float x10 = !(x9 > 1e-10) ? 0.0f : std::sqrt(x9);
    self->field_C = x10;
    const float x11 = x10 / self->field_4;
    auto* result3 = callVirtual<Vec3*>(entityPose, 13, {&local});
    local.field_C = result3->x * x11;
    local.field_10 = result3->y * x11;
    local.field_14 = x11 * result3->z;
    local.field_0 = local.field_C + x_FC2;
    local.field_4 = local.field_10 + x_1002;
    local.field_8 = local.field_14 + x_1042;
    self->field_10 = local.field_0;
    self->field_14 = local.field_4;
    self->field_18 = local.field_8;
    return result3;
}

// 9A2710
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9A2710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_BotApproachCloseToShip_DestructBody, game::exe::fn::shared::fn_9A2710 + 0x8);  // BotApproachCloseToShip_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9A2728;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9A2710 + 0x15);  // _free
at9A2728:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9A2890
s32 BotTaskCloseToShip_GetTypeId() {
    return 3;
}

// 9A28A0
s32 Closetoship_GetTypeName() {
    return kText_closetoship;
}

// 9A28C0
bool BotTaskCloseToShip_VSlot30_ReturnTrue() {
    return true;
}

// 9A29B0
void BotTaskCloseToShip_SetState(BotTaskCloseToShip* self, Object_22* object) {
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9A2B90
Object_23* BotTaskCloseToShip_GetTargetPoint(BotTaskCloseToShip* self, Object_23* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9A2F20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9A2F20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_BotTaskCloseToShip_DestructBody, game::exe::fn::shared::fn_9A2F20 + 0x8);  // BotTaskCloseToShip_DestructBody
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9A2F38;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_9A2F20 + 0x15);  // _free
at9A2F38:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// ---- functions whose arguments come in registers
void enter_99C3C0(Cpu& c) { enterPrivate(c, 1, [&] { return Bot_LeadPointOnTarget(incoming<Bot*>(c.ecx), incoming<s32>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::save::ContentPackageList_Slot7Noop), "lanec_save", "ContentPackageList_Slot7Noop", GAME_STDCALL(ContentPackageList_Slot7Noop)},
    {EXE_ROW(fn::save::ContentPackageList_Slot8Noop), "lanec_save", "ContentPackageList_Slot8Noop", GAME_STDCALL(ContentPackageList_Slot8Noop)},
    {EXE_ROW(fn::save::ContentPackageList_Slot9Noop), "lanec_save", "ContentPackageList_Slot9Noop", GAME_STDCALL(ContentPackageList_Slot9Noop)},
    {EXE_ROW(fn::save::ContentPackageList_Slot10Noop), "lanec_save", "ContentPackageList_Slot10Noop", GAME_STDCALL(ContentPackageList_Slot10Noop)},
    {EXE_ROW(fn::save::BotConditionSimpleTimed_ScalarDelete), "lanec_save", "BotConditionSimpleTimed_ScalarDelete", GAME_MEMBER(BotConditionSimpleTimed_ScalarDelete)},
    {EXE_ROW(fn::save::PilotBot_GetAimBulletThrowMul), "lanec_save", "PilotBot_GetAimBulletThrowMul", GAME_MEMBER(PilotBot_GetAimBulletThrowMul)},
    {EXE_ROW(fn::save::validate_PilotBot_parameters), "lanec_save", "validate_PilotBot_parameters", GAME_STDCALL(validate_PilotBot_parameters)},
    {EXE_ROW(fn::save::PilotParkPredicate_ScalarDelete), "lanec_save", "PilotParkPredicate_ScalarDelete", GAME_MEMBER(PilotParkPredicate_ScalarDelete)},
    {EXE_ROW(fn::other::thunk_BSP_ObserverLink_DestroyBase_0099a010), "lanec_save", "thunk_BSP_ObserverLink_DestroyBase", GAME_MEMBER(thunk_BSP_ObserverLink_DestroyBase)},
    {EXE_ROW(fn::save::Plane_CommandBandRepairIfControlled), "lanec_save", "Plane_CommandBandRepairIfControlled", GAME_MEMBER(Plane_CommandBandRepairIfControlled)},
    {EXE_ROW(fn::AI::fn_99B6E0), "lanec_save", "function_99B6E0", GAME_STDCALL(function_99B6E0)},
    {EXE_ROW(fn::save::function_99B6F0), "lanec_save", "function_99B6F0", GAME_STDCALL(function_99B6F0)},
    {EXE_ROW(fn::save::function_99B700), "lanec_save", "function_99B700", GAME_STDCALL(function_99B700)},
    {s32(game::exe::fn::shot::rocketWait), "lanec_save", "sub_99B720", enter_99B720},
    {EXE_ROW(fn::save::function_99B730), "lanec_save", "function_99B730", GAME_STDCALL(function_99B730)},
    {s32(game::exe::fn::ai::BSP_Bot_LeadPointOnTarget), "lanec_save", "Bot_LeadPointOnTarget", enter_99C3C0},
    {s32(game::exe::fn::shared::fn_9A2710), "lanec_save", "sub_9A2710", enter_9A2710},
    {EXE_ROW(fn::save::BotTaskCloseToShip_GetTypeId), "lanec_save", "BotTaskCloseToShip_GetTypeId", GAME_STDCALL(BotTaskCloseToShip_GetTypeId)},
    {EXE_ROW(fn::save::Closetoship_GetTypeName), "lanec_save", "Closetoship_GetTypeName", GAME_STDCALL(Closetoship_GetTypeName)},
    {EXE_ROW(fn::save::BotTaskCloseToShip_VSlot30_ReturnTrue), "lanec_save", "BotTaskCloseToShip_VSlot30_ReturnTrue", GAME_STDCALL(BotTaskCloseToShip_VSlot30_ReturnTrue)},
    {EXE_ROW(fn::ships::BSP_BotTaskCloseToShip_SetState), "lanec_save", "BotTaskCloseToShip_SetState", GAME_MEMBER(BotTaskCloseToShip_SetState)},
    {EXE_ROW(fn::save::BotTaskCloseToShip_GetTargetPoint), "lanec_save", "BotTaskCloseToShip_GetTargetPoint", GAME_MEMBER(BotTaskCloseToShip_GetTargetPoint)},
    {s32(game::exe::fn::shared::fn_9A2F20), "lanec_save", "sub_9A2F20", enter_9A2F20},
};
extern "C" const x32::Fn k3a_0099B6E0 = GAME_STDCALL(function_99B6E0); extern "C" void k3_0099B6E0(x32::Cpu& c) { k3a_0099B6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A29B0 = GAME_MEMBER(BotTaskCloseToShip_SetState); extern "C" void k3_009A29B0(x32::Cpu& c) { k3a_009A29B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
