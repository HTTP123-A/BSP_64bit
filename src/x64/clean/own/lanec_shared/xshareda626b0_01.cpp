// xshareda626b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda626b0_calls.h"
#include "../auto/plain_support.h"

namespace game::xshareda626b0 {
namespace {
// A626B0
// to polish: 4 places without a name
Object_1* end_capture(Object_1* object, Object_2* object2, Object_4* object3) {
    auto* child_C = object2->field_C.get();
    s32 result = addressOf(advance(child_C, -1));
    bool leave = false;
    if (s32(addressOf(advance(child_C, -1))) >= 0) {
        auto* object4 = &object2->items_14[result];
        do {
            if (object4->field_0 == -1) {
                leave = true;
                break;
            }
            --result;
            --object4;
        } while (result >= 0);
    }
    if (!leave) result = exe::function_A698B0(object2->field_8, kText_invalid_pattern_capture);
    object2->items_14[result].field_0 = s32(addressOf(object)) - at<s32>(object2, result * 8 + 16);
    auto* match = exe::match(object2, object, object3);
    if (!match) object2->items_14[result].field_0 = -1;
    return match;
}

// A62710
// to polish: 8 places without a name, block left with break
Object_1* match_capture(Object_2* self, s32 extra, Object_1* object) {
    s32 result = extra - 49;
    if (result < 0 || result >= s32(self->field_C.address) || self->items_14[result].field_0 == -1) {
        result = exe::function_A698B0(self->field_8, kText_invalid_capture_index);
    }
    const s32 value_0 = self->items_14[result].field_0;
    if (u32(s32(self->field_4.address - addressOf(object))) >= u32(value_0)) {
        s32 value{};
        s32 value2{};
        s32 value3{};
        Object_1* object2{};
        bool leave{};
        bool leave2{};
        Object_5* object3{};
        do {
            object3 = pointer<Object_5>(at<s32>(self, result * 8 + 16));
            leave2 = false;
            leave = false;
            s32 value_02{};
            s32 value_03{};
            if (u32(value_0) < 4u) {
                value2 = value_0;
                object2 = object;
                if (value2 == 0) {
                    value = 0;
                    leave2 = true;
                    leave = true;
                    break;
                }
            }
            else {
                object2 = object;
                value2 = value_0;
                bool leave3 = false;
                do {
                    if (at<s32>(object3, 0) != at<s32>(object2, 0)) {
                        leave3 = true;
                        break;
                    }
                    value2 -= 4;
                    object2 = advance(object2, 4);
                    object3 = advance(object3, 4);
                } while (u32(value2) >= 4u);
                if (leave3) {
                    value_03 = object3->field_0;
                    value_02 = object2->field_0;
                    value3 = value_03 - value_02;
                    if (value_03 == value_02) break;
                    leave = true;
                    break;
                }
                if (value2 == 0) {
                    value = 0;
                    leave2 = true;
                    leave = true;
                    break;
                }
            }
            value_03 = object3->field_0;
            value_02 = object2->field_0;
            value3 = value_03 - value_02;
            if (value_03 != value_02) leave = true;
        } while (false);
        if (!leave) {
            const s32 value4 = value2 - 1;
            auto* object4 = advance(object2, 1);
            auto* object5 = as<Object_6>(object3->items_1);
            if (value4 == 0) {
                value = 0;
                leave2 = true;
            }
            else {
                const s32 value_04 = object5->field_0;
                const s32 value_05 = object4->field_0;
                value3 = value_04 - value_05;
                if (value_04 == value_05) {
                    const s32 value5 = value4 - 1;
                    auto* object6 = advance(object4, 1);
                    auto* object7 = &object5->field_1;
                    if (value5 == 0) {
                        value = 0;
                        leave2 = true;
                    }
                    else {
                        const s32 value_06 = object7->field_0;
                        const s32 value_07 = object6->field_0;
                        value3 = value_06 - value_07;
                        if (value_06 == value_07) {
                            auto* object8 = advance(object6, 1);
                            auto* p = &object7->field_1;
                            if (value5 == 1) {
                                value = 0;
                                leave2 = true;
                            }
                            else {
                                const s32 p2 = *p;
                                const s32 value_08 = object8->field_0;
                                value3 = p2 - value_08;
                                if (p2 == value_08) {
                                    value = 0;
                                    leave2 = true;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (!leave2) value = value3 > 0 ? 1 : -1;
        if (value == 0) return advance(object, value_0);
    }
    return nullptr;
}

// A627F0
// to polish: 25 places without a name, block left with break
Object_1* match(Object_2* self, Object_1* matchbalance, Object_4* classend) {
    auto* object = matchbalance;
    s32 value{};
    s32 value_0{};
    s32 value2{};
    Object_1* match{};
    s32 value3{};
    Object_4* object2{};
    s32 class_{};
    Object_8* object3{};
    Object_4* object4{};
    s32 value4{};
    Object_4* classend2{};
    for (;;) {
        const s32 value5 = s8(at<u8>(classend, 0));
        bool leave = false;
        switch (value5) {
        case 0: {
            return matchbalance;
        }
        case 36: {
            if (at<u8>(classend, 1) == 0) return pointer<Object_1>(((matchbalance != self->field_4.get()) - 1) & addressOf(matchbalance));
            break;
        }
        case 37: {
            value3 = at<u8>(classend, 1);
            if (u8(value3) == 98) {
                matchbalance = exe::matchbalance(matchbalance, advance(classend, 2), self);
                if (!matchbalance) {
                    leave = true;
                    break;
                }
                classend = advance(classend, 4);
                object = matchbalance;
                continue;
            }
            if (u8(value3) == 102) {
                object2 = advance(classend, 2);
                if (at<u8>(object2, 0) != 91) exe::function_A698B0(self->field_8, kText_missing_after_f_in_pattern);
                classend = exe::classend(object2, self);
                value = matchbalance != self->field_0.get() ? at<u8>(matchbalance, -1) : 0;
                object3 = as<Object_8>(advance(classend, -1));
                if (exe::matchbracketclass(object2, u8(value), object3) == 0 && exe::matchbracketclass(object2, matchbalance->field_0, object3) != 0) {
                    continue;
                }
                leave = true;
                break;
            }
            if (exe::function_BFD8A1(u8(value3)) != 0) {
                matchbalance = exe::match_capture(self, at<u8>(classend, 1), matchbalance);
                if (!matchbalance) {
                    leave = true;
                    break;
                }
                classend = advance(classend, 2);
                object = matchbalance;
                continue;
            }
            break;
        }
        case 40: {
            object4 = advance(classend, 1);
            if (at<u8>(classend, 1) != 41) return exe::start_capture(matchbalance, self, object4, -1);
            return exe::start_capture(matchbalance, self, advance(classend, 2), -2);
        }
        case 41: {
            return exe::end_capture(matchbalance, self, advance(classend, 1));
        }
        }
        if (leave) break;
        do {
            classend2 = exe::classend(classend, self);
            if (matchbalance < self->field_4.get()) {
                value4 = at<u8>(classend, 0);
                value_0 = matchbalance->field_0;
                if (u8(value4) == 37) {
                    class_ = exe::match_class(value_0, at<u8>(classend, 1));
                }
                else {
                    if (u8(value4) == 46) {
                        value2 = 1;
                        break;
                    }
                    if (u8(value4) == 91) {
                        class_ = exe::matchbracketclass(classend, value_0, advance(classend2, -1));
                    }
                    else {
                        class_ = u8(value4) == value_0;
                    }
                }
                if (class_ != 0) {
                    value2 = 1;
                    break;
                }
            }
            value2 = 0;
        } while (false);
        const s32 value6 = s8(at<u8>(classend2, 0)) - 42;
        bool leave2 = false;
        switch (value6) {
        case 0: {
            return exe::max_expand(self, matchbalance, classend, classend2);
        }
        case 1: {
            if (value2 != 0) return exe::max_expand(self, advance(matchbalance, 1), classend, classend2);
            leave2 = true;
            break;
        }
        case 3: {
            return exe::min_expand(object, classend, self, classend2);
        }
        case 21: {
            if (value2 != 0) {
                match = exe::match(self, advance(matchbalance, 1), advance(classend2, 1));
                if (match) return match;
            }
            classend = advance(classend2, 1);
            break;
        }
        default: {
            if (value2 == 0) {
                leave2 = true;
                break;
            }
            matchbalance = advance(matchbalance, 1);
            classend = classend2;
            object = matchbalance;
            break;
        }
        }
        if (leave2) break;
    }
    return nullptr;
}

// A62AE0
// to polish: 18 places without a name, block left with break
Object_9* lmemfind(Object_9* object, u32 arg2, Object_4* object2, u32 arg4) {
    if (arg4 == 0u) return object;
    if (arg4 <= arg2) {
        const u32 value = arg4 - 1;
        s32 value2 = arg2 - value;
        if (arg2 != value) {
            bool leave{};
            s32 value3{};
            bool leave2{};
            Object_9* object4{};
            s32 value_0{};
            Object_9* object5{};
            u32 value4{};
            s32 value5{};
            s32 value6{};
            Object_4* object3{};
            bool leave3{};
            for (;;) {
                const s32 memchr = exe::memchr(object, s8(at<u8>(object2, 0)), value2);
                if (memchr == 0) break;
                do {
                    object5 = pointer<Object_9>(memchr + 1);
                    object3 = advance(object2, 1);
                    leave3 = false;
                    leave = false;
                    if (value < 4u) {
                        value4 = value;
                        object4 = object5;
                        if (value4 == 0u) {
                            value6 = 0;
                            leave3 = true;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        object4 = object5;
                        value4 = value;
                        leave2 = false;
                        do {
                            if (at<s32>(object4, 0) != at<s32>(object3, 0)) {
                                leave2 = true;
                                break;
                            }
                            value4 -= 4;
                            object3 = advance(object3, 4);
                            object4 = advance(object4, 4);
                        } while (value4 >= 4u);
                        if (leave2) {
                            value3 = at<u8>(object3, 0);
                            value_0 = object4->field_0;
                            value5 = value_0 - value3;
                            if (value_0 == value3) break;
                            leave = true;
                            break;
                        }
                        if (value4 == 0u) {
                            value6 = 0;
                            leave3 = true;
                            leave = true;
                            break;
                        }
                    }
                    value3 = at<u8>(object3, 0);
                    value_0 = object4->field_0;
                    value5 = value_0 - value3;
                    if (value_0 != value3) leave = true;
                } while (false);
                if (!leave) {
                    const s32 value7 = value4 - 1;
                    auto* object6 = advance(object3, 1);
                    auto* object7 = as<Object_10>(object4->items_1);
                    if (value7 == 0) {
                        value6 = 0;
                        leave3 = true;
                    }
                    else {
                        const s32 value8 = at<u8>(object6, 0);
                        const s32 value_02 = object7->field_0;
                        value5 = value_02 - value8;
                        if (value_02 == value8) {
                            const s32 value9 = value7 - 1;
                            auto* object8 = advance(object6, 1);
                            auto* object9 = &object7->field_1;
                            if (value9 == 0) {
                                value6 = 0;
                                leave3 = true;
                            }
                            else {
                                const s32 value10 = at<u8>(object8, 0);
                                const s32 value_03 = object9->field_0;
                                value5 = value_03 - value10;
                                if (value_03 == value10) {
                                    auto* object10 = advance(object8, 1);
                                    auto* p = &object9->field_1;
                                    if (value9 == 1) {
                                        value6 = 0;
                                        leave3 = true;
                                    }
                                    else {
                                        const s32 value11 = at<u8>(object10, 0);
                                        const s32 p2 = *p;
                                        value5 = p2 - value11;
                                        if (p2 == value11) {
                                            value6 = 0;
                                            leave3 = true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if (!leave3) value6 = value5 > 0 ? 1 : -1;
                if (value6 == 0) return advance(object5, -1);
                value2 = value2 + s32(addressOf(object) - addressOf(object5));
                if (value2 == 0) break;
                object = object5;
            }
        }
    }
    return nullptr;
}

// A62BE0
// to polish: 13 places without a name
void push_onecapture(s32 extra, s32 extra2, Object_12* object, s32 extra3) {
    if (extra3 >= object->field_C) {
        if (extra3 != 0) {
            exe::function_A698B0(object->field_8, kText_invalid_capture_index);
            return;
        }
        exe::function_A67A10(object->field_8, extra, extra2 - extra);
        return;
    }
    const s32 value = at<s32>(object, extra3 * 8 + 20);
    if (value == -1) {
        exe::function_A698B0(object->field_8, kText_unfinished_capture);
    }
    else if (value == -2) {
        auto* child_8 = object->field_8.get();
        const s32 value2 = at<s32>(object, extra3 * 8 + 16) - object->field_0 + 1;
        auto* child_82 = child_8->field_8.get();
        child_82->field_8 = 3;
        child_82->field_0 = double(value2);
        child_8->field_8.address = addressOf(advance(child_8->field_8.get(), 16));
        return;
    }
    exe::function_A67A10(object->field_8, at<s32>(object, extra3 * 8 + 16), value);
}

// A62C50
// to polish: 10 places without a name, block left with break
Object_1* push_captures(Object_2* object, Object_1* object2, Object_1* object3) {
    auto* child_C = object->field_C.get();
    if (!child_C && object2 != child_C) child_C = pointer<Object_1>(0x1);
    exe::function_A69950(object->field_8, kText_too_many_captures);
    s32 value{};
    s32 value_8{};
    s32 value_0{};
    for (s32 i = 0; i < s32(addressOf(child_C)); ++i) {
        do {
            if (i < s32(object->field_C.address)) {
                value_0 = object->items_14[i].field_0;
                if (value_0 == -1) {
                    exe::function_A698B0(object->field_8, kText_unfinished_capture);
                }
                else if (value_0 == -2) {
                    value = at<s32>(object, i * 8 + 16) - s32(object->field_0.address) + 1;
                    exe::function_A679F0(object->field_8, value);
                    break;
                }
                exe::function_A67A10(object->field_8, at<s32>(object, i * 8 + 16), value_0);
            }
            else {
                value_8 = object->field_8;
                if (i == 0) {
                    exe::function_A67A10(value_8, object2, s32(addressOf(object3) - addressOf(object2)));
                }
                else {
                    exe::function_A698B0(value_8, kText_invalid_capture_index);
                }
            }
        } while (false);
    }
    return child_C;
}

// A63010
// to polish: 6 places without a name
void add_s(Object_15* object, Object_12* object2, s32 arg2, s32 arg3) {
    u32 local{};
    auto* result = exe::function_A67810(object2->field_8, 3, &local);
    u32 value = 0u;
    while (value < local) {
        u32 value2{};
        if (at<u8>(result, s32(value)) == 37) {
            value2 = value + 1;
            const u32 result2 = exe::function_BFD8A1(result->items_1[s32(value)]);
            if (result2 == 0u) {
                if (addressOf(object->field_0.get()) >= addressOf(&object->field_20C)) exe::luaL_prepbuffer(object);
                object->field_0->field_0 = at<u8>(result, s32(value2));
                object->field_0.address = addressOf(advance(object->field_0.get(), 1));
            }
            else {
                const s32 value3 = (result2 & 0xFFFFFF00u) | at<u8>(result, s32(value2));
                if (u8(value3) == 48) {
                    exe::luaL_addlstring(object, arg2, arg3 - arg2);
                }
                else {
                    exe::push_onecapture(arg2, arg3, object2, s8(value3) - 49);
                    exe::luaL_addvalue(object);
                }
            }
        }
        else {
            if (addressOf(object->field_0.get()) >= addressOf(&object->field_20C)) exe::luaL_prepbuffer(object);
            object->field_0->field_0 = at<u8>(result, s32(value));
            object->field_0.address = addressOf(advance(object->field_0.get(), 1));
            value2 = value;
        }
        value = value2 + 1;
    }
}

// A630F0
// to be polished: plain form, because: argument nobody takes at A631C5
void enter_A630F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    esi = eax;
    ebx = memory<u32>(esi + 8);
    word10 = edi;
    edx = 3;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA675A0u, 0xA63107u);
    eax += 0xFFFFFFFDu;
    if (eax > 3) goto atA631E3;
    switch (eax) {
    case 0: case 1: goto atA6311A;
    case 2: goto atA63158;
    case 3: goto atA63132;
    default: x32::trap(c, 0xA63113u); return;
    }
atA6311A:
    eax = arg3;
    ecx = arg2;
    ebx = arg1;
    word14 = eax;
    word18 = ecx;
    word1C = esi;
    enter(c, entry - 0x1C, 0xA63010u, 0xA6312Bu);  // add_s
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
atA63132:
    edx = 3;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA67570u, 0xA6313Eu);
    edi = arg3;
    edx = arg2;
    word14 = edi;
    word18 = edx;
    enter(c, entry - 0x18, 0xA62C50u, 0xA6314Bu);  // push_captures
    word14 = 1;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x14, 0xA68090u, 0xA63156u);
    goto atA63172;
atA63158:
    eax = arg3;
    edx = arg2;
    edi = 0;
    enter(c, entry - 0x10, 0xA62BE0u, 0xA63165u);  // push_onecapture
    edx = edi + 3;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA67C20u, 0xA6316Fu);
    edi = arg3;
atA63172:
    edx |= 0xFFFFFFFFu;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA677E0u, 0xA6317Cu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = ebx;
    if (!zero) goto atA631A6;
    edx = eax - 2;
    enter(c, entry - 0x10, 0xA673E0u, 0xA6318Au);
    edx = arg2;
    edi -= edx;
    word14 = edi;
    ecx = ebx;
    enter(c, entry - 0x14, 0xA67A10u, 0xA63197u);
    ecx = arg1;
    enter(c, entry - 0x10, 0xA69D00u, 0xA6319Fu);  // luaL_addvalue
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
atA631A6:
    edx |= 0xFFFFFFFFu;
    enter(c, entry - 0x10, 0xA67630u, 0xA631AEu);
    if (eax != 0) goto atA631D4;
    edx |= 0xFFFFFFFFu;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA675A0u, 0xA631BCu);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA675C0u, 0xA631C5u);  // lua_typename
    word14 = eax;
    word18 = 0xD57590u;  // "invalid replacement value (a %s)"
    word1C = ebx;
    enter(c, entry - 0x1C, 0xA698B0u, 0xA631D1u);
atA631D4:
    ecx = arg1;
    enter(c, entry - 0x10, 0xA69D00u, 0xA631DCu);  // luaL_addvalue
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
atA631E3:
    word14 = 0xD57570u;  // "string/function/table expected"
    edx = 3;
    ecx = ebx;
    enter(c, entry - 0x14, 0xA6A290u, 0xA631F4u);
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
}

// A63380
// to polish: 4 places without a name
void addquoted(s32 value, s32 extra, Ref<Object_18>* to) {
    s32 local{};
    auto* result = as<Object_19>(exe::function_A6A4E0(value, extra, &local));
    const u32 value2 = addressOf(to + 131);
    if ((*to).address >= value2) exe::luaL_prepbuffer(to);
    (*to)->field_0 = 34;
    (*to).address = addressOf(advance((*to).get(), 1));
    while (local != 0) {
        --local;
        const s32 value3 = s8(result->field_0);
        bool leave = false;
        switch (value3) {
        case 0: {
            exe::luaL_addlstring(to, kText__000, 4);
            leave = true;
            break;
        }
        case 10: case 34: case 92: {
            if ((*to).address >= value2) exe::luaL_prepbuffer(to);
            (*to)->field_0 = 92;
            (*to).address = addressOf(advance((*to).get(), 1));
            if ((*to).address >= value2) exe::luaL_prepbuffer(to);
            break;
        }
        case 13: {
            exe::luaL_addlstring(to, kText_r, 2);
            leave = true;
            break;
        }
        default: {
            if ((*to).address >= value2) exe::luaL_prepbuffer(to);
            break;
        }
        }
        if (!leave) {
            (*to)->field_0 = result->field_0;
            (*to).address = addressOf(advance((*to).get(), 1));
        }
        result = advance(result, 1);
    }
    --local;
    if ((*to).address >= value2) exe::luaL_prepbuffer(to);
    (*to)->field_0 = 34;
    (*to).address = addressOf(advance((*to).get(), 1));
}

// A634C0
Object_20* function_A634C0(s32 extra, Object_20* object, Object_21* object2) {
    Object_20* object3{};
    if (exe::strchr(kText__0, s8(object->field_0)) == 0) {
        object3 = object;
    }
    else {
        auto* object4 = object;
        for (;;) {
            object3 = as<Object_20>(&object4->field_1);
            if (exe::strchr(kText__0, s8(object4->field_1)) == 0) break;
            object4 = object3;
        }
    }
    if (u32(s32(addressOf(object3) - addressOf(object))) >= 6u) exe::function_A698B0(extra, kText_invalid_format_repeated_flags);
    if (exe::function_BFD8A1(object3->field_0) != 0) object3 = advance(object3, 1);
    if (exe::function_BFD8A1(object3->field_0) != 0) object3 = advance(object3, 1);
    Object_20* object5{};
    if (object3->field_0 == 46) {
        object5 = as<Object_20>(&object3->field_1);
        if (exe::function_BFD8A1(object3->field_1) != 0) object5 = advance(object5, 1);
        if (exe::function_BFD8A1(object5->field_0) != 0) object5 = advance(object5, 1);
    }
    else {
        object5 = object3;
    }
    if (exe::function_BFD8A1(object5->field_0) != 0) exe::function_A698B0(extra, kText_invalid_format_width_or_precision_too_lo);
    const s32 value = s32(addressOf(object5) - addressOf(object));
    object2->field_0 = 37;
    auto* object6 = &object2->field_1;
    exe::strncpy(object6, object, value + 1);
    object6->items_1[value] = 0;
    return object5;
}

// A638A0
void createmetatable(Object_23* object) {
    exe::function_A67D10(object, 0, 1);
    exe::function_A67A10(object, 0xce3a0c, 0);
    exe::function_A67570(object, -2);
    exe::function_A673E0(object, -2, exe::function_A67F70(object, -2));
    exe::function_A67570(object, -2);
    exe::function_A67E40(object, -2, kText_index);
    object->field_8 -= 16;
}

// A63910
s32 function_A63910(Object_23* self) {
    exe::function_A6AA00(self, kText_string, 0xd57398);
    exe::function_A67C40(self, -1, kText_gmatch);
    exe::function_A67E40(self, -2, kText_gfind);
    exe::createmetatable(self);
    return 1;
}

// A639B0
s32 os_pushresult(s32 extra, s32 arg1, u32) {
    auto* unmatched = exe::unmatched();
    const s32 unmatched2 = *unmatched;
    if (arg1 != 0) {
        exe::function_A67BC0(extra, 1);
        return 1;
    }
    exe::function_A679C0(extra);
    exe::function_BFFA8A(unmatched2);
    exe::function_A67AF0(extra, kText_s_s);
    exe::function_A679F0(extra, unmatched2);
    return 3;
}

// A63A40
s32 function_A63A40(s32 value) {
    const s32 result = addressOf(exe::function_A6A4E0(value, 1, 0));
    return exe::os_pushresult(value, (exe::function_BFFD99(result) != 0 ? -1 : 0) + 1, result);
}

// A63A70
s32 function_A63A70(s32 value) {
    const s32 result = addressOf(exe::function_A6A4E0(value, 1, 0));
    return exe::os_pushresult(value, (exe::function_BFFDC8(result, exe::function_A6A4E0(value, 2, 0)) != 0 ? -1 : 0) + 1, result);
}

// A63AB0
s32 function_A63AB0(s32 value) {
    u32 local[4]{};
    if (exe::function_C000D5(local) == 0) return exe::function_A698B0(value, kText_unable_to_generate_a_unique_filename);
    exe::function_A67A50(value, local);
    return 1;
}

// A63AF0
s32 function_A63AF0(s32 value) {
    exe::function_A67A50(value, exe::function_C004F8(exe::function_A6A4E0(value, 1, 0)));
    return 1;
}

// A63C30
// to be polished: plain form, because: repe cmpsb
void enter_A63C30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120);
    u32 &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    word4 = ebp;
    ebp = (entry - 4);
    word118 = ebx;
    word11C = esi;
    word120 = 0;
    word124 = 0xD577F4u;
    edx = 1;
    ebx = ecx;
    enter(c, entry - 0x124, 0xA6A540u, 0xA63C4Eu);
    esi = eax;
    edx = 2;
    ecx = ebx;
    wordC = esi;
    enter(c, entry - 0x11C, 0xA675A0u, 0xA63C5Fu);
    if (s32(eax) > 0) goto atA63C6F;
    word120 = 0;
    enter(c, entry - 0x120, 0xBF9886u, 0xA63C6Au);  // __time64
    goto atA63C80;
atA63C6F:
    edx = 2;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA6A5A0u, 0xA63C7Bu);  // luaL_checknumber
    { const u64 whole = u64(x32::ftol2(fpu.pop())); eax = u32(whole); edx = u32(whole >> 32); }  // to a whole number
atA63C80:
    word10 = edx;
    word14 = eax;
    if (memory<u8>(esi) != 0x21u) goto atA63CA2;
    eax = entry - 0x14;
    word120 = eax;
    enter(c, entry - 0x120, 0xBFF48Du, 0xA63C94u);
    esi += 1;
    word8 = eax;
    wordC = esi;
    goto atA63CB1;
atA63CA2:
    ecx = entry - 0x14;
    word120 = ecx;
    enter(c, entry - 0x120, 0xBFF776u, 0xA63CABu);
    word8 = eax;
atA63CB1:
    if (eax != 0) goto atA63CC7;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679C0u, 0xA63CBCu);
    esi = word11C;
    eax = 1;
    ebx = word118;
    ebp = word4;
    c.esp = entry + 4; return;
atA63CC7:
    word120 = edi;
    edi = 0xD577F0u;
    ecx = 3;
    edx = 0;
    { u8 left = 0, right = 0; while (ecx) { --ecx; left = memory<u8>(esi); right = memory<u8>(edi); esi += 1; edi += 1; if (left != right) break; } zero = left == right; }
    edi = word120;
    if (!zero) goto atA63DF9;
    word120 = 9;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67D10u, 0xA63CE6u);
    esi = word8;
    edx = memory<u32>(esi);
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63CF2u);
    word120 = 0xD15F40u;  // "sec"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D03u);
    edx = memory<u32>(esi + 4);
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63D0Du);
    word120 = 0xD15F48u;  // "min"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D1Eu);
    edx = memory<u32>(esi + 8);
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63D28u);
    word120 = 0xD577E8u;  // "hour"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D39u);
    edx = memory<u32>(esi + 0xC);
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63D43u);
    word120 = 0xD577E4u;  // "day"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D54u);
    edx = memory<u32>(esi + 0x10);
    edx += 1;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63D61u);
    word120 = 0xD577DCu;  // "month"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D72u);
    edx = memory<u32>(esi + 0x14);
    edx += 0x76Cu;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63D82u);
    word120 = 0xD577D4u;  // "year"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63D93u);
    edx = memory<u32>(esi + 0x18);
    edx += 1;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63DA0u);
    word120 = 0xD577CCu;  // "wday"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63DB1u);
    edx = memory<u32>(esi + 0x1C);
    edx += 1;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA679F0u, 0xA63DBEu);
    word120 = 0xD577C4u;  // "yday"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63DCFu);
    edx = memory<u32>(esi + 0x20);
    if (s32(edx) < 0) goto atA63E23;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA67BC0u, 0xA63DDDu);
    word120 = 0xD577BCu;  // "isdst"
    edx = 0xFFFFFFFEu;
    ecx = ebx;
    enter(c, entry - 0x120, 0xA67E40u, 0xA63DEEu);
    esi = word11C;
    eax = 1;
    ebx = word118;
    ebp = word4;
    c.esp = entry + 4; return;
