// xaia03b00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia03b00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia03b00e {
namespace {
// A03B00
s32 function_A03B00(Object_1* self) {
    auto* child_4 = self->field_4.get();
    const s32 child_42 = *child_4;
    checked::checkIterator(u32(child_42) != addressOf(child_4));
    return child_42 + 8;
}

// A03B90
// to polish: block left with break
Object_3* function_A03B90(Object_2* self, Object_3* outIterator, Object_4* key) {
    Object_5 local{};
    Object_6* child_4{};
    Object_5* object{};
    Object_6* child_42{};
    do {
        auto* result = exe::function_A00370(self, key);
        local.field_4.address = addressOf(result);
        checked::checkIterator(self != nullptr);
        child_42 = self->field_4.get();
        local.field_0.address = addressOf(self);
        if (result != child_42) {
            const u32 value_0 = key->field_0;
            const u32 value_C = result->field_C;
            if (value_0 >= value_C) {
                if (value_0 <= value_C) {
                    const s32 value_4 = key->field_4;
                    const s32 value_10 = result->field_10;
                    if (value_4 < value_10) break;
                    if (value_4 <= value_10) {
                        const u32 value_8 = key->field_8;
                        const u32 value_14 = result->field_14;
                        if (value_8 < value_14 || (value_8 <= value_14 && key->field_C < result->field_18)) break;
                    }
                }
                object = &local;
                child_4 = object->field_4.get();
                outIterator->field_0.address = object->field_0.address;
                outIterator->field_4.address = addressOf(child_4);
                return outIterator;
            }
        }
    } while (false);
    Object_5 local2{};
    local2.field_4.address = addressOf(child_42);
    local2.field_0.address = addressOf(self);
    object = &local2;
    child_4 = object->field_4.get();
    outIterator->field_0.address = object->field_0.address;
    outIterator->field_4.address = addressOf(child_4);
    return outIterator;
}

// A03CF0
s32 function_A03CF0(Object_7* self, s32 arg1, u32 arg2, Object_8* object) {
    exe::function_A01870(arg1, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return s32(arg2 * 32) + arg1;
}

// A03DE0
Object_10* function_A03DE0(Object_9* self, Object_10* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_A025A0(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// A03EA0
void function_A03EA0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_A00BF0(arg1, arg2, arg3);
}

// A04400
Object_12* function_A04400(Object_11* self, Object_12* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_A01770(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// A05290
void function_A05290() {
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

// A05300
void function_A05300() {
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

// A05370
void function_A05370() {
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

// A05480
bool function_A05480(Object_17* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x7FFFFFF)) exe::function_A04F60();
    const s32 result = exe::function_9FF420(bad_alloc_std);
    self->field_C = s32(addressOf(bad_alloc_std)) * 32 + result;
    self->field_4 = result;
    self->field_8 = result;
    return true;
}

// A05600
s32 function_A05600(Object_7* self, u32, s32 arg2, u32 arg3, Object_19* object) {
    const s32 value_C = object->field_C;
    Object_8 local{};
    local.field_4 = object->field_4;
    const s32 value_0 = object->field_0;
    local.field_8 = object->field_8;
    const float x_14 = object->field_14;
    local.field_0 = value_0;
    const s32 value_10 = object->field_10;
    local.field_C = u8(value_C);
    const s32 value_1C = object->field_1C;
    local.field_14 = x_14;
    const float x_18 = object->field_18;
    const s32 value_4 = self->field_4;
    local.field_10 = value_10;
    local.field_18 = x_18;
    local.field_1C = value_1C;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 5) : 0u;
    if (arg3 == 0u) return value_4;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (u32(s32(maxItems(32)) - value2) < arg3) exe::function_A04F60();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 5) >= arg3) {
            const s32 value4 = arg3 * 32;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_A04450(self, value5, value_8, value_8);
            exe::function_A03EA0(arg2, value5, value_8);
            const s32 result = exe::function_A00810(arg2, value4 + arg2, &local);
            return result;
        }
        const s32 value6 = arg3 * 32;
        exe::function_A04450(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_A03CF0(self, value_82, s32(arg3) - (value_82 - arg2 >> 5), &local);
        self->field_8 += value6;
        return exe::function_A00810(arg2, self->field_8 - value6, &local);
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(32)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result2 = exe::function_9FF420(bad_alloc_std);
    const u32 value10 = arg3 & 0xFFFFFF00u;
    const s32 result3 = exe::function_A03CF0(self, exe::function_A00F60(self->field_4, arg2, result2, self, result2, value10), arg3, &local);
    exe::function_A00F60(arg2, self->field_8, result3, self, result2, value10 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    const s32 value11 = value_42 != 0 ? self->field_8 - value_42 >> 5 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 32 + result2;
    self->field_8 = value12 * 32 + result2;
    self->field_4 = result2;
    return result2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A03B00), "auto_ai", "function_A03B00", GAME_MEMBER(function_A03B00)},
    {EXE_ROW(fn::ai::function_A03B90), "auto_ai", "function_A03B90", GAME_MEMBER(function_A03B90)},
    {EXE_ROW(fn::AI::fn_A03CF0), "auto_ai", "function_A03CF0", GAME_MEMBER(function_A03CF0)},
    {EXE_ROW(fn::AI::fn_A03DE0), "auto_ai", "function_A03DE0", GAME_MEMBER(function_A03DE0)},
    {EXE_ROW(fn::AI::fn_A03EA0), "auto_ai", "function_A03EA0", GAME_CDECL(function_A03EA0)},
    {EXE_ROW(fn::AI::fn_A04400), "auto_ai", "function_A04400", GAME_MEMBER(function_A04400)},
    {EXE_ROW(fn::AI::fn_A05290), "auto_ai", "function_A05290", GAME_STDCALL(function_A05290)},
    {EXE_ROW(fn::AI::fn_A05300), "auto_ai", "function_A05300", GAME_STDCALL(function_A05300)},
    {EXE_ROW(fn::AI::fn_A05370), "auto_ai", "function_A05370", GAME_STDCALL(function_A05370)},
    {EXE_ROW(fn::AI::fn_A05480), "auto_ai", "function_A05480", GAME_MEMBER(function_A05480)},
    {EXE_ROW(fn::AI::fn_A05600), "auto_ai", "function_A05600", GAME_MEMBER(function_A05600)},
};
extern "C" const x32::Fn k3a_00A03CF0 = GAME_MEMBER(function_A03CF0); extern "C" void k3_00A03CF0(x32::Cpu& c) { k3a_00A03CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A03DE0 = GAME_MEMBER(function_A03DE0); extern "C" void k3_00A03DE0(x32::Cpu& c) { k3a_00A03DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A03EA0 = GAME_CDECL(function_A03EA0); extern "C" void k3_00A03EA0(x32::Cpu& c) { k3a_00A03EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A04400 = GAME_MEMBER(function_A04400); extern "C" void k3_00A04400(x32::Cpu& c) { k3a_00A04400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05290 = GAME_STDCALL(function_A05290); extern "C" void k3_00A05290(x32::Cpu& c) { k3a_00A05290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05300 = GAME_STDCALL(function_A05300); extern "C" void k3_00A05300(x32::Cpu& c) { k3a_00A05300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05370 = GAME_STDCALL(function_A05370); extern "C" void k3_00A05370(x32::Cpu& c) { k3a_00A05370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05480 = GAME_MEMBER(function_A05480); extern "C" void k3_00A05480(x32::Cpu& c) { k3a_00A05480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05600 = GAME_MEMBER(function_A05600); extern "C" void k3_00A05600(x32::Cpu& c) { k3a_00A05600(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
