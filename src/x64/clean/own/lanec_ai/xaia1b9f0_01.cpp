// xaia1b9f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia1b9f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia1b9f0 {
namespace {
// A1B9F0
// to polish: 11 places without a name
s32 function_A1B9F0(Object_1* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const float x = at<float>(self, value * 8 + -4);
            value2 = !(x > at<float>(self, value * 8 + 4)) ? value : value - 1;
            at<s32>(self, value3 * 8) = at<s32>(self, value2 * 8);
            at<s32>(self, value3 * 8 + 4) = at<s32>(self, value2 * 8 + 4);
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        at<s32>(self, value2 * 8) = at<s32>(self, arg1 * 8 + -8);
        at<s32>(self, value2 * 8 + 4) = at<s32>(self, arg1 * 8 + -4);
        value2 = arg1 - 1;
    }
    return exe::function_A1A5D0(self, value2, extra, arg2, arg3);
}

// A1BAA0
Object_3* function_A1BAA0(Object_2* self, Object_2* object, Object_3* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// A1BAD0
Object_5* function_A1BAD0(Object_4* self, Object_4* object, Object_5* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// A1C550
void function_A1C550(Object_6* self, s32 i, Object_7* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// A1C580
void function_A1C580(Object_8* self, s32 i, Object_9* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// A1C6C0
// to polish: 3 places without a name
void function_A1C6C0(Object_10* self, Object_10* object, Object_10* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) >> 3;
    if (value <= 40) {
        exe::function_A1B980(self, object, object2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 16;
    auto* object3 = advance(self, value4);
    exe::function_A1B980(self, object3, advance(self, value5));
    exe::function_A1B980(s32(addressOf(object)) - value4, object, advance(object, value4));
    Object_10* object4 = pointer<Object_10>(s32(addressOf(object2)) - value4);
    exe::function_A1B980(s32(addressOf(object2)) - value5, object4, object2);
    exe::function_A1B980(object3, object, object4);
}

// A1C740
// to polish: 3 places without a name
void function_A1C740(Object_1* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 3;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        auto* object = as<Object_11>(self + value2);
        for (;;) {
            auto* object2 = advance(object, -8);
            --value2;
            exe::function_A1B9F0(self, value2, value, at<s32>(object, -8), at<s32>(object, -4));
            if (value2 <= 0) break;
            object = object2;
        }
    }
}

// A1C790
// to polish: 4 places without a name
void function_A1C790(Object_12* self, Object_12* object, u32) {
    if (self != object) {
        Object_12* object2{};
        Object_12* object3{};
        for (auto* object4 = as<Object_12>(&self->field_8); object4 != object; object4 = advance(object4, 8)) {
            const float x_4 = object4->field_4;
            const s32 value_0 = object4->field_0;
            if (self->field_4 > x_4) {
                if (self != object4) {
                    auto* object5 = object4;
                    for (;;) {
                        object3 = advance(object5, -8);
                        object3->field_8 = at<s32>(object5, -8);
                        object3->field_C = bitsOf(object3->field_4);
                        if (object3 == self) break;
                        object5 = object3;
                    }
                }
                self->field_0 = value_0;
                self->field_4 = x_4;
            }
            else {
                auto* object6 = object4;
                for (;;) {
                    object2 = advance(object6, -8);
                    if (!(at<float>(object6, -4) > x_4)) break;
                    object6->field_0 = object2->field_0;
                    object6->field_4 = object2->field_4;
                    object6 = object2;
                }
                object6->field_0 = value_0;
                object6->field_4 = x_4;
            }
        }
    }
}

// A1D140
u8 AiPlanner_EscortNeedsReplan(AiPlanner* self) {
    const s32 value_2C = self->field_2C;
    self->field_2C = 0;
    s32 value{};
    if (self->field_28 != 0) {
        auto* child_24 = self->field_24.get();
        auto* child_242 = (*child_24).get();
        checked::checkIterator(addressOf(child_242) != addressOf(child_24));
        if (!exe::AiGroup_CommandIsEngaged(child_242->aiGroup_8)) {
            value = 1;
            return u8(value);
        }
    }
    value = u8(value_2C);
    return u8(value);
}

// A1D170
u8 AiPlanner_SiegeNeedsReplan(AiPlanner* self) {
    const s32 value_2C = self->field_2C;
    self->field_2C = 0;
    s32 value{};
    if (self->field_28 != 0) {
        auto* child_24 = self->field_24.get();
        auto* child_242 = (*child_24).get();
        checked::checkIterator(addressOf(child_242) != addressOf(child_24));
        if (!exe::AiGroup_CommandIsEngaged(child_242->aiGroup_8)) {
            value = 1;
            return u8(value);
        }
    }
    value = u8(value_2C);
    return u8(value);
}

// A1D1D0
void function_A1D1D0(Object_15* self, s32* to) {
    auto* child_4 = self->field_4.get();
    const s32 to2 = *to;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (child_0->field_8 == to2) {
            checked::checkIterator(child_0 != self->field_4.get());
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            checked::checkIterator(child_0 != self->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// A1DBC0
// to polish: 4 places without a name
void function_A1DBC0(Object_17* object, Object_17* object2, s32 arg3) {
    if (object != object2) {
        Object_18* object3 = pointer<Object_18>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// A1DC10
// to polish: 4 places without a name
void function_A1DC10(Object_19* object, Object_19* object2, s32 arg3) {
    if (object != object2) {
        Object_20* object3 = pointer<Object_20>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// A1DCE0
// to polish: 14 places without a name, long
void function_A1DCE0(Object_21* self, Object_10* object, Object_22* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 3;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 8);
    exe::function_A1C6C0(object, object3, advance(object2, -8));
    auto* object4 = as<Object_22>(&object3->field_8);
    for (; object < object3; object3 = advance(object3, -8)) {
        const float x = at<float>(object3, -4);
        const float x_4 = floatOf(object3->field_4);
        if (x_4 > x || x > x_4) break;
    }
    bool leave = false;
    const s32 value2 = s32(addressOf(object2) - addressOf(object4)) + 7;
    if (value2 + s32((value2 >> 31) & 7) >> 3 >= 4) {
        const float x_42 = floatOf(object3->field_4);
        bool leave2 = false;
        for (;;) {
            const float x_43 = floatOf(object4->field_4);
            if (x_42 > x_43 || x_43 > x_42) {
                leave = true;
                break;
            }
            const float x_C = object4->field_C;
            if (x_42 > x_C || x_C > x_42) {
                object4 = advance(object4, 8);
                leave = true;
                break;
            }
            const float x_14 = object4->field_14;
            if (x_42 > x_14 || x_14 > x_42) {
                object4 = advance(object4, 16);
                leave = true;
                break;
            }
            const float x_1C = object4->field_1C;
            if (x_42 > x_1C || x_1C > x_42) break;
            object4 = advance(object4, 32);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -24)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object4 = advance(object4, 24);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        const float x_44 = floatOf(object3->field_4);
        do {
            const float x_45 = floatOf(object4->field_4);
            if (x_44 > x_45 || x_45 > x_44) break;
            object4 = advance(object4, 8);
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    auto* object7 = object3;
    float x_46{};
    float x_1C2{};
    float x_47{};
    float x_142{};
    float x_48{};
    s32 value_0{};
    float x_49{};
    float x_C2{};
    float x_410{};
    s32 value_4{};
    s32 value_02{};
    float x_411{};
    s32 value_42{};
    float x_412{};
    float x_413{};
    s32 value_03{};
    s32 value_04{};
    s32 value3{};
    float x_414{};
    s32 value_43{};
    s32 value_44{};
    s32 value4{};
    s32 value_45{};
    s32 value_05{};
    for (;;) {
        bool leave3 = false;
        const s32 value5 = s32(addressOf(object2) - addressOf(object4)) + 7;
        if (value5 + s32((value5 >> 31) & 7) >> 3 >= 4) {
            bool leave4 = false;
            for (;;) {
                x_413 = floatOf(object3->field_4);
                x_414 = floatOf(object4->field_4);
                if (!(x_414 > x_413)) {
                    if (x_413 > x_414) {
                        leave3 = true;
                        break;
                    }
                    value_45 = object5->field_4;
                    value_05 = object5->field_0;
                    object5->field_0 = object4->field_0;
                    object5->field_4 = object4->field_4;
                    object4->field_0 = value_05;
                    object5 = advance(object5, 8);
                    object4->field_4 = value_45;
                }
                x_48 = floatOf(object3->field_4);
                x_C2 = object4->field_C;
                if (!(x_C2 > x_48)) {
                    if (x_48 > x_C2) {
                        object4 = advance(object4, 8);
                        leave3 = true;
                        break;
                    }
                    value_04 = object5->field_0;
                    value_44 = object5->field_4;
                    object5->field_0 = object4->field_8;
                    object5->field_4 = bitsOf(object4->field_C);
                    object4->field_C = floatOf(value_44);
                    object5 = advance(object5, 8);
                    object4->field_8 = value_04;
                    object7 = object6;
                }
                x_47 = floatOf(object3->field_4);
                x_142 = object4->field_14;
                if (!(x_142 > x_47)) {
                    if (x_47 > x_142) {
                        object4 = advance(object4, 16);
                        leave3 = true;
                        break;
                    }
                    value_02 = object5->field_0;
                    value_42 = object5->field_4;
                    object5->field_0 = object4->field_10;
                    object5->field_4 = bitsOf(object4->field_14);
                    object4->field_14 = floatOf(value_42);
                    object5 = advance(object5, 8);
                    object4->field_10 = value_02;
                    object7 = object6;
                }
                x_46 = floatOf(object3->field_4);
                x_1C2 = object4->field_1C;
                if (!(x_1C2 > x_46)) {
                    if (x_46 > x_1C2) break;
                    value_0 = object5->field_0;
                    value_4 = object5->field_4;
                    object5->field_0 = object4->field_18;
                    object5->field_4 = bitsOf(object4->field_1C);
                    object4->field_1C = floatOf(value_4);
                    object5 = advance(object5, 8);
                    object4->field_18 = value_0;
                    object7 = object6;
                }
                object4 = advance(object4, 32);
                if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -24)))) {
                    leave4 = true;
                    break;
                }
            }
            if (!leave3 && !leave4) {
                object4 = advance(object4, 24);
                leave3 = true;
            }
        }
        if (!leave3 && object4 < object2) {
            do {
                x_49 = floatOf(object3->field_4);
                x_410 = floatOf(object4->field_4);
                if (!(x_410 > x_49)) {
                    if (x_49 > x_410) break;
                    value_03 = object5->field_0;
                    value_43 = object5->field_4;
                    object5->field_0 = object4->field_0;
                    object5->field_4 = object4->field_4;
                    object4->field_4 = value_43;
                    object5 = advance(object5, 8);
                    object4->field_0 = value_03;
                    object7 = object6;
                }
                object4 = advance(object4, 8);
            } while (object4 < object2);
        }
        bool yes = object7 != object;
        if (object7 > object) {
            auto* object8 = as<Object_23>(advance(object7, -8));
            do {
                x_411 = floatOf(object8->field_4);
                x_412 = floatOf(object3->field_4);
                if (!(x_412 > x_411)) {
                    if (x_411 > x_412) break;
                    value3 = at<s32>(object3, -4);
                    value4 = at<s32>(object3, -8);
                    object3 = advance(object3, -8);
                    object3->field_0 = object8->field_0;
                    object3->field_4 = object8->field_4;
                    object8->field_0 = value4;
                    object8->field_4 = value3;
                }
                object7 = advance(object7, -8);
                --object8;
            } while (object < object7);
            yes = object7 != object;
            object6 = object7;
        }
        if (yes) {
            object6 = advance(object7, -8);
            if (object4 == object2) {
                object3 = advance(object3, -8);
                if (object6 != object3) {
                    const s32 value_06 = object6->field_0;
                    const s32 value_46 = object6->field_4;
                    object6->field_0 = object3->field_0;
                    object6->field_4 = object3->field_4;
                    object3->field_0 = value_06;
                    object3->field_4 = value_46;
                }
                const s32 value_07 = object3->field_0;
                const s32 value_47 = object3->field_4;
                auto* object9 = advance(object5, -8);
                object3->field_0 = at<s32>(object5, -8);
                object3->field_4 = object9->field_4;
                object9->field_0 = value_07;
                object9->field_4 = value_47;
                object5 = object9;
                object7 = object6;
            }
            else {
                const s32 value_08 = object4->field_0;
                const s32 value_48 = object4->field_4;
                object4->field_0 = object6->field_0;
                object4->field_4 = object6->field_4;
                object6->field_0 = value_08;
                object6->field_4 = value_48;
                object4 = advance(object4, 8);
                object7 = object6;
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object3);
                self->field_4.address = addressOf(object5);
                return;
            }
            if (object5 != object4) {
                const s32 value_09 = object3->field_0;
                const s32 value_49 = object3->field_4;
                object3->field_0 = object5->field_0;
                object3->field_4 = object5->field_4;
                object5->field_0 = value_09;
                object5->field_4 = value_49;
            }
            const s32 value_010 = object3->field_0;
            const s32 value_410 = object3->field_4;
            object3->field_0 = object4->field_0;
            object3->field_4 = object4->field_4;
            object4->field_0 = value_010;
            object5 = advance(object5, 8);
            object3 = advance(object3, 8);
            auto* object10 = as<Object_22>(&object4->field_8);
            object4->field_4 = value_410;
            object4 = object10;
        }
    }
}

// A1EE00
// to polish: 6 places without a name
s32 function_A1EE00(Object_1* self, s32 extra) {
    s32 value = extra - s32(addressOf(self));
    const s32 value2 = value >> 3;
    if (value2 <= 1) return value2;
    for (;;) {
        const s32 value3 = at<s32>(self, value + -4);
        const s32 value4 = at<s32>(self, value + -8);
        at<s32>(self, value + -8) = self->field_0;
        at<s32>(self, value + -4) = self->field_4;
        exe::function_A1B9F0(self, 0, value - 8 >> 3, value4, value3);
        value -= 8;
        const s32 value5 = value >> 3;
        if (value5 <= 1) return value5;
    }
}

// A1EEE0
void function_A1EEE0() {

}

// A1F090
s32 function_A1F090() {
    return 0;
}

// A1F0A0
bool AiPlanner_Defend_IsType(s32 arg1) {
    return arg1 == 0;
}

// A1F1C0
s32 function_A1F1C0() {
    return 1;
}

// A1F1D0
bool AiPlanner_Attack_IsType(s32 arg1) {
    return arg1 == 1;
}

// A1F2F0
s32 function_A1F2F0() {
    return 2;
}

// A1F300
bool AiPlanner_Sell_IsType(s32 arg1) {
    return arg1 == 2;
}

// A1F480
s32 function_A1F480() {
    return 3;
}

// A1F490
bool AiPlanner_Capture_IsType(s32 arg1) {
    return arg1 == 1;
}

// A1F5D0
s32 function_A1F5D0() {
    return 4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A1B9F0), "lanec_ai", "function_A1B9F0", GAME_REGISTERS(function_A1B9F0)},
    {EXE_ROW(fn::ai::function_A1BAA0), "lanec_ai", "function_A1BAA0", GAME_REGISTERS(function_A1BAA0)},
    {EXE_ROW(fn::ai::function_A1BAD0), "lanec_ai", "function_A1BAD0", GAME_REGISTERS(function_A1BAD0)},
    {EXE_ROW(fn::ai::function_A1C550), "lanec_ai", "function_A1C550", GAME_REGISTERS(function_A1C550)},
    {EXE_ROW(fn::ai::function_A1C580), "lanec_ai", "function_A1C580", GAME_REGISTERS(function_A1C580)},
    {EXE_ROW(fn::AI::fn_A1C6C0), "lanec_ai", "function_A1C6C0", GAME_REGISTERS(function_A1C6C0)},
    {EXE_ROW(fn::AI::fn_A1C740), "lanec_ai", "function_A1C740", GAME_REGISTERS(function_A1C740)},
    {EXE_ROW(fn::AI::fn_A1C790), "lanec_ai", "function_A1C790", GAME_REGISTERS(function_A1C790)},
    {EXE_ROW(fn::ai::AiPlanner_EscortNeedsReplan), "lanec_ai", "AiPlanner_EscortNeedsReplan", GAME_MEMBER(AiPlanner_EscortNeedsReplan)},
    {EXE_ROW(fn::ai::AiPlanner_SiegeNeedsReplan), "lanec_ai", "AiPlanner_SiegeNeedsReplan", GAME_MEMBER(AiPlanner_SiegeNeedsReplan)},
    {EXE_ROW(fn::ai::function_A1D1D0), "lanec_ai", "function_A1D1D0", GAME_MEMBER(function_A1D1D0)},
    {EXE_ROW(fn::ai::function_A1DBC0), "lanec_ai", "function_A1DBC0", GAME_CDECL(function_A1DBC0)},
    {EXE_ROW(fn::ai::function_A1DC10), "lanec_ai", "function_A1DC10", GAME_CDECL(function_A1DC10)},
    {EXE_ROW(fn::AI::fn_A1DCE0), "lanec_ai", "function_A1DCE0", GAME_REGISTERS(function_A1DCE0)},
    {EXE_ROW(fn::AI::fn_A1EE00), "lanec_ai", "function_A1EE00", GAME_REGISTERS(function_A1EE00)},
    {EXE_ROW(fn::ai::function_A1EEE0), "lanec_ai", "function_A1EEE0", GAME_STDCALL(function_A1EEE0)},
    {EXE_ROW(fn::ai::function_A1F090), "lanec_ai", "function_A1F090", GAME_STDCALL(function_A1F090)},
    {EXE_ROW(fn::ai::AiPlanner_Defend_IsType), "lanec_ai", "AiPlanner_Defend_IsType", GAME_STDCALL(AiPlanner_Defend_IsType)},
    {EXE_ROW(fn::ai::function_A1F1C0), "lanec_ai", "function_A1F1C0", GAME_STDCALL(function_A1F1C0)},
    {EXE_ROW(fn::ai::AiPlanner_Attack_IsType), "lanec_ai", "AiPlanner_Attack_IsType", GAME_STDCALL(AiPlanner_Attack_IsType)},
    {EXE_ROW(fn::ai::function_A1F2F0), "lanec_ai", "function_A1F2F0", GAME_STDCALL(function_A1F2F0)},
    {EXE_ROW(fn::ai::AiPlanner_Sell_IsType), "lanec_ai", "AiPlanner_Sell_IsType", GAME_STDCALL(AiPlanner_Sell_IsType)},
    {EXE_ROW(fn::ai::function_A1F480), "lanec_ai", "function_A1F480", GAME_STDCALL(function_A1F480)},
    {EXE_ROW(fn::ai::AiPlanner_Capture_IsType), "lanec_ai", "AiPlanner_Capture_IsType", GAME_STDCALL(AiPlanner_Capture_IsType)},
    {EXE_ROW(fn::ai::function_A1F5D0), "lanec_ai", "function_A1F5D0", GAME_STDCALL(function_A1F5D0)},
};
extern "C" const x32::Fn k3a_00A1B9F0 = GAME_REGISTERS(function_A1B9F0); extern "C" void k3_00A1B9F0(x32::Cpu& c) { k3a_00A1B9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1C6C0 = GAME_REGISTERS(function_A1C6C0); extern "C" void k3_00A1C6C0(x32::Cpu& c) { k3a_00A1C6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1C740 = GAME_REGISTERS(function_A1C740); extern "C" void k3_00A1C740(x32::Cpu& c) { k3a_00A1C740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1C790 = GAME_REGISTERS(function_A1C790); extern "C" void k3_00A1C790(x32::Cpu& c) { k3a_00A1C790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1DCE0 = GAME_REGISTERS(function_A1DCE0); extern "C" void k3_00A1DCE0(x32::Cpu& c) { k3a_00A1DCE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1EE00 = GAME_REGISTERS(function_A1EE00); extern "C" void k3_00A1EE00(x32::Cpu& c) { k3a_00A1EE00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
