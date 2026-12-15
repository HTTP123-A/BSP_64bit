// xai9bb6b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bb6b0_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9bb6b0 {
namespace {
// 9BB6B0
bool BotTaskLeaveAlone_VSlot34_ReturnFalse() {
    return false;
}

// 9BB6D0
bool BotTaskLeaveAlone_VSlot30_ReturnFalse() {
    return false;
}

// 9BB6E0
s32 BotTaskLeaveAlone_GetTypeId() {
    return 3;
}

// 9BB9E0
s32 BotTaskFlikFlak_GetTypeId() {
    return 10;
}

// 9BB9F0
s32 BotTaskFlikFlak_GetName() {
    return kText_flikflak;
}

// 9BBAD0
BotTaskSplitS* BotTaskSplitS_Construct(BotTaskSplitS* self, s32 arg1) {
    exe::BotTask_ConstructBase(self, arg1, 15);
    self->field_0 = kTable_BotTaskSplitS;
    self->field_3F8 = 0;
    float x{};
    if (exe::Random_UniformFloatRange(1, 0, 1.0f) > 0.5f) {
        x = -1.0f;
    }
    else {
        x = 1.0f;
    }
    self->field_3FC = x;
    float result = callVirtualFloat(self->field_2F4.get(), 14);
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->planeClass_2F8);
    if (levelFlightSpeed > result) result = levelFlightSpeed;
    self->field_400 = result;
    return self;
}

// 9BBBC0
bool function_9BBBC0() {
    return true;
}

// 9BBBD0
s32 BotTaskSplitS_GetTypeId() {
    return 10;
}

// 9BCE30
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9BCE30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9BCB70u, 0x9BCE38u);  // BotApproachMoveOnPath_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9BCE48;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x9BCE45u);  // _free
at9BCE48:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9BCFD0
s32 BotTaskMoveOnPath_Slot10() {
    return 3;
}

// 9BCFE0
s32 BotTaskMoveOnPath_GetName() {
    return kText_moveonpath;
}

// 9BD3C0
Object_3* BotTaskMoveOnPath_GetSteerPoint(BotTaskMoveOnPath* self, Object_3* object) {
    u32 local[3]{};
    auto* result = call<Vec3*>(u32(*self->field_3F8.get()), &self->field_3F8, {local});
    object->field_0 = result->x;
    object->field_C = 1;
    object->field_4 = result->y;
    object->field_8 = result->z;
    return object;
}

// 9BDB90
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9BDB90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x9BD9D0u, 0x9BDB98u);  // BotTaskMoveOnPath_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at9BDBA8;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x9BDBA5u);  // _free
at9BDBA8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 9BE0E0
s32 VirtualReturnZero() {
    return 0;
}

// 9BE2C0
Vec3* BotApproachMoveTo_GetTargetPoint(BotApproachMoveTo* self, Vec3* to) {
    to->x = self->field_48;
    to->y = self->field_4C;
    to->z = self->field_50;
    return to;
}

// 9C2670
void BotStateMoveToCircle_DebugDraw(BotStateMoveToCircle* self) {
    auto* child_4 = self->field_4.get();
    DebugDraw debugDraw{};
    debugDraw.field_C = 1.0f;
    debugDraw.field_10 = 1.0f;
    debugDraw.field_14 = 1.0f;
    debugDraw.field_18 = 1.0f;
    auto* child_8 = child_4->field_8.get();
    callVirtual(child_4, 0, {&debugDraw});
    exe::DebugDraw_Circle64(&debugDraw, &debugDraw.field_C, child_8->field_268);
}

// 9C2B70
s32 LandMoveTo_CallbackScalarAdjustor(BotStateMoveTo* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -24), arg1);
}

// 9C2CF0
LandMoveToState* function_9C2CF0(BotStateDogfightMoveTo* self, u32 arg1) {
    auto* landMoveToState = as<LandMoveToState>(advance(self, -24));
    exe::LandMoveToState_Destroy(landMoveToState);
    if (arg1 & 1) exe::free(landMoveToState);
    return landMoveToState;
}

// 9C3160
s32 BotTaskMoveTo_Slot10() {
    return 3;
}

// 9C3170
s32 BotTaskMoveTo_GetName() {
    return kText_moveto;
}

// 9C32A0
s32 BotTaskMoveTo_Release(BotTaskMoveTo* self) {
    const s32 refreshPathLeg = exe::BotApproach_RefreshPathLeg(&self->field_3F8, -1.0f, 0xF87574u);
    auto* child_310 = self->field_310.get();
    if (!child_310) return refreshPathLeg;
    return callVirtual<s32>(child_310, 2);
}

