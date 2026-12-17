// xscripta6aa60_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta6aa60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscripta6aa60 {
namespace {
// A6AA60
s32 currentline(Object_2* object, Object_6* object2) {
    auto* child_4 = object2->field_4.get();
    if (child_4->field_8 == 6 && child_4->field_0->field_6 == 0) {
        if (object2 == object->field_14.get()) object2->field_C = object->field_18;
        auto* child_10 = child_4->field_0->field_10.get();
        const s32 value = object2->field_C - child_10->field_C >> 2;
        const s32 value2 = value - 1;
        if (value - 1 >= 0) {
            auto* child_14 = child_10->field_14.get();
            if (!child_14) return 0;
            return child_14[value2];
        }
    }
    return -1;
}

// A6AE50
s32 luaG_checkopenop(u32 value) {
    const s32 value2 = value & 0x3Fu;
    if (value2 >= 28 && (value2 <= 30 || value2 == 34)) return (value & 0xFF800000u ? -1 : 0) + 1;
    return 0;
}

// A6AE80
u8 checkArgMode(s32 value, Object_18* object, s32 extra) {
    if (extra == 0) {
        if (value != 0) return 0;
    }
    else {
        const s32 value2 = extra - 2;
        if (extra == 2) {
            if (value >= object->field_4B) return 0;
        }
        else {
            const u32 value3 = value2 - 1;
            if (value2 == 1) {
                s32 value4{};
                if (!(value & 0x100u)) {
                    value4 = value < object->field_4B;
                }
                else {
                    value4 = (value3 & 0xFFFFFF00u) | (s32(value & 0xFFFFFEFFu) < object->field_28);
                }
                if (value4 == 0) return u8(value4);
            }
        }
    }
    return 1;
}

// A6AED0
// to polish: 9 places without a name, block left with break, long
u32 symbexec(Object_18* object, s32 arg2, s32 arg3) {
    const s32 value_2C = object->field_2C;
    s32 value = value_2C - 1;
    u32 value2 = (value & 0xFFFFFF00u) | object->field_4B;
    const u32 value3 = u8(value2) * 0x1000000;
    if (u8(value2) > 250) return 0u;
    const s32 value_48 = object->field_48;
    if (object->field_24 > value_48) return 0u;
    const s32 value_30 = object->field_30;
    if (value_30 != value_2C && value_30 != 0) return 0u;
    auto* child_C = object->field_C.get();
    if ((at<s32>(child_C, value_2C * 4 + -4) & 0x3Fu) != 30u) return 0u;
    if (arg2 > 0) {
        s32 value4 = 0;
        s32 value5{};
        bool yes{};
        s32 value6{};
        s32 value7{};
        u32 value8{};
        s32 value9{};
        u32 value10{};
        s32 value11{};
        s32 value_482{};
        s32 value12{};
        u32 value_4A{};
        s32 value13{};
        s32 value14{};
        Object_20* object2{};
        s32 value15{};
        s32 value16{};
        s32 value17{};
        s32 value18{};
        s32 value19{};
        Object_22* child_8{};
        u32 value20{};
        s32 value21{};
        s32 value22{};
        bool yes2{};
        for (;;) {
            const u32 value23 = at<s32>(&child_C->items_0, value4 * 4);
            Object_23* object3 = pointer<Object_23>(value23 & 0x3Fu);
            const s32 value24 = u8(value23 >> 6);
            if (s32(addressOf(object3)) >= 38) return 0u;
            const s32 value25 = u8(value2);
            if (value24 >= value25) return 0u;
            bool leave = false;
            do {
                value8 = (value2 & 0xFFFFFF00u) | object3->field_D58DDC;
                value10 = u8(value8);
                value11 = value10 & 3;
                if (value11 != 0) {
                    value22 = value11 - 1;
                    if (value11 == 1) {
                        value5 = value23 >> 14;
                        value9 = (value8 & 0xFFFFFF00u) | (value8 & 0x30u);
                        if (u8(value9) == 48 && value5 >= object->field_28) return 0u;
                    }
                    else if (value22 == 1) {
                        value5 = (value23 >> 14) - 0x1ffff;
                        value16 = (value8 & 0xFFFFFF00u) | (value8 & 0x30u);
                        if (u8(value16) == 32) {
                            value18 = value5 + value4 + 1;
                            if (value18 < 0 || value18 >= value_2C) return 0u;
                            if (value18 > 0) {
                                value20 = at<s32>(child_C, value18 * 4 + -4);
                                value21 = value20 & 0x3Fu;
                                if (u8(value21) == 34) {
                                    yes2 = !(value20 & 0x7FC000u);
                                    value6 = 0;
                                    break;
                                }
                            }
                        }
                    }
                    else {
                        value5 = 0;
                    }
                    value6 = 0;
                    leave = true;
                    break;
                }
                value6 = (value23 >> 14) & 0x1FFu;
                value5 = value23 >> 23;
                if (!exe::checkArgMode(value5, object, (value10 >> 4) & 3)) return 0u;
                yes2 = !exe::checkArgMode(value6, object, (value10 >> 2) & 3);
            } while (false);
            if (!leave && yes2) return 0u;
            const u32 value_D58DDC = object3->field_D58DDC;
            if (value_D58DDC & 0x40u && value24 == arg3) value = value4;
            if (s8(value_D58DDC) < 0 && (value4 + 2 >= value_2C || (child_C->items_4[value4] & 0x3Fu) != 22u)) return 0u;
            bool leave2 = false;
            void* p = as<void>(advance(object3, -2));
            bool leave3 = false;
            switch (s32(addressOf(p))) {
            case 0: {
                if (value6 == 0) {
                    leave2 = true;
                    break;
                }
                yes = value4 + 2 >= value_2C;
                leave3 = true;
                break;
            }
            case 1: {
                if (value24 > arg3 || arg3 > value5) {
                    leave2 = true;
                    break;
                }
                value = value4;
                leave2 = true;
                break;
            }
            case 2: case 6: {
                yes = value5 >= value_48;
                leave3 = true;
                break;
            }
            case 3: case 5: {
                child_8 = object->field_8.get();
                if (at<s32>(child_8, value5 * 16 + 8) != 4) return 0u;
                leave2 = true;
                break;
            }
            case 9: {
                value19 = value24 + 1;
                if (value19 >= value25) return 0u;
                if (arg3 != value19) {
                    leave2 = true;
                    break;
                }
                value = value4;
                leave2 = true;
                break;
            }
            case 19: {
                yes = value5 >= value6;
                leave3 = true;
                break;
            }
            case 20:
                break;
            case 26: case 27: {
                if (value5 != 0 && value5 + value24 - 1 >= value25) return 0u;
                value13 = value6 - 1;
                if (value13 == -1) {
                    if (exe::luaG_checkopenop(child_C->items_4[value4]) == 0) return 0u;
                }
                else if (value13 != 0 && value13 + value24 - 1 >= value25) return 0u;
                if (arg3 < value24) {
                    leave2 = true;
                    break;
                }
                value = value4;
                leave2 = true;
                break;
            }
            case 28: {
                value7 = value5 - 1;
                if (value7 <= 0) {
                    leave2 = true;
                    break;
                }
                yes = value7 + value24 - 1 >= value25;
                leave3 = true;
                break;
            }
            case 29: case 30: {
                if (value24 + 3 >= value25) return 0u;
                break;
            }
            case 31: {
                if (value6 < 1) return 0u;
                value14 = value6 + value24 + 2;
                if (value14 >= value25) return 0u;
                if (arg3 < value24 + 2) {
                    leave2 = true;
                    break;
                }
                value = value4;
                leave2 = true;
                break;
            }
            case 32: {
                if (value5 > 0 && value5 + value24 >= value25) return 0u;
                if (value6 != 0) {
                    leave2 = true;
                    break;
                }
                ++value4;
                leave2 = true;
                break;
            }
            case 34: {
                if (value5 >= object->field_34) return 0u;
                value_482 = object->field_10.get()[value5]->field_48;
                value12 = value4 + value_482;
                if (value12 >= value_2C) return 0u;
                if (value_482 <= 0) {
                    leave2 = true;
                    break;
                }
                object2 = as<Object_20>(advance(child_C, value12 * 4));
                for (;;) {
                    value17 = object2->field_0 & 0x3Fu;
                    if (value17 != 4 && value17 != 0) return 0u;
                    --value_482;
                    --object2;
                    if (value_482 <= 0) {
                        leave2 = true;
                        break;
                    }
                }
                if (leave2) break;
                break;
            }
            case 35: {
                value_4A = object->field_4A;
                if (!(value_4A & 2) || value_4A & 4) return 0u;
                value15 = value5 - 1;
                if (value15 == -1 && exe::luaG_checkopenop(child_C->items_4[value4]) == 0) return 0u;
                yes = value15 + value24 - 1 >= value25;
                leave3 = true;
                break;
            }
            default: {
                leave2 = true;
                break;
            }
            }
            if (!leave2 && !leave3) {
                const s32 value26 = value5 + value4 + 1;
                if (arg3 == 255 || value4 >= value26 || value26 > arg2) {
                    leave2 = true;
                }
                else {
                    value4 = value5 + value4;
                    leave2 = true;
                }
            }
            if (!leave2 && yes) return 0u;
            ++value4;
            if (value4 >= arg2) break;
            value2 = value3 >> 24;
        }
    }
    return at<s32>(&child_C->items_0, value * 4);
}

// A6B330
s32 kname(Object_18* self, u32 extra) {
    if (extra & 0x100u) {
        auto* object = as<Object_24>(advance(self->field_8.get(), s32(extra & 0xFFFFFEFFu) * 16));
        if (object->field_8 == 4) return object->field_0 + 16;
    }
    return s32(game::exe::var::rdata::rdata_D5809C);
}

// A6B360
s32 getobjname(s32 extra, Object_25* object, Object_26* object2, s32* to) {
    if (object2->field_4->field_8 == 6) {
        s32* child_1C{};
        bool leave{};
        s32 value{};
        do {
            auto* child_4 = object2->field_4.get();
            auto* child_0 = child_4->field_0.get();
            if (child_0->field_6 != 0) break;
            auto* child_10 = child_0->field_10.get();
            s32 value2{};
            if (child_4->field_8 == 6) {
                if (object2 == object->field_14.get()) object2->field_C = object->field_18;
                value2 = (object2->field_C - s32(child_4->field_0->field_10->field_C.address) >> 2) - 1;
            }
            else {
                value2 = -1;
            }
            const s32 getlocalname = exe::luaF_getlocalname(child_10, extra + 1, value2);
            *to = getlocalname;
            if (getlocalname != 0) return kText_local;
            const u32 symbexec = exe::symbexec(child_10, value2, extra);
            const s32 value3 = symbexec & 0x3Fu;
            leave = false;
            switch (value3) {
            case 0: {
                extra = symbexec >> 23;
                if (extra >= u8(symbexec >> 6) || object2->field_4->field_8 != 6) {
                    leave = true;
                    break;
                }
                break;
            }
            case 4: {
                child_1C = child_10->field_1C.get();
                if (!child_1C) {
                    *to = game::exe::var::rdata::rdata_D5809C;
                    return kText_upvalue;
                }
                *to = child_1C[s32(symbexec >> 23)] + 16;
                return kText_upvalue;
            }
            case 5: {
                value = at<s32>(child_10->field_8, s32(symbexec >> 14) * 16) + 16;
                *to = value;
                return kText_global;
            }
            case 6: {
                *to = exe::kname(child_10, (symbexec >> 14) & 0x1FFu);
                return kText_field;
            }
            case 11: {
                *to = exe::kname(child_10, (symbexec >> 14) & 0x1FFu);
                return kText_method;
            }
            default: {
                leave = true;
                break;
            }
            }
        } while (!leave);
    }
    return 0;
}

// A6B5D0
void addinfo(Object_2* object, u32) {
    auto* child_14 = object->field_14.get();
    auto* child_4 = child_14->field_4.get();
    if (child_4->field_8 != 6 || child_4->field_0->field_6 != 0) return;
    exe::currentline(object, child_14);
    auto* child_42 = child_14->field_4.get();
    struct { Object_10 part; u8 rest[48]; } local_{};
    Object_10& local = local_.part;
    Object_9* child_10{};
    if (child_42->field_8 == 6) {
        auto* child_0 = child_42->field_0.get();
        if (child_0->field_6 == 0) {
            child_10 = child_0->field_10.get();
            exe::luaO_chunkid(&local, child_10->field_20 + 16, 60);
            exe::function_A6BF60(object, kText_s_d_s);
            return;
        }
    }
    child_10 = nullptr;
    exe::luaO_chunkid(&local, child_10->field_20 + 16, 60);
    exe::function_A6BF60(object, kText_s_d_s);
}

// A6B640
// to polish: 8 places without a name
void luaG_errormsg(Object_2* self) {
    const s32 value_74 = self->field_74;
    if (value_74 != 0) {
        Object_11* object = pointer<Object_11>(self->field_20 + value_74);
        if (object->field_8 != 6) exe::function_A69330(self, 5);
        auto* child_8 = self->field_8.get();
        at<s32>(child_8, 0) = at<s32>(child_8, -16);
        part<s32>(child_8->field_2.items_0, 2) = at<s32>(child_8, -12);
        at<s32>(&child_8->field_2, 6) = at<s32>(child_8, -8);
        auto* object2 = as<Object_12>(advance(self->field_8.get(), -16));
        object2->field_0.address = object->field_0.address;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
        if (self->field_1C - s32(self->field_8.address) <= 16) exe::luaD_growstack(self, 1);
        self->field_8.address = addressOf(advance(&self->field_8->field_2.field_8, 6));
        exe::function_A69580(self, advance(self->field_8.get(), -32), 1);
    }
    auto* child_70 = self->field_70.get();
    if (child_70) {
        child_70->field_44 = 2;
        exe::function_C03570(&self->field_70->field_4, 1);
        return;
    }
    self->field_6 = 2;
    if (self->field_10->field_58 != 0) {
        exe::resetstack(self, 2);
        call(u32(self->field_10->field_58), self);
    }
    exe::function_BFBDBB(1);
    return;
}

// A6B900
// to be polished: plain form, because: argument nobody takes at A6B96A
void enter_A6B900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    eax = edx;
    esi = ecx;
    ecx = memory<u32>(eax + 8);
    ebx = memory<u32>(ecx * 4 + game::exe::var::rdata::rdata_D58580);
    word14 = edi;
    edi = memory<u32>(esi + 0x14);
    word8 = 0;
    ecx = memory<u32>(edi);
    edx = memory<u32>(edi + 8);
    if (ecx >= edx) goto atA6B933;
atA6B928:
    if (eax == ecx) goto atA6B94F;
    ecx += 0x10u;
    if (ecx < edx) goto atA6B928;
atA6B933:
    eax = arg1;
    word18 = ebx;
    word1C = eax;
    word20 = game::exe::var::text::attempt_to_s_a_s_value;  // "attempt to %s a %s value"
    word24 = esi;
    enter(c, entry - 0x24, game::exe::fn::script::fn_A6B6D0, game::exe::fn::script::fn_A6B900 + 0x43);
    edi = word14;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 8; return;
atA6B94F:
    eax -= memory<u32>(esi + 0xC);
    edx = entry - 8;
    word18 = edx;
    word1C = edi;
    eax = u32(s32(eax) >> 4);
    word20 = esi;
    enter(c, entry - 0x20, game::exe::fn::other::getobjname, game::exe::fn::script::fn_A6B900 + 0x60);  // getobjname
    if (eax == 0) goto atA6B933;
    ecx = word8;
    edx = arg1;
    word18 = ebx;
    word1C = ecx;
    word20 = eax;
    word24 = edx;
    word28 = game::exe::var::text::attempt_to_s_s_s_a_s_value;  // "attempt to %s %s '%s' (a %s value)"
    word2C = esi;
    enter(c, entry - 0x2C, game::exe::fn::script::fn_A6B6D0, game::exe::fn::script::fn_A6B900 + 0x79);
    edi = word14;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6B990
void function_A6B990(Object_2* self, Object_29* object, Object_29* object2) {
    exe::function_A6B900(self, object->field_8 == 4 ? object2 : object, kText_concatenate);
}

// A6BAA0
s32 function_A6BAA0(Object_34* self) {
    s32 value{};
    if (self < pointer<Object_34>(0x100)) {
        value = -1;
    }
    else {
        value = -1;
        do {
            self = pointer<Object_34>(addressOf(self) >> 8);
            value += 8;
        } while (self >= pointer<Object_34>(0x100));
    }
    return self->field_D583B0 + value;
}

// A6BBD0
// to polish: 3 places without a name
void pushstr(Object_1* object, Object_2* object2) {
    auto* child_8 = object2->field_8.get();
    at<s32>(child_8, 0) = addressOf(exe::function_A6FD10(object2, object, s32(std::strlen(as<char>(object)))));
    at<s32>(&child_8->field_2, 6) = 4;
    if (object2->field_1C - s32(object2->field_8.address) <= 16) exe::luaD_growstack(object2, 1);
    object2->field_8.address = addressOf(advance(&object2->field_8->field_2.field_8, 6));
}

// A6BC20
// to polish: 32 places without a name, long
s32 luaO_pushvfstring(Object_2* self, Object_1* object, Object_3* object2) {
    Object_1 local2{};
    part<s32>(local2.items_0, 0) = addressOf(object2);
    auto* child_8 = self->field_8.get();
    Object_1 local{};
    local.field_18 = 1;
    local.field_1C.address = addressOf(child_8);
    auto* result = exe::function_A6FD10(self, s32(game::exe::var::strings::empty), 0);
    auto* child_1C = local.field_1C.get();
    at<s32>(child_1C, 0) = addressOf(result);
    at<s32>(&child_1C->field_2, 6) = 4;
    if (self->field_1C - s32(self->field_8.address) <= 16) exe::luaD_growstack(self, 1);
    self->field_8.address = addressOf(advance(&self->field_8->field_2.field_8, 6));
    auto* strchr = exe::strchr(object, 37);
    local.field_1C.address = addressOf(strchr);
    s32 value_18{};
    if (!strchr) {
        value_18 = 1;
    }
    else {
        Object_3* object3 = pointer<Object_3>(part<s32>(local2.items_0, 0));
        local.field_20.address = addressOf(advance(object3, -4));
        local.field_24.address = addressOf(advance(object3, -8));
        double value_8{};
        s32 value{};
        Object_3* child_82{};
        Object_1* child_4{};
        Object_5* object4{};
        Object_5* child_202{};
        bool yes{};
        double value2{};
        Object_5* child_203{};
        Object_1* child_42{};
        Object_5* child_20{};
        Object_1* child_24{};
        Object_1* object5{};
        for (;;) {
            auto* child_83 = self->field_8.get();
            at<s32>(child_83, 0) = addressOf(exe::function_A6FD10(self, object, s32(addressOf(strchr) - addressOf(object))));
            at<s32>(&child_83->field_2, 6) = 4;
            s32 growstack = self->field_1C - s32(self->field_8.address);
            if (growstack <= 16) growstack = exe::luaD_growstack(self, 1);
            bool leave = false;
            bool leave2 = false;
            self->field_8.address = addressOf(advance(&self->field_8->field_2.field_8, 6));
            const s32 value3 = (growstack & 0xFFFFFF00u) | local.field_1C->field_1;
            auto* child_84 = self->field_8.get();
            const s32 value4 = s8(value3) - 37;
            bool leave3 = false;
            switch (value4) {
            case 0: {
                object5 = pointer<Object_1>(game::exe::var::rdata::rdata_CED1C4);
                value = 1;
                leave3 = true;
                break;
            }
            case 62: {
                local.field_24.address = addressOf(advance(local.field_24.get(), 4));
                object4 = as<Object_5>(&local.field_20->field_4);
                local.field_20.address = addressOf(object4);
                local2.items_0[0] = object4->field_0;
                local2.items_0[1] = 0;
                value = s32(std::strlen(as<char>(&local2)));
                object5 = &local2;
                leave3 = true;
                break;
            }
            case 63: {
                child_202 = local.field_20.get();
                local.field_24.address = addressOf(advance(local.field_24.get(), 4));
                value2 = double(s32(child_202->field_4.address));
                local.field_20.address = addressOf(&child_202->field_4);
                at<double>(child_84, 0) = value2;
                at<s32>(&child_84->field_2, 6) = 3;
                break;
            }
            case 65: {
                child_24 = local.field_24.get();
                value_8 = child_24->field_8;
                local.field_20.address = addressOf(advance(local.field_20.get(), 8));
                at<double>(child_84, 0) = value_8;
                local.field_24.address = addressOf(&child_24->field_8);
                at<s32>(&child_84->field_2, 6) = 3;
                yes = self->field_1C - s32(self->field_8.address) > 16;
                leave2 = true;
                break;
            }
            case 75: {
                child_203 = local.field_20.get();
                child_42 = child_203->field_4.get();
                local.field_24.address = addressOf(advance(local.field_24.get(), 4));
                local.field_20.address = addressOf(&child_203->field_4);
                exe::sprintf(&local, kText_p, child_42);
                child_82 = self->field_8.get();
                at<s32>(child_82, 0) = addressOf(exe::function_A6FD10(self, &local, s32(std::strlen(as<char>(&local)))));
                at<s32>(&child_82->field_2, 6) = 4;
                yes = self->field_1C - s32(self->field_8.address) > 16;
                leave2 = true;
                break;
            }
            case 78: {
                child_20 = local.field_20.get();
                child_4 = child_20->field_4.get();
                local.field_24.address = addressOf(advance(local.field_24.get(), 4));
                local.field_20.address = addressOf(&child_20->field_4);
                if (!child_4) child_4 = pointer<Object_1>(kText_null);
                exe::pushstr(child_4, self);
                leave = true;
                break;
            }
            default: {
                part<u8>(local.field_28, 1) = u8(value3);
                part<u8>(local.field_28, 0) = 37;
                part<u8>(local.field_28, 2) = 0;
                at<s32>(child_84, 0) = addressOf(exe::function_A6FD10(self, &local.field_28, s32(std::strlen(as<char>(&local.field_28)))));
                at<s32>(&child_84->field_2, 6) = 4;
                break;
            }
            }
            if (!leave3 && !leave2 && !leave) {
                yes = self->field_1C - s32(self->field_8.address) > 16;
                leave2 = true;
            }
            if (!leave2 && !leave) {
                at<s32>(child_84, 0) = addressOf(exe::function_A6FD10(self, object5, value));
                at<s32>(&child_84->field_2, 6) = 4;
                yes = self->field_1C - s32(self->field_8.address) > 16;
            }
            if (!leave) {
                if (!yes) exe::luaD_growstack(self, 1);
                self->field_8.address = addressOf(advance(&self->field_8->field_2.field_8, 6));
            }
            local.field_18 += 2;
            object = &local.field_1C->field_2;
            auto* strchr2 = exe::strchr(object, 37);
            local.field_1C.address = addressOf(strchr2);
            if (!strchr2) break;
            strchr = local.field_1C.get();
        }
        value_18 = local.field_18;
    }
    part<s32>(local2.items_0, 0) = self->field_8.address;
    auto* result2 = exe::function_A6FD10(self, object, s32(std::strlen(as<char>(object))));
    Object_3* object6 = pointer<Object_3>(part<s32>(local2.items_0, 0));
    at<s32>(object6, 0) = addressOf(result2);
    at<s32>(&object6->field_2, 6) = 4;
    if (self->field_1C - s32(self->field_8.address) <= 16) exe::luaD_growstack(self, 1);
    self->field_8.address = addressOf(advance(&self->field_8->field_2.field_8, 6));
    const s32 value5 = (s32(self->field_8.address) - self->field_C >> 4) - 1;
    exe::luaV_concat(self, value_18 + 1, value5);
    self->field_8.address = addressOf(advance(self->field_8.get(), -value_18 * 16));
    return at<s32>(self->field_8, -16) + 16;
}

// A6BF80
// to polish: 34 places without a name
void luaO_chunkid(Object_10* self, Object_16* object, s32 arg1) {
    const s32 value = at<u8>(&object->items_0[0], 0);
    if (u8(value) == 61) {
        exe::strncpy(self, advance(&object->items_0[0], 1), arg1);
        at<u8>(self, arg1 + -1) = 0;
        return;
    }
    if (u8(value) == 64) {
        auto* object2 = as<Object_16>(advance(&object->items_0[0], 1));
        const u32 value2 = arg1 - 8;
        auto* object3 = as<Object_16>(advance(&object2->items_0[0], 1));
        auto* object4 = object2;
        s32 value3{};
        do {
            value3 = at<u8>(&object4->items_0[0], 0);
            object4 = advance(object4, 1);
        } while (u8(value3) != 0);
        const u32 value4 = s32(addressOf(object4) - addressOf(object3));
        at<u8>(self, 0) = u8(value3);
        if (value4 > value2) {
            object2 = advance(object2, s32(value4 - value2));
            auto* object5 = as<Object_17>(advance(self, -1));
            Object_17* object6{};
            for (;;) {
                object6 = as<Object_17>(advance(&object5->items_0[0], 1));
                if (at<u8>(&object5->items_0[0], 1) == 0) break;
                object5 = object6;
            }
            at<s32>(&object6->items_0[0], 0) = 0x2e2e2e;
        }
        auto* object7 = object2;
        Object_16* object8{};
        for (;;) {
            object8 = as<Object_16>(advance(&object7->items_0[0], 1));
            if (at<u8>(&object7->items_0[0], 0) == 0) break;
            object7 = object8;
        }
        const u32 value5 = s32(addressOf(object8) - addressOf(object2));
        auto* object9 = as<Object_17>(advance(self, -1));
        Object_17* object10{};
        for (;;) {
            object10 = as<Object_17>(advance(&object9->items_0[0], 1));
            if (at<u8>(&object9->items_0[0], 1) == 0) break;
            object9 = object10;
        }
        const s32 value6 = value5 >> 2;
        std::memcpy(object10, object2, u32(value6 * 4));
        std::memcpy(&object10->items_0[value6], &object2->items_0[value6], value5 & 3);
        return;
    }
    const u32 strcspn = exe::strcspn(object, kText_x);
    const u32 value7 = arg1 - 17;
    const u32 value8 = strcspn > value7 ? value7 : strcspn;
    at<s32>(self, 0) = 0x7274735b;
    self->field_4 = 0x20676e69;
    self->field_8 = 34;
    if (at<u8>(&object->items_0, s32(value8)) == 0) {
        auto* object11 = object;
        Object_16* object12{};
        for (;;) {
            object12 = as<Object_16>(advance(&object11->items_0[0], 1));
            if (at<u8>(&object11->items_0[0], 0) == 0) break;
            object11 = object12;
        }
        const u32 value9 = s32(addressOf(object12) - addressOf(object));
        auto* object13 = as<Object_17>(advance(self, -1));
        Object_17* object14{};
        for (;;) {
            object14 = as<Object_17>(advance(&object13->items_0[0], 1));
            if (at<u8>(&object13->items_0[0], 1) == 0) break;
            object13 = object14;
        }
        const s32 value10 = value9 >> 2;
        std::memcpy(object14, object, u32(value10 * 4));
        std::memcpy(&object14->items_0[value10], &object->items_0[value10], value9 & 3);
    }
    else {
        exe::function_BFB7B0(self, object, value8);
        auto* object15 = as<Object_17>(advance(self, -1));
        Object_17* object16{};
        for (;;) {
            object16 = as<Object_17>(advance(&object15->items_0[0], 1));
            if (at<u8>(&object15->items_0[0], 1) == 0) break;
            object15 = object16;
        }
        at<s32>(&object16->items_0[0], 0) = 0x2e2e2e;
    }
    auto* object17 = as<Object_17>(advance(self, -1));
    for (;;) {
        auto* object18 = as<Object_17>(advance(&object17->items_0[0], 1));
        if (at<u8>(&object17->items_0[0], 1) == 0) {
            at<u16>(&object18->items_0[0], 0) = 23842;
            at<u8>(&object18->items_0[0], 2) = 0;
            return;
        }
        object17 = object18;
    }
}

// A6DA10
// to polish: 14 places without a name
void luaV_concat(Object_2* self, s32 extra, s32 arg1) {
    Object_1 local{};
    local.field_28 = extra;
    local.field_30.address = addressOf(self);
    s32 value{};
    s32 value_C{};
    double value2{};
    Object_30* child_0{};
    s32 value_C2{};
    s32 value3{};
    for (;;) {
        Object_5* child_20 = pointer<Object_5>((arg1 + 1) * 16 + self->field_C);
        const s32 value4 = at<s32>(child_20, -24);
        local.field_20.address = addressOf(child_20);
        local.field_34 = 2;
        if ((value4 == 4 || exe::luaV_tostring(self, advance(child_20, -32)) != 0) && (at<s32>(child_20, -8) == 4 || exe::luaV_tostring(self, advance(child_20, -16)) != 0)) {
            const s32 value5 = at<s32>(pointer<u8>(at<s32>(child_20, -16)), 12);
            if (value5 != 0) {
                local.field_2C = value5;
                local.field_34 = 1;
                if (local.field_28 > 1) {
                    auto* object = as<Object_29>(advance(child_20, -32));
                    do {
                        if (object->field_8 != 4) {
                            if (object->field_8 != 3) break;
                            value2 = at<double>(object, 0);
                            exe::sprintf(&local, kText__14g, lowWord(value2), highWord(value2));
                            object->field_0.address = addressOf(exe::function_A6FD10(self, &local, s32(std::strlen(as<char>(&local)))));
                            object->field_8 = 4;
                        }
                        value_C = object->field_0->field_C;
                        if (u32(value_C) >= u32(-3 - local.field_2C)) exe::function_A6B6D0(local.field_30, kText_string_length_overflow);
                        local.field_2C += value_C;
                        self = local.field_30.get();
                        value3 = local.field_34 + 1;
                        object = advance(object, -16);
                        local.field_34 = value3;
                    } while (value3 < local.field_28);
                }
                local.field_24.address = addressOf(exe::luaZ_openspace(self, &self->field_10->field_34, local.field_2C));
                s32 value_34 = local.field_34;
                local.field_2C = value_34;
                s32 value6{};
                if (value_34 <= 0) {
                    value6 = 0;
                }
                else {
                    Object_31* object2 = pointer<Object_31>(s32(addressOf(child_20)) - value_34 * 16);
                    value6 = 0;
                    do {
                        child_0 = object2->field_0.get();
                        value_C2 = child_0->field_C;
                        std::memcpy(&local.field_24->items_0[value6], &child_0->field_10, u32(value_C2));
                        value = local.field_2C - 1;
                        value6 += value_C2;
                        object2 = advance(object2, 16);
                        local.field_2C = value;
                    } while (value > 0);
                    child_20 = local.field_20.get();
                    value_34 = local.field_34;
                }
                Object_32* object3 = pointer<Object_32>(s32(addressOf(child_20)) - value_34 * 16);
                auto* result = exe::function_A6FD10(local.field_30, local.field_24, value6);
                self = local.field_30.get();
                object3->field_0.address = addressOf(result);
                object3->field_8 = 4;
            }
        }
        else {
            auto* object4 = as<Object_29>(advance(child_20, -16));
            auto* object5 = as<Object_29>(advance(child_20, -32));
            auto* gettmbyobj = exe::luaT_gettmbyobj(self, object5, 15);
            if (gettmbyobj->field_8 == 0) gettmbyobj = exe::luaT_gettmbyobj(self, object4, 15);
            if (gettmbyobj->field_8 == 6) {
                exe::callTMres(object4, object5, object5, self, gettmbyobj);
            }
            else {
                exe::function_A6B990(self, object5, object4);
            }
        }
        const s32 value_342 = local.field_34;
        const s32 value7 = local.field_28 + 1 - value_342;
        arg1 = arg1 + 1 - value_342;
        local.field_28 = value7;
        if (value7 <= 1) return;
    }
}

// A6F040
s32 computesizes(Object_41* object, s32* to) {
    const s32 to2 = *to;
    if (to2 <= 0) {
        *to = 0;
        return 0;
    }
    s32 value = 0;
    s32 value2 = 1;
    s32 value3 = 0;
    s32 value4 = 0;
    do {
        const s32 value_0 = object->field_0;
        if (value_0 > 0) {
            value += value_0;
            if (value > value2 - (value2 >> 31) >> 1) {
                value3 = value2;
                value4 = value;
            }
        }
        if (value == to2) break;
        object = advance(object, 4);
        value2 *= 2;
    } while (value2 - (value2 >> 31) >> 1 < *to);
    *to = value3;
    return value4;
}

// A6F130
// to polish: block left with break
s32 numusearray(Object_42* object, s32* to) {
    s32 value = 1;
    s32 value2 = 1;
    s32 value3 = 1;
    s32 value4 = 0;
    s32 value5 = 0;
    s32 value6{};
    s32 value7{};
    Object_43* object2{};
    s32 value_1C{};
    s32 value8{};
    for (;;) {
        do {
            value_1C = object->field_1C;
            if (value <= value_1C) {
                if (value2 > value) {
                    value8 = 0;
                    break;
                }
                value_1C = value;
            }
            else if (value2 > value_1C) return value5;
            object2 = pointer<Object_43>(value2 * 16 + object->field_C - 8);
            value7 = value_1C - value3 + 1;
            value2 = value3 + value7;
            value8 = 0;
            for (;;) {
                if (object2->field_0 != 0) ++value8;
                object2 = advance(object2, 16);
                value6 = value7 - 1;
                if (value7 == 1) break;
                value7 = value6;
            }
            value3 = value2;
        } while (false);
        to[value4] += value8;
        value5 += value8;
        ++value4;
        value *= 2;
        if (value4 > 26) return value5;
    }
}

// A6F270
void setarrayvector(s32 value, Object_35* object, s32 extra) {
    Object_36* toobig{};
    if (u32(extra + 1) > 0xFFFFFFFu) {
        toobig = exe::luaM_toobig(value);
    }
    else {
        toobig = exe::luaM_realloc(value, object->field_1C * 16, extra * 16);
    }
    const s32 value_1C = object->field_1C;
    object->field_C.address = addressOf(toobig);
    if (value_1C < extra) {
        s32 value2 = value_1C * 16;
        s32 value3 = extra - value_1C;
        for (;;) {
            at<s32>(object->field_C, value2 + 8) = 0;
            value2 += 16;
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
    object->field_1C = extra;
}

// A6F2D0
void function_A6F2D0(s32 extra, Object_35* object, s32 arg1) {
    s32 value{};
    if (extra == 0) {
        object->field_10 = game::exe::var::rdata::rdata_D586A8;
        value = 0;
    }
    else {
        value = exe::function_A6BAA0(extra - 1) + 1;
        if (value > 26) exe::function_A6B6D0(arg1, kText_table_overflow);
        extra = 1u << s32(value & 0x1Fu);
        u32 toobig{};
        if (u32(extra + 1) > 0x7FFFFFFu) {
            toobig = addressOf(exe::luaM_toobig(arg1));
        }
        else {
            toobig = addressOf(exe::luaM_realloc(arg1, 0, extra * 32));
        }
        object->field_10 = toobig;
        if (extra > 0) {
            s32 value2 = 0;
            s32 value3 = extra;
            for (;;) {
                Object_38* object2 = pointer<Object_38>(s32(object->field_10) + value2);
                value2 += 32;
                const s32 value4 = value3 - 1;
                object2->field_1C = 0;
                object2->field_18 = 0;
                object2->field_8 = 0;
                if (value3 == 1) break;
                value3 = value4;
            }
        }
    }
    object->field_7 = u8(value);
    object->field_14.address = extra * 32 + s32(object->field_10);
}

// A6F380
Object_35* function_A6F380(s32 value, s32 extra, s32 arg1) {
    auto* result = as<Object_35>(exe::luaM_realloc(value, 0, 32));
    exe::function_A6D020(value, result, 5);
    result->field_8 = 0;
    result->field_6 = 255;
    result->field_C.address = 0;
    result->field_1C = 0;
    result->field_7 = 0;
    result->field_10 = game::exe::var::rdata::rdata_D586A8;
    exe::setarrayvector(value, result, extra);
    exe::function_A6F2D0(0, arg1, result, value);
    return result;
}

// A6F5D0
Object_40* luaH_set(s32 value, Object_35* object, Object_39* object2) {
    auto* get = exe::luaH_get(object, object2);
    object->field_6 = 0;
    if (get != pointer<Object_40>(game::exe::var::rdata::rdata_D583A0)) return get;
    const s32 value_8 = object2->field_8;
    Object_40* newkey{};
    s32 value2{};
    if (value_8 == 0) {
        value2 = kText_table_index_is_nil;
    }
    else {
        if (value_8 != 3) {
            newkey = exe::newkey(value, object, object2);
            return newkey;
        }
        const double value_0 = object2->field_0;
        if (value_0 == value_0) {
            newkey = exe::newkey(value, object, object2);
            return newkey;
        }
        value2 = kText_table_index_is_NaN;
    }
    exe::function_A6B6D0(value, value2);
    newkey = exe::newkey(value, object, object2);
    return newkey;
}

// A6F780
// to polish: block left with break
void resize(Object_35* self, s32 extra, s32 arg1, s32 arg2) {
    const u32 value_7 = self->field_7;
    const u32 value_10 = self->field_10;
    const s32 value_1C = self->field_1C;
    Object_39 local{};
    local.field_20 = value_1C;
    local.field_10 = value_7;
    local.field_1C = value_10;
    if (extra > value_1C) exe::setarrayvector(arg1, self, extra);
    exe::function_A6F2D0(0, arg2, self, arg1);
    s32 value_20 = local.field_20;
    if (extra < value_20) {
        s32 value = extra + 1;
        local.field_14 = value;
        s32 value_18 = extra * 16;
        self->field_1C = extra;
        local.field_18 = value_18;
        local.field_24 = value_18;
        s32 value2 = value_20 - extra;
        for (;;) {
            auto* object = as<Object_37>(&self->field_C->items_0[local.field_24]);
            if (object->field_8 != 0) {
                auto* getnum = exe::luaH_getnum(self, value);
                if (getnum == pointer<Object_40>(game::exe::var::rdata::rdata_D583A0)) {
                    local.field_0 = double(value);
                    local.field_8 = 3;
                    getnum = exe::newkey(arg1, self, &local);
                }
                getnum->field_0 = object->field_0;
                getnum->field_4 = object->field_4;
                getnum->field_8 = object->field_8;
                value_18 = local.field_18;
                value_20 = local.field_20;
            }
            local.field_24 += 16;
            ++value;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
        Object_36* toobig{};
        if (u32(local.field_14) > 0xFFFFFFFu) {
            toobig = exe::luaM_toobig(arg1);
        }
        else {
            toobig = exe::luaM_realloc(arg1, value_20 * 16, value_18);
        }
        self->field_C.address = addressOf(toobig);
    }
    const s32 value4 = 1u << s32(local.field_10 & 0x1Fu);
    s32 value5 = value4 - 1;
    if (value5 >= 0) {
        Object_39* object2 = pointer<Object_39>(value5 * 32 + s32(local.field_1C) + 16);
        s32 value6{};
        double value_0{};
        Object_40* get{};
        s32 value_8{};
        do {
            if (at<s32>(object2, -8) != 0) {
                do {
                    get = exe::luaH_get(self, object2);
                    self->field_6 = 0;
                    if (get == pointer<Object_40>(game::exe::var::rdata::rdata_D583A0)) {
                        value_8 = object2->field_8;
                        if (value_8 == 0) {
                            value6 = kText_table_index_is_nil;
                        }
                        else {
                            if (value_8 != 3) {
                                get = exe::newkey(arg1, self, object2);
                                break;
                            }
                            value_0 = object2->field_0;
                            if (value_0 == value_0) {
                                get = exe::newkey(arg1, self, object2);
                                break;
                            }
                            value6 = kText_table_index_is_NaN;
                        }
                        exe::function_A6B6D0(arg1, value6);
                        get = exe::newkey(arg1, self, object2);
                    }
                } while (false);
                get->field_0 = at<s32>(object2, -16);
                get->field_4 = at<s32>(object2, -12);
                get->field_8 = at<s32>(object2, -8);
            }
            --value5;
            object2 = advance(object2, -32);
        } while (value5 >= 0);
    }
    if (local.field_1C != game::exe::var::rdata::rdata_D586A8) exe::luaM_realloc(arg1, value4 * 32, 0);
}

// A6F970
// to be polished: plain form, because: plain form asked for
void enter_A6F970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    word4 = ebp;
    ebp = (entry - 4);
    word84 = ebx;
    ebx = eax;
    eax = 0;
    word88 = esi;
    word80 = eax;
    word7C = eax;
    word78 = eax;
    word74 = eax;
    word70 = eax;
    word6C = eax;
    word68 = eax;
    word64 = eax;
    word60 = eax;
    word5C = eax;
    word58 = eax;
    word54 = eax;
    word50 = eax;
    word4C = eax;
    word48 = eax;
    word44 = eax;
    word40 = eax;
    word3C = eax;
    word38 = eax;
    word34 = eax;
    word30 = eax;
    word2C = eax;
    word28 = eax;
    word24 = eax;
    word20 = eax;
    word1C = eax;
    word18 = eax;
    eax = entry - 0x80;
    word8C = eax;
    word90 = ebx;
    enter(c, entry - 0x90, game::exe::fn::other::numusearray, game::exe::fn::other::rehash + 0x67);  // numusearray
    ecx = entry - 8;
    word8C = ecx;
    edx = entry - 0x80;
    word90 = edx;
    word8 = eax;
    esi = eax;
    enter(c, entry - 0x90, game::exe::fn::other::numusehash, game::exe::fn::other::rehash + 0x79);  // numusehash
    esi += eax;
    if (memory<u32>(edi + 8) != 3) goto atA6FA32;
    fpu.push(memory<double>(edi));
    memory<double>(entry - 0x14) = fpu.pop();
    fpu.push(memory<double>(entry - 0x14));
    wordC = fpu.whole(fpu.pop());
    fpu.push(memory<double>(entry - 0x14));
    fpu.push(part<s32>(wordC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto atA6FA32;
    eax = wordC;
    if (s32(eax) <= 0) goto atA6FA32;
    if (s32(eax) > 67108864) goto atA6FA32;
    ecx = eax - 1;
    enter(c, entry - 0x88, game::exe::fn::script::fn_A6BAA0, game::exe::fn::other::rehash + 0xB2);
    memory<u32>(entry + eax * 4 - 0x7C) += 1;
    eax = entry + eax * 4 - 0x7C;
    eax = 1;
    goto atA6FA34;
atA6FA32:
    eax = 0;
atA6FA34:
    word8 += eax;
    eax = entry - 8;
    word8C = eax;
    ecx = entry - 0x80;
    word90 = ecx;
    enter(c, entry - 0x90, game::exe::fn::other::computesizes, game::exe::fn::other::rehash + 0xD4);  // computesizes
    edx = arg1;
    esi -= eax;
    eax = word8;
    esi += 1;
    word8C = esi;
    word90 = edx;
    ecx = ebx;
    enter(c, entry - 0x90, game::exe::fn::other::resize, game::exe::fn::other::rehash + 0xE8);  // resize
    esi = word88;
    ebx = word84;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6FA60
// to polish: block left with break
Object_40* newkey(s32 value, Object_35* object, Object_39* object2) {
    Object_40* child_14{};
    do {
        auto* mainposition = exe::mainposition(object2, object);
        if (mainposition->field_8 != 0 || mainposition == pointer<Object_40>(game::exe::var::rdata::rdata_D586A8)) {
            if (object->field_14.address <= object->field_10) {
                object->field_14.address = addressOf(advance(object->field_14.get(), -32));
            }
            else {
                bool leave = false;
                do {
                    object->field_14.address = addressOf(advance(object->field_14.get(), -32));
                    child_14 = object->field_14.get();
                    if (child_14->field_10.field_8 == 0) {
                        leave = true;
                        break;
                    }
                } while (addressOf(child_14) > object->field_10);
                if (!leave) {
                    object->field_14.address = addressOf(advance(object->field_14.get(), -32));
                }
                else if (child_14) {
                    auto* mainposition2 = exe::mainposition(&mainposition->field_10, object);
                    if (mainposition2 == mainposition) {
                        child_14->field_10.field_C.address = mainposition->field_10.field_C.address;
                        mainposition->field_10.field_C.address = addressOf(child_14);
                        break;
                    }
                    while (mainposition2->field_10.field_C.get() != mainposition) mainposition2 = mainposition2->field_10.field_C.get();
                    mainposition2->field_10.field_C.address = addressOf(child_14);
                    std::memcpy(child_14, mainposition, 32u);
                    mainposition->field_10.field_C.address = 0;
                    mainposition->field_8 = 0;
                    child_14 = mainposition;
                    break;
                }
            }
            exe::rehash(object, object2, value);
            return exe::luaH_set(value, object, object2);
        }
        child_14 = mainposition;
    } while (false);
    part<s32>(child_14->field_10.field_0, 0) = part<s32>(object2->field_0, 0);
    part<s32>(child_14->field_10.field_0, 4) = part<s32>(object2->field_0, 4);
    child_14->field_10.field_8 = object2->field_8;
    if (object2->field_8 >= 4 && pointer<u8>(part<s32>(object2->field_0, 0))[5] & 3 && object->field_5 & 4) {
        exe::luaC_barrierback(value, object);
    }
    return child_14;
}

// ---- functions whose arguments come in registers
void enter_A6AA60(Cpu& c) { enterPrivate(c, 0, [&] { return currentline(incoming<Object_2*>(c.edx), incoming<Object_6*>(c.eax)); }); }
void enter_A6AE80(Cpu& c) { enterPrivate(c, 0, [&] { return checkArgMode(incoming<s32>(c.ecx), incoming<Object_18*>(c.edx), incoming<s32>(c.eax)); }); }
void enter_A6B330(Cpu& c) { enterPrivate(c, 0, [&] { return kname(incoming<Object_18*>(c.ecx), incoming<u32>(c.eax)); }); }
void enter_A6B360(Cpu& c) { enterPrivate(c, 3, [&] { return getobjname(incoming<s32>(c.eax), incomingArgument<Object_25*>(c, 0), incomingArgument<Object_26*>(c, 1), incomingArgument<s32*>(c, 2)); }); }
void enter_A6B5D0(Cpu& c) { enterPrivate(c, 1, [&] { return addinfo(incoming<Object_2*>(c.edi), incomingArgument<u32>(c, 0)); }); }
void enter_A6BBD0(Cpu& c) { enterPrivate(c, 0, [&] { return pushstr(incoming<Object_1*>(c.edx), incoming<Object_2*>(c.esi)); }); }
void enter_A6F270(Cpu& c) { enterPrivate(c, 0, [&] { return setarrayvector(incoming<s32>(c.ecx), incoming<Object_35*>(c.esi), incoming<s32>(c.edi)); }); }
void enter_A6F2D0(Cpu& c) { enterPrivate(c, 1, [&] { return function_A6F2D0(incoming<s32>(c.eax), incoming<Object_35*>(c.edi), incomingArgument<s32>(c, 0)); }); }
void enter_A6F780(Cpu& c) { enterPrivate(c, 2, [&] { return resize(incoming<Object_35*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::currentline), "lanec_script", "currentline", enter_A6AA60},
    {EXE_ROW(fn::script::luaG_checkopenop), "lanec_script", "luaG_checkopenop", GAME_MEMBER(luaG_checkopenop)},
    {s32(game::exe::fn::other::checkArgMode), "lanec_script", "checkArgMode", enter_A6AE80},
    {EXE_ROW(fn::other::symbexec), "lanec_script", "symbexec", GAME_STDCALL(symbexec)},
    {s32(game::exe::fn::other::kname), "lanec_script", "kname", enter_A6B330},
    {s32(game::exe::fn::other::getobjname), "lanec_script", "getobjname", enter_A6B360},
    {s32(game::exe::fn::other::addinfo), "lanec_script", "addinfo", enter_A6B5D0},
    {EXE_ROW(fn::script::luaG_errormsg), "lanec_script", "luaG_errormsg", GAME_MEMBER(luaG_errormsg)},
    {s32(game::exe::fn::script::fn_A6B900), "lanec_script", "sub_A6B900", enter_A6B900},
    {EXE_ROW(fn::script::fn_A6B990), "lanec_script", "function_A6B990", GAME_REGISTERS(function_A6B990)},
    {EXE_ROW(fn::script::fn_A6BAA0), "lanec_script", "function_A6BAA0", GAME_MEMBER(function_A6BAA0)},
    {s32(game::exe::fn::other::pushstr), "lanec_script", "pushstr", enter_A6BBD0},
    {EXE_ROW(fn::script::luaO_pushvfstring), "lanec_script", "luaO_pushvfstring", GAME_REGISTERS(luaO_pushvfstring)},
    {EXE_ROW(fn::script::luaO_chunkid), "lanec_script", "luaO_chunkid", GAME_REGISTERS(luaO_chunkid)},
    {EXE_ROW(fn::script::luaV_concat), "lanec_script", "luaV_concat", GAME_REGISTERS(luaV_concat)},
    {EXE_ROW(fn::other::computesizes), "lanec_script", "computesizes", GAME_STDCALL(computesizes)},
    {EXE_ROW(fn::other::numusearray), "lanec_script", "numusearray", GAME_STDCALL(numusearray)},
    {s32(game::exe::fn::other::setarrayvector), "lanec_script", "setarrayvector", enter_A6F270},
    {s32(game::exe::fn::script::fn_A6F2D0), "lanec_script", "function_A6F2D0", enter_A6F2D0},
    {EXE_ROW(fn::script::fn_A6F380), "lanec_script", "function_A6F380", GAME_REGISTERS(function_A6F380)},
    {EXE_ROW(fn::script::luaH_set), "lanec_script", "luaH_set", GAME_REGISTERS(luaH_set)},
    {s32(game::exe::fn::other::resize), "lanec_script", "resize", enter_A6F780},
    {s32(game::exe::fn::other::rehash), "lanec_script", "rehash", enter_A6F970},
    {EXE_ROW(fn::other::newkey), "lanec_script", "newkey", GAME_REGISTERS(newkey)},
};
extern "C" const x32::Fn k3a_00A6AE50 = GAME_MEMBER(luaG_checkopenop); extern "C" void k3_00A6AE50(x32::Cpu& c) { k3a_00A6AE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6AED0 = GAME_STDCALL(symbexec); extern "C" void k3_00A6AED0(x32::Cpu& c) { k3a_00A6AED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6B990 = GAME_REGISTERS(function_A6B990); extern "C" void k3_00A6B990(x32::Cpu& c) { k3a_00A6B990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6BAA0 = GAME_MEMBER(function_A6BAA0); extern "C" void k3_00A6BAA0(x32::Cpu& c) { k3a_00A6BAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6BC20 = GAME_REGISTERS(luaO_pushvfstring); extern "C" void k3_00A6BC20(x32::Cpu& c) { k3a_00A6BC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6BF80 = GAME_REGISTERS(luaO_chunkid); extern "C" void k3_00A6BF80(x32::Cpu& c) { k3a_00A6BF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6F380 = GAME_REGISTERS(function_A6F380); extern "C" void k3_00A6F380(x32::Cpu& c) { k3a_00A6F380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6F5D0 = GAME_REGISTERS(luaH_set); extern "C" void k3_00A6F5D0(x32::Cpu& c) { k3a_00A6F5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6FA60 = GAME_REGISTERS(newkey); extern "C" void k3_00A6FA60(x32::Cpu& c) { k3a_00A6FA60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A6B900 = &::game::xscripta6aa60::enter_A6B900; extern "C" void k3_00A6B900(x32::Cpu& c) { k3a_00A6B900(c); }   // K3 direct target (batch 6: adapter of this module)
