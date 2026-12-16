// xaia24c40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia24c40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia24c40e {
namespace {
// A24C40
// to polish: 9 places without a name
void function_A24C40(Object_1* self, Object_1* object, Object_1* object2) {
    if (at<float>(object, 4) > 0.0f && at<float>(object, 8) > at<float>(self, 8)) exe::function_A23470(object, self);
    if (at<float>(object2, 4) > 0.0f && at<float>(object2, 8) > at<float>(object, 8)) exe::function_A23470(object2, object);
    if (at<float>(object, 4) > 0.0f && at<float>(object, 8) > at<float>(self, 8)) exe::function_A23470(object, self);
}

// A24CC0
void function_A24CC0(Object_2* self, s32 extra, s32 arg1, s32 arg2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    Object_4& local2 = argumentObject<Object_4>(10);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const s32 value4 = value * 52;
            auto* object = as<Object_6>(&self->items_0[value4]);
            if (at<float>(self, value4 + 4) > 0.0f && object->field_8 > at<float>(object, -44)) {
                value2 = value - 1;
            }
            else {
                value2 = value;
            }
            const s32 value5 = value3 * 52;
            const s32 value6 = value2 * 52;
            at<s32>(self, value5) = at<s32>(self, value6);
            auto* object2 = as<Object_3>(&self->items_0[value6]);
            auto* object3 = as<Object_3>(&self->items_0[value5]);
            object3->field_4 = object2->field_4;
            object3->field_8 = object2->field_8;
            object3->field_C = object2->field_C;
            object3->field_10 = object2->field_10;
            object3->field_14 = object2->field_14;
            object3->field_18 = object2->field_18;
            object3->field_1C = object2->field_1C;
            exe::function_A21D90(&object3->field_20, &object2->field_20);
            object3->field_20.field_10 = object2->field_20.field_10;
            value = value2 * 2 + 2;
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        auto* object4 = as<Object_7>(advance(self, arg1 * 52 + -52));
        const s32 value7 = value2 * 52;
        at<s32>(self, value7) = object4->field_0;
        auto* object5 = as<Object_3>(&self->items_0[value7]);
        object5->field_4 = object4->field_4;
        object5->field_8 = object4->field_8;
        object5->field_C = object4->field_C;
        object5->field_10 = object4->field_10;
        object5->field_14 = object4->field_14;
        object5->field_18 = object4->field_18;
        object5->field_1C = object4->field_1C;
        exe::function_A21D90(&object5->field_20, &object4->field_20);
        object5->field_20.field_10 = object4->field_20.field_10;
        value2 = arg1 - 1;
    }
    Object_5 local{};
    local.field_0 = arg2;
    local.field_4 = x3;
    local.field_8 = x4;
    local.field_C = x5;
    local.field_10 = x6;
    local.field_14 = x7;
    local.field_18 = x8;
    local.field_1C = x9;
    exe::function_A214F0(&local.field_20, &local2);
    local.field_20.field_10 = local2.field_10;
    const s32 value_0 = local.field_0;
    const s32 value_4 = bitsOf(local.field_4);
    const s32 value_8 = bitsOf(local.field_8);
    const s32 value_C = bitsOf(local.field_C);
    const s32 value_10 = bitsOf(local.field_10);
    const s32 value_14 = bitsOf(local.field_14);
    const s32 value_18 = bitsOf(local.field_18);
    const s32 value_1C = bitsOf(local.field_1C);
    const s32 value_02 = local.field_20.field_0;
    const s32 value_42 = local.field_20.field_4;
    const s32 value_82 = local.field_20.field_8;
    const s32 value_C2 = local.field_20.field_C;
    const s32 value_102 = bitsOf(local.field_20.field_10);
    exe::function_A235A0(self, value2, extra, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_02, value_42, value_82, value_C2, value_102);
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

// A24EC0
Object_9* function_A24EC0(Object_8* self, Object_8* object, Object_9* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
            object2->field_14 = self->field_14;
            object2->field_18 = self->field_18;
            object2->field_1C = self->field_1C;
            exe::function_A214F0(&object2->field_20, &self->field_20);
            object2->field_20.field_10 = self->field_20.field_10;
        }
        object2 = advance(object2, 52);
        self = advance(self, 52);
    }
}