// 9C3B90
BotTaskMoveTo* function_9C3B90(BotTaskMoveToForAttackMove* self, u32 arg1) {
    auto* botTaskMoveTo = as<BotTaskMoveTo>(advance(self, -1016));
    exe::BotTaskMoveTo_DestructBody(botTaskMoveTo);
    if (arg1 & 1) exe::free(botTaskMoveTo);
    return botTaskMoveTo;
}

// 9C3BA0
BotTaskMoveTo* function_9C3BA0(BotTaskMoveToForAttackMove* self, u32 arg1) {
    auto* botTaskMoveTo = as<BotTaskMoveTo>(advance(self, -1128));
    exe::BotTaskMoveTo_DestructBody(botTaskMoveTo);
    if (arg1 & 1) exe::free(botTaskMoveTo);
    return botTaskMoveTo;
}

x32::Rep rows[] = {
    {0x9BB6B0, "lanec_ai", "BotTaskLeaveAlone_VSlot34_ReturnFalse", GAME_STDCALL(BotTaskLeaveAlone_VSlot34_ReturnFalse)},
    {0x9BB6D0, "lanec_ai", "BotTaskLeaveAlone_VSlot30_ReturnFalse", GAME_STDCALL(BotTaskLeaveAlone_VSlot30_ReturnFalse)},
    {0x9BB6E0, "lanec_ai", "BotTaskLeaveAlone_GetTypeId", GAME_STDCALL(BotTaskLeaveAlone_GetTypeId)},
    {0x9BB9E0, "lanec_ai", "BotTaskFlikFlak_GetTypeId", GAME_STDCALL(BotTaskFlikFlak_GetTypeId)},
    {0x9BB9F0, "lanec_ai", "BotTaskFlikFlak_GetName", GAME_STDCALL(BotTaskFlikFlak_GetName)},
    {0x9BBAD0, "lanec_ai", "BotTaskSplitS_Construct", GAME_MEMBER(BotTaskSplitS_Construct)},
    {0x9BBBC0, "lanec_ai", "function_9BBBC0", GAME_STDCALL(function_9BBBC0)},
    {0x9BBBD0, "lanec_ai", "BotTaskSplitS_GetTypeId", GAME_STDCALL(BotTaskSplitS_GetTypeId)},
    {0x9BCE30, "lanec_ai", "sub_9BCE30", enter_9BCE30},
    {0x9BCFD0, "lanec_ai", "BotTaskMoveOnPath_Slot10", GAME_STDCALL(BotTaskMoveOnPath_Slot10)},
    {0x9BCFE0, "lanec_ai", "BotTaskMoveOnPath_GetName", GAME_STDCALL(BotTaskMoveOnPath_GetName)},
    {0x9BD3C0, "lanec_ai", "BotTaskMoveOnPath_GetSteerPoint", GAME_MEMBER(BotTaskMoveOnPath_GetSteerPoint)},
    {0x9BDB90, "lanec_ai", "sub_9BDB90", enter_9BDB90},
    {0x9BE0E0, "lanec_ai", "VirtualReturnZero", GAME_STDCALL(VirtualReturnZero)},
    {0x9BE2C0, "lanec_ai", "BotApproachMoveTo_GetTargetPoint", GAME_MEMBER(BotApproachMoveTo_GetTargetPoint)},
    {0x9C2670, "lanec_ai", "BotStateMoveToCircle_DebugDraw", GAME_MEMBER(BotStateMoveToCircle_DebugDraw)},
    {0x9C2B70, "lanec_ai", "LandMoveTo_CallbackScalarAdjustor", GAME_MEMBER(LandMoveTo_CallbackScalarAdjustor)},
    {0x9C2CF0, "lanec_ai", "function_9C2CF0", GAME_MEMBER(function_9C2CF0)},
    {0x9C3160, "lanec_ai", "BotTaskMoveTo_Slot10", GAME_STDCALL(BotTaskMoveTo_Slot10)},
    {0x9C3170, "lanec_ai", "BotTaskMoveTo_GetName", GAME_STDCALL(BotTaskMoveTo_GetName)},
    {0x9C32A0, "lanec_ai", "BotTaskMoveTo_Release", GAME_MEMBER(BotTaskMoveTo_Release)},
    {0x9C3B90, "lanec_ai", "function_9C3B90", GAME_MEMBER(function_9C3B90)},
    {0x9C3BA0, "lanec_ai", "function_9C3BA0", GAME_MEMBER(function_9C3BA0)},
};
const bool installed = install(rows);
}  // namespace
}
