// xsharedbcdf60_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbcdf60_lc3_calls.h"

namespace game::xsharedbcdf60_lc3 {
namespace {
// BCDF60
// to polish: 46 places without a name
void gen_bitlen__prov(Object_1* self, Object_2* object) {
    const s32 value_4 = self->field_4;
    auto* child_0 = self->field_0.get();
    auto* child_8 = self->field_8.get();
    auto* child_4 = child_8->field_4.get();
    auto* child_02 = child_8->field_0.get();
    const s32 value_8 = child_8->field_8;
    s32 i = child_8->field_10;
    at<s32>(object, 2868) = 0;
    part<s32>(object->items_B36, 2) = 0;
    part<s32>(object->items_B36, 6) = 0;
    part<s32>(object->items_B36, 10) = 0;
    part<s32>(object->items_B36, 14) = 0;
    part<s32>(object->items_B36, 18) = 0;
    part<s32>(object->items_B36, 22) = 0;
    part<s32>(object->items_B36, 26) = 0;
    const s32 value = at<s32>(object, object->field_144C * 4 + 2900);
    at<u16>(child_0, value * 4 + 2) = 0;
    const s32 value2 = object->field_144C + 1;
    if (value2 < 573) {
        auto* object2 = as<Object_4>(advance(object, value2 * 4 + 2900));
        s32 value3 = 573 - value2;
        s32 value4 = value2 + value3;
        s32 value5 = 0;
        for (;;) {
            const s32 value_0 = object2->field_0;
            s32 value6 = at<u16>(child_0, at<u16>(child_0, value_0 * 4 + 2) * 4 + 2) + 1;
            if (value6 > i) {
                ++value5;
                value6 = i;
            }
            at<u16>(child_0, value_0 * 4 + 2) = u16(value6);
            if (value_0 <= value_4) {
                const s32 value7 = u16(at<u16>(object, value6 * 2 + 2868) + 1);
                at<u16>(object, value6 * 2 + 2868) = u16(value7);
                const s32 value8 = value_0 < value_8 ? 0 : child_4[value_0 - value_8];
                const s32 value9 = at<u16>(child_0, value_0 * 4);
                object->field_16A0 = object->field_16A0 + (value6 + value8) * value9;
                if (child_02) {
                    const s32 value10 = object->field_16A4 + (at<u16>(child_02, value_0 * 4 + 2) + value8) * value9;
                    object->field_16A4 = value10;
                }
            }
            object2 = advance(object2, 4);
            const s32 value11 = value3 - 1;
            if (value3 == 1) break;
            value3 = value11;
        }
        if (value5 != 0) {
            const s32 value12 = i - 1;
            auto* object3 = as<Object_3>(advance(object, i * 2 + 2868));
            do {
                auto* object4 = as<Object_3>(advance(object, value12 * 2 + 2868));
                s32 value13{};
                if (at<u16>(object, value12 * 2 + 2868) == 0) {
                    value13 = value12;
                    do {
                        object4 = advance(object4, -2);
                        --value13;
                    } while (at<u16>(object4, 0) == 0);
                }
                else {
                    value13 = value12;
                }
                const s32 value14 = u16(at<u16>(object, value13 * 2 + 2868) + 65535);
                at<u16>(object, value13 * 2 + 2868) = u16(value14);
                const s32 value15 = u16(object->items_B36[value13] + 2);
                object->items_B36[value13] = u16(value15);
                at<u16>(object3, 0) = u16(at<u16>(object3, 0) + 65535);
                value5 -= 2;
            } while (value5 > 0);
            s32 value16 = value4;
            s32 value18{};
            s32 value19{};
            s32 value17{};
            u16* p{};
            for (; i != 0; --i) {
                s32 value20 = at<u16>(object3, 0);
                if (value20 != 0) {
                    auto* object5 = as<Object_4>(advance(object, value4 * 4 + 2900));
                    s32 value21 = value20;
                    do {
                        value17 = at<s32>(object5, -4);
                        --value16;
                        object5 = advance(object5, -4);
                        if (value17 <= value_4) {
                            value18 = at<u16>(child_0, value17 * 4 + 2);
                            p = as<u16>(advance(child_0, value17 * 4 + 2));
                            if (value18 != i) {
                                value19 = object->field_16A0 + (i - value18) * at<u16>(child_0, value17 * 4);
                                object->field_16A0 = value19;
                                *p = u16(i);
                            }
                            value21 = value20 - 1;
                            value20 = value21;
                        }
                    } while (value21 != 0);
                    value4 = value16;
                }
                object3 = advance(object3, -2);
            }
        }
    }
}

// BCE180
// to polish: 9 places without a name
void scan_tree(s32 value, Object_8* object, Object_10* object2) {
    s32 value_2 = object->field_2;
    s32 value2{};
    s32 value3{};
    if (value_2 == 0) {
        value2 = 138;
        value3 = 3;
    }
    else {
        value2 = 7;
        value3 = 4;
    }
    at<u16>(&object->field_6, value * 4) = 65535;
    if (value >= 0) {
        auto* object3 = &object->field_6;
        s32 value4 = value + 1;
        s32 value5 = 0;
        s32 value6 = -1;
        for (;;) {
            const s32 value_0 = object3->field_0;
            ++value5;
            if (value5 >= value2 || value_2 != value_0) {
                if (value5 >= value3) {
                    if (value_2 == 0) {
                        if (value5 > 10) {
                            object2->field_ABC = u16(object2->field_ABC + 1);
                        }
                        else {
                            object2->field_AB8 = u16(object2->field_AB8 + 1);
                        }
                    }
                    else {
                        if (value_2 != value6) {
                            const s32 value7 = u16(at<u16>(object2, value_2 * 4 + 2676) + 1);
                            at<u16>(object2, value_2 * 4 + 2676) = u16(value7);
                        }
                        object2->field_AB4 = u16(object2->field_AB4 + 1);
                    }
                }
                else {
                    const s32 value8 = u16(at<u16>(object2, value_2 * 4 + 2676) + u16(value5));
                    at<u16>(object2, value_2 * 4 + 2676) = u16(value8);
                }
                if (value_0 == 0) {
                    value5 = 0;
                    value2 = 138;
                    value3 = 3;
                    value6 = value_2;
                }
                else if (value_2 == value_0) {
                    value5 = 0;
                    value2 = 6;
                    value3 = 3;
                    value6 = value_2;
                }
                else {
                    value5 = 0;
                    value2 = 7;
                    value3 = 4;
                    value6 = value_2;
                }
            }
            object3 = advance(object3, 4);
            const s32 value9 = value4 - 1;
            if (value4 == 1) break;
            value_2 = value_0;
            value4 = value9;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_BCDF60(Cpu& c) { enterPrivate(c, 0, [&] { return gen_bitlen__prov(incoming<Object_1*>(c.ecx), incoming<Object_2*>(c.eax)); }); }
void enter_BCE180(Cpu& c) { enterPrivate(c, 1, [&] { return scan_tree(incoming<s32>(c.ecx), incoming<Object_8*>(c.eax), incomingArgument<Object_10*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::gen_bitlen_prov), "lanec_shared", "gen_bitlen__prov", enter_BCDF60},
    {s32(game::exe::fn::other::scan_tree), "lanec_shared", "scan_tree", enter_BCE180},
};
const bool installed = install(rows);
}  // namespace
}
