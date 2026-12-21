// xcontainers786be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers786be0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout786be0e {
namespace {
// 78A360
void DwordVector_ThrowLengthError() {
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

// 78B090
void DwordVector_InsertN(Object_9* self, u32, s32 arg2, u32 arg3, Object_10* object) {
    Object_11 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_78A360();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_788340(self, value5, value_8, value_8);
            exe::function_7880A0(arg2, value5, value_8);
            exe::function_787E70(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_788340(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_788190(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_787E70(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_787210(bad_alloc_std);
    const s32 result2 = exe::function_788190(self, exe::function_787810(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_787810(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

// 78B400
Object_13* DwordVector_CopyConstruct(Object_13* self, Object_14* object) {
    const u32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0u ? pointer<Bad_alloc_std>(object->field_8 - s32(value_4) >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_78A360();
    const s32 result = exe::function_787210(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    const u32 value_42 = object->field_4;
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_787790(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 78B6B0
// to polish: block left with break, long
Object_16* VectorMap_EraseNode(Out_of_range_std* self, Object_16* object, s32 arg2, Object_8* object2) {
    Object_17& local = argumentObject<Object_17>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_8* child_43{};
    Object_8* child_8{};
    do {
        exe::function_7870D0(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_21 == 0) {
            if (child_4->field_8->field_21 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_20 = child_42->field_20;
                    child_42->field_20 = child_4->field_20;
                    child_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_8* result{};
            if (child_8->field_21 == 0) {
                result = exe::function_787000(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::function_786FE0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_20 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_20 = 1;
        }
        else {
            bool leave = false;
            Object_8* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_7875C0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_786EB0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::function_7875C0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_786EB0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_7875C0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::function_786EB0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_20 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_20 = 1;
        }
    }
    const s32 value_14 = child_4->field_14;
    if (value_14 != 0) exe::free(value_14);
    child_4->field_14 = 0;
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 78B980
Object_20* VectorMap_AllocateNode(s32 arg1, s32 arg2, s32 arg3, Object_19* object, s32 arg5) {
    auto* allocate2 = as<Object_20>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_78B400(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_78A360), "auto_shared_containers", "DwordVector_ThrowLengthError", GAME_STDCALL(DwordVector_ThrowLengthError)},
    {EXE_ROW(fn::network::function_78B090), "auto_shared_containers", "DwordVector_InsertN", GAME_MEMBER(DwordVector_InsertN)},
    {EXE_ROW(fn::network::fn_78B400), "auto_shared_containers", "DwordVector_CopyConstruct", GAME_MEMBER(DwordVector_CopyConstruct)},
    {EXE_ROW(fn::network::function_78B6B0), "auto_shared_containers", "VectorMap_EraseNode", GAME_MEMBER(VectorMap_EraseNode)},
    {EXE_ROW(fn::network::function_78B980), "auto_shared_containers", "VectorMap_AllocateNode", GAME_STDCALL(VectorMap_AllocateNode)},
};
extern "C" const x32::Fn k3a_0078A360 = GAME_STDCALL(DwordVector_ThrowLengthError); extern "C" void k3_0078A360(x32::Cpu& c) { k3a_0078A360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078B400 = GAME_MEMBER(DwordVector_CopyConstruct); extern "C" void k3_0078B400(x32::Cpu& c) { k3a_0078B400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
