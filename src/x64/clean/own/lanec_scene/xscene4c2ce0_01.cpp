// xscene4c2ce0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4c2ce0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene4c2ce0 {
namespace {
// 4C2CE0
void SceneLinkList_ClearActualStorage(SceneLinkList* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 504EA0
void STL_Vector_ThrowSubscript() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_invalid_vector_T_subscript, 27);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_out_of_range_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    return;
}

// 5056C0
s32 STL_LibraryEntryVector_At(Object_17* self, u32 extra, s32 value_8, u32 arg1) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) {
        arg1 = extra;
        exe::STL_Vector_ThrowSubscript();
    }
    else {
        value_8 = self->field_8;
        const u32 value2 = s32(u32(value_8) - u32(value_4)) / 108;
        if (value2 <= arg1) exe::STL_Vector_ThrowSubscript();
    }
    if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 value = u32(value_4) + arg1 * 108;
    if (u32(value) > u32(self->field_8) || u32(value) < u32(self->field_4)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (value >= u32(self->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    return s32(value);
}

// 6A62D0
void STL_ControllerNameTree_DestroySubtree(s32 value, Object_21* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::STL_ControllerNameTree_DestroySubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::STL_ControllerNamePair_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 725020
Object_36* function_725020(Object_35* self, Object_36* object) {
    const s32 value_4 = self->field_4;
    const u32 value_8 = at<u32>(self, 8);
    object->field_0.address = 0;
    if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 725050
Object_38* function_725050(Object_37* self, Object_38* object) {
    const s32 value_8 = self->field_8;
    const u32 value_4 = at<u32>(self, 4);
    object->field_0.address = 0;
    if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 754B80
// to polish: block left with break, long
Object_23* STL_inst_754B80(Out_of_range_std* self, Object_23* object, s32 arg2, Object_15* object2) {
    Object_24& local = argumentObject<Object_24>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_15* child_43{};
    Object_15* child_8{};
    do {
        exe::STL_TreeIter_Inc(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_21 == 0) {
            if (child_4->field_8->field_21 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_20 = child_42->field_20;
                    child_42->field_20 = child_4->field_20;
                    child_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_15* min{};
            if (child_8->field_21 == 0) {
                min = exe::STL_Tree_Min(child_8);
            }
            else {
                min = child_43;
            }
            child_47->field_0.address = addressOf(min);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::STL_Tree_Max(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_20 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_20 = 1;
        }
        else {
            bool leave = false;
            Object_15* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::STL_Tree_Rotate(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::STL_Tree_Rotate_750CD0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::STL_Tree_Rotate(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::STL_Tree_Rotate_750CD0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::STL_Tree_Rotate(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::STL_Tree_Rotate_750CD0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_20 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_20 = 1;
        }
    }
    const s32 value_4 = child_4->field_10.field_4;
    auto* object3 = &child_4->field_10;
    if (value_4 != 0) {
        exe::STL_inst(value_4, object3->field_8, object3, object);
        exe::free(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 754F00
void STL_inst_754F00(s32 value, Object_26* object) {
    if (object->field_21 == 0) {
        auto* object2 = object;
        for (;;) {
            exe::STL_inst_754F00(value, object2->field_8);
            const s32 value_4 = object2->field_10.field_4;
            auto* child_0 = object2->field_0.get();
            auto* object3 = &object2->field_10;
            if (value_4 != 0) {
                exe::STL_inst(value_4, object3->field_8, object3, object);
                exe::free(object3->field_4);
            }
            object3->field_4 = 0;
            object3->field_8 = 0;
            object3->field_C = 0;
            exe::free(object2);
            if (child_0->field_21 != 0) break;
            object2 = child_0;
        }
    }
}

// 78BA20
void function_78BA20(s32 value, Object_28* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_78BA20(value, object->field_8);
            const s32 value_14 = object->field_14;
            auto* child_0 = object->field_0.get();
            if (value_14 != 0) exe::free(value_14);
            object->field_14 = 0;
            object->field_18 = 0;
            object->field_1C = 0;
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// A4D45E
s32 function_A4D45E(s32 handle) {
    return call<s32>(imported(kImport_xlive_72), 0, {handle});
}

// BCD720
s32 adler32(u32 value, Object_1* bytes, s32 length2) {
    u32 value2 = u16(value);
    s32 value3 = value >> 16;
    if (!bytes) return addressOf(&bytes->field_1);
    s32 value4{};
    s32 value5{};
    s32 value6{};
    s32 value7{};
    s32 value8{};
    s32 value9{};
    s32 value10{};
    s32 value11{};
    s32 value12{};
    s32 value13{};
    s32 value14{};
    s32 value15{};
    s32 value16{};
    s32 value17{};
    s32 value18{};
    s32 value19{};
    s32 value20{};
    s32 value21{};
    while (length2 != 0) {
        s32 value22 = u32(length2) < 5552u ? length2 : 5552;
        length2 -= value22;
        if (value22 >= 16) {
            s32 value23 = u32(value22) >> 4;
            value22 = value22 + -value23 * 16;
            for (;;) {
                value17 = s32(value2) + bytes->field_0;
                value5 = value17 + bytes->field_1.field_0;
                value8 = value5 + bytes->field_1.field_1;
                value12 = value8 + bytes->field_1.field_2;
                value16 = value12 + bytes->field_1.field_3;
                value20 = value16 + bytes->field_5;
                value6 = value20 + bytes->field_6;
                value10 = value6 + bytes->field_7;
                value13 = value3 + value17 + value5 + value8 + value12 + value16 + value20 + value6 + value10;
                value14 = value10 + bytes->field_8;
                value18 = value14 + bytes->field_9;
                value4 = value18 + bytes->field_A;
                value7 = value4 + bytes->field_B;
                value11 = value7 + bytes->field_C;
                value15 = value11 + bytes->field_D;
                value19 = value15 + bytes->field_E;
                value2 = value19 + bytes->field_F;
                value3 = value13 + value14 + value18 + value4 + value7 + value11 + value15 + value19 + s32(value2);
                bytes = advance(bytes, 16);
                value9 = value23 - 1;
                if (value23 == 1) break;
                value23 = value9;
            }
        }
        if (value22 != 0) {
            for (;;) {
                value2 = s32(value2) + bytes->field_0;
                bytes = advance(bytes, 1);
                value3 += s32(value2);
                value21 = value22 - 1;
                if (value22 == 1) break;
                value22 = value21;
            }
        }
        value2 = value2 + (highProductUnsigned(0x80078071u, value2) >> 15) * 0xFFFF000Fu;
        value3 = value3 + s32((highProductUnsigned(0x80078071u, u32(value3)) >> 15) * 0xFFFF000Fu);
    }
    return value3 * 65536 | value2;
}

// BCD860
// to polish: 15 places without a name, block left with break
s32 function_BCD860(Object_3* self, u32 extra, s32 extra2) {
    bool leave{};
    u32 value{};
    u32 value2{};
    do {
        value = ~extra2;
        leave = false;
        if (extra == 0u) {
            value2 = extra;
        }
        else {
            bool leave2 = false;
            for (;;) {
                if (!(addressOf(self) & 3)) {
                    leave2 = true;
                    break;
                }
                value = (value >> 8) ^ table_D657C0[u8(self->field_0 ^ value)];
                self = advance(self, 1);
                value2 = extra - 1;
                if (extra == 1u) break;
                extra = value2;
            }
            if (!leave2) {
                if (value2 >= 32u) break;
                leave = true;
                break;
            }
            value2 = extra;
        }
        if (value2 < 32u) leave = true;
    } while (false);
    if (!leave) {
        s32 value3 = value2 >> 5;
        for (;;) {
            const u32 value4 = value ^ at<s32>(self, 0);
            const u32 entry_D65FC0 = table_D65FC0[u8(value4 >> 8)];
            const u32 entry_D657C0 = table_D657C0[s32(value4 >> 24)];
            const u32 entry_D663C0 = table_D663C0[u8(value4)];
            auto* object = &self->field_C;
            const u32 value5 = at<s32>(object, -8);
            const u32 value6 = (((table_D65BC0[u8(value4 >> 16)] ^ entry_D65FC0) ^ entry_D657C0) ^ entry_D663C0) ^ value5;
            const u32 entry_D65FC02 = table_D65FC0[u8(value6 >> 8)];
            const u32 entry_D657C02 = table_D657C0[s32(value6 >> 24)];
            const u32 entry_D663C02 = table_D663C0[u8(value6)];
            auto* object2 = &object->field_C;
            const u32 value7 = at<s32>(object2, -16);
            const u32 value8 = (((table_D65BC0[u8(value6 >> 16)] ^ entry_D65FC02) ^ entry_D657C02) ^ entry_D663C02) ^ value7;
            const u32 entry_D65FC03 = table_D65FC0[u8(value8 >> 8)];
            const u32 entry_D657C03 = table_D657C0[s32(value8 >> 24)];
            const u32 entry_D663C03 = table_D663C0[u8(value8)];
            const u32 value9 = at<s32>(object2, -12);
            const u32 value10 = (((table_D65BC0[u8(value8 >> 16)] ^ entry_D65FC03) ^ entry_D657C03) ^ entry_D663C03) ^ value9;
            const u32 entry_D65FC04 = table_D65FC0[u8(value10 >> 8)];
            const u32 entry_D657C04 = table_D657C0[s32(value10 >> 24)];
            const u32 entry_D663C04 = table_D663C0[u8(value10)];
            const u32 value11 = at<s32>(object2, -8);
            const u32 value12 = (((table_D65BC0[u8(value10 >> 16)] ^ entry_D65FC04) ^ entry_D657C04) ^ entry_D663C04) ^ value11;
            const u32 entry_D65FC05 = table_D65FC0[u8(value12 >> 8)];
            const u32 entry_D657C05 = table_D657C0[s32(value12 >> 24)];
            const u32 entry_D663C05 = table_D663C0[u8(value12)];
            const u32 value13 = at<s32>(object2, -4);
            const u32 value14 = (((table_D65BC0[u8(value12 >> 16)] ^ entry_D65FC05) ^ entry_D657C05) ^ entry_D663C05) ^ value13;
            const u32 entry_D65FC06 = table_D65FC0[u8(value14 >> 8)];
            const u32 entry_D657C06 = table_D657C0[s32(value14 >> 24)];
            const u32 entry_D663C06 = table_D663C0[u8(value14)];
            const u32 value_0 = object2->field_0;
            const u32 value15 = (((table_D65BC0[u8(value14 >> 16)] ^ entry_D65FC06) ^ entry_D657C06) ^ entry_D663C06) ^ value_0;
            const u32 entry_D65FC07 = table_D65FC0[u8(value15 >> 8)];
            const u32 entry_D657C07 = table_D657C0[s32(value15 >> 24)];
            self = as<Object_3>(advance(object2, 8));
            const u32 entry_D663C07 = table_D663C0[u8(value15)];
            value2 -= 32;
            const u32 value16 = at<s32>(self, -4);
            const u32 value17 = (((table_D65BC0[u8(value15 >> 16)] ^ entry_D65FC07) ^ entry_D657C07) ^ entry_D663C07) ^ value16;
            const u32 entry_D65FC08 = table_D65FC0[u8(value17 >> 8)];
            const u32 entry_D657C08 = table_D657C0[s32(value17 >> 24)];
            const u32 entry_D663C08 = table_D663C0[u8(value17)];
            value = ((table_D65BC0[u8(value17 >> 16)] ^ entry_D65FC08) ^ entry_D657C08) ^ entry_D663C08;
            const s32 value18 = value3 - 1;
            if (value3 == 1) break;
            value3 = value18;
        }
    }
    if (value2 >= 4u) {
        s32 value19 = value2 >> 2;
        for (;;) {
            const u32 value20 = value ^ at<s32>(self, 0);
            self = advance(self, 4);
            const u32 entry_D65FC09 = table_D65FC0[u8(value20 >> 8)];
            const u32 entry_D657C09 = table_D657C0[s32(value20 >> 24)];
            const u32 entry_D663C09 = table_D663C0[u8(value20)];
            value = ((table_D65BC0[u8(value20 >> 16)] ^ entry_D65FC09) ^ entry_D657C09) ^ entry_D663C09;
            value2 -= 4;
            const s32 value21 = value19 - 1;
            if (value19 == 1) break;
            value19 = value21;
        }
    }
    if (value2 != 0u) {
        for (;;) {
            value = (value >> 8) ^ table_D657C0[u8(self->field_0 ^ value)];
            self = advance(self, 1);
            const u32 value22 = value2 - 1;
            if (value2 == 1u) break;
            value2 = value22;
        }
    }
    return ~s32(value);
}

// BCDDF0
s32 function_BCDDF0(s32 value, Object_3* object, u32 arg1) {
    if (object) return exe::function_BCD860(object, arg1, value);
    return 0;
}

// BCDE20
void init_block(Object_6* object) {
    auto* object2 = as<Object_7>(&object->field_8C);
    s32 value = 286;
    for (;;) {
        object2->field_0 = 0;
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* object3 = as<Object_8>(&object->field_980);
    s32 value3 = 30;
    for (;;) {
        object3->field_0 = 0;
        object3 = advance(object3, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    auto* object4 = as<Object_9>(&object->field_A74);
    s32 value5 = 19;
    for (;;) {
        object4->field_0 = 0;
        object4 = advance(object4, 4);
        const s32 value6 = value5 - 1;
        if (value5 == 1) break;
        value5 = value6;
    }
    object->field_16A4 = 0;
    object->field_16A0 = 0;
    object->field_16A8 = 0;
    object->field_1698 = 0;
    object->field_48C = 1;
}

// BCEF40
Object_10* bi_flush(Object_10* object) {
    const s32 value_16B4 = object->field_16B4;
    if (value_16B4 != 16) {
        if (value_16B4 >= 8) {
            object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
            ++object->field_14;
            object->field_16B4 -= 8;
            object->field_16B0 = u16(part<u8>(object->field_16B0, 1));
        }
        return object;
    }
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
    ++object->field_14;
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
    ++object->field_14;
    object->field_16B4 = 0;
    object->field_16B0 = 0;
    return object;
}

// BCEFC0
Object_11* bi_windup(Object_11* object) {
    const s32 value_16B4 = object->field_16B4;
    if (value_16B4 <= 8) {
        if (value_16B4 > 0) {
            object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
            ++object->field_14;
        }
        object->field_16B0 = 0;
        object->field_16B4 = 0;
        return object;
    }
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 0);
    ++object->field_14;
    object->field_8.get()[object->field_14] = part<u8>(object->field_16B0, 1);
    ++object->field_14;
    object->field_16B0 = 0;
    object->field_16B4 = 0;
    return object;
}

// BCF040
Object_11* copy_block(u32 value, Object_12* object, Object_11* object2, s32 arg1) {
    exe::bi_windup(object2);
    object2->field_16AC = 8;
    if (arg1 != 0) {
        object2->field_8.get()[object2->field_14] = u8(value);
        ++object2->field_14;
        object2->field_8.get()[object2->field_14] = u8(value >> 8);
        ++object2->field_14;
        object2->field_8.get()[object2->field_14] = u8(~u8(value));
        ++object2->field_14;
        object2->field_8.get()[object2->field_14] = u8(u16(~s32(value)) >> 8);
        ++object2->field_14;
    }
    while (value != 0u) {
        --value;
        object2->field_8.get()[object2->field_14] = object->field_0;
        ++object2->field_14;
        object = advance(object, 1);
    }
    return object2;
}

// BCF0D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BCF0D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = ecx + 0x8C;
    memory<u32>(ecx + 0xB10) = eax;
    eax = ecx + 0xA74;
    edx = ecx + 0x980;
    memory<u32>(ecx + 0xB28) = eax;
    eax = 0;
    memory<u32>(ecx + 0xB1C) = edx;
    memory<u32>(ecx + 0xB18) = game::exe::var::data::data_E1470C;
    memory<u32>(ecx + 0xB24) = game::exe::var::data::data_E14720;
    memory<u32>(ecx + 0xB30) = game::exe::var::data::data_E14734;
    memory<u16>(ecx + 0x16B0) = u16(u16(eax));
    memory<u32>(ecx + 0x16B4) = eax;
    memory<u32>(ecx + 0x16AC) = 8;
    edx = ecx;
    { leaveTo(c, entry, game::exe::fn::app::init_block); return; }  // init_block
}

// BCF490
void function_BCF490(Object_11* self, Object_12* object, u32 arg1, s32 arg2) {
    const s32 value_16B4 = self->field_16B4;
    if (value_16B4 <= 13) {
        self->field_16B4 = value_16B4 + 3;
        self->field_16B0 = u16(self->field_16B0 | u16(u32(arg2) << s32(value_16B4 & 0x1Fu)));
        exe::copy_block(arg1, object, self, 1);
        return;
    }
    self->field_16B0 = u16(self->field_16B0 | u16(u32(arg2) << s32(value_16B4 & 0x1Fu)));
    self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 0);
    ++self->field_14;
    self->field_8.get()[self->field_14] = part<u8>(self->field_16B0, 1);
    const s32 value_16B42 = self->field_16B4;
    ++self->field_14;
    self->field_16B4 = value_16B42 - 13;
    self->field_16B0 = u16(u16(arg2) >> s32((16 - u8(value_16B42)) & 0x1Fu));
    exe::copy_block(arg1, object, self, 1);
}

// BE5F00
Object_40* FindNativeFileStorePendingName(BSP* self, Object_40* object, s32 arg2) {
    const s32 result = exe::LowerBoundNativeFileStorePendingName(self, arg2);
    Object_41 local{};
    local.field_4 = result;
    if (self == nullptr) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 order = self->order;
    local.bsp_0.address = addressOf(self);
    Object_41 local2{};
    Object_41* object2{};
    if (result != order && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->order;
        local2.bsp_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_4 = object2->field_4;
    object->bsp_0.address = object2->bsp_0.address;
    object->field_4 = value_4;
    return object;
}

// BE8DF0
// to polish: 4 places without a name
void DebugFeatureRecordArray_Reserve_Provisional(DebugFeatureRecordArray* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 136);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 136;
        auto* string = as<String>(&new_->items_0[value]);
        if (string) {
            auto* string2 = as<String>(&self->field_0->items_0[value]);
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            std::memcpy(advance(string, 8), advance(string2, 8), 128u);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 136 + 4));
        auto* string3 = as<String>(child_0 + j);
        if (sizedStoragePool) {
            const s32 value3 = string3->length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = capacity;
}

// BE8F30
void DebugFeatureRecordArray_Resize_Provisional(DebugFeatureRecordArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::DebugFeatureRecordArray_Reserve_Provisional(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 136;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_33>(&self->field_0->items_0[value]);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                std::memset(&object->field_8, 0, 128u);
            }
            value += 136;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* string = as<String>(self->field_0.get() + self->field_4);
        string->destroy();
    }
    self->field_4 = arg1;
}

// BE9560
void DebugFeatureOwner_Destruct(DebugFeatureOwner* self) {
    auto* debugFeatureRecordArray = &self->field_18;
    exe::DebugFeatureRecordArray_Resize_Provisional(debugFeatureRecordArray, 0);
    exe::free_BF6989(debugFeatureRecordArray->field_0);
    self->field_10.destroy();
    auto* p = &self->field_4;
    exe::NativeStringVector_Resize(p, 0);
    exe::free_BF6989(*p);
    g_109DB70 = 0;
    self->field_0 = kText_A;
}

// ---- functions whose arguments come in registers
void enter_5056C0(Cpu& c) { enterPrivate(c, 1, [&] { return STL_LibraryEntryVector_At(incoming<Object_17*>(c.ecx), incoming<u32>(c.ebx), incoming<s32>(c.ebp), incomingArgument<u32>(c, 0)); }); }
void enter_BCD860(Cpu& c) { enterPrivate(c, 0, [&] { return function_BCD860(incoming<Object_3*>(c.ecx), incoming<u32>(c.edx), incoming<s32>(c.eax)); }); }
void enter_BCDE20(Cpu& c) { enterPrivate(c, 0, [&] { return init_block(incoming<Object_6*>(c.edx)); }); }
void enter_BCEF40(Cpu& c) { enterPrivate(c, 0, [&] { return bi_flush(incoming<Object_10*>(c.eax)); }); }
void enter_BCEFC0(Cpu& c) { enterPrivate(c, 0, [&] { return bi_windup(incoming<Object_11*>(c.eax)); }); }
void enter_BCF040(Cpu& c) { enterPrivate(c, 1, [&] { return copy_block(incoming<u32>(c.ecx), incoming<Object_12*>(c.edx), incoming<Object_11*>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SceneLinkList_ClearActualStorage), "lanec_scene", "SceneLinkList_ClearActualStorage", GAME_MEMBER(SceneLinkList_ClearActualStorage)},
    {EXE_ROW(fn::script::STL_Vector_ThrowSubscript_00504ea0), "lanec_scene", "STL_Vector_ThrowSubscript", GAME_STDCALL(STL_Vector_ThrowSubscript)},
    {s32(game::exe::fn::other::STL_LibraryEntryVector_At_005056c0), "lanec_scene", "STL_LibraryEntryVector_At", enter_5056C0},
    {EXE_ROW(fn::other::STL_ControllerNameTree_DestroySubtree_006A62D0), "lanec_scene", "STL_ControllerNameTree_DestroySubtree", GAME_MEMBER(STL_ControllerNameTree_DestroySubtree)},
    {EXE_ROW(fn::scene::function_725020), "lanec_scene", "function_725020", GAME_MEMBER(function_725020)},
    {EXE_ROW(fn::scene::function_725050), "lanec_scene", "function_725050", GAME_MEMBER(function_725050)},
    {EXE_ROW(fn::scene::STL_inst_754B80), "lanec_scene", "STL_inst_754B80", GAME_MEMBER(STL_inst_754B80)},
    {EXE_ROW(fn::other::STL_inst_00754f00), "lanec_scene", "STL_inst_754F00", GAME_MEMBER(STL_inst_754F00)},
    {EXE_ROW(fn::network::fn_78BA20), "lanec_scene", "function_78BA20", GAME_MEMBER(function_78BA20)},
    {EXE_ROW(fn::network::fn_A4D45E), "lanec_scene", "function_A4D45E", GAME_STDCALL(function_A4D45E)},
    {EXE_ROW(fn::scene::adler32), "lanec_scene", "adler32", GAME_REGISTERS(adler32)},
    {s32(game::exe::fn::scene::fn_BCD860), "lanec_scene", "function_BCD860", enter_BCD860},
    {EXE_ROW(fn::scene::fn_BCDDF0), "lanec_scene", "function_BCDDF0", GAME_REGISTERS(function_BCDDF0)},
    {s32(game::exe::fn::app::init_block), "lanec_scene", "init_block", enter_BCDE20},
    {s32(game::exe::fn::other::bi_flush), "lanec_scene", "bi_flush", enter_BCEF40},
    {s32(game::exe::fn::other::bi_windup), "lanec_scene", "bi_windup", enter_BCEFC0},
    {s32(game::exe::fn::other::copy_block), "lanec_scene", "copy_block", enter_BCF040},
    {s32(game::exe::fn::shared::fn_BCF0D0), "lanec_scene", "sub_BCF0D0", enter_BCF0D0},
    {EXE_ROW(fn::script::fn_BCF490), "lanec_scene", "function_BCF490", GAME_REGISTERS(function_BCF490)},
    {EXE_ROW(fn::files::BSP_FindNativeFileStorePendingName), "lanec_scene", "FindNativeFileStorePendingName", GAME_MEMBER(FindNativeFileStorePendingName)},
    {EXE_ROW(fn::other::BSP_DebugFeatureRecordArray_Reserve_Provisional), "lanec_scene", "DebugFeatureRecordArray_Reserve_Provisional", GAME_MEMBER(DebugFeatureRecordArray_Reserve_Provisional)},
    {EXE_ROW(fn::other::BSP_DebugFeatureRecordArray_Resize_Provisional), "lanec_scene", "DebugFeatureRecordArray_Resize_Provisional", GAME_MEMBER(DebugFeatureRecordArray_Resize_Provisional)},
    {EXE_ROW(fn::scene::DebugFeatureOwner_Destruct), "lanec_scene", "DebugFeatureOwner_Destruct", GAME_MEMBER(DebugFeatureOwner_Destruct)},
};
extern "C" const x32::Fn k3a_00504EA0 = GAME_STDCALL(STL_Vector_ThrowSubscript); extern "C" void k3_00504EA0(x32::Cpu& c) { k3a_00504EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A62D0 = GAME_MEMBER(STL_ControllerNameTree_DestroySubtree); extern "C" void k3_006A62D0(x32::Cpu& c) { k3a_006A62D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00754F00 = GAME_MEMBER(STL_inst_754F00); extern "C" void k3_00754F00(x32::Cpu& c) { k3a_00754F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078BA20 = GAME_MEMBER(function_78BA20); extern "C" void k3_0078BA20(x32::Cpu& c) { k3a_0078BA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCD720 = GAME_REGISTERS(adler32); extern "C" void k3_00BCD720(x32::Cpu& c) { k3a_00BCD720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCDDF0 = GAME_REGISTERS(function_BCDDF0); extern "C" void k3_00BCDDF0(x32::Cpu& c) { k3a_00BCDDF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCF490 = GAME_REGISTERS(function_BCF490); extern "C" void k3_00BCF490(x32::Cpu& c) { k3a_00BCF490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5F00 = GAME_MEMBER(FindNativeFileStorePendingName); extern "C" void k3_00BE5F00(x32::Cpu& c) { k3a_00BE5F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE8DF0 = GAME_MEMBER(DebugFeatureRecordArray_Reserve_Provisional); extern "C" void k3_00BE8DF0(x32::Cpu& c) { k3a_00BE8DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE8F30 = GAME_MEMBER(DebugFeatureRecordArray_Resize_Provisional); extern "C" void k3_00BE8F30(x32::Cpu& c) { k3a_00BE8F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BCDE20 = &::game::xscene4c2ce0::enter_BCDE20; extern "C" void k3_00BCDE20(x32::Cpu& c) { k3a_00BCDE20(c); }   // K3 direct target (batch 6: adapter of this module)