// A24F90
void function_A24F90(Object_2* self, s32 extra, s32 arg1, float x2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    Object_4& local2 = argumentObject<Object_4>(10);
    exe::function_A23360(arg1, self);
    Object_10 local{};
    local.field_0 = x2;
    local.field_4 = x3;
    local.field_8 = x4;
    local.field_C = x5;
    local.field_10 = x6;
    local.field_14 = x7;
    local.field_18 = x8;
    local.field_1C = x9;
    exe::function_A214F0(&local.field_20, &local2);
    const s32 value = (extra - s32(addressOf(self))) / 52;
    const s32 value2 = value;
    local.field_20.field_10 = local2.field_10;
    const s32 value_0 = bitsOf(local.field_0);
    const s32 value_4 = bitsOf(local.field_4);
    const s32 value_8 = bitsOf(local.field_8);
    const s32 value_C = bitsOf(local.field_C);
    const s32 value_10 = bitsOf(local.field_10);
    const s32 value_14 = bitsOf(local.field_14);
    const s32 value_18 = bitsOf(local.field_18);
    const s32 value_1C = bitsOf(local.field_1C);
    const s32 value_02 = local.field_20.field_0;
    const s32 value_42 = local.field_20.field_4;
    const s32 value_82 = local.field_20.field_8;
    const s32 value_C2 = local.field_20.field_C;
    const s32 value_102 = bitsOf(local.field_20.field_10);
    exe::function_A24CC0(self, 0, value2, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_02, value_42, value_82, value_C2, value_102);
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

// A25350
Object_12* function_A25350(s32 arg1, s32 arg2, s32 arg3, Object_11* object, s32 arg5) {
    auto* allocate2 = as<Object_12>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_list_copy_construct(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// A253F0
Object_14* function_A253F0(s32 arg1, s32 arg2, s32 arg3, Object_13* object, s32 arg5) {
    auto* allocate2 = as<Object_14>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_list_copy_construct(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// A25520
void function_A25520(Object_15* self, s32 extra, Object_16* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
            self->field_14 = object->field_14;
            self->field_18 = object->field_18;
            self->field_1C = object->field_1C;
            exe::function_A214F0(&self->field_20, &object->field_20);
            self->field_20.field_10 = object->field_20.field_10;
        }
        --extra;
        self = advance(self, 52);
    }
}

// A25620
// to polish: 3 places without a name
void function_A25620(Object_1* self, Object_1* object, Object_1* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) / 52;
    const s32 value2 = value;
    if (value2 <= 40) {
        exe::function_A24C40(self, object, object2);
        return;
    }
    const s32 value3 = value2 + 1;
    const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
    const s32 value5 = value4 * 104;
    const s32 value6 = value4 * 52;
    auto* object3 = advance(self, value6);
    exe::function_A24C40(self, object3, advance(self, value5));
    exe::function_A24C40(s32(addressOf(object)) - value6, object, advance(object, value6));
    Object_1* object4 = pointer<Object_1>(s32(addressOf(object2)) - value6);
    exe::function_A24C40(s32(addressOf(object2)) - value5, object4, object2);
    exe::function_A24C40(object3, object, object4);
}

// A256B0
// to polish: 5 places without a name
void function_A256B0(Object_2* self, s32 extra, u32, u32) {
    const s32 value = (extra - s32(addressOf(self))) / 52;
    const s32 value2 = value;
    s32 value3 = value2 - (value2 >> 31) >> 1;
    Object_17 local{};
    if (value3 > 0) {
        auto* object = as<Object_18>(advance(self, value3 * 52 + 12));
        for (;;) {
            auto* object2 = advance(object, -52);
            local.field_0 = at<s32>(object, -64);
            local.field_4 = at<float>(object2, -8);
            local.field_8 = at<float>(object2, -4);
            local.field_C = object2->field_0;
            --value3;
            local.field_10 = object2->field_4;
            local.field_14 = object2->field_8;
            local.field_18 = object2->field_C;
            local.field_1C = object2->field_10;
            exe::function_A214F0(&local.field_20, &object2->field_14);
            local.field_20.field_10 = object2->field_14.field_10;
            const s32 value_0 = local.field_0;
            const s32 value_4 = bitsOf(local.field_4);
            const s32 value_8 = bitsOf(local.field_8);
            const s32 value_C = bitsOf(local.field_C);
            const s32 value_10 = bitsOf(local.field_10);
            const s32 value_14 = bitsOf(local.field_14);
            const s32 value_18 = bitsOf(local.field_18);
            const s32 value_1C = bitsOf(local.field_1C);
            const s32 value_02 = local.field_20.field_0;
            const s32 value_42 = local.field_20.field_4;
            const s32 value_82 = local.field_20.field_8;
            const s32 value_C2 = local.field_20.field_C;
            const s32 value_102 = bitsOf(local.field_20.field_10);
            exe::function_A24CC0(self, value3, value2, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_02, value_42, value_82, value_C2, value_102);
            if (value3 <= 0) break;
            object = object2;
        }
    }
}

// A25750
// to polish: 24 places without a name
void function_A25750(Object_19* self, Object_19* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_19>(&self->field_20.field_14);
        auto* object3 = as<Object_20>(&object2->field_C);
        Object_4 local{};
        for (; object2 != object; object2 = advance(object2, 52)) {
            const s32 value_0 = object2->field_0;
            const float x = at<float>(object3, -8);
            const float x2 = at<float>(object3, -4);
            const float x3 = at<float>(object3, 0);
            const float x4 = at<float>(object3, 4);
            const float x5 = at<float>(object3, 8);
            const float x6 = at<float>(object3, 12);
            const float x7 = at<float>(object3, 16);
            exe::function_A214F0(&local, &object3->field_14);
            local.field_10 = object3->field_14.field_10;
            if (x > 0.0f && x2 > self->field_8) {
                exe::function_A233F0(self, object2, &object3->field_14.field_14);
                self->field_0 = value_0;
                self->field_4 = x;
                self->field_8 = x2;
                self->field_C = x3;
                self->field_10 = x4;
                self->field_14 = x5;
                self->field_18 = x6;
                self->field_1C = x7;
                exe::function_A21D90(&self->field_20, &local);
                self->field_20.field_10 = local.field_10;
            }
            else {
                auto* object4 = object3;
                auto* object5 = object2;
                for (;;) {
                    object4 = advance(object4, -52);
                    if (!(x > 0.0f) || !(x2 > at<float>(object4, -4))) break;
                    object5->field_0 = at<s32>(object4, -12);
                    object5->field_4 = at<float>(object4, -8);
                    object5->field_8 = at<float>(object4, -4);
                    object5->field_C = at<float>(object4, 0);
                    object5->field_10 = at<float>(object4, 4);
                    object5->field_14 = at<float>(object4, 8);
                    object5->field_18 = at<float>(object4, 12);
                    object5->field_1C = at<float>(object4, 16);
                    exe::function_A21D90(&object5->field_20, &object4->field_14);
                    object5->field_20.field_10 = object4->field_14.field_10;
                    object5 = as<Object_19>(advance(object4, -12));
                }
                object5->field_0 = value_0;
                object5->field_4 = x;
                object5->field_8 = x2;
                object5->field_C = x3;
                object5->field_10 = x4;
                object5->field_14 = x5;
                object5->field_18 = x6;
                object5->field_1C = x7;
                exe::function_A21D90(&object5->field_20, &local);
                object5->field_20.field_10 = local.field_10;
            }
            const s32 value_4 = local.field_4;
            if (value_4 != 0) exe::free(value_4);
            object3 = advance(object3, 52);
        }
    }
}

// A26CD0
// to polish: 42 places without a name
void function_A26CD0(Object_21* self, Object_1* object, Object_1* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 52;
    const s32 value2 = value;
    auto* object3 = advance(object, (value2 - (value2 >> 31) >> 1) * 52);
    exe::function_A25620(object, object3, advance(object2, -52));
    auto* object4 = advance(object3, 52);
    if (object < object3) {
        auto* object5 = as<Object_22>(advance(object3, -44));
        while ((!(at<float>(object5, -4) > 0.0f) || !(object5->field_0 > object5->field_34)) && (!(object5->field_30 > 0.0f) || !(object5->field_34 > object5->field_0))) {
            object3 = advance(object3, -52);
            object5 = advance(object5, -52);
            if (object >= object3) break;
        }
    }
    bool leave = false;
    const s32 value3 = (s32(addressOf(object2) - addressOf(object4)) + 51) / 52;
    if (value3 >= 4) {
        bool leave2 = false;
        for (;;) {
            if (at<float>(object4, 4) > 0.0f && at<float>(object4, 8) > at<float>(object3, 8)) {
                leave = true;
                break;
            }
            const float x = at<float>(object3, 4);
            if (x > 0.0f && at<float>(object3, 8) > at<float>(object4, 8)) {
                leave = true;
                break;
            }
            if ((object4->field_38 > 0.0f && object4->field_3C > at<float>(object3, 8)) || (x > 0.0f && at<float>(object3, 8) > object4->field_3C)) {
                object4 = advance(object4, 52);
                leave = true;
                break;
            }
            if ((object4->field_6C > 0.0f && object4->field_70 > at<float>(object3, 8)) || (x > 0.0f && at<float>(object3, 8) > object4->field_70)) {
                object4 = advance(object4, 104);
                leave = true;
                break;
            }
            if ((object4->field_A0 > 0.0f && object4->field_A4 > at<float>(object3, 8)) || (x > 0.0f && at<float>(object3, 8) > object4->field_A4)) {
                break;
            }
            object4 = advance(object4, 208);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -156)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave && !leave2) {
            object4 = advance(object4, 156);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        while ((!(at<float>(object4, 4) > 0.0f) || !(at<float>(object4, 8) > at<float>(object3, 8))) && (!(at<float>(object3, 4) > 0.0f) || !(at<float>(object3, 8) > at<float>(object4, 8)))) {
            object4 = advance(object4, 52);
            if (object4 >= object2) break;
        }
    }
    auto* object6 = object3;
    auto* object7 = object4;
    Object_1* object8{};
    for (;;) {
        for (; object4 < object2; object4 = advance(object4, 52)) {
            if (!(at<float>(object3, 4) > 0.0f) || !(at<float>(object3, 8) > at<float>(object4, 8))) {
                if (at<float>(object4, 4) > 0.0f && at<float>(object4, 8) > at<float>(object3, 8)) break;
                object8 = advance(object7, 52);
                exe::function_A23470(object7, object4);
                object7 = object8;
            }
        }
        bool yes = object6 != object;
        if (object6 > object) {
            auto* object9 = as<Object_22>(advance(object6, -44));
            do {
                if (!(at<float>(object9, -4) > 0.0f) || !(object9->field_0 > at<float>(object3, 8))) {
                    if (at<float>(object3, 4) > 0.0f && at<float>(object3, 8) > object9->field_0) break;
                    object3 = advance(object3, -52);
                    exe::function_A23470(object3, advance(object9, -8));
                }
                object6 = advance(object6, -52);
                object9 = advance(object9, -52);
            } while (object < object6);
            yes = object6 != object;
        }
        Object_1* object10{};
        Object_1* object11{};
        if (yes) {
            object6 = advance(object6, -52);
            if (object4 != object2) {
                exe::function_A23470(object4, object6);
                object4 = advance(object4, 52);
                continue;
            }
            object11 = advance(object3, -52);
            if (object6 != object11) exe::function_A23470(object6, object11);
            object10 = advance(object7, -52);
            object3 = object11;
            object7 = object10;
        }
        else {
            if (object4 == object2) {
                self->field_4.address = addressOf(object7);
                self->field_0.address = addressOf(object3);
                return;
            }
            if (object7 != object4) exe::function_A23470(object3, object7);
            object7 = advance(object7, 52);
            auto* object12 = advance(object3, 52);
            auto* object13 = advance(object4, 52);
            object11 = object3;
            object10 = object4;
            object4 = object13;
            object3 = object12;
        }
        exe::function_A23470(object11, object10);
    }
}

// A27090
void* function_A27090(u32 value, Object_15* object, s32 arg2, Object_16* object2) {
    exe::function_A25520(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 52));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A24C40), "auto_ai", "function_A24C40", GAME_REGISTERS(function_A24C40)},
    {EXE_ROW(fn::AI::fn_A24CC0), "auto_ai", "function_A24CC0", GAME_REGISTERS(function_A24CC0)},
    {EXE_ROW(fn::AI::fn_A24EC0), "auto_ai", "function_A24EC0", GAME_REGISTERS(function_A24EC0)},
    {EXE_ROW(fn::AI::fn_A24F90), "auto_ai", "function_A24F90", GAME_REGISTERS(function_A24F90)},
    {EXE_ROW(fn::ai::function_A25350), "auto_ai", "function_A25350", GAME_STDCALL(function_A25350)},
    {EXE_ROW(fn::ai::function_A253F0), "auto_ai", "function_A253F0", GAME_STDCALL(function_A253F0)},
    {EXE_ROW(fn::AI::fn_A25520), "auto_ai", "function_A25520", GAME_REGISTERS(function_A25520)},
    {EXE_ROW(fn::AI::fn_A25620), "auto_ai", "function_A25620", GAME_REGISTERS(function_A25620)},
    {EXE_ROW(fn::AI::fn_A256B0), "auto_ai", "function_A256B0", GAME_REGISTERS(function_A256B0)},
    {EXE_ROW(fn::AI::fn_A25750), "auto_ai", "function_A25750", GAME_REGISTERS(function_A25750)},
    {EXE_ROW(fn::AI::fn_A26CD0), "auto_ai", "function_A26CD0", GAME_REGISTERS(function_A26CD0)},
    {EXE_ROW(fn::AI::fn_A27090), "auto_ai", "function_A27090", GAME_MEMBER(function_A27090)},
};
extern "C" const x32::Fn k3a_00A24C40 = GAME_REGISTERS(function_A24C40); extern "C" void k3_00A24C40(x32::Cpu& c) { k3a_00A24C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A24CC0 = GAME_REGISTERS(function_A24CC0); extern "C" void k3_00A24CC0(x32::Cpu& c) { k3a_00A24CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A24EC0 = GAME_REGISTERS(function_A24EC0); extern "C" void k3_00A24EC0(x32::Cpu& c) { k3a_00A24EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A24F90 = GAME_REGISTERS(function_A24F90); extern "C" void k3_00A24F90(x32::Cpu& c) { k3a_00A24F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A25520 = GAME_REGISTERS(function_A25520); extern "C" void k3_00A25520(x32::Cpu& c) { k3a_00A25520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A25620 = GAME_REGISTERS(function_A25620); extern "C" void k3_00A25620(x32::Cpu& c) { k3a_00A25620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A256B0 = GAME_REGISTERS(function_A256B0); extern "C" void k3_00A256B0(x32::Cpu& c) { k3a_00A256B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A25750 = GAME_REGISTERS(function_A25750); extern "C" void k3_00A25750(x32::Cpu& c) { k3a_00A25750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A26CD0 = GAME_REGISTERS(function_A26CD0); extern "C" void k3_00A26CD0(x32::Cpu& c) { k3a_00A26CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A27090 = GAME_MEMBER(function_A27090); extern "C" void k3_00A27090(x32::Cpu& c) { k3a_00A27090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