atA63DF9:
    word120 = eax;
    eax = wordC;
    word124 = eax;
    ecx = entry - 0x114;
    word128 = 0x100u;
    word12C = ecx;
    enter(c, entry - 0x12C, 0xC01784u, 0xA63E0Fu);
    if (eax == 0) goto atA63E2E;
    edx = entry - 0x114;
    ecx = ebx;
    enter(c, entry - 0x11C, 0xA67A50u, 0xA63E23u);
atA63E23:
    esi = word11C;
    eax = 1;
    ebx = word118;
    ebp = word4;
    c.esp = entry + 4; return;
atA63E2E:
    word120 = 0xD577A4u;  // "'date' format too long"
    word124 = ebx;
    enter(c, entry - 0x124, 0xA698B0u, 0xA63E39u);
    esi = word11C;
    ebx = word118;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A63E50
// to be polished: plain form, because: argument nobody takes at A63F81
void enter_A63E50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    word4 = ebp;
    ebp = (entry - 4);
    word34 = esi;
    edx = 1;
    esi = ecx;
    enter(c, entry - 0x34, 0xA675A0u, 0xA63E63u);
    if (s32(eax) > 0) goto atA63E76;
    word38 = 0;
    enter(c, entry - 0x38, 0xBF9886u, 0xA63E6Eu);  // __time64
    goto atA64087;
