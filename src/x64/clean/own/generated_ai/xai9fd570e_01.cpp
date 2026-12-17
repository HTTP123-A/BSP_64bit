// xai9fd570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9fd570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9fd570e {
namespace {
// 9FEC40
bool AiKey4_Less(Object_12* lhs, Object_13* rhs) {
    const u32 value_0 = lhs->field_0;
    const u32 value_02 = rhs->field_0;
    if (value_0 < value_02) return true;
    if (value_0 <= value_02) {
        const s32 value_4 = lhs->field_4;
        const s32 value_42 = rhs->field_4;
        if (value_4 < value_42) return true;
        if (value_4 <= value_42) {
            const u32 value_8 = lhs->field_8;
            const u32 value_82 = rhs->field_8;
            if (value_8 < value_82 || (value_8 <= value_82 && lhs->field_C < rhs->field_C)) return true;
        }
    }
    return false;
}

// 9FF4F0
s32 function_9FF4F0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 120u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 120)));
}

// A00370
// to polish: block left with break
Object_18* function_A00370(Object_16* self, Object_17* object) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 value_0 = object->field_0;
        s32 value_4{};
        u32 value_C{};
        u32 value_14{};
        Object_18* child_0{};
        u32 value_8{};
        s32 value_10{};
        do {
            do {
                value_C = child_42->field_C;
                if (value_C < value_0) {
                    child_42 = child_42->field_8.get();
                }
                else {
                    if (value_C <= value_0) {
                        value_10 = child_42->field_10;
                        value_4 = object->field_4;
                        if (value_10 < value_4) {
                            child_42 = child_42->field_8.get();
                            break;
                        }
                        if (value_10 <= value_4) {
                            value_14 = child_42->field_14;
                            value_8 = object->field_8;
                            if (value_14 < value_8 || (value_14 <= value_8 && child_42->field_18 < object->field_C)) {
                                child_42 = child_42->field_8.get();
                                break;
                            }
                        }
                    }
                    child_0 = child_42->field_0.get();
                    child_4 = child_42;
                    child_42 = child_0;
                }
            } while (false);
        } while (child_42->field_21 == 0);
    }
    return child_4;
}

// A00810
// to polish: 6 places without a name
Object_19* function_A00810(Object_19* object, Object_19* object2, Object_20* object3) {
    while (object != object2) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object = advance(object, 32);
        at<float>(object, -24) = object3->field_8;
        at<u8>(object, -20) = object3->field_C;
        at<s32>(object, -16) = object3->field_10;
        at<float>(object, -12) = object3->field_14;
        at<float>(object, -8) = object3->field_18;
        at<s32>(object, -4) = object3->field_1C;
    }
    return object;
}

// A00A00
// to polish: 12 places without a name
void function_A00A00(Object_21* object, Object_21* object2, Object_22* object3) {
    while (object != object2) {
        part<s32>(object3->items_0, 0) = object->field_0;
        part<float>(object3->items_0, 4) = object->field_4;
        object = advance(object, 32);
        object3 = advance(object3, 32);
        at<float>(object3, -24) = at<float>(object, -24);
        at<u8>(object3, -20) = at<u8>(object, -20);
        at<s32>(object3, -16) = at<s32>(object, -16);
        at<float>(object3, -12) = at<float>(object, -12);
        at<float>(object3, -8) = at<float>(object, -8);
        at<s32>(object3, -4) = at<s32>(object, -4);
    }
}

// A00BF0
// to polish: 2 places without a name
void function_A00BF0(Object_23* object, Object_23* object2, Object_24* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -32);
            --object3;
            object3->field_0 = at<s32>(object2, -32);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            object3->field_14 = object4->field_14;
            object3->field_18 = object4->field_18;
            object3->field_1C = object4->field_1C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// A00F60
Object_26* function_A00F60(Object_25* self, Object_25* object, Object_26* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
            object2->field_14 = self->field_14;
            object2->field_18 = self->field_18;
            object2->field_1C = self->field_1C;
        }
        object2 = advance(object2, 32);
    }
    return object2;
}

// A01770
s32 function_A01770(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_9FF7C0(0, arg1, arg2, arg3, arg3, 0, 0);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// A01870
void function_A01870(Object_27* self, s32 i, Object_28* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
            self->field_14 = object->field_14;
            self->field_18 = object->field_18;
            self->field_1C = object->field_1C;
        }
        self = advance(self, 32);
    }
}

