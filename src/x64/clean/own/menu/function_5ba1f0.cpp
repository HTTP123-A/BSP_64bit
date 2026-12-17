// by hand: fix_menu, 15.12.2026; the judge: proven
#include "function_5ba1f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_function_5ba1f0 {
namespace {
// 5BA1F0
void function_5BA1F0(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    u32 local[14]{};
    std::memcpy(local, pointer<void>(arg4), 52u);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 52;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_4 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_4) / 52;
        value3 = value4;
    }
    if (u32(s32(maxItems(52)) - value3) < arg3) exe::function_5B9CD0();
    s32 value5{};
    if (value_4 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_4) / 52;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const u32 value7 = (value_8 - arg2) / 52;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 52;
            const s32 value9 = value_8 - value8;
            self->field_8 = exe::function_5B9020(self, value9, value_8, value_8);
            exe::function_5B7EA0(arg2, value9, value_8);
            exe::function_5B79B0(arg2, value8 + arg2, local);
            return;
        }
        const s32 value10 = arg3 * 52;
        exe::function_5B9020(self, arg2, value_8, value10 + arg2);
        const s32 value_82 = self->field_8;
        const s32 value11 = (value_82 - arg2) / 52;
        exe::function_5B8220(self, value_82, s32(arg3) - value11, local);
        self->field_8 += value10;
        exe::function_5B79B0(arg2, self->field_8 - value10, local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(52)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_4 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_4) / 52;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4484F0(self) + s32(arg3));
    }
    const s32 result = exe::function_5B63C0(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_5B8220(self, exe::function_5B7140(self->field_4, arg2, result, self, result, value15), arg3, local);
    exe::function_5B7140(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_42 = self->field_4;
    s32 value16{};
    if (value_42 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_42) / 52;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = s32(addressOf(bad_alloc_std)) * 52 + result;
    self->field_8 = value18 * 52 + result;
    self->field_4 = result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_5BA1F0), "menu_function_5ba1f0", "function_5BA1F0", GAME_MEMBER(function_5BA1F0)},
};
extern "C" const x32::Fn k3a_005BA1F0 = GAME_MEMBER(function_5BA1F0); extern "C" void k3_005BA1F0(x32::Cpu& c) { k3a_005BA1F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