atA63E76:
    word38 = edi;
    word3C = 5;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x3C, 0xA6A450u, 0xA63E85u);
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63E91u);
    word3C = 0xD15F40u;  // "sec"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63EA0u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA63EAAu);
    if (eax == 0) goto atA63EBC;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA63EB8u);
    edi = eax;
    goto atA63EBE;
atA63EBC:
    edi = 0;
atA63EBE:
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63ECAu);
    word3C = 0xD15F48u;  // "min"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word30 = edi;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63EDCu);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA63EE6u);
    if (eax == 0) goto atA63EF8;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA63EF4u);
    edi = eax;
    goto atA63EFA;
atA63EF8:
    edi = 0;
atA63EFA:
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63F06u);
    word3C = 0xD577E8u;  // "hour"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word2C = edi;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63F18u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA63F22u);
    if (eax == 0) goto atA63F34;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA63F30u);
    edi = eax;
    goto atA63F39;
atA63F34:
    edi = 0xCu;
atA63F39:
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63F45u);
    word3C = 0xD577E4u;  // "day"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word28 = edi;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63F57u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA63F61u);
    if (eax == 0) goto atA63F81;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA63F6Fu);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63F7Du);
    eax = edi;
    goto atA63F94;
atA63F81:
    word3C = 0xD577E4u;  // "day"
    word40 = 0xD57780u;  // "field '%s' missing in date table"
    word44 = esi;
    enter(c, entry - 0x44, 0xA698B0u, 0xA63F91u);
