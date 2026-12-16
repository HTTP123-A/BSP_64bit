// xsharedbce780_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbce780_lc3_calls.h"

namespace game::xsharedbce780_lc3 {
namespace {
// BCE780
// to polish: 12 places without a name
void function_BCE780(Object_1* object, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value_16B4 = object->field_16B4;
    if (value_16B4 <= 11) {
        const s32 value = object->field_16B0 | u16(u32(arg1 - 257) << s32(value_16B4 & 0x1Fu));
        object->field_16B0 = u16(value);
        object->field_16B4 = value_16B4 + 5;
    }
    else {
        const s32 value2 = arg1 - 257;
        object->field_16B0 = u16(object->field_16B0 | u16(u32(value2) << s32(value_16B4 & 0x1Fu)));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 0);
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 1);
        const s32 value_16B42 = object->field_16B4;
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_16B4 = value_16B42 - 11;
        object->field_16B0 = u16(u16(value2) >> s32((16 - u8(value_16B42)) & 0x1Fu));
    }
    const s32 value_16B43 = object->field_16B4;
    if (value_16B43 <= 11) {
        const s32 value3 = object->field_16B0 | u16(u32(arg2 - 1) << s32(value_16B43 & 0x1Fu));
        object->field_16B0 = u16(value3);
        object->field_16B4 = value_16B43 + 5;
    }
    else {
        const s32 value4 = arg2 - 1;
        object->field_16B0 = u16(object->field_16B0 | u16(u32(value4) << s32(value_16B43 & 0x1Fu)));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 0);
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 1);
        const s32 value_16B44 = object->field_16B4;
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_16B4 = value_16B44 - 11;
        object->field_16B0 = u16(u16(value4) >> s32((16 - u8(value_16B44)) & 0x1Fu));
    }
    const s32 value_16B45 = object->field_16B4;
    if (value_16B45 <= 12) {
        const s32 value5 = object->field_16B0 | u16(u32(arg3 - 4) << s32(value_16B45 & 0x1Fu));
        object->field_16B0 = u16(value5);
        object->field_16B4 = value_16B45 + 4;
    }
    else {
        const s32 value6 = arg3 - 4;
        object->field_16B0 = u16(object->field_16B0 | u16(u32(value6) << s32(value_16B45 & 0x1Fu)));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 0);
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 1);
        const s32 value_16B46 = object->field_16B4;
        object->field_14.address = addressOf(advance(object->field_14.get(), 1));
        object->field_16B4 = value_16B46 - 12;
        object->field_16B0 = u16(u16(value6) >> s32((16 - u8(value_16B46)) & 0x1Fu));
    }
    for (Object_3* object2 = nullptr; s32(addressOf(object2)) < arg3; object2 = advance(object2, 1)) {
        const s32 value_16B47 = object->field_16B4;
        const s32 value_D67834 = object2->field_D67834;
        if (value_16B47 <= 13) {
            const u32 value_16B0 = object->field_16B0;
            const s32 value7 = u16(value_16B0 | u16(at<u16>(object, value_D67834 * 4 + 2678) << s32(value_16B47 & 0x1Fu)));
            object->field_16B0 = u16(value7);
            object->field_16B4 = value_16B47 + 3;
        }
        else {
            const s32 value8 = at<u16>(object, value_D67834 * 4 + 2678);
            object->field_16B0 = u16(object->field_16B0 | u16(u32(value8) << s32(value_16B47 & 0x1Fu)));
            object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 0);
            object->field_14.address = addressOf(advance(object->field_14.get(), 1));
            object->field_14->items_0[object->field_8] = part<u8>(object->field_16B0, 1);
            const s32 value_16B48 = object->field_16B4;
            object->field_14.address = addressOf(advance(object->field_14.get(), 1));
            object->field_16B4 = value_16B48 - 13;
            object->field_16B0 = u16(u16(value8) >> s32((16 - u8(value_16B48)) & 0x1Fu));
        }
    }
    exe::function_BCE270(arg1 - 1, &object->field_8C, object);
    exe::function_BCE270(arg2 - 1, &object->field_980, object);
}

