// xphysicsc40800_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40800_lc2_calls.h"

namespace game::xphysicsc40800_lc2 {
namespace {
// C40800
void DynSap_RemoveEndpoints(DynSap* self, s32 extra, Object_3* object) {
    auto* object2 = &self->items_0[extra];
    const s32 value_4 = object2->field_4;
    Object_4* object3 = pointer<Object_4>(value_4 + at<u16>(object, extra * 2 + 32) * 8 + 8);
    Object_4* object4 = pointer<Object_4>(value_4 + object->items_26[extra] * 8);
    for (; object3 != object4; object3 = advance(object3, 8)) {
        const u32 value_42 = object3->field_4;
        u16* p{};
        if (!(value_42 & 1)) {
            p = pointer<u16>(s32(value_42 & 0xFFFFFFFEu) + extra * 2 + 38);
        }
        else {
            p = pointer<u16>(s32(value_42 & 0xFFFFFFFEu) + extra * 2 + 32);
        }
        *p = u16(*p + 65535);
    }
    Object_5* object5 = pointer<Object_5>(object2->field_4 + object2->field_8 * 8);
    for (auto* object6 = &object3->field_8; object6 != object5; object6 = advance(object6, 8)) {
        const u32 value_43 = object6->field_4;
        u16* p2{};
        if (!(value_43 & 1)) {
            p2 = pointer<u16>(s32(value_43 & 0xFFFFFFFEu) + extra * 2 + 38);
        }
        else {
            p2 = pointer<u16>(s32(value_43 & 0xFFFFFFFEu) + extra * 2 + 32);
        }
        *p2 = u16(*p2 + 65534);
    }
    Object_6* object7 = pointer<Object_6>(object2->field_4 + object->items_26[extra] * 8);
    Object_6* object8 = pointer<Object_6>(object2->field_4 + object2->field_8 * 8 - 8);
    if (object7 != object8) {
        auto* object9 = as<Object_7>(&object7->field_8);
        Object_6* object10{};
        do {
            object7->field_0 = object9->field_0;
            object7->field_4 = object9->field_4;
            object7 = advance(object7, 8);
            object10 = pointer<Object_6>(object2->field_4 + object2->field_8 * 8 - 8);
            object9 = advance(object9, 8);
        } while (object7 != object10);
    }
    --object2->field_8;
    Object_8* object11 = pointer<Object_8>(object2->field_4 + at<u16>(object, extra * 2 + 32) * 8);
    Object_8* object12 = pointer<Object_8>(object2->field_4 + object2->field_8 * 8 - 8);
    if (object11 != object12) {
        auto* object13 = as<Object_9>(&object11->field_8);
        Object_8* object14{};
        do {
            object11->field_0 = object13->field_0;
            object11->field_4 = object13->field_4;
            object11 = advance(object11, 8);
            object14 = pointer<Object_8>(object2->field_4 + object2->field_8 * 8 - 8);
            object13 = advance(object13, 8);
        } while (object11 != object14);
    }
    --object2->field_8;
}

// ---- functions whose arguments come in registers
void enter_C40800(Cpu& c) { enterPrivate(c, 0, [&] { return DynSap_RemoveEndpoints(incoming<DynSap*>(c.ecx), incoming<s32>(c.edx), incoming<Object_3*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_RemoveEndpoints_00C40800), "lanec_physics", "DynSap_RemoveEndpoints", enter_C40800},
};
const bool installed = install(rows);
}  // namespace
}
