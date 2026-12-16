// xships9322f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9322f0e_calls.h"

namespace game::xships9322f0e {
namespace {
// 9322F0
void insert_n_nested(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_2 local{};
    local.field_14.address = addressOf(self);
    exe::function_930CE0(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_9301C0();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_932190(self, value5, value_8, value_8);
                exe::function_9321C0(arg2, value5, local.field_10);
                exe::function_931AF0(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_932190(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_9320D0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::function_931AF0(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_92C750(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_9320D0(self, exe::uninit_swap_move_vectors(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::uninit_swap_move_vectors(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_9316F0(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::insert_n_nested), "auto_ships", "insert_n_nested", GAME_MEMBER(insert_n_nested)},
};
const bool installed = install(rows);
}  // namespace
}