atA63F94:
    word3C = 0xD577DCu;  // "month"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word24 = eax;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63FA6u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA63FB0u);
    if (eax == 0) goto atA63FD0;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA63FBEu);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x38, 0xA673E0u, 0xA63FCCu);
    eax = edi;
    goto atA63FE3;
atA63FD0:
    word3C = 0xD577DCu;  // "month"
    word40 = 0xD57780u;  // "field '%s' missing in date table"
    word44 = esi;
    enter(c, entry - 0x44, 0xA698B0u, 0xA63FE0u);
atA63FE3:
    eax += 0xFFFFFFFFu;
    word3C = 0xD577D4u;  // "year"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word20 = eax;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA63FF8u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA67600u, 0xA64002u);
    if (eax == 0) goto atA64022;
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677A0u, 0xA64010u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x38, 0xA673E0u, 0xA6401Eu);
    eax = edi;
    goto atA64035;
atA64022:
    word3C = 0xD577D4u;  // "year"
    word40 = 0xD57780u;  // "field '%s' missing in date table"
    word44 = esi;
    enter(c, entry - 0x44, 0xA698B0u, 0xA64032u);
atA64035:
    eax += 0xFFFFF894u;
    word3C = 0xD577BCu;  // "isdst"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    word1C = eax;
    enter(c, entry - 0x3C, 0xA67C40u, 0xA6404Cu);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA675A0u, 0xA64056u);
    if (eax != 0) goto atA6405F;
    edi |= 0xFFFFFFFFu;
    goto atA6406B;
