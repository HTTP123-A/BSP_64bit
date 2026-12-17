// xshared7b3300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7b3300e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared7b3300e {
namespace {
// 7B3300
UnitOwnerEntity* function_7B3300(NetPath* self, u32 arg1) {
    auto* unitOwnerEntity = as<UnitOwnerEntity>(advance(self, -16));
    auto* point3PtrArray = as<Point3PtrArray>(unitOwnerEntity->items_310);
    unitOwnerEntity->field_0 = kText_P4;
    unitOwnerEntity->field_10 = kTable_NetPath;
    unitOwnerEntity->field_24 = kTable_NetPath_;
    unitOwnerEntity->field_170 = kTable_NetPath__;
    unitOwnerEntity->field_1E4 = kTable_NetPath___;
    point3PtrArray->table = kTable_NetPath____;
    point3PtrArray->table = kText_x;
    exe::Point3PtrArray_Destruct(point3PtrArray);
    exe::UnitOwnerEntity_Destruct(unitOwnerEntity);
    if (arg1 & 1) exe::free(unitOwnerEntity);
    return unitOwnerEntity;
}

// 7B3310
UnitOwnerEntity* function_7B3310(NetPath* self, u32 arg1) {
    auto* unitOwnerEntity = as<UnitOwnerEntity>(advance(self, -36));
    auto* point3PtrArray = as<Point3PtrArray>(unitOwnerEntity->items_310);
    unitOwnerEntity->field_0 = kText_P4;
    unitOwnerEntity->field_10 = kTable_NetPath;
    unitOwnerEntity->field_24 = kTable_NetPath_;
    unitOwnerEntity->field_170 = kTable_NetPath__;
    unitOwnerEntity->field_1E4 = kTable_NetPath___;
    point3PtrArray->table = kTable_NetPath____;
    point3PtrArray->table = kText_x;
    exe::Point3PtrArray_Destruct(point3PtrArray);
    exe::UnitOwnerEntity_Destruct(unitOwnerEntity);
    if (arg1 & 1) exe::free(unitOwnerEntity);
    return unitOwnerEntity;
}

// 7B3360
s32 function_7B3360(NetPath* self, s32 arg1) {
    return exe::PathOwner_SaveEntityAndPoints(advance(self, -784), arg1);
}

// 7B3450
// to polish: 5 places without a name
NetPath* function_7B3450(NetPath* self, u32 arg1) {
    auto* point3PtrArray = as<Point3PtrArray>(self->items_310);
    at<s32>(self, 0) = kText_P4;
    at<s32>(self, 16) = kTable_NetPath;
    at<s32>(self, 36) = kTable_NetPath_;
    at<s32>(self, 368) = kTable_NetPath__;
    at<s32>(self, 484) = kTable_NetPath___;
    point3PtrArray->table = kTable_NetPath____;
    point3PtrArray->table = kText_x;
    exe::Point3PtrArray_Destruct(point3PtrArray);
    exe::UnitOwnerEntity_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7B34B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_7B34B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    push(c, ecx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x20);
    enter(c, esp, edx, game::exe::fn::other::BSP_Point3PtrArray_AddPoint + 0xB);
    ecx = memory<u32>(esp + 0xC);
    fpu.push(memory<float>(ecx));
    memory<u32>(esp + 4) = eax;
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    ecx = esi + 4;
    memory<float>(eax + 8) = float(fpu.pop());
    eax = esp + 4;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_7B3190, game::exe::fn::other::BSP_Point3PtrArray_AddPoint + 0x30);
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 7B3AA0
bool function_7B3AA0(s32 value, Object_4* object) {
    const s32 value2 = object->field_10 - 217;
    switch (value2) {
    case 0: {
        exe::Point3Array_SetAtDirty(value + 784, object->field_20, &object->field_24);
        return true;
    }
    case 1: {
        exe::function_480890(value + 784, &object->field_20);
        return true;
    }
    case 2: {
        const s32 value_20 = object->field_20;
        Point3PtrArray* point3PtrArray = pointer<Point3PtrArray>(value + 784);
        point3PtrArray->field_18 = 0;
        exe::Point3PtrArray_InsertAt(point3PtrArray, value_20, &object->field_24);
        return true;
    }
    case 3: {
        const s32 value_202 = object->field_20;
        Point3PtrArray* point3PtrArray2 = pointer<Point3PtrArray>(value + 784);
        point3PtrArray2->field_18 = 0;
        exe::Point3PtrArray_EraseAt(point3PtrArray2, value_202);
        return true;
    }
    default: {
        return false;
    }
    }
}

// 7B3BB0
PilotPlanElement* function_7B3BB0(PilotPlanElement* self, u32 arg1) {
    self->field_0 = kTable_PilotPlanElement;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B4650
void LandSharedState_DestroyThunk(LandSharedState* self, s32 extra) {
    exe::LandSharedState_Destroy(self, extra);
}

// 7B4E90
float Vector3_CompassHeading(Vector3* self) {
    const float x = 1.5707964f - float(std::atan2(double(self->field_8), double(self->field_0)));
    if (!(0.0f > x)) return x;
    const float x2 = x + 6.2831855f;
    return x2;
}

// 7B5920
BotCondition* function_7B5920(BotCondition* self, u32 arg1) {
    self->field_0 = kTable_BotCondition;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_7B4650(Cpu& c) { enterPrivate(c, 0, [&] { return LandSharedState_DestroyThunk(incoming<LandSharedState*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_7B3300), "auto_mixed", "function_7B3300", GAME_MEMBER(function_7B3300)},
    {EXE_ROW(fn::mixed::function_7B3310), "auto_mixed", "function_7B3310", GAME_MEMBER(function_7B3310)},
    {EXE_ROW(fn::mixed::function_7B3360), "auto_mixed", "function_7B3360", GAME_MEMBER(function_7B3360)},
    {EXE_ROW(fn::mixed::function_7B3450), "auto_mixed", "function_7B3450", GAME_MEMBER(function_7B3450)},
    {EXE_ROW(fn::other::BSP_Point3PtrArray_AddPoint), "auto_mixed", "Point3PtrArray_AddPoint", enter_7B34B0},
    {EXE_ROW(fn::mixed::function_7B3AA0), "auto_mixed", "function_7B3AA0", GAME_MEMBER(function_7B3AA0)},
    {EXE_ROW(fn::mixed::function_7B3BB0), "auto_mixed", "function_7B3BB0", GAME_MEMBER(function_7B3BB0)},
    {s32(game::exe::fn::other::BSP_LandSharedState_DestroyThunk_007b4650), "auto_mixed", "LandSharedState_DestroyThunk", enter_7B4650},
    {EXE_ROW(fn::other::BSP_Vector3_CompassHeading), "auto_mixed", "Vector3_CompassHeading", GAME_MEMBER(Vector3_CompassHeading)},
    {EXE_ROW(fn::mixed::function_7B5920), "auto_mixed", "function_7B5920", GAME_MEMBER(function_7B5920)},
};
extern "C" const x32::Fn k3a_007B34B0 = enter_7B34B0; extern "C" void k3_007B34B0(x32::Cpu& c) { k3a_007B34B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B4E90 = GAME_MEMBER(Vector3_CompassHeading); extern "C" void k3_007B4E90(x32::Cpu& c) { k3a_007B4E90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
