// xaia169c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia169c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia169c0e {
namespace {
// A169C0
Object_1* function_A169C0(Object_1* object, Object_1* object2, void* to) {
    if (object == object2) return object;
    for (;;) {
        auto* object3 = advance(object, 28);
        std::memcpy(object, to, 28u);
        if (object3 == object2) return object3;
        object = object3;
    }
}

// A16E10
Object_1* function_A16E10(Object_2* self, Object_1* object, u32 arg2, void* to) {
    exe::function_A169F0(object, arg2, to, self, to, addressOf(self) & 0xFFFFFF00u);
    return object + s32(arg2);
}

// A17230
void function_A17230() {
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

// A17390
void function_A17390(Object_2* self, u32, Object_1* object, u32 arg3, s32 arg4) {
    auto* child_4 = self->field_4.get();
    u32 local[8]{};
    std::memcpy(local, pointer<void>(arg4), 28u);
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - s32(addressOf(child_4));
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 == 0u) return;
    auto* child_42 = self->field_4.get();
    if (child_42) {
        const s32 value4 = s32(self->field_8.address - addressOf(child_42));
        Object_1* object2 = pointer<Object_1>(value4 / 28);
        child_42 = object2;
    }
    if (u32(s32(maxItems(28)) - s32(addressOf(child_42))) < arg3) exe::function_A17230();
    auto* child_43 = self->field_4.get();
    if (child_43) {
        const s32 value5 = s32(self->field_8.address - addressOf(child_43));
        Object_1* object3 = pointer<Object_1>(value5 / 28);
        child_43 = object3;
    }
    if (value >= addressOf(&child_43->items_0[s32(arg3)])) {
        auto* child_8 = self->field_8.get();
        const s32 value6 = s32(addressOf(child_8) - addressOf(object));
        const u32 value7 = value6 / 28;
        const s32 value8 = arg3 * 8;
        if (value7 >= arg3) {
            const s32 value9 = (value8 - s32(arg3)) * 4;
            Object_1* object4 = pointer<Object_1>(s32(addressOf(child_8)) - value9);
            self->field_8.address = addressOf(exe::function_A16EC0(self, object4, child_8, child_8));
            exe::function_A16C60(object, object4, child_8);
            exe::function_A169C0(object, &object->items_0[value9], local);
            return;
        }
        const s32 value10 = (value8 - s32(arg3)) * 4;
        exe::function_A16EC0(self, object, child_8, &object->items_0[value10]);
        const s32 value11 = s32(self->field_8.address - addressOf(object));
        const s32 value12 = value11 / 28;
        exe::function_A16E10(self, self->field_8, s32(arg3) - value12, local);
        self->field_8.address = addressOf(&self->field_8->items_0[value10]);
        exe::function_A169C0(object, s32(self->field_8.address) - value10, local);
        return;
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(28)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    auto* child_44 = self->field_4.get();
    if (child_44) {
        const s32 value14 = s32(self->field_8.address - addressOf(child_44));
        Object_1* object5 = pointer<Object_1>(value14 / 28);
        child_44 = object5;
    }
    if (addressOf(bad_alloc_std) < addressOf(&child_44->items_0[s32(arg3)])) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_A15DB0(self) + s32(arg3));
    }
    auto* result = exe::function_A161C0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_A16E10(self, exe::function_A16820(self->field_4, object, result, self, result, value15), arg3, local);
    exe::function_A16820(object, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    auto* child_45 = self->field_4.get();
    if (child_45) {
        const s32 value16 = s32(self->field_8.address - addressOf(child_45));
        Object_1* object6 = pointer<Object_1>(value16 / 28);
        child_45 = object6;
    }
    const s32 value17 = addressOf(&child_45->items_0[s32(arg3)]);
    auto* child_46 = self->field_4.get();
    if (child_46) exe::free(child_46);
    self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
    self->field_8.address = addressOf(result + value17);
    self->field_4.address = addressOf(result);
}

// A176A0
Object_6* function_A176A0(Object_2* self, Object_6* object, s32 arg2, Object_1* object2, s32 arg4) {
    auto* child_4 = self->field_4.get();
    void* p{};
    s32 value{};
    Object_1* child_42{};
    if (child_4) {
        auto* child_8 = self->field_8.get();
        const s32 value2 = s32(addressOf(child_8) - addressOf(child_4));
        const s32 value3 = value2 / 28;
        if (value3 != 0) {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = s32(addressOf(object2) - addressOf(child_4));
            const s32 value5 = value4 / 28;
            value = value5;
            exe::function_A17390(self, arg2, object2, 1, arg4);
            child_42 = self->field_4.get();
            checked::checkIteratorRange(addressOf(child_42), self->field_8.address);
            p = as<void>(advance(child_42, s32(u32(value) * 28)));
            checked::checkIteratorPoint(self, addressOf(p));
            object->field_4.address = addressOf(p);
            object->field_0.address = addressOf(self);
            return object;
        }
    }
    value = 0;
    exe::function_A17390(self, arg2, object2, 1, arg4);
    child_42 = self->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), self->field_8.address);
    p = as<void>(advance(child_42, s32(u32(value) * 28)));
    checked::checkIteratorPoint(self, addressOf(p));
    object->field_4.address = addressOf(p);
    object->field_0.address = addressOf(self);
    return object;
}

