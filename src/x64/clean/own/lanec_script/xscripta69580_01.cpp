// xscripta69580_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscripta69580_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscripta69580 {
namespace {
// A69580
Object_8* function_A69580(Object_7* self, s32 extra, s32 arg1) {
    self->field_34 = u16(self->field_34 + 1);
    const s32 value_34 = self->field_34;
    if (u16(value_34) >= 200) {
        if (u16(value_34) == 200) {
            exe::function_A6B6D0(self, kText_C_stack_overflow);
        }
        else if (u16(value_34) >= 225) {
            exe::function_A69330(self, 5);
            return {};
        }
    }
    const s32 result = exe::function_A693B0(self, extra, arg1);
    if (result == 0) exe::function_A6DDB0(self, result + 1);
    auto* child_10 = self->field_10.get();
    self->field_34 = u16(self->field_34 + 65535);
    if (child_10->field_44 < child_10->field_40) return child_10;
    auto* result2 = exe::function_A6CEE0(self);
    return result2;
}

// A6B9B0
s32 function_A6B9B0(Object_9* self, Object_10* object, Object_10* object2) {
    u32 local[3]{};
    if (exe::function_A6D190(object, local) == 0) object2 = object;
    return exe::function_A6B900(self, object2, kText_perform_arithmetic_on);
}

// A6B9F0
// to be polished: plain form, because: argument nobody takes at A6BA2B
void enter_A6B9F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(edx + 8);
    eax = memory<u32>(eax * 4 + game::exe::var::rdata::rdata_D58580);
    word8 = esi;
    esi = ecx;
    ecx = arg1;
    edx = memory<u32>(ecx + 8);
    edx = memory<u32>(edx * 4 + game::exe::var::rdata::rdata_D58580);
    setLow(ecx, memory<u8>(eax + 2));
    if (u8(ecx) != memory<u8>(edx + 2)) goto atA6BA2B;
    wordC = eax;
    word10 = game::exe::var::text::attempt_to_compare_two_s_values;  // "attempt to compare two %s values"
    word14 = esi;
    enter(c, entry - 0x14, game::exe::fn::script::fn_A6B6D0, game::exe::fn::script::fn_A6B9F0 + 0x31);
    eax = 0;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA6BA2B:
    wordC = edx;
    word10 = eax;
    word14 = game::exe::var::text::attempt_to_compare_s_with_s;  // "attempt to compare %s with %s"
    word18 = esi;
    enter(c, entry - 0x18, game::exe::fn::script::fn_A6B6D0, game::exe::fn::script::fn_A6B9F0 + 0x48);
    eax = 0;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6BA80
s32 function_A6BA80(s32 value) {
    const s32 value2 = (value >> 3) & 0x1Fu;
    if (value2 == 0) return value;
    const s32 value3 = (value & 7) + 8 << s32((value2 - 1) & 0x1Fu);
    return value3;
}

// A6BB20
bool luaO_str2d(Object_11* self, Object_12* object) {
    Ref<Object_11> local{};
    object->field_0 = exe::unmatched(self, &local);
    auto* local2 = local.get();
    if (local2 == self) return false;
    const s32 value_0 = local2->field_0;
    if (u8(value_0) == 120 || u8(value_0) == 88) {
        const s32 result = exe::function_C034AC(self, &local, 16);
        double value = double(result);
        if (result < 0) value += 4294967296.0;
        local2 = local.get();
        object->field_0 = value;
    }
    const s32 value_02 = local2->field_0;
    if (u8(value_02) == 0) return true;
    if (exe::function_BFD998(u8(value_02)) != 0) {
        Object_11* object2{};
        do {
            object2 = advance(local.get(), 1);
            local.address = addressOf(object2);
        } while (exe::function_BFD998(object2->field_0) != 0);
    }
    return local->field_0 == 0;
}

// A6D420
Object_15* luaV_gettable(Object_9* self, Object_10* object, Object_10* object2, Object_15* object3) {
    s32 value = 0;
    Object_29* get{};
    for (;;) {
        Object_10* gettm{};
        if (object->field_8 == 5) {
            auto* child_0 = object->field_0.get();
            get = exe::luaH_get(child_0, object2);
            if (get->field_8 != 0) break;
            auto* child_8 = child_0->field_8.get();
            if (!child_8 || child_8->field_6 & 1) break;
            gettm = exe::luaT_gettm(child_8, 0, self->field_10->items_BC[0]);
            if (!gettm) break;
        }
        else {
            gettm = exe::luaT_gettmbyobj(self, object, 0);
            if (gettm->field_8 == 0) exe::function_A6B900(self, object, kText_index);
        }
        if (gettm->field_8 == 6) return exe::callTMres(object2, object, object3, self, gettm);
        ++value;
        if (value >= 100) return pointer<Object_15>(exe::function_A6B6D0(self, kText_loop_in_gettable));
        object = gettm;
    }
    part<s32>(object3->field_0, 0) = get->field_0;
    part<s32>(object3->field_0, 4) = get->field_4;
    object3->field_8 = get->field_8;
    return object3;
}

// A6D500
s32 luaV_settable(Object_9* self, Object_10* object, s32 arg1, Object_26* object2) {
    s32 value = 0;
    Object_16* child_0{};
    Object_27* set{};
    for (;;) {
        Object_10* gettm{};
        if (object->field_8 == 5) {
            child_0 = object->field_0.get();
            set = exe::luaH_set(self, child_0, arg1);
            if (set->field_8 != 0) break;
            auto* child_8 = child_0->field_8.get();
            if (!child_8 || child_8->field_6 & 2) break;
            gettm = exe::luaT_gettm(child_8, 1, self->field_10->items_BC[1]);
            if (!gettm) break;
        }
        else {
            gettm = exe::luaT_gettmbyobj(self, object, 1);
            if (gettm->field_8 == 0) exe::function_A6B900(self, object, kText_index);
        }
        if (gettm->field_8 == 6) return exe::callTM(object2, arg1, object, self, gettm);
        ++value;
        if (value >= 100) {
            const s32 result = exe::function_A6B6D0(self, kText_loop_in_settable);
            return result;
        }
        object = gettm;
    }
    set->field_0.address = object2->field_0.address;
    set->field_4 = object2->field_4;
    set->field_8 = object2->field_8;
    if (object2->field_8 >= 4 && object2->field_0->field_5 & 3 && child_0->field_5 & 4) return exe::luaC_barrierback(self, child_0);
    return 4;
}

// A6D660
Object_10* get_compTM(u32 extra, Object_13* object, Object_9* object2, Object_13* object3) {
    if (object) {
        const s32 value = u8(1u << s32(extra & 0x1Fu));
        if (!(object->field_6 & u8(value))) {
            auto* gettm = exe::luaT_gettm(object, extra, object2->field_10->items_BC[s32(extra)]);
            if (gettm) {
                if (object == object3) return gettm;
                if (object3 && !(object3->field_6 & u8(value))) {
                    auto* gettm2 = exe::luaT_gettm(object3, extra, object2->field_10->items_BC[s32(extra)]);
                    if (gettm2) {
                        auto* object4 = exe::luaO_rawequalObj(gettm, gettm2) != 0 ? gettm : nullptr;
                        return object4;
                    }
                }
            }
        }
    }
    return nullptr;
}

// A6D6F0
s32 call_orderTM(Object_9* object, Object_10* object2, Object_10* object3, s32 arg2) {
    auto* gettmbyobj = exe::luaT_gettmbyobj(object, object3, arg2);
    if (gettmbyobj->field_8 == 0 || exe::luaO_rawequalObj(gettmbyobj, exe::luaT_gettmbyobj(object, object2, arg2)) == 0) return -1;
    exe::callTMres(object2, object3, object->field_8, object, gettmbyobj);
    auto* child_8 = object->field_8.get();
    const s32 value_8 = child_8->field_8;
    if (value_8 != 0 && (value_8 != 1 || part<s32>(child_8->field_0, 0) != 0)) return 1;
    return 0;
}

// A6D770
s32 l_strcmp(Object_16* self, Object_16* object) {
    s32 value_C = object->field_C;
    auto* object2 = as<Object_17>(object->items_10);
    auto* object3 = as<Object_18>(as<Object_17>(self->items_10));
    s32 value_C2 = self->field_C;
    const s32 result = exe::function_C037F3(object3, object2);
    if (result != 0) return result;
    for (;;) {
        const s32 value = s32(std::strlen(as<char>(object3)));
        if (value == value_C) return value != value_C2;
        if (value == value_C2) return -1;
        const s32 value2 = value + 1;
        value_C2 -= value2;
        object2 = advance(object2, value2);
        object3 = advance(object3, value2);
        value_C -= value2;
        const s32 result2 = exe::function_C037F3(object3, object2);
        if (result2 != 0) return result2;
    }
}

// A6D7F0
// to polish: 2 places without a name
s32 luaV_lessthan(Object_9* self, Object_10* object, Object_10* object2) {
    const s32 value_8 = object->field_8;
    if (value_8 == object2->field_8) {
        if (value_8 == 3) {
            if (!(at<double>(object2, 0) > at<double>(object, 0))) return 0;
            return 1;
        }
        if (value_8 == 4) return exe::l_strcmp(object->field_0, object2->field_0) < 0;
        const s32 orderTM = exe::call_orderTM(self, object2, object, 13);
        if (orderTM != -1) return orderTM;
    }
    const s32 result = exe::function_A6B9F0(self, object, object2);
    return result;
}

// A6D870
// to polish: 2 places without a name
s32 lessequal(Object_10* object, Object_10* object2, Object_9* object3) {
    const s32 value_8 = object2->field_8;
    if (value_8 != object->field_8) return exe::function_A6B9F0(object3, object2, object);
    if (value_8 == 3) {
        if (!(at<double>(object, 0) >= at<double>(object2, 0))) return 0;
        return 1;
    }
    if (value_8 == 4) return exe::l_strcmp(object2->field_0, object->field_0) <= 0;
    const s32 orderTM = exe::call_orderTM(object3, object, object2, 14);
    if (orderTM != -1) return orderTM;
    const s32 orderTM2 = exe::call_orderTM(object3, object2, object, 13);
    if (orderTM2 != -1) return orderTM2 == 0;
    const s32 result = exe::function_A6B9F0(object3, object2, object);
    return result;
}

// A6D910
// to polish: 2 places without a name
s32 luaV_equalval(Object_9* self, Object_10* object, Object_10* object2) {
    const s32 value_8 = object->field_8;
    switch (value_8) {
    case 0: {
        return 1;
    }
    case 3: {
        if (at<double>(object, 0) == at<double>(object2, 0)) return 1;
        break;
    }
    case 5: case 7: {
        auto* child_0 = object2->field_0.get();
        auto* child_02 = object->field_0.get();
        if (child_02 == child_0) return 1;
        auto* compTM = exe::get_compTM(4, child_02->field_8, self, child_0->field_8);
        if (compTM) {
            exe::callTMres(object2, object, self->field_8, self, compTM);
            auto* child_8 = self->field_8.get();
            const s32 value_82 = child_8->field_8;
            if (value_82 != 0) {
                if (value_82 != 1) return 1;
                if (part<s32>(child_8->field_0, 0) != 0) return value_82;
            }
        }
        break;
    }
    default: {
        return object->field_0.get() == object2->field_0.get();
    }
    }
    return 0;
}

// A6DC00
// to polish: 6 places without a name, block left with break
void lvm_Arith(Object_10* object, Object_10* object2, Object_15* object3, Object_9* object4, s32 arg2) {
    struct { Object_10 part; u8 rest[4]; } local_{};
    Object_10& local = local_.part;
    Object_10 local2{};
    Object_12 local3{};
    Object_12 local4{};
    do {
        const s32 value_8 = object2->field_8;
        if (value_8 == 3) {
            part<s32>(local4.field_0, 4) = addressOf(object2);
        }
        else {
            if (value_8 != 4 || exe::luaO_str2d(as<Object_17>(object2->field_0->items_10), &local4) == 0) break;
            at<double>(&local, 0) = local4.field_0;
            local.field_8 = 3;
            part<s32>(local4.field_0, 4) = addressOf(&local);
        }
        const s32 value_82 = object->field_8;
        if (value_82 != 3) {
            if (value_82 != 4 || exe::luaO_str2d(as<Object_17>(object->field_0->items_10), &local3) == 0) break;
            const double value_0 = local3.field_0;
            part<s32>(local3.field_0, 0) = 3;
            at<double>(&local2, 0) = value_0;
            object = &local2;
        }
        const double value = at<double>(pointer<u8>(part<s32>(local4.field_0, 4)), 0);
        local4.field_0 = value;
        const s32 value2 = arg2 - 5;
        const double value3 = at<double>(object, 0);
        local3.field_0 = value3;
        switch (value2) {
        case 0: {
            object3->field_8 = 3;
            object3->field_0 = value + value3;
            return;
        }
        case 1: {
            object3->field_8 = 3;
            object3->field_0 = value - value3;
            return;
        }
        case 2: {
            object3->field_8 = 3;
            object3->field_0 = value * value3;
            return;
        }
        case 3: {
            object3->field_8 = 3;
            object3->field_0 = value / value3;
            return;
        }
        case 4: {
            const double value4 = std::floor(value / value3) * local3.field_0;
            object3->field_8 = 3;
            object3->field_0 = local4.field_0 - value4;
            return;
        }
        case 5: {
            exe::CRT_PowDispatchCurrentControls();
            object3->field_0 = value3;
            object3->field_8 = 3;
            return;
        }
        case 6: {
            object3->field_8 = 3;
            object3->field_0 = -value;
            return;
        }
        default: {
            return;
        }
        }
    } while (false);
    auto* gettmbyobj = exe::luaT_gettmbyobj(object4, object2, arg2);
    if (gettmbyobj->field_8 == 0) gettmbyobj = exe::luaT_gettmbyobj(object4, object, arg2);
    if (gettmbyobj->field_8 != 6) {
        exe::function_A6B9B0(object4, object2, object);
        return;
    }
    exe::callTMres(object, object2, object3, object4, gettmbyobj);
}

// A6F1B0
// to polish: block left with break
s32 numusehash(Object_1* object, Object_2* object2, s32* to) {
    s32 value = 1u << s32(object->field_7 & 0x1Fu);
    if (value == 0) {
        *to = *to;
        return 0;
    }
    s32 value2 = value * 32;
    s32 value3 = 0;
    s32 value4 = 0;
    s32 result{};
    s32 value5{};
    s32 value6{};
    double value_10{};
    for (;;) {
        value2 -= 32;
        Object_3* object3 = pointer<Object_3>(object->field_10 + value2);
        --value;
        if (object3->field_8 != 0) {
            do {
                if (object3->field_18 == 3) {
                    value_10 = object3->field_10;
                    value6 = s32(std::rint(value_10));
                    if (double(value6) == value_10 && value6 > 0 && value6 <= 0x4000000) {
                        result = exe::function_A6BAA0(value6 - 1);
                        ++object2->items_4[result];
                        value5 = 1;
                        break;
                    }
                }
                value5 = 0;
            } while (false);
            value3 += value5;
            ++value4;
        }
        if (value == 0) {
            *to += value3;
            return value4;
        }
    }
}

// A6F640
Object_6* luaH_setnum(s32 value, Object_4* object, s32 arg1) {
    auto* getnum = exe::luaH_getnum(object, arg1);
    if (getnum != pointer<Object_6>(game::exe::var::rdata::rdata_D583A0)) return getnum;
    struct { Object_5 part; u8 rest[4]; } local_{};
    Object_5& local = local_.part;
    local.field_0 = double(arg1);
    local.field_8 = 3;
    auto* newkey = exe::newkey(value, object, &local);
    return newkey;
}

// A6F680
s32 unbound_search(s32 extra, Object_4* object) {
    s32 value = extra + 1;
    auto* getnum = exe::luaH_getnum(object, value);
    s32 value2{};
    if (getnum->field_8 == 0) {
        value2 = value;
        value = extra;
        if (u32(value2 - value) <= 1u) return value;
    }
    else {
        bool leave = false;
        for (;;) {
            value2 = value * 2;
            if (u32(value2) > 0x7FFFFFFDu) {
                leave = true;
                break;
            }
            auto* getnum2 = exe::luaH_getnum(object, value2);
            if (getnum2->field_8 == 0) break;
            value = value2;
        }
        if (leave) {
            auto* getnum3 = exe::luaH_getnum(object, 1);
            s32 value3{};
            if (getnum3->field_8 == 0) {
                value3 = 1;
            }
            else {
                value3 = 1;
                Object_6* getnum4{};
                do {
                    ++value3;
                    getnum4 = exe::luaH_getnum(object, value3);
                } while (getnum4->field_8 != 0);
            }
            return value3 - 1;
        }
        if (u32(value2 - value) <= 1u) return value;
    }
    for (;;) {
        const s32 value4 = u32(value + value2) >> 1;
        auto* getnum5 = exe::luaH_getnum(object, value4);
        if (getnum5->field_8 == 0) {
            value2 = value4;
        }
        else {
            value = value4;
        }
        if (u32(value2 - value) <= 1u) return value;
    }
}

// A6F720
// to polish: 2 places without a name
s32 luaH_getn(Object_4* self) {
    s32 value_1C = self->field_1C;
    if (value_1C != 0) {
        auto* child_C = self->field_C.get();
        if (at<s32>(child_C, value_1C * 16 + -8) == 0) {
            if (u32(value_1C) <= 1u) return 0;
            s32 value = 0;
            for (;;) {
                const s32 value2 = u32(value + value_1C) >> 1;
                if (at<s32>(child_C, value2 * 16 + -8) == 0) {
                    value_1C = value2;
                }
                else {
                    value = value2;
                }
                if (u32(value_1C - value) <= 1u) return value;
            }
        }
    }
    if (self->field_10 == game::exe::var::rdata::rdata_D586A8) return value_1C;
    const s32 search = exe::unbound_search(value_1C, self);
    return search;
}

// A6F930
void luaH_resizearray(s32 value, Object_20* object, s32 arg1) {
    if (object->field_10 != game::exe::var::rdata::rdata_D586A8) {
        exe::resize(object, arg1, value, 1u << s32(object->field_7 & 0x1Fu));
        return;
    }
    exe::resize(object, arg1, value, 0);
}

// A6FF10
Object_21* luaF_newLclosure(s32 value, s32 extra, s32 arg1) {
    auto* result = exe::luaM_realloc(value, 0, extra * 4 + 20);
    exe::function_A6D020(value, result, 6);
    result->field_6 = 0;
    result->field_C = arg1;
    result->field_7 = u8(extra);
    auto* object = &result->items_14[extra];
    while (extra != 0) {
        --extra;
        --object;
        object->field_0 = 0;
    }
    return result;
}

// A6FFA0
Object_24* luaF_findupval(Object_23* self, u32 extra) {
    auto* child_0 = self->field_68.field_0.get();
    auto* child_10 = self->field_10.get();
    auto* object = &self->field_68;
    if (!child_0) {
        child_0 = object;
    }
    else {
        bool leave = false;
        for (;;) {
            const u32 value_8 = child_0->field_8;
            if (value_8 < extra) break;
            if (value_8 == extra) {
                const u32 value_5 = child_0->field_5;
                if (u8(~child_10->field_14) & (value_5 & 3)) child_0->field_5 = u8(u8(value_5) ^ 3);
                return child_0;
            }
            auto* child_02 = child_0->field_0.get();
            if (!child_02) {
                leave = true;
                break;
            }
            object = child_0;
            child_0 = child_02;
        }
        if (!leave) child_0 = object;
    }
    auto* result = as<Object_24>(exe::luaM_realloc(self, 0, 32));
    result->field_4 = 10;
    result->field_5 = u8(child_10->field_14 & 3);
    result->field_8 = extra;
    result->field_0.address = child_0->field_0.address;
    child_0->field_0.address = addressOf(result);
    result->field_10.address = addressOf(&child_10->field_78);
    auto* child_14 = child_10->field_78.field_14.get();
    result->field_14.address = addressOf(child_14);
    child_14->field_10.address = addressOf(result);
    child_10->field_78.field_14.address = addressOf(result);
    return result;
}

// B106C0
MaterialDiagnosticsRecord* MaterialDiagnosticsRecord_InitializeEmpty(MaterialDiagnosticsRecord* self) {
    self->field_11C = 0;
    self->field_120 = 0;
    self->field_124 = 0;
    self->field_128 = 0;
    self->field_0 = 0;
    auto* object = &self->field_3C;
    s32 value = 14;
    for (;;) {
        at<s32>(object, -56) = 0;
        object->field_0 = 0;
        object->field_38 = 0;
        object->field_70 = 0;
        object->field_A8 = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return self;
        value = value2;
    }
}

// B16F80
// to polish: 18 places without a name
void MaterialDiagnostics_RecordDraw(MaterialDiagnostics* self, Effect* effect, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    const s32 value_681 = self->field_681;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = addressOf(self);
    if (value_681 == 0) return;
    auto* materialRecordVector = &self->field_68C;
    auto* child_4 = materialRecordVector->field_4.get();
    Object_36* object = nullptr;
    checked::checkIteratorRange(addressOf(child_4), materialRecordVector->field_8.address);
    for (;;) {
        auto* child_8 = materialRecordVector->field_8.get();
        checked::checkIteratorRange(materialRecordVector->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(materialRecordVector) == addressOf(materialRecordVector));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < materialRecordVector->field_8.address);
        if (child_4->effect_0.get() == effect) {
            checked::checkIterator(addressOf(child_4) < materialRecordVector->field_8.address);
            if (exe::NativeString_EqualsInsensitive(&child_4->field_11C, string.length + 1668)) {
                checked::checkIterator(addressOf(child_4) < materialRecordVector->field_8.address);
                object = child_4;
            }
        }
        checked::checkIterator(addressOf(child_4) < materialRecordVector->field_8.address);
        child_4 = advance(child_4, 300);
    }
    MaterialDiagnosticsRecord materialDiagnosticsRecord{};
    if (!object) {
        exe::MaterialDiagnosticsRecord_InitializeEmpty(&materialDiagnosticsRecord);
        exe::MaterialRecordVector_Append(materialRecordVector, &materialDiagnosticsRecord);
        auto* child_82 = materialRecordVector->field_8.get();
        checked::checkIteratorRange(materialRecordVector->field_4.address, addressOf(child_82));
        at<s32>(&string, 12) = addressOf(child_82);
        object = advance(child_82, -300);
        checked::checkIteratorPoint(materialRecordVector, addressOf(object));
        checked::checkIterator(addressOf(object) < materialRecordVector->field_8.address);
        String* string2 = pointer<String>(string.length + 1668);
        auto* string3 = &object->field_11C;
        object->effect_0.address = addressOf(effect);
        string3->assign(*string2);
        auto* concat = exe::NativeString_Concat(string3, &string, exe::Effect_GetName(object->effect_0));
        auto* string4 = &object->field_124;
        string4->assign(*concat);
        string.destroy();
        exe::RendererRecord_Destroy(&materialDiagnosticsRecord);
    }
    at<s32>(object, s32(u32(arg2) * 4 + 60)) += arg3;
    at<s32>(object, s32(u32(arg2) * 4 + 116)) += arg4;
    ++at<s32>(object, s32(u32(arg2) * 4 + 4));
    at<s32>(object, s32(u32(arg2) * 4 + 172)) += arg5;
    at<s32>(object, s32(u32(arg2) * 4 + 228)) += arg6;
}

