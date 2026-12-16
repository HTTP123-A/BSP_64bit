// xscriptbcf3c0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbcf3c0_lc3_calls.h"

namespace game::xscriptbcf3c0_lc3 {
namespace {
// BCF3C0
// to polish: 6 places without a name
Object_2* function_BCF3C0(Object_1* object) {
    exe::scan_tree(object->field_B14, &object->field_8C, object);
    exe::scan_tree(object->field_B20, &object->field_980, object);
    exe::function_BCF1C0(object, &object->field_B28);
    auto* object2 = pointer<Object_2>(0x12);
    for (;;) {
        if (at<u16>(object, object2->field_D67834 * 4 + 2678) != 0) {
            object->field_16A0 = object->field_16A0 + s32(addressOf(object2)) * 3 + 17;
            return object2;
        }
        if (at<u16>(object, object2->field_D67833 * 4 + 2678) != 0) {
            auto* object3 = advance(object2, -1);
            object->field_16A0 = object->field_16A0 + s32(addressOf(object3)) * 3 + 17;
            return object3;
        }
        if (at<u16>(object, object2->field_D67832 * 4 + 2678) != 0) {
            auto* object4 = advance(object2, -2);
            object->field_16A0 = object->field_16A0 + s32(addressOf(object4)) * 3 + 17;
            return object4;
        }
        if (at<u16>(object, object2->field_D67831 * 4 + 2678) != 0) break;
        object2 = advance(object2, -4);
        if (s32(addressOf(object2)) < 3) {
            object->field_16A0 = object->field_16A0 + s32(addressOf(object2)) * 3 + 17;
            return object2;
        }
    }
    object2 = advance(object2, -3);
    object->field_16A0 = object->field_16A0 + s32(addressOf(object2)) * 3 + 17;
    return object2;
}

// ---- functions whose arguments come in registers
void enter_BCF3C0(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCF3C0(incoming<Object_1*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::fn_BCF3C0), "lanec_script", "function_BCF3C0", enter_BCF3C0},
};
const bool installed = install(rows);
}  // namespace
}