atA6405F:
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA677E0u, 0xA64069u);
    edi = eax;
atA6406B:
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 0x38, 0xA673E0u, 0xA64077u);
    eax = entry - 0x30;
    word3C = eax;
    word10 = edi;
    enter(c, entry - 0x3C, 0xBFFA4Du, 0xA64083u);
    edi = word38;
atA64087:
    wordC = eax;
    eax &= edx;
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    word8 = edx;
    ecx = esi;
    if (!zero) goto atA640A5;
    enter(c, entry - 0x34, 0xA679C0u, 0xA6409Bu);
    eax = 1;
    esi = word34;
    ebp = word4;
    c.esp = entry + 4; return;
atA640A5:
    fpu.push(double(memory<int64_t>(entry - 0xC)));
    memory<double>(entry - 0x3C) = fpu.pop();
    enter(c, entry - 0x3C, 0xA679D0u, 0xA640B3u);
    eax = 1;
    esi = word34;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A640C0
s32 function_A640C0(s32 value) {
    const float optnumber = exe::luaL_optnumber(value, 2, lowWord(0.0f), highWord(0.0f));
    const float result = exe::function_BFF210(s32(exe::luaL_checknumber(value, 1)), 0, s32(optnumber), 0);
    exe::function_A679D0(value, lowWord(result), highWord(result));
    return 1;
}

