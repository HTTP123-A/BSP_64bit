// xmission946570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission946570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission946570e {
namespace {
// 946570
// to polish: 5 places without a name
void spawn_member_make_heap(s32 value, s32 extra, s32 arg1, u32, u32) {
    const s32 value2 = extra - value >> 4;
    s32 value3 = value2 - (value2 >> 31) >> 1;
    String* string2 = pointer<String>(value3 * 16 + value + 4);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    while (value3 > 0) {
        const s32 value4 = at<s32>(string2, -20);
        at<s32>(&string, 12) = arg1;
        string2 += -2;
        --value3;
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string2);
        exe::spawn_member_adjust_heap(value, value3, value2, value4, string.length, string.characters, at<s32>(string2, 8), at<s32>(&string, 12));
    }
}

// 946610
void spawn_member_median3(Object_2* self, Object_2* object, Object_2* object2, u32) {
    if (object->field_0->field_B0 > self->field_0->field_B0) exe::record_swap(object, self);
    if (object2->field_0->field_B0 > object->field_0->field_B0) exe::record_swap(object2, object);
    if (object->field_0->field_B0 > self->field_0->field_B0) exe::record_swap(object, self);
}

// 9466A0
// to polish: 2 places without a name
Object_5* record_uninit_copy(Object_4* self, Object_4* object, Object_5* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            auto* string = as<String>(advance(object2, 4));
            auto* string2 = as<String>(advance(self, 4));
            object2->field_0 = self->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            object2->field_C = self->field_C;
        }
        object2 = advance(object2, 16);
        self = advance(self, 16);
    }
}

// 946A80
void function_946A80() {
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

// 946C00
void function_946C00(s32 arg1, s32 arg2, s32 arg3) {
    exe::spawn_member_copy_backward(arg1, arg2, arg3);
}

// 946C80
// to polish: 2 places without a name
void record_uninit_fill_n(Object_8* self, s32 extra, Object_9* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            auto* string = as<String>(advance(self, 4));
            auto* string2 = as<String>(advance(object, 4));
            self->field_0 = object->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            self->field_C = object->field_C;
        }
        --extra;
        self = advance(self, 16);
    }
}

// 946DD0
// to polish: 3 places without a name
void spawn_member_median(Object_2* self, Object_2* object, Object_2* object2, s32 arg2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) >> 4;
    if (value <= 40) {
        exe::spawn_member_median3(self, object, object2, arg2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 16;
    const s32 value5 = value3 * 32;
    auto* object3 = advance(self, value4);
    exe::spawn_member_median3(self, object3, advance(self, value5), arg2);
    exe::spawn_member_median3(s32(addressOf(object)) - value4, object, advance(object, value4), arg2);
    Object_2* object4 = pointer<Object_2>(s32(addressOf(object2)) - value4);
    exe::spawn_member_median3(s32(addressOf(object2)) - value5, object4, object2, arg2);
    exe::spawn_member_median3(object3, object, object4, arg2);
}

// 947680
// to polish: 3 places without a name, block left with break
void spawn_member_insertion_sort(Object_10* self, Object_10* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_10>(&self->field_10);
        auto* object3 = as<Object_10>(&object2->field_10);
        Object_10* object4{};
        float x_B0{};
        Object_10* object5{};
        for (; object2 != object; object2 = advance(object2, 16)) {
            do {
                x_B0 = object2->field_0->field_B0;
                if (x_B0 > self->field_0->field_B0) {
                    if (self == object2 || object2 == object3) break;
                    object5 = self;
                }
                else {
                    object5 = object2;
                    for (;;) {
                        object4 = advance(object5, -16);
                        if (!(x_B0 > at<float>(pointer<u8>(at<s32>(object5, -16)), 176))) break;
                        object5 = object4;
                    }
                    if (object5 == object2 || object2 == object3) break;
                }
                exe::record_rotate(object5, object2, object3, 0, 0);
            } while (false);
            object3 = advance(object3, 16);
        }
    }
}

