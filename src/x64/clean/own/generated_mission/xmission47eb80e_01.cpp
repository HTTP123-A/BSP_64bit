// xmission47eb80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission47eb80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission47eb80e {
namespace {
// 47EB80
s32 function_47EB80(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 76u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 76)));
}

// 484230
Record4C* function_484230(s32 value, s32 extra, Record4C* record4C, u32, u32, u32) {
    for (; value != extra; value += 76) {
        if (record4C) exe::Record4C_Copy(record4C, value);
        record4C = advance(record4C, 76);
    }
    return record4C;
}

// 486980
void function_486980(Record4C* record4C, Record4C* record4C2, s32 arg3) {
    for (; record4C != record4C2; record4C = advance(record4C, 76)) exe::Record4C_CopyAssign(record4C, arg3);
}

// 486C60
void function_486C60(Record4C* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) exe::Record4C_Copy(self, arg1);
        self = advance(self, 76);
    }
}

// 48D370
void* function_48D370(u32 value, Record4C* record4C, s32 arg2, s32 arg3) {
    exe::function_486C60(record4C, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return as<void>(advance(record4C, arg2 * 76));
}

// 48E190
Object_5* function_48E190(Object_4* self, Object_5* object, Object_4* object2, s32 arg3, Object_4* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) self->field_8 = exe::STL_Record4CRange_Copy(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0.address = addressOf(object2);
    return object;
}

// 490470
void function_490470() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 495E20
void function_495E20(Object_4* self, u32 arg1, Object_4* object, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20) {
    Object_5& local = argumentObject<Object_5>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 76;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 76;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::STL_Vector_InsertN_Record4C(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 76;
        if (arg1 < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, at<u32>(self, 8));
            const s32 value6 = s32(arg1 * 76 + u32(value_42));
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_48E190(self, &local, self, value6, self, value_82);
        }
    }
}

// 49F2D0
s32 function_49F2D0(Object_8* self, s32 value) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(value_8, at<u32>(self, 12));
    Object_9 local{};
    local.field_0.address = 0;
    local.field_4 = value_8;
    local.field_8 = 0;
    checked::checkIterator(addressOf(self) != 0);
    local.field_0.address = addressOf(self);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) exe::STL_BitIterator_Advance(&local, value_0);
    u32 local2[3]{};
    return exe::function_49E150(self, local2, local.field_0, local.field_4, local.field_8, value);
}

// 4A9AC0
void GameClassRegistry_ClearGlobals(GameClassRegistry* self) {
    auto* singleton = exe::GameClassRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* child_02 = &singleton->field_4;
    Object_11 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    for (;;) {
        auto* singleton2 = exe::GameClassRegistry_GetSingleton(0);
        auto* child_42 = singleton2->field_4.field_4.get();
        checked::checkIteratorOwner(local.field_0.address, addressOf(&singleton2->field_4));
        if (child_0 == child_42) break;
        checked::checkIteratorNode(local.field_0.address, local.field_4.address);
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
        child_0->field_14.address = 0;
        exe::STL_ClassKeyTree_IncrementIterator(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    auto* singleton3 = exe::GameClassRegistry_GetSingleton(0);
    auto* object = &singleton3->field_4;
    exe::STL_ClassKeyTree_DestroySubtree(object, singleton3->field_4.field_4->field_4);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    object->field_8 = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_8.address = addressOf(child_45);
    exe::STL_CheckedClassWordVector_Resize(game::exe::var::data::data_E1875C, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1876C, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1879C, 0, 0);
    exe::STL_CheckedDwordVector_Resize(game::exe::var::data::data_E1878C, 0, 0);
    exe::STL_CheckedDwordVector_Resize(game::exe::var::data::data_E187AC, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1877C, 0, 0);
}

// 4B4740
void Game_SetLocalPlayerSlot(Game* self, s32 slot) {
    self->localPlayer = slot;
}

// 4B4750
void* MissionScoring_GetCommitRecord(MissionScoring* self) {
    auto* child_21A0 = self->field_21A0.get();
    return as<void>(advance(child_21A0, child_21A0->field_1424 * 644 + 4));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_47EB80), "auto_mission", "function_47EB80", GAME_MEMBER(function_47EB80)},
    {EXE_ROW(fn::mission::fn_484230), "auto_mission", "function_484230", GAME_REGISTERS(function_484230)},
    {EXE_ROW(fn::mission::fn_486980), "auto_mission", "function_486980", GAME_CDECL(function_486980)},
    {EXE_ROW(fn::mission::fn_486C60), "auto_mission", "function_486C60", GAME_REGISTERS(function_486C60)},
    {EXE_ROW(fn::mission::fn_48D370), "auto_mission", "function_48D370", GAME_MEMBER(function_48D370)},
    {EXE_ROW(fn::mission::fn_48E190), "auto_mission", "function_48E190", GAME_MEMBER(function_48E190)},
    {EXE_ROW(fn::mission::fn_490470), "auto_mission", "function_490470", GAME_STDCALL(function_490470)},
    {EXE_ROW(fn::mission::fn_495E20), "auto_mission", "function_495E20", GAME_MEMBER(function_495E20)},
    {EXE_ROW(fn::mission::appendBit), "auto_mission", "function_49F2D0", GAME_MEMBER(function_49F2D0)},
    {EXE_ROW(fn::other::BSP_GameClassRegistry_ClearGlobals), "auto_mission", "GameClassRegistry_ClearGlobals", GAME_MEMBER(GameClassRegistry_ClearGlobals)},
    {EXE_ROW(fn::other::BSP_Game_SetLocalPlayerSlot), "auto_mission", "Game_SetLocalPlayerSlot", GAME_MEMBER(Game_SetLocalPlayerSlot)},
    {EXE_ROW(fn::missionScoring::getCommitRecord), "auto_mission", "MissionScoring_GetCommitRecord", GAME_MEMBER(MissionScoring_GetCommitRecord)},
};
extern "C" const x32::Fn k3a_0047EB80 = GAME_MEMBER(function_47EB80); extern "C" void k3_0047EB80(x32::Cpu& c) { k3a_0047EB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00484230 = GAME_REGISTERS(function_484230); extern "C" void k3_00484230(x32::Cpu& c) { k3a_00484230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486980 = GAME_CDECL(function_486980); extern "C" void k3_00486980(x32::Cpu& c) { k3a_00486980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486C60 = GAME_REGISTERS(function_486C60); extern "C" void k3_00486C60(x32::Cpu& c) { k3a_00486C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D370 = GAME_MEMBER(function_48D370); extern "C" void k3_0048D370(x32::Cpu& c) { k3a_0048D370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048E190 = GAME_MEMBER(function_48E190); extern "C" void k3_0048E190(x32::Cpu& c) { k3a_0048E190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00490470 = GAME_STDCALL(function_490470); extern "C" void k3_00490470(x32::Cpu& c) { k3a_00490470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049F2D0 = GAME_MEMBER(function_49F2D0); extern "C" void k3_0049F2D0(x32::Cpu& c) { k3a_0049F2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A9AC0 = GAME_MEMBER(GameClassRegistry_ClearGlobals); extern "C" void k3_004A9AC0(x32::Cpu& c) { k3a_004A9AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B4740 = GAME_MEMBER(Game_SetLocalPlayerSlot); extern "C" void k3_004B4740(x32::Cpu& c) { k3a_004B4740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B4750 = GAME_MEMBER(MissionScoring_GetCommitRecord); extern "C" void k3_004B4750(x32::Cpu& c) { k3a_004B4750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
