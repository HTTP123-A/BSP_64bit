// xscriptbcf140_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbcf140_lc3_calls.h"

namespace game::xscriptbcf140_lc3 {
namespace {
// BCF140
// to polish: 10 places without a name
s32 gen_codes__prov(void* counts, s32 maxCode, Object_1* tree) {
    struct { Object_2 part; u8 rest[24]; } local_{};
    Object_2& local = local_.part;
    const s32 value = s32(addressOf(counts) - addressOf(&local.field_2));
    s32 value2 = 1;
    s32 value3 = 0;
    do {
        const s32 value4 = u16(at<u16>(&local, value2 * 2 + value) + u16(value3));
        value3 = u16(u16(value4) + u16(value4));
        at<u16>(&local, value2 * 2) = u16(value3);
        ++value2;
    } while (value2 <= 15);
    u32 value5{};
    for (s32 i = 0; i <= maxCode; ++i) {
        s32 value6 = at<u16>(tree, i * 4 + 2);
        if (value6 != 0) {
            const s32 value7 = at<u16>(&local, value6 * 2);
            u32 value8 = u16(value7);
            at<u16>(&local, value6 * 2) = u16(value7 + 1);
            u32 value9 = 0u;
            for (;;) {
                --value6;
                value5 = value8 >> 1;
                value9 = (value9 | (value8 & 1)) * 2;
                if (value6 <= 0) break;
                value8 = value5;
            }
            value2 = value9 >> 1;
            at<u16>(tree, i * 4) = u16(value2);
        }
    }
    return value2;
}

// BCF1C0
// to polish: 18 places without a name
void function_BCF1C0(Object_3* object, Object_4* object2) {
    auto* child_0 = object2->field_0.get();
    auto* child_8 = object2->field_8.get();
    s32 value_C = child_8->field_C;
    auto* child_02 = child_8->field_0.get();
    object->field_1448 = 0;
    object->field_144C = 573;
    s32 value{};
    s32 value2{};
    if (value_C <= 0) {
        value2 = -1;
        value = -1;
    }
    else {
        s32 value3 = 0;
        value2 = -1;
        value = -1;
        do {
            if (at<u16>(child_0, value3 * 4) == 0) {
                at<u16>(child_0, value3 * 4 + 2) = 0;
            }
            else {
                ++object->field_1448;
                object->items_B54[object->field_1448] = value3;
                at<u8>(object, value3 + 5200) = 0;
                value2 = value3;
                value = value3;
            }
            ++value3;
        } while (value3 < value_C);
    }
    if (object->field_1448 < 2) {
        do {
            s32 value4{};
            if (value2 >= 2) {
                value4 = 0;
            }
            else {
                value4 = value2 + 1;
                value2 = value4;
            }
            ++object->field_1448;
            object->items_B54[object->field_1448] = value4;
            at<u16>(child_0, value4 * 4) = 1;
            at<u8>(object, value4 + 5200) = 0;
            --object->field_16A0;
            if (child_02) {
                const s32 value5 = object->field_16A4 - at<u16>(child_02, value4 * 4 + 2);
                object->field_16A4 = value5;
            }
        } while (object->field_1448 < 2);
        value = value2;
    }
    object2->field_4 = value2;
    const s32 value_1448 = object->field_1448;
    for (s32 i = value_1448 - (value_1448 >> 31) >> 1; i >= 1; --i) exe::pqdownheap__prov(object, child_0, i);
    do {
        const s32 value_14482 = object->field_1448;
        const s32 value_B54 = object->items_B54[value_14482];
        const s32 value_B542 = object->items_B54[1];
        object->field_1448 = value_14482 - 1;
        object->items_B54[1] = value_B54;
        exe::pqdownheap__prov(object, child_0, 1);
        const s32 value_B543 = object->items_B54[1];
        --object->field_144C;
        object->items_B54[object->field_144C] = value_B542;
        --object->field_144C;
        object->items_B54[object->field_144C] = value_B543;
        const s32 value6 = u16(at<u16>(child_0, value_B543 * 4) + at<u16>(child_0, value_B542 * 4));
        at<u16>(child_0, value_C * 4) = u16(value6);
        const u32 value7 = at<u8>(object, value_B543 + 5200);
        const s32 value8 = u8(at<u8>(object, value_B542 + 5200) | 0xFFFFFF00u);
        const s32 value9 = u8(value8) < u8(value7) ? u8(value7) : u8(value8);
        at<u8>(object, value_C + 5200) = u8(u8(value9) + 1);
        const s32 value10 = u16(value_C);
        at<u16>(child_0, value_B543 * 4 + 2) = u16(value10);
        at<u16>(child_0, value_B542 * 4 + 2) = u16(value10);
        object->items_B54[1] = value_C;
        ++value_C;
        exe::pqdownheap__prov(object, child_0, 1);
    } while (object->field_1448 >= 2);
    --object->field_144C;
    object->items_B54[object->field_144C] = object->items_B54[1];
    exe::gen_bitlen__prov(object2, object);
    exe::gen_codes__prov(&object->field_B34, value, child_0);
}

// ---- functions whose arguments come in registers
void enter_BCF140(Cpu& c) { enterPrivate(c, 0, [&] { return gen_codes__prov(incoming<void*>(c.edx), incoming<s32>(c.ebx), incoming<Object_1*>(c.edi)); }); }
void enter_BCF1C0(Cpu& c) { enterPrivate(c, 1, [&] { return function_BCF1C0(incoming<Object_3*>(c.esi), incomingArgument<Object_4*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::gen_codes_prov), "lanec_script", "gen_codes__prov", enter_BCF140},
    {s32(game::exe::fn::script::fn_BCF1C0), "lanec_script", "function_BCF1C0", enter_BCF1C0},
};
const bool installed = install(rows);
}  // namespace
}