// A025A0
void* function_A025A0(Object_21* object, Object_21* object2, Object_22* object3) {
    exe::function_A00A00(object, object2, object3);
    return as<void>(advance(object3, (s32(addressOf(object2) - addressOf(object)) >> 5) * 32));
}

// A038C0
void Ai_ForcedTargetWeightClear() {
    exe::function_A01340(game::exe::var::data::data_F8A734, g_F8A738->field_4);
    auto* object_29 = g_F8A738.get();
    object_29->field_4.address = addressOf(object_29);
    auto* object_292 = g_F8A738.get();
    g_F8A73C = 0;
    object_292->field_0.address = addressOf(object_292);
    auto* object_293 = g_F8A738.get();
    object_293->field_8.address = addressOf(object_293);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AiKey4_Less), "auto_ai", "AiKey4_Less", GAME_STDCALL(AiKey4_Less)},
    {EXE_ROW(fn::AI::fn_9FF4F0), "auto_ai", "function_9FF4F0", GAME_MEMBER(function_9FF4F0)},
    {EXE_ROW(fn::AI::fn_A00370), "auto_ai", "function_A00370", GAME_MEMBER(function_A00370)},
    {EXE_ROW(fn::AI::fn_A00810), "auto_ai", "function_A00810", GAME_CDECL(function_A00810)},
    {EXE_ROW(fn::AI::fn_A00A00), "auto_ai", "function_A00A00", GAME_CDECL(function_A00A00)},
    {EXE_ROW(fn::AI::fn_A00BF0), "auto_ai", "function_A00BF0", GAME_CDECL(function_A00BF0)},
    {EXE_ROW(fn::AI::fn_A00F60), "auto_ai", "function_A00F60", GAME_REGISTERS(function_A00F60)},
    {EXE_ROW(fn::AI::fn_A01770), "auto_ai", "function_A01770", GAME_CDECL(function_A01770)},
    {EXE_ROW(fn::AI::fn_A01870), "auto_ai", "function_A01870", GAME_REGISTERS(function_A01870)},
    {EXE_ROW(fn::AI::fn_A025A0), "auto_ai", "function_A025A0", GAME_CDECL(function_A025A0)},
    {EXE_ROW(fn::ai::BSP_Ai_ForcedTargetWeightClear), "auto_ai", "Ai_ForcedTargetWeightClear", GAME_STDCALL(Ai_ForcedTargetWeightClear)},
};
extern "C" const x32::Fn k3a_009FEC40 = GAME_STDCALL(AiKey4_Less); extern "C" void k3_009FEC40(x32::Cpu& c) { k3a_009FEC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FF4F0 = GAME_MEMBER(function_9FF4F0); extern "C" void k3_009FF4F0(x32::Cpu& c) { k3a_009FF4F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01770 = GAME_CDECL(function_A01770); extern "C" void k3_00A01770(x32::Cpu& c) { k3a_00A01770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A025A0 = GAME_CDECL(function_A025A0); extern "C" void k3_00A025A0(x32::Cpu& c) { k3a_00A025A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A038C0 = GAME_STDCALL(Ai_ForcedTargetWeightClear); extern "C" void k3_00A038C0(x32::Cpu& c) { k3a_00A038C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00370 = GAME_MEMBER(function_A00370); extern "C" void k3_00A00370(x32::Cpu& c) { k3a_00A00370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00810 = GAME_CDECL(function_A00810); extern "C" void k3_00A00810(x32::Cpu& c) { k3a_00A00810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00A00 = GAME_CDECL(function_A00A00); extern "C" void k3_00A00A00(x32::Cpu& c) { k3a_00A00A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00BF0 = GAME_CDECL(function_A00BF0); extern "C" void k3_00A00BF0(x32::Cpu& c) { k3a_00A00BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00F60 = GAME_REGISTERS(function_A00F60); extern "C" void k3_00A00F60(x32::Cpu& c) { k3a_00A00F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01870 = GAME_REGISTERS(function_A01870); extern "C" void k3_00A01870(x32::Cpu& c) { k3a_00A01870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
