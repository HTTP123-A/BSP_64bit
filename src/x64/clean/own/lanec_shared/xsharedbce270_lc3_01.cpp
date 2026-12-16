// xsharedbce270_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbce270_lc3_calls.h"

namespace game::xsharedbce270_lc3 {
namespace {
// BCE270
// to polish: block left with break, long
Object_3* function_BCE270(s32 value, Object_1* object, Object_3* object2) {
    s32 value_2 = object->field_2;
    s32 value2{};
    s32 value3{};
    if (value_2 == 0) {
        value2 = value_2 + 3;
        value3 = 138;
    }
    else {
        value3 = 7;
        value2 = 4;
    }
    if (value >= 0) {
        auto* object3 = &object->field_6;
        s32 value4 = value + 1;
        s32 value5 = 0;
        s32 value6 = -1;
        s32 value_16B4{};
        s32 value_16B42{};
        s32 value_ABE{};
        u32 value_16B0{};
        s32 value7{};
        s32 value8{};
        s32 value9{};
        s32 value10{};
        s32 value11{};
        s32 value12{};
        s32 value13{};
        u32 value_16B02{};
        s32 value14{};
        s32 value15{};
        s32 value_16B43{};
        s32 value_16B44{};
        s32 value16{};
        s32 value_AB4{};
        s32 value17{};
        s32 value18{};
        s32 value_16B45{};
        s32 value_16B46{};
        s32 value_AB8{};
        s32 value19{};
        s32 value20{};
        s32 value_AB6{};
        s32 value21{};
        s32 value22{};
        s32 value_16B47{};
        s32 value_16B48{};
        s32 value23{};
        s32 value24{};
        s32 value_16B49{};
        s32 value25{};
        s32 value_ABA{};
        s32 value_16B410{};
        s32 value_16B411{};
        s32 value_16B412{};
        s32 value_ABC{};
        for (;;) {
            const s32 value_0 = object3->field_0;
            ++value5;
            if (value5 >= value3 || value_2 != value_0) {
                do {
                    if (value5 >= value2) {
                        if (value_2 == 0) {
                            value_16B42 = object2->field_16B4;
                            if (value5 > 10) {
                                value_ABE = object2->field_ABE;
                                if (value_16B42 <= 16 - value_ABE) {
                                    value23 = object2->field_16B0 | u16(object2->field_ABC << s32(value_16B42 & 0x1Fu));
                                    object2->field_16B0 = u16(value23);
                                    value24 = value_16B42 + value_ABE;
                                }
                                else {
                                    value_ABC = object2->field_ABC;
                                    object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value_ABC) << s32(value_16B42 & 0x1Fu)));
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                    ++object2->field_14;
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                    value_16B411 = object2->field_16B4;
                                    ++object2->field_14;
                                    value24 = value_16B411 + value_ABE - 16;
                                    object2->field_16B0 = u16(u16(value_ABC) >> s32((16 - u8(value_16B411)) & 0x1Fu));
                                }
                                value22 = value5 - 11;
                                object2->field_16B4 = value24;
                                if (value24 > 9) {
                                    object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value22) << s32(value24 & 0x1Fu)));
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                    ++object2->field_14;
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                    value_16B4 = object2->field_16B4;
                                    ++object2->field_14;
                                    object2->field_16B4 = value_16B4 - 9;
                                    object2->field_16B0 = u16(u16(value22) >> s32((16 - u8(value_16B4)) & 0x1Fu));
                                    break;
                                }
                                object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value22) << s32(value24 & 0x1Fu)));
                                value21 = value24 + 7;
                            }
                            else {
                                value_ABA = object2->field_ABA;
                                if (value_16B42 <= 16 - value_ABA) {
                                    value14 = object2->field_16B0 | u16(object2->field_AB8 << s32(value_16B42 & 0x1Fu));
                                    object2->field_16B0 = u16(value14);
                                    value11 = value_16B42 + value_ABA;
                                }
                                else {
                                    value_AB8 = object2->field_AB8;
                                    object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value_AB8) << s32(value_16B42 & 0x1Fu)));
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                    ++object2->field_14;
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                    value_16B45 = object2->field_16B4;
                                    ++object2->field_14;
                                    value11 = value_16B45 + value_ABA - 16;
                                    object2->field_16B0 = u16(u16(value_AB8) >> s32((16 - u8(value_16B45)) & 0x1Fu));
                                }
                                value7 = value5 - 3;
                                object2->field_16B4 = value11;
                                if (value11 > 13) {
                                    object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value7) << s32(value11 & 0x1Fu)));
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                    ++object2->field_14;
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                    value_16B410 = object2->field_16B4;
                                    ++object2->field_14;
                                    object2->field_16B4 = value_16B410 - 13;
                                    object2->field_16B0 = u16(u16(value7) >> s32((16 - u8(value_16B410)) & 0x1Fu));
                                    break;
                                }
                                object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value7) << s32(value11 & 0x1Fu)));
                                value21 = value11 + 3;
                            }
                        }
                        else {
                            if (value_2 != value6) {
                                value25 = at<u16>(object2, value_2 * 4 + 2678);
                                value_16B412 = object2->field_16B4;
                                if (value_16B412 <= 16 - value25) {
                                    value_16B02 = object2->field_16B0;
                                    value16 = u16(value_16B02 | u16(at<u16>(object2, value_2 * 4 + 2676) << s32(value_16B412 & 0x1Fu)));
                                    object2->field_16B0 = u16(value16);
                                    value18 = value_16B412 + value25;
                                }
                                else {
                                    value19 = at<u16>(object2, value_2 * 4 + 2676);
                                    object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value19) << s32(value_16B412 & 0x1Fu)));
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                    ++object2->field_14;
                                    object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                    value_16B46 = object2->field_16B4;
                                    ++object2->field_14;
                                    value18 = value_16B46 + value25 - 16;
                                    object2->field_16B0 = u16(u16(value19) >> s32((16 - u8(value_16B46)) & 0x1Fu));
                                }
                                --value5;
                                object2->field_16B4 = value18;
                            }
                            value_AB6 = object2->field_AB6;
                            value_16B48 = object2->field_16B4;
                            if (value_16B48 <= 16 - value_AB6) {
                                value10 = object2->field_16B0 | u16(object2->field_AB4 << s32(value_16B48 & 0x1Fu));
                                object2->field_16B0 = u16(value10);
                                value12 = value_16B48 + value_AB6;
                            }
                            else {
                                value_AB4 = object2->field_AB4;
                                object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value_AB4) << s32(value_16B48 & 0x1Fu)));
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                ++object2->field_14;
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                value_16B44 = object2->field_16B4;
                                ++object2->field_14;
                                value12 = value_16B44 + value_AB6 - 16;
                                object2->field_16B0 = u16(u16(value_AB4) >> s32((16 - u8(value_16B44)) & 0x1Fu));
                            }
                            value8 = value5 - 3;
                            object2->field_16B4 = value12;
                            if (value12 > 14) {
                                object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value8) << s32(value12 & 0x1Fu)));
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                ++object2->field_14;
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                value_16B49 = object2->field_16B4;
                                ++object2->field_14;
                                object2->field_16B4 = value_16B49 - 14;
                                object2->field_16B0 = u16(u16(value8) >> s32((16 - u8(value_16B49)) & 0x1Fu));
                                break;
                            }
                            object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value8) << s32(value12 & 0x1Fu)));
                            value21 = value12 + 2;
                        }
                        object2->field_16B4 = value21;
                    }
                    else {
                        for (;;) {
                            value20 = at<u16>(object2, value_2 * 4 + 2678);
                            value_16B47 = object2->field_16B4;
                            if (value_16B47 <= 16 - value20) {
                                value_16B0 = object2->field_16B0;
                                value9 = u16(value_16B0 | u16(at<u16>(object2, value_2 * 4 + 2676) << s32(value_16B47 & 0x1Fu)));
                                object2->field_16B0 = u16(value9);
                                value15 = value_16B47 + value20;
                            }
                            else {
                                value17 = at<u16>(object2, value_2 * 4 + 2676);
                                object2->field_16B0 = u16(object2->field_16B0 | u16(u32(value17) << s32(value_16B47 & 0x1Fu)));
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 0);
                                ++object2->field_14;
                                object2->field_8.get()[object2->field_14] = part<u8>(object2->field_16B0, 1);
                                value_16B43 = object2->field_16B4;
                                ++object2->field_14;
                                value15 = value_16B43 + value20 - 16;
                                object2->field_16B0 = u16(u16(value17) >> s32((16 - u8(value_16B43)) & 0x1Fu));
                            }
                            value13 = value5 - 1;
                            object2->field_16B4 = value15;
                            if (value5 == 1) break;
                            value5 = value13;
                        }
                    }
                } while (false);
                if (value_0 == 0) {
                    value5 = 0;
                    value3 = 138;
                    value2 = 3;
                    value6 = value_2;
                }
                else if (value_2 == value_0) {
                    value5 = 0;
                    value3 = 6;
                    value2 = 3;
                    value6 = value_2;
                }
                else {
                    value5 = 0;
                    value3 = 7;
                    value2 = 4;
                    value6 = value_2;
                }
            }
            object3 = advance(object3, 4);
            const s32 value26 = value4 - 1;
            if (value4 == 1) break;
            value_2 = value_0;
            value4 = value26;
        }
    }
    return object2;
}

// ---- functions whose arguments come in registers
void enter_BCE270(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCE270(incoming<s32>(c.ecx), incoming<Object_1*>(c.edx), incoming<Object_3*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BCE270), "lanec_shared", "function_BCE270", enter_BCE270},
};
const bool installed = install(rows);
}  // namespace
}
