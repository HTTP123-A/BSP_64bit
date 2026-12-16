// xphysicsc4c700_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4c700_lc2_calls.h"

namespace game::xphysicsc4c700_lc2 {
namespace {
// C4C700
// to polish: 62 places without a name, block left with break, long
void DynSap_UpdateAxisEndpoints(u32 extra, s32 arg1, Object_1* object) {
    Object_2* object2{};
    do {
        object2 = pointer<Object_2>(arg1 + s32(extra * 12) + 4);
        auto* p = as<float>(object2->field_0.get() + at<u16>(object, s32(extra) * 2 + 32));
        *p = object->items_4[s32(extra)];
        const u32 p2 = bitsOf(*p);
        *p = floatOf(((~s32(p2 >> 31) + 1) | 0x80000000u) ^ p2);
        auto* p3 = as<float>(object2->field_0.get() + object->items_26[s32(extra)]);
        *p3 = at<float>(object, s32(extra) * 4 + 16);
        const u32 p32 = bitsOf(*p3);
        *p3 = floatOf(((~s32(p32 >> 31) + 1) | 0x80000000u) ^ p32);
        const s32 value = at<u16>(object, s32(extra) * 2 + 32);
        auto* object3 = as<Object_5>(object2->field_0.get() + value);
        const u32 value_4 = object3->field_4;
        const u32 value_0 = object3->field_0;
        const u32 value2 = value_4 & 1;
        s32 value3 = value + 1;
        Object_6* object4 = pointer<Object_6>(value_4 & 0xFFFFFFFEu);
        if (value3 < object2->field_4) {
            s32 value4 = value;
            do {
                auto* child_0 = object2->field_0.get();
                auto* object5 = as<Object_7>(child_0 + value4);
                if (u32(at<s32>(child_0, value4 * 8 + 8)) >= value_0) break;
                object5->field_0 = object5->field_8;
                object5->field_4 = object5->field_C;
                const u32 value5 = at<s32>(object2->field_0, value4 * 8 + 4);
                Object_8* object6 = pointer<Object_8>(value5 & 0xFFFFFFFEu);
                if (!(value5 & 1)) {
                    const s32 value6 = u16(object6->items_26[s32(extra)] + 65535);
                    object6->items_26[s32(extra)] = u16(value6);
                    if (object4->field_1C == 0 || object6->field_1C == 0) {
                        const u32 value7 = (1u << s32(extra & 0x1Fu)) & 3;
                        const s32 value8 = (1u << s32(value7 & 0x1Fu)) & 3;
                        if (at<u16>(object4, s32(value7) * 2 + 32) <= object6->items_26[s32(value7)] && at<u16>(object6, s32(value7) * 2 + 32) <= object4->items_26[s32(value7)] && at<u16>(object4, value8 * 2 + 32) <= object6->items_26[value8]) {
                            if (at<u16>(object6, value8 * 2 + 32) <= object4->items_26[value8]) exe::DynPairStorage_RetirePair(object4, arg1, object6);
                        }
                    }
                }
                else {
                    const s32 value9 = u16(at<u16>(object6, s32(extra) * 2 + 32) + 65535);
                    at<u16>(object6, s32(extra) * 2 + 32) = u16(value9);
                }
                ++value3;
                ++value4;
            } while (value3 < object2->field_4);
            if (value4 != value) {
                at<u16>(object4, s32(extra) * 2 + 32) = u16(value4);
                const s32 value10 = value4 * 8;
                at<s32>(object2->field_0, value10 + 4) = value2 | addressOf(object4);
                at<s32>(object2->field_0, value10) = value_0;
                break;
            }
        }
        if (value != 0) {
            s32 value11 = value;
            bool leave = false;
            s32 value12{};
            for (;;) {
                auto* child_02 = object2->field_0.get();
                auto* object7 = as<Object_4>(child_02 + value11);
                if (u32(at<s32>(child_02, value11 * 8 + -8)) <= value_0) {
                    leave = true;
                    break;
                }
                object7->field_0 = at<s32>(object7, -8);
                object7->field_4 = at<s32>(object7, -4);
                const u32 value13 = at<s32>(object2->field_0, value11 * 8 + 4);
                Object_9* object8 = pointer<Object_9>(value13 & 0xFFFFFFFEu);
                if (!(value13 & 1)) {
                    const s32 value14 = u16(object8->items_26[s32(extra)] + 1);
                    object8->items_26[s32(extra)] = u16(value14);
                    if (object4->field_1C == 0 || object8->field_1C == 0) {
                        const u32 value15 = (1u << s32(extra & 0x1Fu)) & 3;
                        const s32 value16 = (1u << s32(value15 & 0x1Fu)) & 3;
                        if (at<u16>(object4, s32(value15) * 2 + 32) <= object8->items_26[s32(value15)] && at<u16>(object8, s32(value15) * 2 + 32) <= object4->items_26[s32(value15)] && at<u16>(object4, value16 * 2 + 32) <= object8->items_26[value16]) {
                            if (at<u16>(object8, value16 * 2 + 32) <= object4->items_26[value16]) exe::DynPairStorage_AddPair(arg1, object4, object8);
                        }
                    }
                }
                else {
                    const s32 value17 = u16(at<u16>(object8, s32(extra) * 2 + 32) + 1);
                    at<u16>(object8, s32(extra) * 2 + 32) = u16(value17);
                }
                value12 = value11 - 1;
                if (value11 == 1) break;
                value11 = value12;
            }
            if (!leave) {
                if (value12 == value) break;
            }
            else {
                value12 = value11;
                if (value12 == value) break;
            }
            at<u16>(object4, s32(extra) * 2 + 32) = u16(value12);
            const s32 value18 = value12 * 8;
            at<s32>(object2->field_0, value18 + 4) = value2 | addressOf(object4);
            at<s32>(object2->field_0, value18) = value_0;
        }
    } while (false);
    const s32 value_26 = object->items_26[s32(extra)];
    auto* object9 = as<Object_4>(object2->field_0.get() + value_26);
    const u32 value_42 = object9->field_4;
    const u32 value_02 = object9->field_0;
    const u32 value19 = value_42 & 1;
    s32 value20 = value_26 + 1;
    Object_6* object10 = pointer<Object_6>(value_42 & 0xFFFFFFFEu);
    if (value20 < object2->field_4) {
        s32 value21 = value_26;
        do {
            auto* child_03 = object2->field_0.get();
            auto* object11 = as<Object_4>(child_03 + value21);
            if (u32(at<s32>(child_03, value21 * 8 + 8)) >= value_02) break;
            object11->field_0 = object11->field_8;
            object11->field_4 = object11->field_C;
            const u32 value22 = at<s32>(object2->field_0, value21 * 8 + 4);
            Object_9* object12 = pointer<Object_9>(value22 & 0xFFFFFFFEu);
            if (!(value22 & 1)) {
                const s32 value23 = u16(object12->items_26[s32(extra)] + 65535);
                object12->items_26[s32(extra)] = u16(value23);
            }
            else {
                const s32 value24 = u16(at<u16>(object12, s32(extra) * 2 + 32) + 65535);
                at<u16>(object12, s32(extra) * 2 + 32) = u16(value24);
                if (object10->field_1C == 0 || object12->field_1C == 0) {
                    const u32 value25 = (1u << s32(extra & 0x1Fu)) & 3;
                    const s32 value26 = (1u << s32(value25 & 0x1Fu)) & 3;
                    if (at<u16>(object10, s32(value25) * 2 + 32) <= object12->items_26[s32(value25)] && at<u16>(object12, s32(value25) * 2 + 32) <= object10->items_26[s32(value25)] && at<u16>(object10, value26 * 2 + 32) <= object12->items_26[value26]) {
                        if (at<u16>(object12, value26 * 2 + 32) <= object10->items_26[value26]) exe::DynPairStorage_AddPair(arg1, object10, object12);
                    }
                }
            }
            ++value20;
            ++value21;
        } while (value20 < object2->field_4);
        if (value21 != value_26) {
            object10->items_26[s32(extra)] = u16(value21);
            const s32 value27 = value21 * 8;
            at<s32>(object2->field_0, value27 + 4) = value19 | addressOf(object10);
            at<s32>(object2->field_0, value27) = value_02;
            return;
        }
    }
    if (value_26 != 0) {
        s32 value28 = value_26;
        s32 value29{};
        bool leave2{};
        for (;;) {
            auto* object13 = as<Object_4>(object2->field_0.get() + value28);
            leave2 = false;
            if (u32(at<s32>(object13, -8)) <= value_02) break;
            object13->field_0 = at<s32>(object13, -8);
            object13->field_4 = at<s32>(object13, -4);
            const u32 value30 = at<s32>(object2->field_0, value28 * 8 + 4);
            Object_8* object14 = pointer<Object_8>(value30 & 0xFFFFFFFEu);
            if (!(value30 & 1)) {
                const s32 value31 = u16(object14->items_26[s32(extra)] + 1);
                object14->items_26[s32(extra)] = u16(value31);
            }
            else {
                const s32 value32 = u16(at<u16>(object14, s32(extra) * 2 + 32) + 1);
                at<u16>(object14, s32(extra) * 2 + 32) = u16(value32);
                if (object10->field_1C == 0 || object14->field_1C == 0) {
                    const u32 value33 = (1u << s32(extra & 0x1Fu)) & 3;
                    const s32 value34 = (1u << s32(value33 & 0x1Fu)) & 3;
                    if (at<u16>(object10, s32(value33) * 2 + 32) <= object14->items_26[s32(value33)] && at<u16>(object14, s32(value33) * 2 + 32) <= object10->items_26[s32(value33)] && at<u16>(object10, value34 * 2 + 32) <= object14->items_26[value34]) {
                        if (at<u16>(object14, value34 * 2 + 32) <= object10->items_26[value34]) exe::DynPairStorage_RetirePair(object10, arg1, object14);
                    }
                }
            }
            value29 = value28 - 1;
            if (value28 == 1) {
                leave2 = true;
                break;
            }
            value28 = value29;
        }
        if (!leave2) value29 = value28;
        if (value29 != value_26) {
            object10->items_26[s32(extra)] = u16(value29);
            const s32 value35 = value29 * 8;
            at<s32>(object2->field_0, value35 + 4) = value19 | addressOf(object10);
            at<s32>(object2->field_0, value35) = value_02;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_C4C700(Cpu& c) { enterPrivate(c, 2, [&] { return DynSap_UpdateAxisEndpoints(incoming<u32>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<Object_1*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_UpdateAxisEndpoints_00C4C700), "lanec_physics", "DynSap_UpdateAxisEndpoints", enter_C4C700},
};
const bool installed = install(rows);
}  // namespace
}