// B172C0
s32 MaterialPass_GetEffectOwner(MaterialPass* self) {
    return self->field_14;
}

// B17320
s32 Material_GetWord104(Material* self) {
    return self->field_104;
}

// ---- functions whose arguments come in registers
void enter_A6D660(Cpu& c) { enterPrivate(c, 2, [&] { return get_compTM(incoming<u32>(c.esi), incoming<Object_13*>(c.edi), incomingArgument<Object_9*>(c, 0), incomingArgument<Object_13*>(c, 1)); }); }
void enter_A6D6F0(Cpu& c) { enterPrivate(c, 2, [&] { return call_orderTM(incoming<Object_9*>(c.eax), incoming<Object_10*>(c.ebx), incomingArgument<Object_10*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A6D770(Cpu& c) { enterPrivate(c, 0, [&] { return l_strcmp(incoming<Object_16*>(c.ecx), incoming<Object_16*>(c.eax)); }); }
void enter_A6D870(Cpu& c) { enterPrivate(c, 1, [&] { return lessequal(incoming<Object_10*>(c.esi), incoming<Object_10*>(c.edi), incomingArgument<Object_9*>(c, 0)); }); }
void enter_A6DC00(Cpu& c) { enterPrivate(c, 2, [&] { return lvm_Arith(incoming<Object_10*>(c.eax), incoming<Object_10*>(c.esi), incoming<Object_15*>(c.edi), incomingArgument<Object_9*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A6F1B0(Cpu& c) { enterPrivate(c, 2, [&] { return numusehash(incoming<Object_1*>(c.ebx), incomingArgument<Object_2*>(c, 0), incomingArgument<s32*>(c, 1)); }); }
void enter_A6F680(Cpu& c) { enterPrivate(c, 1, [&] { return unbound_search(incoming<s32>(c.eax), incomingArgument<Object_4*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_A69580), "lanec_script", "function_A69580", GAME_REGISTERS(function_A69580)},
    {EXE_ROW(fn::script::fn_A6B9B0), "lanec_script", "function_A6B9B0", GAME_REGISTERS(function_A6B9B0)},
    {s32(game::exe::fn::script::fn_A6B9F0), "lanec_script", "sub_A6B9F0", enter_A6B9F0},
    {EXE_ROW(fn::script::fn_A6BA80), "lanec_script", "function_A6BA80", GAME_MEMBER(function_A6BA80)},
    {EXE_ROW(fn::script::luaO_str2d), "lanec_script", "luaO_str2d", GAME_REGISTERS(luaO_str2d)},
    {EXE_ROW(fn::script::luaV_gettable), "lanec_script", "luaV_gettable", GAME_REGISTERS(luaV_gettable)},
    {EXE_ROW(fn::script::luaV_settable), "lanec_script", "luaV_settable", GAME_REGISTERS(luaV_settable)},
    {s32(game::exe::fn::other::get_compTM), "lanec_script", "get_compTM", enter_A6D660},
    {s32(game::exe::fn::other::call_orderTM), "lanec_script", "call_orderTM", enter_A6D6F0},
    {s32(game::exe::fn::other::l_strcmp), "lanec_script", "l_strcmp", enter_A6D770},
    {EXE_ROW(fn::script::luaV_lessthan), "lanec_script", "luaV_lessthan", GAME_REGISTERS(luaV_lessthan)},
    {s32(game::exe::fn::other::lessequal), "lanec_script", "lessequal", enter_A6D870},
    {EXE_ROW(fn::script::luaV_equalval), "lanec_script", "luaV_equalval", GAME_REGISTERS(luaV_equalval)},
    {s32(game::exe::fn::other::lvm_Arith), "lanec_script", "lvm_Arith", enter_A6DC00},
    {s32(game::exe::fn::other::numusehash), "lanec_script", "numusehash", enter_A6F1B0},
    {EXE_ROW(fn::script::luaH_setnum), "lanec_script", "luaH_setnum", GAME_REGISTERS(luaH_setnum)},
    {s32(game::exe::fn::other::unbound_search), "lanec_script", "unbound_search", enter_A6F680},
    {EXE_ROW(fn::script::luaH_getn), "lanec_script", "luaH_getn", GAME_MEMBER(luaH_getn)},
    {EXE_ROW(fn::script::luaH_resizearray), "lanec_script", "luaH_resizearray", GAME_REGISTERS(luaH_resizearray)},
    {EXE_ROW(fn::script::luaF_newLclosure), "lanec_script", "luaF_newLclosure", GAME_REGISTERS(luaF_newLclosure)},
    {EXE_ROW(fn::script::luaF_findupval), "lanec_script", "luaF_findupval", GAME_REGISTERS(luaF_findupval)},
    {EXE_ROW(fn::render::BSP_MaterialDiagnosticsRecord_InitializeEmpty), "lanec_script", "MaterialDiagnosticsRecord_InitializeEmpty", GAME_MEMBER(MaterialDiagnosticsRecord_InitializeEmpty)},
    {EXE_ROW(fn::script::MaterialDiagnostics_RecordDraw), "lanec_script", "MaterialDiagnostics_RecordDraw", GAME_MEMBER(MaterialDiagnostics_RecordDraw)},
    {EXE_ROW(fn::script::MaterialPass_GetEffectOwner), "lanec_script", "MaterialPass_GetEffectOwner", GAME_MEMBER(MaterialPass_GetEffectOwner)},
    {EXE_ROW(fn::script::Material_GetWord104), "lanec_script", "Material_GetWord104", GAME_MEMBER(Material_GetWord104)},
};
extern "C" const x32::Fn k3a_00A69580 = GAME_REGISTERS(function_A69580); extern "C" void k3_00A69580(x32::Cpu& c) { k3a_00A69580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6B9B0 = GAME_REGISTERS(function_A6B9B0); extern "C" void k3_00A6B9B0(x32::Cpu& c) { k3a_00A6B9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6BB20 = GAME_REGISTERS(luaO_str2d); extern "C" void k3_00A6BB20(x32::Cpu& c) { k3a_00A6BB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D420 = GAME_REGISTERS(luaV_gettable); extern "C" void k3_00A6D420(x32::Cpu& c) { k3a_00A6D420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6F640 = GAME_REGISTERS(luaH_setnum); extern "C" void k3_00A6F640(x32::Cpu& c) { k3a_00A6F640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B106C0 = GAME_MEMBER(MaterialDiagnosticsRecord_InitializeEmpty); extern "C" void k3_00B106C0(x32::Cpu& c) { k3a_00B106C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A6B9F0 = &::game::xscripta69580::enter_A6B9F0; extern "C" void k3_00A6B9F0(x32::Cpu& c) { k3a_00A6B9F0(c); }   // K3 direct target (batch 6: adapter of this module)
