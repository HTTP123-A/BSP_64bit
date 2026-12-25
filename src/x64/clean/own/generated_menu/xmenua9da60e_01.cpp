// xmenua9da60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenua9da60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua9da60e {
namespace {
// A9F060
Object_16* function_A9F060(Object_16* object, Object_16* object2, Object_17* object3) {
    for (; object != object2; object = advance(object, 2)) part<u16>(object->items_0, 0) = part<u16>(object3->field_0, 0);
    return object;
}

// A9F080
s32 function_A9F080(Object_16* object, Object_16* object2, Object_16* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = s32(addressOf(object3)) - value2;
    if (value > 0) exe::memmove_s(value3, value2, object, value2);
    return value3;
}

// A9F400
Object_16* function_A9F400(Object_16* object, Object_16* object2, Object_16* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 1;
    const s32 value2 = value * 2;
    auto* object4 = as<Object_16>(&object3->items_0[value2]);
    if (value != 0) exe::memmove_s(object3, value2, object, value2);
    return object4;
}

// A9F430
void* function_A9F430(Object_16* object, u32 arg2, Object_17* object2) {
    auto* object3 = object;
    for (u32 i = arg2; i != 0u; --i) {
        part<u16>(object3->items_0, 0) = part<u16>(object2->field_0, 0);
        object3 = advance(object3, 2);
    }
    return as<void>(advance(object, s32(arg2) * 2));
}

// A9FD50
void function_A9FD50(Object_20* self, u32, Object_16* object, u32 arg3, Object_21* object2) {
    Object_17 local{};
    local.field_0.address = addressOf(object2);
    local.field_0.address = local.field_0->field_0;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 1) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (u32(s32(maxItems(2)) - value2) < arg3) exe::function_73C340();
    const s32 value3 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        const s32 value4 = arg3 * 2;
        if (u32(s32(addressOf(child_8) - addressOf(object)) >> 1) >= arg3) {
            Object_16* object3 = pointer<Object_16>(s32(addressOf(child_8)) - value4);
            self->field_8.address = addressOf(exe::function_A9F400(object3, child_8, child_8));
            exe::function_A9F080(object, object3, child_8);
            exe::function_A9F060(object, &object->items_0[value4], &local);
            return;
        }
        exe::function_A9F400(object, child_8, &object->items_0[value4]);
        auto* child_82 = self->field_8.get();
        exe::function_A9F430(child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 1), &local);
        self->field_8.address = addressOf(&self->field_8->items_0[value4]);
        exe::function_A9F060(object, s32(self->field_8.address) - value4, &local);
        return;
    }
    const s32 value5 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(2)) - value5) >= value ? pointer<Bad_alloc_std>(s32(value) + value5) : nullptr;
    const s32 value6 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (addressOf(bad_alloc_std) < u32(value6 + s32(arg3))) {
        const s32 value7 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value7 + s32(arg3));
    }
    const s32 result = exe::function_567EE0(bad_alloc_std);
    const s32 value_42 = self->field_4;
    const s32 value8 = s32(addressOf(object)) - value_42 >> 1;
    const s32 value9 = value8 * 2;
    Object_16* object4 = pointer<Object_16>(value9 + result);
    if (value8 != 0) exe::memmove_s(result, value9, value_42, value9);
    void* result2 = pointer<void>(exe::function_A9F430(object4, arg3, &local));
    const s32 value10 = s32(self->field_8.address - addressOf(object)) >> 1;
    if (value10 != 0) {
        const s32 value11 = value10 * 2;
        exe::memmove_s(result2, value11, object, value11);
    }
    const s32 value_43 = self->field_4;
    const s32 value12 = value_43 != 0 ? s32(self->field_8.address) - value_43 >> 1 : 0;
    const s32 value13 = s32(arg3) + value12;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    self->field_8.address = result + value13 * 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_A9F060), "auto_menu", "function_A9F060", GAME_CDECL(function_A9F060)},
    {EXE_ROW(fn::menu::fn_A9F080), "auto_menu", "function_A9F080", GAME_CDECL(function_A9F080)},
    {EXE_ROW(fn::menu::fn_A9F400), "auto_menu", "function_A9F400", GAME_STDCALL(function_A9F400)},
    {EXE_ROW(fn::menu::fn_A9F430), "auto_menu", "function_A9F430", GAME_STDCALL(function_A9F430)},
    {EXE_ROW(fn::menu::function_A9FD50), "auto_menu", "function_A9FD50", GAME_MEMBER(function_A9FD50)},
};
extern "C" const x32::Fn k3a_00A9F080 = GAME_CDECL(function_A9F080); extern "C" void k3_00A9F080(x32::Cpu& c) { k3a_00A9F080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F400 = GAME_STDCALL(function_A9F400); extern "C" void k3_00A9F400(x32::Cpu& c) { k3a_00A9F400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F060 = GAME_CDECL(function_A9F060); extern "C" void k3_00A9F060(x32::Cpu& c) { k3a_00A9F060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F430 = GAME_STDCALL(function_A9F430); extern "C" void k3_00A9F430(x32::Cpu& c) { k3a_00A9F430(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
