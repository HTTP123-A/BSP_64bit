// xscript555060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript555060e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript555060e {
namespace {
// 555060
Object_2* function_555060(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// 5578C0
Object_3* function_5578C0(Object_3* self, Object_4* object) {
    auto* child_4 = object->field_4.get();
    Bad_alloc_std* bad_alloc_std{};
    if (!child_4) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>(s32(object->field_8.address - addressOf(child_4)) / 20);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0xCCCCCCC)) exe::function_556D50();
    auto* result = exe::function_5536A0(bad_alloc_std);
    self->field_4.address = addressOf(result);
    self->field_8.address = addressOf(result);
    self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 20));
    auto* child_8 = object->field_8.get();
    checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
    auto* child_42 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), object->field_8.address);
    const s32 value = addressOf(child_42) & 0xFFFFFF00u;
    self->field_8.address = addressOf(exe::function_555060(child_42, child_8, self->field_4, self, value, value));
    return self;
}

// 5765A0
void function_5765A0(s32 value, Object_6* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_5765A0(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_4F02E0(object2, local, object2, *child_4, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 59AD50
void function_59AD50(Object_8* self) {
    self->field_5F0 = 0;
}

// 5C5DA0
void MissionTree_ReadSideBlockFromLua(MissionTree* self, MissionTree* out) {
    self->field_0 = 1;
    callVirtual(out, 4, {0, kText_briefingGuiLayer, 0, &self->field_4});
    if (callVirtual<bool>(out, 5, {0, kText_primaryObjectives})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_primaryObjectives, &self->field_14);
    }
    if (callVirtual<bool>(out, 5, {0, kText_secondaryObjectives})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_secondaryObjectives, &self->field_24);
    }
    if (callVirtual<bool>(out, 5, {0, kText_hiddenObjectives})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_hiddenObjectives, &self->field_34);
    }
    if (callVirtual<bool>(out, 5, {0, kText_hiddenHints})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_hiddenHints, &self->field_44);
    }
    if (callVirtual<bool>(out, 5, {0, kText_loadingBackgrounds})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_loadingBackgrounds, &self->field_54);
    }
    if (callVirtual<bool>(out, 5, {0, kText_hints})) exe::MissionTree_ReadStringVector(out, 0, kText_hints, &self->field_64);
    if (callVirtual<bool>(out, 5, {0, kText_allunitsid}) && callVirtual<bool>(out, 5, {0, kText_allunitsid})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_allunitsid, &self->field_74);
    }
    if (callVirtual<bool>(out, 5, {0, kText_allunitsnum}) && callVirtual<bool>(out, 5, {0, kText_allunitsnum})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_allunitsnum, &self->field_84);
    }
    if (callVirtual<bool>(out, 5, {0, kText_allunitslockid}) && callVirtual<bool>(out, 5, {0, kText_allunitslockid})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_allunitslockid, &self->field_A4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_allunitslocknum}) && callVirtual<bool>(out, 5, {0, kText_allunitslocknum})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_allunitslocknum, &self->field_B4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_allunitslockhint}) && callVirtual<bool>(out, 5, {0, kText_allunitslockhint})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_allunitslockhint, &self->field_C4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_changeables}) && callVirtual<bool>(out, 5, {0, kText_changeables})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_changeables, &self->field_94);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidIC1v1}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidIC1v1})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidIC1v1, &self->field_114);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidIC2v2}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidIC2v2})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidIC2v2, &self->field_124);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidIC3v3}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidIC3v3})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidIC3v3, &self->field_134);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidIC4v4}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidIC4v4})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidIC4v4, &self->field_144);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidDuel}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidDuel})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidDuel, &self->field_D4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidSiege}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidSiege})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidSiege, &self->field_E4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidEscort}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidEscort})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidEscort, &self->field_F4);
    }
    if (callVirtual<bool>(out, 5, {0, kText_multiunitsidCompetitive}) && callVirtual<bool>(out, 5, {0, kText_multiunitsidCompetitive})) {
        exe::MissionTree_ReadStringVector(out, 0, kText_multiunitsidCompetitive, &self->field_104);
    }
}

// 5C8170
MissionRecord* function_5C8170(s32 i, s32 arg2, MissionRecord* missionRecord) {
    for (; i != arg2; i += 1076) {
        exe::MissionRecord_Assign_Provisional(missionRecord, i);
        missionRecord = advance(missionRecord, 1076);
    }
    return missionRecord;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_555060), "auto_script", "function_555060", GAME_REGISTERS(function_555060)},
    {EXE_ROW(fn::script::fn_5578C0), "auto_script", "function_5578C0", GAME_MEMBER(function_5578C0)},
    {EXE_ROW(fn::script::fn_5765A0), "auto_script", "function_5765A0", GAME_MEMBER(function_5765A0)},
    {EXE_ROW(fn::script::function_59AD50), "auto_script", "function_59AD50", GAME_MEMBER(function_59AD50)},
    {EXE_ROW(fn::script::BSP_MissionTree_ReadSideBlockFromLua), "auto_script", "MissionTree_ReadSideBlockFromLua", GAME_MEMBER(MissionTree_ReadSideBlockFromLua)},
    {EXE_ROW(fn::script::fn_5C8170), "auto_script", "function_5C8170", GAME_CDECL(function_5C8170)},
};
extern "C" const x32::Fn k3a_005578C0 = GAME_MEMBER(function_5578C0); extern "C" void k3_005578C0(x32::Cpu& c) { k3a_005578C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005765A0 = GAME_MEMBER(function_5765A0); extern "C" void k3_005765A0(x32::Cpu& c) { k3a_005765A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C8170 = GAME_CDECL(function_5C8170); extern "C" void k3_005C8170(x32::Cpu& c) { k3a_005C8170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00555060 = GAME_REGISTERS(function_555060); extern "C" void k3_00555060(x32::Cpu& c) { k3a_00555060(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