// A1D110
u8 AiPlanner_DuelNeedsReplan(AiPlanner* self) {
    const s32 value_2C = self->field_2C;
    self->field_2C = 0;
    s32 value{};
    if (self->field_28 != 0) {
        auto* child_24 = self->field_24.get();
        auto* child_242 = (*child_24).get();
        checked::checkIterator(addressOf(child_242) != addressOf(child_24));
        if (!exe::AiGroup_CommandIsEngaged(child_242->aiGroup_8)) {
            value = 1;
            return u8(value);
        }
    }
    value = u8(value_2C);
    return u8(value);
}

// A1E990
Object_9* function_A1E990(Object_9* self) {
    self->field_4 = exe::function_A168A0();
    self->field_8 = 0;
    return self;
}

// A1F9C0
void function_A1F9C0(Object_10* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    if (value_4 != value_8) self->field_8 = exe::function_A025A0(value_8, self->field_8, value_4);
}

// A1FC30
void AiPlanner_Capture_DebugDrawStripped(AiPlanner* self) {
    auto* child_16C = g_E188A8->field_19CC->field_16C.get();
    String string{};
    while (child_16C) {
        auto* entityPose_8 = child_16C->entityPose_8.get();
        auto* aiPlanner_24 = self->field_1C->aiPlanner_24.get();
        if (entityPose_8->aiPlanner_54.get() != aiPlanner_24) {
            string.length = 0;
            string.characters.address = 0;
            exe::AiPlanner_CaptureTargetScore(aiPlanner_24, entityPose_8, 0, &string);
            if (!(g_F8A9D0 & 1)) {
                global<u32>(game::exe::var::data::data_F8A9D0) |= 1;
                g_F8A9C0 = 1.0f;
                g_F8A9C4 = 1.0f;
                g_F8A9C8 = 1.0f;
                g_F8A9CC = 1.0f;
            }
            if (entityPose_8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_8, 0);
            string.destroy();
        }
        child_16C = child_16C->field_4.get();
    }
}

// A20190
void function_A20190() {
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

// A20200
void function_A20200() {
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

// A214F0
Object_17* function_A214F0(Object_17* self, Object_18* object) {
    const u32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0u ? pointer<Bad_alloc_std>(object->field_8 - s32(value_4) >> 5) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x7FFFFFF)) exe::function_A04F60();
    const s32 result = exe::function_9FF420(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 32 + result;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4, value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_A1B8A0(value_42, value_8, self->field_4, self, value, value);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A169C0), "auto_ai", "function_A169C0", GAME_CDECL(function_A169C0)},
    {EXE_ROW(fn::AI::fn_A16E10), "auto_ai", "function_A16E10", GAME_MEMBER(function_A16E10)},
    {EXE_ROW(fn::AI::fn_A17230), "auto_ai", "function_A17230", GAME_STDCALL(function_A17230)},
    {EXE_ROW(fn::AI::fn_A17390), "auto_ai", "function_A17390", GAME_MEMBER(function_A17390)},
    {EXE_ROW(fn::AI::fn_A176A0), "auto_ai", "function_A176A0", GAME_MEMBER(function_A176A0)},
    {EXE_ROW(fn::ai::AiPlanner_DuelNeedsReplan), "auto_ai", "AiPlanner_DuelNeedsReplan", GAME_MEMBER(AiPlanner_DuelNeedsReplan)},
    {EXE_ROW(fn::AI::fn_A1E990), "auto_ai", "function_A1E990", GAME_MEMBER(function_A1E990)},
    {EXE_ROW(fn::AI::fn_A1F9C0), "auto_ai", "function_A1F9C0", GAME_MEMBER(function_A1F9C0)},
    {EXE_ROW(fn::ai::AiPlanner_Capture_DebugDrawStripped), "auto_ai", "AiPlanner_Capture_DebugDrawStripped", GAME_MEMBER(AiPlanner_Capture_DebugDrawStripped)},
    {EXE_ROW(fn::ai::function_A20190), "auto_ai", "function_A20190", GAME_STDCALL(function_A20190)},
    {EXE_ROW(fn::AI::fn_A20200), "auto_ai", "function_A20200", GAME_STDCALL(function_A20200)},
    {EXE_ROW(fn::AI::fn_A214F0), "auto_ai", "function_A214F0", GAME_MEMBER(function_A214F0)},
};
extern "C" const x32::Fn k3a_00A16E10 = GAME_MEMBER(function_A16E10); extern "C" void k3_00A16E10(x32::Cpu& c) { k3a_00A16E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A17230 = GAME_STDCALL(function_A17230); extern "C" void k3_00A17230(x32::Cpu& c) { k3a_00A17230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A17390 = GAME_MEMBER(function_A17390); extern "C" void k3_00A17390(x32::Cpu& c) { k3a_00A17390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A176A0 = GAME_MEMBER(function_A176A0); extern "C" void k3_00A176A0(x32::Cpu& c) { k3a_00A176A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1F9C0 = GAME_MEMBER(function_A1F9C0); extern "C" void k3_00A1F9C0(x32::Cpu& c) { k3a_00A1F9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A20200 = GAME_STDCALL(function_A20200); extern "C" void k3_00A20200(x32::Cpu& c) { k3a_00A20200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A214F0 = GAME_MEMBER(function_A214F0); extern "C" void k3_00A214F0(x32::Cpu& c) { k3a_00A214F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A169C0 = GAME_CDECL(function_A169C0); extern "C" void k3_00A169C0(x32::Cpu& c) { k3a_00A169C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