// A64120
s32 function_A64120(s32 value) {
    const s32 result = exe::function_A6A540(value, 1, 0, 0);
    const s32 result2 = exe::function_A6A950(value, 2, kText_all, 0xd576d0);
    exe::function_A67A50(value, exe::function_C027AC(table_D576B8[result2], result));
    return 1;
}

// A64190
s32 function_A64190(s32 value) {
    exe::function_A6AA00(value, kText_os, 0xd576f0);
    return 1;
}

// A64230
void fileerror(s32 extra, s32 arg1, u32) {
    auto* unmatched = exe::unmatched();
    exe::function_BFFA8A(*unmatched);
    exe::function_A67AF0(extra, kText_s_s);
    exe::function_A6A290(extra, arg1, exe::function_A67810(extra, -1, 0));
}

// ---- functions whose arguments come in registers
void enter_A626B0(Cpu& c) { enterPrivate(c, 1, [&] { return end_capture(incoming<Object_1*>(c.ebx), incoming<Object_2*>(c.esi), incomingArgument<Object_4*>(c, 0)); }); }
void enter_A62710(Cpu& c) { enterPrivate(c, 1, [&] { return match_capture(incoming<Object_2*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_1*>(c, 0)); }); }
void enter_A62BE0(Cpu& c) { enterPrivate(c, 0, [&] { return push_onecapture(incoming<s32>(c.edx), incoming<s32>(c.eax), incoming<Object_12*>(c.esi), incoming<s32>(c.edi)); }); }
void enter_A62C50(Cpu& c) { enterPrivate(c, 2, [&] { return push_captures(incoming<Object_2*>(c.esi), incomingArgument<Object_1*>(c, 0), incomingArgument<Object_1*>(c, 1)); }); }
void enter_A63010(Cpu& c) { enterPrivate(c, 3, [&] { return add_s(incoming<Object_15*>(c.ebx), incomingArgument<Object_12*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }
void enter_A63380(Cpu& c) { enterPrivate(c, 0, [&] { return addquoted(incoming<s32>(c.ecx), incoming<s32>(c.edx), incoming<Ref<Object_18>*>(c.esi)); }); }
void enter_A634C0(Cpu& c) { enterPrivate(c, 1, [&] { return function_A634C0(incoming<s32>(c.eax), incoming<Object_20*>(c.ebx), incomingArgument<Object_21*>(c, 0)); }); }
void enter_A638A0(Cpu& c) { enterPrivate(c, 0, [&] { return createmetatable(incoming<Object_23*>(c.esi)); }); }
void enter_A639B0(Cpu& c) { enterPrivate(c, 2, [&] { return os_pushresult(incoming<s32>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<u32>(c, 1)); }); }
void enter_A64230(Cpu& c) { enterPrivate(c, 2, [&] { return fileerror(incoming<s32>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {0xA626B0, "lanec_shared", "end_capture", enter_A626B0},
    {0xA62710, "lanec_shared", "match_capture", enter_A62710},
    {0xA627F0, "lanec_shared", "match", GAME_REGISTERS(match)},
    {0xA62AE0, "lanec_shared", "lmemfind", GAME_STDCALL(lmemfind)},
    {0xA62BE0, "lanec_shared", "push_onecapture", enter_A62BE0},
    {0xA62C50, "lanec_shared", "push_captures", enter_A62C50},
    {0xA63010, "lanec_shared", "add_s", enter_A63010},
    {0xA630F0, "lanec_shared", "add_value", enter_A630F0},
    {0xA63380, "lanec_shared", "addquoted", enter_A63380},
    {0xA634C0, "lanec_shared", "function_A634C0", enter_A634C0},
    {0xA638A0, "lanec_shared", "createmetatable", enter_A638A0},
    {0xA63910, "lanec_shared", "function_A63910", GAME_MEMBER(function_A63910)},
    {0xA639B0, "lanec_shared", "os_pushresult", enter_A639B0},
    {0xA63A40, "lanec_shared", "function_A63A40", GAME_MEMBER(function_A63A40)},
    {0xA63A70, "lanec_shared", "function_A63A70", GAME_MEMBER(function_A63A70)},
    {0xA63AB0, "lanec_shared", "function_A63AB0", GAME_MEMBER(function_A63AB0)},
    {0xA63AF0, "lanec_shared", "function_A63AF0", GAME_MEMBER(function_A63AF0)},
    {0xA63C30, "lanec_shared", "sub_A63C30", enter_A63C30},
    {0xA63E50, "lanec_shared", "sub_A63E50", enter_A63E50},
    {0xA640C0, "lanec_shared", "function_A640C0", GAME_MEMBER(function_A640C0)},
    {0xA64120, "lanec_shared", "function_A64120", GAME_MEMBER(function_A64120)},
    {0xA64190, "lanec_shared", "function_A64190", GAME_MEMBER(function_A64190)},
    {0xA64230, "lanec_shared", "fileerror", enter_A64230},
};
const bool installed = install(rows);
}  // namespace
}
