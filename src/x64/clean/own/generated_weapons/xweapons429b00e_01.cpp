// xweapons429b00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons429b00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons429b00e {
namespace {
// 429B00
void VoiceDataPayload_WriteBits(VoiceDataPayload* self, Object_2* payload) {
    Object_3 local2{};
    local2.field_0.address = addressOf(payload);
    auto* child_0 = local2.field_0.get();
    auto* child_02 = child_0->field_0.get();
    Object_3 local{};
    local.field_4 = child_0->field_4;
    local.field_0.address = addressOf(child_02);
    exe::BitCursor_WriteBits(self, &local, 64);
    const s32 value_C = child_0->field_C;
    s32 value{};
    if (value_C == 0) {
        value = 0;
    }
    else {
        const s32 value2 = (child_0->field_10 - value_C) / 10;
        value = u8(value2);
    }
    part<u8>(local2.field_0, 0) = u8(value);
    exe::BitCursor_WriteBits(self, &local2, 8);
    if (u8(value) != 0) {
        s32 value3 = u8(value);
        s32 value4 = 0;
        s32 value5 = 0;
        for (;;) {
            const s32 value_C2 = child_0->field_C;
            exe::BitCursor_WriteBits(self, child_0->field_C + value5, 80);
            ++value4;
            value5 += 10;
            const s32 value6 = value3 - 1;
            if (value3 == 1) break;
            value3 = value6;
        }
    }
}

// 429E50
Object_5* function_429E50(Object_4* self, Object_5* object, Object_4* object2, s32 arg3, Object_4* object3, s32 arg5) {
    if (arg3 != arg5) self->field_8 = exe::STL_Pod10Range_Copy(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0.address = addressOf(object2);
    return object;
}

// 429EB0
s32 function_429EB0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Pod10Range_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 10;
}

// 42A380
Object_5* function_42A380(Object_4* self, u32 arg1, Object_4* object, s32 arg3, s32 arg4) {
    Object_5& local = argumentObject<Object_5>(2);
    const s32 value_4 = self->field_4;
    Object_5* object2{};
    if (value_4 == 0) {
        object2 = nullptr;
    }
    else {
        Object_5* object3 = pointer<Object_5>((self->field_8 - value_4) / 10);
        object2 = object3;
    }
    if (addressOf(object2) < arg1) {
        s32 value{};
        if (value_4 == 0) {
            value = 0;
        }
        else {
            const s32 value2 = (self->field_8 - value_4) / 10;
            value = value2;
        }
        const s32 value_8 = self->field_8;
        return exe::STL_Pod10Vector_InsertN(self, self, value_8, s32(arg1) - value, &local);
    }
    if (value_4 == 0) return object2;
    const s32 value_82 = self->field_8;
    Object_5* object4 = pointer<Object_5>((value_82 - value_4) / 10);
    auto* object5 = object4;
    if (arg1 >= addressOf(object5)) return object5;
    const s32 value_42 = self->field_4;
    const s32 value3 = value_42 + s32(arg1 * 10);
    local.field_4 = value_42;
    auto* result = exe::function_429E50(self, &local, self, value3, self, value_82);
    return result;
}

// 42A480
void VoiceDataPayload_ReadBits(VoiceDataPayload* self, Object_6* payload) {
    Object_7 local2{};
    local2.field_0.address = addressOf(payload);
    Object_7 local{};
    exe::BitCursor_ReadBits(self, &local, 64);
    auto* child_0 = local2.field_0.get();
    const s32 value_4 = local.field_4;
    child_0->field_0.address = local.field_0.address;
    child_0->field_4 = value_4;
    part<u8>(local2.field_0, 0) = 0;
    exe::BitCursor_ReadBits(self, &local2, 8);
    const s32 value = part<u8>(local2.field_0, 0);
    u32 value2 = u8(value);
    auto* object = &child_0->field_8;
    exe::function_42A380(object, value2, 0, 0, 0);
    if (u8(value) != 0) {
        s32 value3 = 0;
        s32 value4 = 0;
        for (;;) {
            exe::BitCursor_ReadBits(self, &local, 80);
            const s32 value_42 = object->field_4;
            const s32 value_43 = local.field_4;
            Object_8* object2 = pointer<Object_8>(object->field_4 + value4);
            object2->field_0.address = local.field_0.address;
            const s32 value_8 = local.field_8;
            ++value3;
            value4 += 10;
            const u32 value5 = value2 - 1;
            object2->field_4 = value_43;
            object2->field_8 = u16(value_8);
            if (value2 == 1u) break;
            value2 = value5;
        }
    }
}

// 42ECA0
ObserverRef* ObserverRef_Set(ObserverRef* self, Observer* object) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != object) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(object);
        if (object) exe::Observer_RegisterPair(object, self);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_VoiceDataPayload_WriteBits), "auto_weapons", "VoiceDataPayload_WriteBits", GAME_MEMBER(VoiceDataPayload_WriteBits)},
    {EXE_ROW(fn::weapons::fn_429E50), "auto_weapons", "function_429E50", GAME_MEMBER(function_429E50)},
    {EXE_ROW(fn::weapons::fn_429EB0), "auto_weapons", "function_429EB0", GAME_MEMBER(function_429EB0)},
    {EXE_ROW(fn::weapons::fn_42A380), "auto_weapons", "function_42A380", GAME_MEMBER(function_42A380)},
    {EXE_ROW(fn::weapons::BSP_VoiceDataPayload_ReadBits), "auto_weapons", "VoiceDataPayload_ReadBits", GAME_MEMBER(VoiceDataPayload_ReadBits)},
    {EXE_ROW(fn::other::BSP_ObserverRef_Set_0042ECA0), "auto_weapons", "ObserverRef_Set", GAME_MEMBER(ObserverRef_Set)},
};
extern "C" const x32::Fn k3a_00429B00 = GAME_MEMBER(VoiceDataPayload_WriteBits); extern "C" void k3_00429B00(x32::Cpu& c) { k3a_00429B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429E50 = GAME_MEMBER(function_429E50); extern "C" void k3_00429E50(x32::Cpu& c) { k3a_00429E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429EB0 = GAME_MEMBER(function_429EB0); extern "C" void k3_00429EB0(x32::Cpu& c) { k3a_00429EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A380 = GAME_MEMBER(function_42A380); extern "C" void k3_0042A380(x32::Cpu& c) { k3a_0042A380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042A480 = GAME_MEMBER(VoiceDataPayload_ReadBits); extern "C" void k3_0042A480(x32::Cpu& c) { k3a_0042A480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042ECA0 = GAME_MEMBER(ObserverRef_Set); extern "C" void k3_0042ECA0(x32::Cpu& c) { k3a_0042ECA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