// BCEA80
// to polish: 17 places without a name, block left with break, long
void function_BCEA80(Object_4* object, Object_5* object2, Object_6* object3) {
    u32 value = 0u;
    Object_7* object4{};
    s32 value2{};
    s32 value_16B4{};
    s32 entry_D67848{};
    s32 value4{};
    s32 value5{};
    s32 value_16B42{};
    s32 value_16B43{};
    s32 value6{};
    s32 value7{};
    s32 value3{};
    s32 value8{};
    s32 value9{};
    s32 value10{};
    s32 entry_D677C0{};
    s32 value11{};
    s32 value_16B44{};
    u32 value_16B0{};
    s32 value12{};
    s32 value_16B45{};
    s32 value13{};
    Object_8* object5{};
    s32 value14{};
    s32 value_16B46{};
    s32 value_16B47{};
    s32 value15{};
    s32 value16{};
    s32 value_16B48{};
    s32 value_16B49{};
    s32 value_D68008{};
    while (value < object->field_1698) {
        do {
            value10 = object->field_169C.get()[s32(value)];
            object5 = pointer<Object_8>(object->field_1690.get()[s32(value)]);
            ++value;
            value_16B47 = object->field_16B4;
            if (value10 == 0) {
                value12 = at<u16>(object2, s32(addressOf(object5)) * 4 + 2);
                if (value_16B47 <= 16 - value12) {
                    value4 = object->field_16B0 | u16(at<u16>(object2, s32(addressOf(object5)) * 4) << s32(value_16B47 & 0x1Fu));
                    object->field_16B0 = u16(value4);
                    value6 = value_16B47 + value12;
                }
                else {
                    value8 = at<u16>(object2, s32(addressOf(object5)) * 4);
                    object->field_16B0 = u16(object->field_16B0 | u16(u32(value8) << s32(value_16B47 & 0x1Fu)));
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
                    ++object->field_14;
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
                    value_16B44 = object->field_16B4;
                    ++object->field_14;
                    value6 = value_16B44 + value12 - 16;
                    object->field_16B0 = u16(u16(value8) >> s32((16 - u8(value_16B44)) & 0x1Fu));
                }
            }
            else {
                value_D68008 = object5->field_D68008;
                value2 = at<u16>(object2, value_D68008 * 4 + 1030);
                if (value_16B47 <= 16 - value2) {
                    value_16B0 = object->field_16B0;
                    value13 = u16(value_16B0 | u16(at<u16>(object2, value_D68008 * 4 + 1028) << s32(value_16B47 & 0x1Fu)));
                    object->field_16B0 = u16(value13);
                    object->field_16B4 = value_16B47 + value2;
                }
                else {
                    value16 = at<u16>(object2, value_D68008 * 4 + 1028);
                    object->field_16B0 = u16(object->field_16B0 | u16(u32(value16) << s32(value_16B47 & 0x1Fu)));
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
                    ++object->field_14;
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
                    value_16B46 = object->field_16B4;
                    ++object->field_14;
                    object->field_16B4 = value_16B46 + value2 - 16;
                    object->field_16B0 = u16(u16(value16) >> s32((16 - u8(value_16B46)) & 0x1Fu));
                }
                entry_D677C0 = table_D677C0[value_D68008];
                if (entry_D677C0 != 0) {
                    value14 = s32(addressOf(object5)) - table_D68108[value_D68008];
                    value_16B48 = object->field_16B4;
                    if (value_16B48 <= 16 - entry_D677C0) {
                        object->field_16B0 = u16(object->field_16B0 | u16(u32(value14) << s32(value_16B48 & 0x1Fu)));
                        value15 = value_16B48 + entry_D677C0;
                    }
                    else {
                        object->field_16B0 = u16(object->field_16B0 | u16(u32(value14) << s32(value_16B48 & 0x1Fu)));
                        object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
                        ++object->field_14;
                        object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
                        value_16B4 = object->field_16B4;
                        ++object->field_14;
                        value15 = value_16B4 + entry_D677C0 - 16;
                        object->field_16B0 = u16(u16(value14) >> s32((16 - u8(value_16B4)) & 0x1Fu));
                    }
                    object->field_16B4 = value15;
                }
                object4 = pointer<Object_7>(value10 - 1);
                value3 = object4 >= pointer<Object_7>(0x100) ? pointer<u8>(addressOf(object4) >> 7)[14057224] : object4->field_D67E08;
                value11 = at<u16>(object3, value3 * 4 + 2);
                value_16B45 = object->field_16B4;
                if (value_16B45 <= 16 - value11) {
                    value5 = object->field_16B0 | u16(at<u16>(object3, value3 * 4) << s32(value_16B45 & 0x1Fu));
                    object->field_16B0 = u16(value5);
                    object->field_16B4 = value_16B45 + value11;
                }
                else {
                    value7 = at<u16>(object3, value3 * 4);
                    object->field_16B0 = u16(object->field_16B0 | u16(u32(value7) << s32(value_16B45 & 0x1Fu)));
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
                    ++object->field_14;
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
                    value_16B43 = object->field_16B4;
                    ++object->field_14;
                    object->field_16B4 = value_16B43 + value11 - 16;
                    object->field_16B0 = u16(u16(value7) >> s32((16 - u8(value_16B43)) & 0x1Fu));
                }
                entry_D67848 = table_D67848[value3];
                if (entry_D67848 == 0) break;
                value_16B42 = object->field_16B4;
                value9 = s32(addressOf(object4)) - table_D68180[value3];
                if (value_16B42 <= 16 - entry_D67848) {
                    object->field_16B0 = u16(object->field_16B0 | u16(u32(value9) << s32(value_16B42 & 0x1Fu)));
                    value6 = value_16B42 + entry_D67848;
                }
                else {
                    object->field_16B0 = u16(object->field_16B0 | u16(u32(value9) << s32(value_16B42 & 0x1Fu)));
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
                    ++object->field_14;
                    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
                    value_16B49 = object->field_16B4;
                    ++object->field_14;
                    value6 = value_16B49 + entry_D67848 - 16;
                    object->field_16B0 = u16(u16(value9) >> s32((16 - u8(value_16B49)) & 0x1Fu));
                }
            }
            object->field_16B4 = value6;
        } while (false);
    }
    const s32 value_402 = object2->field_402;
    const s32 value_16B410 = object->field_16B4;
    if (value_16B410 <= 16 - value_402) {
        const s32 value17 = object->field_16B0 | u16(object2->field_400 << s32(value_16B410 & 0x1Fu));
        object->field_16B0 = u16(value17);
        object->field_16B4 = value_16B410 + value_402;
        object->field_16AC = object2->field_402;
        return;
    }
    const s32 value_400 = object2->field_400;
    object->field_16B0 = u16(object->field_16B0 | u16(u32(value_400) << s32(value_16B410 & 0x1Fu)));
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
    ++object->field_14;
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
    const s32 value_16B411 = object->field_16B4;
    ++object->field_14;
    object->field_16B4 = value_16B411 + value_402 - 16;
    object->field_16B0 = u16(u16(value_400) >> s32((16 - u8(value_16B411)) & 0x1Fu));
    object->field_16AC = object2->field_402;
}

// ---- functions whose arguments come in registers
void enter_BCE780(Cpu& c) { enterPrivate(c, 3, [&] { return function_BCE780(incoming<Object_1*>(c.eax), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }
void enter_BCEA80(Cpu& c) { enterPrivate(c, 2, [&] { return function_BCEA80(incoming<Object_4*>(c.eax), incomingArgument<Object_5*>(c, 0), incomingArgument<Object_6*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BCE780), "lanec_shared", "function_BCE780", enter_BCE780},
    {s32(game::exe::fn::shared::fn_BCEA80), "lanec_shared", "function_BCEA80", enter_BCEA80},
};
const bool installed = install(rows);
}  // namespace
}