// 947750
// to polish: 5 places without a name
void spawn_member_sort_heap(s32 value, s32 extra, s32 arg1) {
    if (extra - value >> 4 > 1) {
        const s32 value2 = 12 - value;
        String* string = pointer<String>(extra - 12);
        Object_12 local{};
        do {
            const s32 value3 = at<s32>(string, -4);
            local.field_14 = 0;
            local.field_10 = arg1;
            void* p = as<void>(advance(string, -4));
            local.field_0 = value3;
            local.field_4.length = 0;
            local.field_4.characters.address = 0;
            local.field_4.assign(*string);
            local.field_C = at<s32>(string, 8);
            exe::spawn_member_pop_heap(value, p, p, local.field_0, local.field_4.length, local.field_4.characters, local.field_C, local.field_10, local.field_14);
            string += -2;
        } while (s32(addressOf(advance(string, value2))) >> 4 > 1);
    }
}

// 947810
Object_13* function_947810(Object_13* self, Object_14* source) {
    const s32 value_4 = source->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(source->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_647370();
    const s32 result = exe::function_644620(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = source->field_8;
    checked::checkIteratorRange(source->field_4, value_8);
    const s32 value_42 = source->field_4;
    checked::checkIteratorRange(value_42, source->field_8);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 9478B0
void SpawnManager_RequeueRequest(SpawnManager* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* linkNode = exe::SpawnList_LinkNode(child_4, child_4->field_4, arg1);
    exe::function_946AF0(self, 1);
    child_4->field_4.address = addressOf(linkNode);
    (*linkNode->field_4.get()).address = addressOf(linkNode);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::spawn_member_make_heap), "auto_mission", "spawn_member_make_heap", GAME_REGISTERS(spawn_member_make_heap)},
    {EXE_ROW(fn::other::spawn_member_median3_00946610), "auto_mission", "spawn_member_median3", GAME_REGISTERS(spawn_member_median3)},
    {EXE_ROW(fn::app::record_uninit_copy_009466a0), "auto_mission", "record_uninit_copy", GAME_REGISTERS(record_uninit_copy)},
    {EXE_ROW(fn::mission::fn_946A80), "auto_mission", "function_946A80", GAME_STDCALL(function_946A80)},
    {EXE_ROW(fn::mission::fn_946C00), "auto_mission", "function_946C00", GAME_CDECL(function_946C00)},
    {EXE_ROW(fn::app::record_uninit_fill_n_00946c80), "auto_mission", "record_uninit_fill_n", GAME_REGISTERS(record_uninit_fill_n)},
    {EXE_ROW(fn::other::spawn_member_median_00946dd0), "auto_mission", "spawn_member_median", GAME_REGISTERS(spawn_member_median)},
    {EXE_ROW(fn::mission::spawn_member_insertion_sort), "auto_mission", "spawn_member_insertion_sort", GAME_REGISTERS(spawn_member_insertion_sort)},
    {EXE_ROW(fn::mission::spawn_member_sort_heap), "auto_mission", "spawn_member_sort_heap", GAME_REGISTERS(spawn_member_sort_heap)},
    {EXE_ROW(fn::mission::fn_947810), "auto_mission", "function_947810", GAME_MEMBER(function_947810)},
    {EXE_ROW(fn::mission::SpawnManager_RequeueRequest), "auto_mission", "SpawnManager_RequeueRequest", GAME_MEMBER(SpawnManager_RequeueRequest)},
};
extern "C" const x32::Fn k3a_009466A0 = GAME_REGISTERS(record_uninit_copy); extern "C" void k3_009466A0(x32::Cpu& c) { k3a_009466A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946610 = GAME_REGISTERS(spawn_member_median3); extern "C" void k3_00946610(x32::Cpu& c) { k3a_00946610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946A80 = GAME_STDCALL(function_946A80); extern "C" void k3_00946A80(x32::Cpu& c) { k3a_00946A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946C00 = GAME_CDECL(function_946C00); extern "C" void k3_00946C00(x32::Cpu& c) { k3a_00946C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946C80 = GAME_REGISTERS(record_uninit_fill_n); extern "C" void k3_00946C80(x32::Cpu& c) { k3a_00946C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00947810 = GAME_MEMBER(function_947810); extern "C" void k3_00947810(x32::Cpu& c) { k3a_00947810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
