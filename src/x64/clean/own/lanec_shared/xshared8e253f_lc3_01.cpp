// xshared8e253f_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8e253f_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared8e253f_lc3 {
namespace {
// 8E253F
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8E253F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    eax |= 0xFFFFFFFFu;
    c.esp = entry + 4; return;
}

// A613E0
s32 function_A613E0(s32 value) {
    Object_1 local{};
    local.field_64 = 1;
    s32 result{};
    if (exe::function_A675A0(value, 1) == 8) {
        local.field_68 = 1;
        result = exe::function_A67930(value, 1);
    }
    else {
        local.field_68 = 0;
        result = value;
    }
    const s32 value2 = local.field_68 + 2;
    s32 result2{};
    if (exe::function_A67600(value, value2) == 0) {
        result2 = value == result;
        local.field_6C = result2;
    }
    else {
        result2 = exe::function_A677A0(value, value2);
        exe::function_A673E0(value, -2, result2);
    }
    const s32 result3 = exe::function_A673D0(value);
    const s32 value_68 = local.field_68;
    s32 value3{};
    s32 value4{};
    if (result3 == value_68) {
        value4 = game::exe::var::strings::empty;
        value3 = 0;
    }
    else {
        if (exe::function_A67630(value, value_68 + 1) == 0) return 1;
        value4 = game::exe::var::rdata::rdata_CE4390;
        value3 = 1;
    }
    exe::function_A67A10(value, value4, value3);
    exe::function_A67A10(value, kText_stack_traceback, 16);
    s32 value5{};
    while (exe::function_A6AB10(result, result2, &local) != 0) {
        ++result2;
        local.field_6C = result2;
        if (result2 > 12 && local.field_64 != 0) {
            const s32 value6 = result2 + 10;
            const s32 result4 = exe::function_A6AB10(result, value6, &local);
            if (result4 == 0) {
                --local.field_6C;
                result2 = local.field_6C;
                local.field_64 = result4;
            }
            else {
                exe::function_A67A10(value, kText_x, 5);
                if (exe::function_A6AB10(result, value6, &local) != 0) {
                    do {
                        value5 = local.field_6C + 1;
                        local.field_6C = value5;
                    } while (exe::function_A6AB10(result, value5 + 10, &local) != 0);
                }
                result2 = local.field_6C;
                local.field_64 = 0;
            }
        }
        else {
            exe::function_A67A10(value, kText_x_, 2);
            exe::function_A6B840(result, kText_Snl, &local);
            exe::function_A67AF0(value, kText_s);
            if (local.field_14 > 0) exe::function_A67AF0(value, kText_d);
            if (*local.field_8.get() == 0) {
                const s32 value7 = *local.field_C.get();
                if (u8(value7) == 109) {
                    exe::function_A67AF0(value, kText_in_main_chunk);
                }
                else if (u8(value7) != 67 && u8(value7) != 116) {
                    exe::function_A67AF0(value, kText_in_function_s_d);
                }
                else {
                    exe::function_A67A10(value, kText_x__, 2);
                }
            }
            else {
                exe::function_A67AF0(value, kText_in_function_s);
            }
            const s32 result5 = exe::function_A673D0(value);
            exe::function_A683D0(value, result5 - local.field_68);
        }
    }
    const s32 result6 = exe::function_A673D0(value);
    exe::function_A683D0(value, result6 - local.field_68);
    return 1;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_8E253F), "lanec_shared", "sub_8E253F", enter_8E253F},
    {EXE_ROW(fn::shared::function_A613E0), "lanec_shared", "function_A613E0", GAME_MEMBER(function_A613E0)},
};
const bool installed = install(rows);
}  // namespace
}
