// xsharedb94b20_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb94b20_lc3_calls.h"

namespace game::xsharedb94b20_lc3 {
namespace {
// B94B20
void TaggedLeaf_NoOp() {

}

// BCB9C0
// to polish: 10 places without a name
Object_2* function_BCB9C0(u32 extra, Object_1* object2) {
    u32 value_74 = object2->field_74;
    const u32 value_64 = object2->field_64;
    auto* child_70 = object2->field_70.get();
    auto* child_88 = object2->field_88.get();
    const s32 value_24 = object2->field_24;
    Object_3* object3 = pointer<Object_3>(object2->field_30 + s32(value_64));
    const u32 value2 = value_64 <= u32(value_24 - 262) ? 0u : u32(s32(value_64) - value_24 + 262);
    const u32 value3 = addressOf(advance(object3, 258));
    u32 value4 = (at<u8>(object3, s32(addressOf(child_70)) + -1) * 65536 & 0xFFFFFFu) | at<u8>(object3, s32(addressOf(child_70))) * 0x1000000;
    if (addressOf(child_70) >= object2->field_84) value_74 = value_74 >> 2;
    auto* child_6C = object2->field_6C.get();
    if (child_88 <= child_6C) child_6C = child_88;
    Object_5* object4{};
    Object_4* object5{};
    Object_11* object6{};
    Object_8* object7{};
    Object_6* object8{};
    Object_4* object9{};
    Object_9* object10{};
    Object_4* object11{};
    Object_7* object12{};
    Object_10* object13{};
    Object_4* object14{};
    for (;;) {
        Object_12* object15 = pointer<Object_12>(object2->field_30 + s32(extra));
        if (at<u8>(object15, s32(addressOf(child_70))) == s32(value4 >> 24) && at<u8>(object15, s32(addressOf(child_70)) + -1) == u8(value4 >> 16) && object15->field_0 == object3->field_0) {
            auto* object16 = as<Object_13>(object15->items_1);
            if (s32(object15->items_1[0]) == object3->field_1) {
                auto* object17 = &object3->field_2;
                auto* object18 = &object16->field_1;
                do {
                    object14 = as<Object_4>(&object17->field_1);
                    object4 = as<Object_5>(object18->items_1);
                    if (object17->field_1 != object4->field_0) {
                        object17 = object14;
                        break;
                    }
                    object17 = as<Object_4>(&object14->field_1);
                    object8 = as<Object_6>(object4->items_1);
                    if (object14->field_1 != object8->field_0) break;
                    object11 = as<Object_4>(&object17->field_1);
                    object12 = as<Object_7>(object8->items_1);
                    if (object17->field_1 != object12->field_0) {
                        object17 = object11;
                        break;
                    }
                    object17 = as<Object_4>(&object11->field_1);
                    object7 = &object12->field_1;
                    if (object11->field_1 != object7->field_0) break;
                    object9 = as<Object_4>(&object17->field_1);
                    object10 = as<Object_9>(object7->items_1);
                    if (object17->field_1 != object10->field_0) {
                        object17 = object9;
                        break;
                    }
                    object17 = as<Object_4>(&object9->field_1);
                    object13 = &object10->field_1;
                    if (object9->field_1 != object13->field_0) break;
                    object5 = as<Object_4>(&object17->field_1);
                    object6 = &object13->field_1;
                    if (object17->field_1 != object6->field_0) {
                        object17 = object5;
                        break;
                    }
                    object17 = as<Object_4>(&object5->field_1);
                    object18 = as<Object_14>(advance(object6, 1));
                } while (object5->field_1 == object18->field_0 && addressOf(object17) < value3);
                Object_2* object19 = pointer<Object_2>(s32(addressOf(object17)) - s32(value3) + 258);
                object3 = pointer<Object_3>(value3 - 258);
                if (s32(addressOf(object19)) > s32(addressOf(child_70))) {
                    object2->field_68 = extra;
                    if (s32(addressOf(object19)) >= s32(addressOf(child_6C))) {
                        child_70 = object19;
                        break;
                    }
                    const u32 value5 = object19->items_0[s32(addressOf(object3))] * 0x1000000;
                    value4 = (((value4 & 0xFF00FFFFu) | at<u8>(object19, s32(addressOf(object3)) + -1) * 65536) & 0xFFFFFFu) | value5;
                    child_70 = object19;
                }
            }
        }
        extra = object2->field_38.get()[s32(object2->field_2C & extra)];
        if (extra <= value2) break;
        const u32 value6 = value_74 - 1;
        if (value_74 == 1u) break;
        value_74 = value6;
    }
    auto* child_6C2 = object2->field_6C.get();
    if (child_70 > child_6C2) return child_6C2;
    return child_70;
}

// ---- functions whose arguments come in registers
void enter_BCB9C0(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCB9C0(incoming<u32>(c.eax), incoming<Object_1*>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TaggedLeaf_NoOp_00b94b20), "lanec_shared", "TaggedLeaf_NoOp", GAME_STDCALL(TaggedLeaf_NoOp)},
    {s32(game::exe::fn::script::fn_BCB9C0), "lanec_shared", "function_BCB9C0", enter_BCB9C0},
};
const bool installed = install(rows);
}  // namespace
}
