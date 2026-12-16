// xsharedbccdc0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbccdc0_lc3_calls.h"

namespace game::xsharedbccdc0_lc3 {
namespace {
// BCCDC0
void function_BCCDC0(s32 extra) {
    release(pointer<void>(extra));
}

// BCDE90
// to polish: 19 places without a name
void pqdownheap__prov(Object_1* object, Object_2* object2, s32 arg1) {
    const s32 value_B58 = object->items_B58[572];
    const s32 value = at<s32>(object, arg1 * 4 + 2900);
    s32 value2 = arg1 * 2;
    if (value2 > value_B58) {
        at<s32>(object, arg1 * 4 + 2900) = value;
        return;
    }
    bool yes = value2 >= value_B58;
    s32 value3{};
    for (;;) {
        if (!yes) {
            const s32 value_B582 = object->items_B58[value2];
            const s32 value4 = at<s32>(object, value2 * 4 + 2900);
            const s32 value5 = at<u16>(object2, value_B582 * 4);
            const s32 value6 = at<u16>(object2, value4 * 4);
            if (u16(value5) < u16(value6) || (u16(value5) == u16(value6) && object->items_1450[value_B582] <= object->items_1450[value4])) {
                ++value2;
            }
        }
        value3 = value2;
        const s32 value7 = at<s32>(object, value3 * 4 + 2900);
        const s32 value8 = at<u16>(object2, value * 4);
        const s32 value9 = at<u16>(object2, value7 * 4);
        if (u16(value8) < u16(value9)) break;
        if (u16(value8) == u16(value9) && object->items_1450[value] <= object->items_1450[value7]) {
            at<s32>(object, arg1 * 4 + 2900) = value;
            return;
        }
        at<s32>(object, arg1 * 4 + 2900) = value7;
        const s32 value_B583 = object->items_B58[572];
        value2 = value3 * 2;
        yes = value2 >= value_B583;
        if (value2 > value_B583) {
            at<s32>(object, value3 * 4 + 2900) = value;
            return;
        }
        arg1 = value3;
    }
    value3 = arg1;
    at<s32>(object, value3 * 4 + 2900) = value;
}

// ---- functions whose arguments come in registers
void enter_BCCDC0(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCCDC0(incoming<s32>(c.edx)); }); }
void enter_BCDE90(Cpu& c) { enterPrivate(c, 1, [&] { return pqdownheap__prov(incoming<Object_1*>(c.eax), incoming<Object_2*>(c.edi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BCCDC0), "lanec_shared", "function_BCCDC0", enter_BCCDC0},
    {s32(game::exe::fn::other::pqdownheap_prov), "lanec_shared", "pqdownheap__prov", enter_BCDE90},
};
const bool installed = install(rows);
}  // namespace
}
