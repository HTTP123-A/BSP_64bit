// xai41e960e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai41e960e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai41e960e {
namespace {
// 41E960
void AvoidZoneManager_ClearBodyAndHullCaches(AvoidZoneManager* self) {
    u32 value = 0u;
    for (;;) {
        auto* vectorFirst = self->vectorFirst.get();
        if (!vectorFirst || value >= u32(s32(self->vectorLast.address - addressOf(vectorFirst)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x5C), value);
        exe::DYN_QueueBodyRelease_Provisional(g_E188A8->dyn_18, at<s32>(self->vectorFirst, s32(value << 2)));
        ++value;
    }
    auto* vectorLast = self->vectorLast.get();
    checked::checkIteratorRange(self->vectorFirst.address, addressOf(vectorLast));
    auto* vectorFirst2 = self->vectorFirst.get();
    checked::checkIteratorRange(addressOf(vectorFirst2), self->vectorLast.address);
    if (vectorFirst2 != vectorLast) {
        const s32 value2 = s32(self->vectorLast.address - addressOf(vectorLast)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(vectorFirst2, value3);
        if (value2 > 0) exe::memmove_s(vectorFirst2, value3, vectorLast, value3);
        self->vectorLast.address = addressOf(object);
    }
    auto* child_4 = self->field_6C.field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_6C.field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_6C.field_8 = 0;
    if (child_0 != self->field_6C.field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::DYN_ConvexHull_Destroy(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_6C.field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 41F0D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_41F0D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::AvoidZoneRegistry_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    esi = ecx;
    word10 = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CE38E4;
    word4 = 1;
    enter(c, entry - 0x14, game::exe::fn::ai::BSP_AvoidZoneRegistry_ClearLayers, game::exe::fn::ai::AvoidZoneRegistry_Destruct + 0x30);  // AvoidZoneRegistry_ClearLayers
    ecx = esi + 4;
    enter(c, entry - 0x14, game::exe::fn::other::STL_List_Tidy_0041d710, game::exe::fn::ai::AvoidZoneRegistry_Destruct + 0x38);  // STL_List_Tidy_0041d710
    ecx = wordC;
    memory<u32>(game::exe::var::deleteSingleton::at) = 0;
    memory<u32>(esi) = game::exe::vtable::NoTable;  // "@$A"
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// 41F3F0
Object_11* function_41F3F0(Object_10* self, Object_11* object, Object_10* object2, s32 arg3, Object_10* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) self->field_8 = exe::function_4195D0(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0.address = addressOf(object2);
    return object;
}

// 41F600
void AvoidZoneManager_ClearGroups(AvoidZoneManager* self) {
    self->groupCount = 0;
    auto* object = &self->groupSlots;
    s32 value = 20;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 0, {1});
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            exe::AvoidZoneManager_ClearBodyAndHullCaches(self);
            return;
        }
        value = value2;
    }
}

// 41F640
TerrainGridLayer* function_41F640(TerrainGridLayer* self, u32 arg1) {
    self->vtable = kTable_TerrainGridLayer;
    const s32 gridFirst = self->gridFirst;
    if (gridFirst != 0) exe::free(gridFirst);
    self->gridFirst = 0;
    self->gridLast = 0;
    self->gridEnd = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 41F7B0
void function_41F7B0(Object_14* self, Object_14* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 41F8E0
void function_41F8E0() {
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

// 41F980
void AvoidZoneManager_Destruct(AvoidZoneManager* self) {
    self->vtable = kTable_AvoidZoneManager;
    exe::AvoidZoneManager_ClearGroups(self);
    exe::CriticalSection_DestroyOwned(&self->criticalSection);
    auto* object = &self->field_6C;
    exe::STL_List_Clear(object);
    exe::free(object->field_4);
    object->field_4.address = 0;
    auto* vectorFirst = self->vectorFirst.get();
    if (vectorFirst) exe::free(vectorFirst);
    self->vectorFirst.address = 0;
    self->vectorLast.address = 0;
    self->vectorEnd = 0;
    g_E17624 = 0;
    self->vtable = kText_A;
}

// 420410
void function_420410() {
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

// 4211D0
s32 function_4211D0(Object_10* self, u32, s32 arg2, u32 arg3, Object_11* object) {
    const s32 value_4 = object->field_4;
    s32 value_8 = object->field_8;
    Object_17 local{};
    local.field_0.address = object->field_0.address;
    const s32 value_42 = self->field_4;
    local.field_4 = value_4;
    local.field_8 = value_8;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_42;
        value_8 = value2 * 0x2aaaaaab;
        const u32 value3 = value2 / 12;
        value = value3;
    }
    if (arg3 == 0u) return value_8;
    s32 value4{};
    if (value_42 == 0) {
        value4 = 0;
    }
    else {
        const s32 value5 = (self->field_8 - value_42) / 12;
        value4 = value5;
    }
    if (u32(s32(maxItems(12)) - value4) < arg3) exe::function_420410();
    s32 value6{};
    if (value_42 == 0) {
        value6 = 0;
    }
    else {
        const s32 value7 = (self->field_8 - value_42) / 12;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value8 = (value_82 - arg2) / 12;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 12;
            const s32 value10 = value_82 - value9;
            self->field_8 = exe::function_41F510(self, value10, value_82, value_82);
            exe::function_41DB10(arg2, value10, value_82);
            const s32 fill = exe::STL_Pod12Range_Fill(arg2, value9 + arg2, &local);
            return fill;
        }
        const s32 value11 = arg3 * 12;
        exe::function_41F510(self, arg2, value_82, value11 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value12 = (value_83 - arg2) / 12;
        exe::function_41E590(self, value_83, s32(arg3) - value12, &local);
        self->field_8 += value11;
        return exe::STL_Pod12Range_Fill(arg2, self->field_8 - value11, &local);
    }
    const s32 value13 = value >> 1;
    u32 value14 = u32(s32(maxItems(12)) - value13) >= value ? u32(s32(value) + value13) : 0u;
    s32 value15{};
    if (value_42 == 0) {
        value15 = 0;
    }
    else {
        const s32 value16 = (self->field_8 - value_42) / 12;
        value15 = value16;
    }
    if (value14 < u32(value15 + s32(arg3))) value14 = exe::STL_vector12_size(self) + s32(arg3);
    const s32 result = exe::STL_allocate_12B(value14);
    const u32 value17 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_41E590(self, exe::STL_Pod12Range_UninitializedCopy(self->field_4, arg2, result, self, result, value17), arg3, &local);
    exe::STL_Pod12Range_UninitializedCopy(arg2, self->field_8, result2, self, result, value17 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value18{};
    if (value_43 == 0) {
        value18 = 0;
    }
    else {
        const s32 value19 = (self->field_8 - value_43) / 12;
        value18 = value19;
    }
    const s32 value20 = s32(arg3) + value18;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(value14 * 12);
    self->field_8 = result + value20 * 12;
    self->field_4 = result;
    return result;
}

// 421500
AvoidZoneManager* AvoidZoneManager_Construct(AvoidZoneManager* self) {
    self->vtable = kTable_AvoidZoneManager;
    self->vectorFirst.address = 0;
    self->vectorLast.address = 0;
    self->vectorEnd = 0;
    auto* object = &self->field_6C;
    object->field_4.address = addressOf(exe::STL_List_BuyHeadNode());
    object->field_8 = 0;
    self->groupCount = 0;
    self->groupSlots.field_0.address = 0;
    self->groupSlots.field_4 = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->criticalSection.field_0 = exe::CriticalSection_Create();
    return self;
}

// 421AE0
void function_421AE0(Object_10* self, u32 arg1, Object_10* object, s32 arg3, s32 arg4) {
    Object_11& local = argumentObject<Object_11>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 12;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 12;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::function_4211D0(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 12;
        if (arg1 < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = s32(u32(value_42) + arg1 * 12);
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_41F3F0(self, &local, self, value6, self, value_82);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_AvoidZoneManager_ClearBodyAndHullCaches_0041), "auto_ai", "AvoidZoneManager_ClearBodyAndHullCaches", GAME_MEMBER(AvoidZoneManager_ClearBodyAndHullCaches)},
    {EXE_ROW(fn::ai::AvoidZoneRegistry_Destruct), "auto_ai", "AvoidZoneRegistry_Destruct", enter_41F0D0},
    {EXE_ROW(fn::AI::fn_41F3F0), "auto_ai", "function_41F3F0", GAME_MEMBER(function_41F3F0)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneManager_ClearGroups), "auto_ai", "AvoidZoneManager_ClearGroups", GAME_MEMBER(AvoidZoneManager_ClearGroups)},
    {EXE_ROW(fn::ai::function_41F640), "auto_ai", "function_41F640", GAME_MEMBER(function_41F640)},
    {EXE_ROW(fn::AI::fn_41F7B0), "auto_ai", "function_41F7B0", GAME_REGISTERS(function_41F7B0)},
    {EXE_ROW(fn::ai::function_41F8E0), "auto_ai", "function_41F8E0", GAME_STDCALL(function_41F8E0)},
    {EXE_ROW(fn::ai::AvoidZoneManager_Destruct), "auto_ai", "AvoidZoneManager_Destruct", GAME_MEMBER(AvoidZoneManager_Destruct)},
    {EXE_ROW(fn::AI::fn_420410), "auto_ai", "function_420410", GAME_STDCALL(function_420410)},
    {EXE_ROW(fn::AI::fn_4211D0), "auto_ai", "function_4211D0", GAME_MEMBER(function_4211D0)},
    {EXE_ROW(fn::ai::AvoidZoneManager_Construct), "auto_ai", "AvoidZoneManager_Construct", GAME_MEMBER(AvoidZoneManager_Construct)},
    {EXE_ROW(fn::AI::fn_421AE0), "auto_ai", "function_421AE0", GAME_MEMBER(function_421AE0)},
};
extern "C" const x32::Fn k3a_0041E960 = GAME_MEMBER(AvoidZoneManager_ClearBodyAndHullCaches); extern "C" void k3_0041E960(x32::Cpu& c) { k3a_0041E960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F3F0 = GAME_MEMBER(function_41F3F0); extern "C" void k3_0041F3F0(x32::Cpu& c) { k3a_0041F3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F600 = GAME_MEMBER(AvoidZoneManager_ClearGroups); extern "C" void k3_0041F600(x32::Cpu& c) { k3a_0041F600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F7B0 = GAME_REGISTERS(function_41F7B0); extern "C" void k3_0041F7B0(x32::Cpu& c) { k3a_0041F7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00420410 = GAME_STDCALL(function_420410); extern "C" void k3_00420410(x32::Cpu& c) { k3a_00420410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004211D0 = GAME_MEMBER(function_4211D0); extern "C" void k3_004211D0(x32::Cpu& c) { k3a_004211D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00421AE0 = GAME_MEMBER(function_421AE0); extern "C" void k3_00421AE0(x32::Cpu& c) { k3a_00421AE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
