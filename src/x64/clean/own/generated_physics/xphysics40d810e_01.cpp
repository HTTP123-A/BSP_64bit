// xphysics40d810e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics40d810e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysics40d810e {
namespace {
// 40D810
Bad_alloc_std* Unwind_0040d810(Bad_alloc_std* self, s32 arg1) {
    exe::exception(self, arg1);
    self->field_0 = kTable_bad_alloc_std;
    return self;
}

// 40EEF0
void DYN_Vector4_SetCapacity(s32 extra, Object_2* object) {
    object->field_8 = extra;
    auto* child_0 = object->field_0.get();
    object->field_0.address = addressOf(exe::operator_new((highProductUnsigned(u32(extra), 4u) != 0u ? -1 : 0) | extra * 4));
    for (s32 i = 0; i < object->field_4; ++i) object->field_0.get()[i] = child_0[i];
    if (child_0) exe::free(child_0);
}

// 446EF0
// to polish: 2 places without a name
Object_4* function_446EF0(Object_3* self, Object_4* object, s32 arg2, Object_5* object2, s32 arg4, Object_5* object3) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = advance(object2, s32((addressOf(child_8) - addressOf(object3)) & ~7u));
        Object_6* object5 = pointer<Object_6>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; object3 = advance(object3, 8)) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3) + 4)) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}

// 6F9AC0
void ConvexObject_ReadU16Array(ConvexObject* self, Ref<u16>* to, Object_9* object) {
    Object_9 local{};
    local.field_0.address = addressOf(object);
    auto* child_0 = local.field_0.get();
    exe::StructuredNode_ReadU32ToOutParam(self, child_0);
    auto* child_02 = child_0->field_0.get();
    (*to).address = addressOf(exe::operator_new((highProductUnsigned(addressOf(child_02), 2u) != 0u ? -1 : 0) | s32(addressOf(child_02)) * 2));
    for (s32 i = 0; i < s32(child_0->field_0.address); ++i) {
        exe::StructuredNode_ReadU32ToOutParam(self, &local);
        (*to).get()[i] = part<u16>(local.field_0, 0);
    }
}

// 6F9B20
ConvexObject* ConvexObject_ReadRecord14(ConvexObject* self, Object_10* object) {
    Object_9 local{};
    exe::StructuredNode_ReadU32ToOutParam(self, &local);
    object->field_0 = part<u16>(local.field_0, 0);
    exe::StructuredNode_ReadU32ToOutParam(self, &local);
    object->field_2 = part<u16>(local.field_0, 0);
    exe::StructuredNode_ReadU32ToOutParam(self, &local);
    object->field_4 = part<u16>(local.field_0, 0);
    exe::StructuredNode_ReadU32ToOutParam(self, &local);
    object->field_6 = part<u16>(local.field_0, 0);
    exe::StructuredNode_ReadU32ToOutParam(self, &local);
    return self;
}

// 6F9CD0
ConvexObject* ConvexObject_Construct(ConvexObject* self) {
    exe::ResourceItem_ConstructReferenceBase(self);
    self->flags = kTable_ConvexObject;
    exe::function_C32D50(&self->field_C);
    return self;
}

// 6F9D20
s32 ReturnZero_PopEight(u32, u32) {
    return 0;
}

// 6F9D40
bool ConvexObject_IsKindOf(s32 arg1) {
    auto* object = pointer<Object_11>(game::exe::var::physics::kinds);
    for (;;) {
        if (object->field_0 == arg1) return true;
        object = advance(object, 4);
        if (object == pointer<Object_11>(game::exe::var::physics::kindsEnd)) return false;
    }
}

// 6F9D70
void ConvexObject_Destruct(ConvexObject* self) {
    self->flags = kTable_ConvexObject;
    exe::DYN_ConvexHull_Destroy(&self->field_C);
    exe::ResourceItem_DestroyReferenceBase(self);
}

// 6F9EE0
// to polish: 7 places without a name
void ConvexObject_ComputeBounds(ConvexObject* self, s32 arg1, s32 arg2) {
    s32 value{};
    float x{};
    float x_1C{};
    float x2{};
    float x_20{};
    float x3{};
    float x_24{};
    if (arg2 < 4) {
        value = 0;
        x2 = 3.4028235e+38f;
        x_1C = -3.4028235e+38f;
        x_20 = -3.4028235e+38f;
        x3 = 3.4028235e+38f;
        x_24 = -3.4028235e+38f;
        x = 3.4028235e+38f;
    }
    else {
        s32 value2 = (u32(arg2 - 4) >> 2) + 1;
        Object_12* object = pointer<Object_12>(arg1 + 8);
        value = value2 * 4;
        x2 = 3.4028235e+38f;
        x3 = 3.4028235e+38f;
        x = 3.4028235e+38f;
        x_1C = -3.4028235e+38f;
        x_20 = -3.4028235e+38f;
        x_24 = -3.4028235e+38f;
        for (;;) {
            float x4 = at<float>(object, -8);
            if (x2 > x4) x2 = x4;
            float x5 = at<float>(object, -4);
            if (x3 > x5) x3 = x5;
            float x_0 = object->field_0;
            if (x > x_0) x = x_0;
            if (!(x4 > x_1C)) x4 = x_1C;
            if (!(x5 > x_20)) x5 = x_20;
            if (!(x_0 > x_24)) x_0 = x_24;
            float x_4 = object->field_4;
            if (x2 > x_4) x2 = x_4;
            float x_8 = object->field_8;
            if (x3 > x_8) x3 = x_8;
            float x_C = object->field_C;
            if (x > x_C) x = x_C;
            if (!(x_4 > x4)) x_4 = x4;
            if (!(x_8 > x5)) x_8 = x5;
            if (!(x_C > x_0)) x_C = x_0;
            float x_10 = object->field_10;
            if (x2 > x_10) x2 = x_10;
            float x_14 = object->field_14;
            if (x3 > x_14) x3 = x_14;
            float x_18 = object->field_18;
            if (x > x_18) x = x_18;
            if (!(x_10 > x_4)) x_10 = x_4;
            if (!(x_14 > x_8)) x_14 = x_8;
            if (!(x_18 > x_C)) x_18 = x_C;
            x_1C = object->field_1C;
            if (x2 > x_1C) x2 = x_1C;
            x_20 = object->field_20;
            if (x3 > x_20) x3 = x_20;
            x_24 = object->field_24;
            if (x > x_24) x = x_24;
            if (!(x_1C > x_10)) x_1C = x_10;
            if (!(x_20 > x_14)) x_20 = x_14;
            if (!(x_24 > x_18)) x_24 = x_18;
            object = advance(object, 48);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    if (value < arg2) {
        Object_13* object2 = pointer<Object_13>(arg1 + value * 12 + 8);
        s32 value4 = arg2 - value;
        for (;;) {
            const float x6 = at<float>(object2, -8);
            if (x2 > x6) x2 = x6;
            const float x7 = at<float>(object2, -4);
            if (x3 > x7) x3 = x7;
            const float x_02 = object2->field_0;
            if (x > x_02) x = x_02;
            if (x6 > x_1C) x_1C = x6;
            if (x7 > x_20) x_20 = x7;
            if (x_02 > x_24) x_24 = x_02;
            object2 = advance(object2, 12);
            const s32 value5 = value4 - 1;
            if (value4 == 1) break;
            value4 = value5;
        }
    }
    self->field_14 = (x_1C + x2) * 0.5f;
    self->field_18 = (x_20 + x3) * 0.5f;
    self->field_1C = (x_24 + x) * 0.5f;
    self->field_20 = (x_1C - x2) * 0.5f;
    self->field_24 = (x_20 - x3) * 0.5f;
    self->field_28 = 0.5f * (x_24 - x);
}

// 6FA7F0
// to polish: 2 places without a name
void Unknown_ConvexPayloadArrays_Read_6FA7F0(Unknown* self, s32* to, Object_9* object) {
    Object_9 local{};
    local.field_4.address = addressOf(to);
    exe::StructuredNode_ReadU32ToOutParam(self, object);
    auto* child_0 = object->field_0.get();
    const u32 value = (highProductUnsigned(addressOf(child_0), 32u) != 0u ? -1 : 0) | s32(addressOf(child_0)) * 32;
    const u32 value2 = value + 4;
    auto* new_ = as<Object_9>(exe::operator_new((value2 < value ? -1 : 0) | value2));
    local.field_0.address = addressOf(new_);
    s32 value3{};
    if (!new_) {
        value3 = 0;
    }
    else {
        value3 = addressOf(&new_->field_4);
        new_->field_0.address = addressOf(child_0);
        exe::function_BF7CD1(value3, 32, child_0, kFunction_ConvexHullArrays_Construct, kFunction_ConvexHullArrays_Destruct);
    }
    *to = value3;
    if (s32(object->field_0.address) > 0) {
        s32 value4 = 0;
        s32 value5 = 0;
        for (;;) {
            Object_15* object2 = pointer<Object_15>(*to + value4);
            const s32 value6 = addressOf(advance(object2, 4));
            exe::StructuredNodeHandle_ReadFloat(exe::StructuredNodeHandle_ReadFloat(exe::StructuredNodeHandle_ReadFloat(self, value6), value6 + 4), value6 + 8);
            exe::ConvexObject_ReadU16Array(self, advance(object2, 16), &local);
            object2->field_1C = part<u16>(local.field_0, 0);
            exe::ConvexObject_ReadU16Array(self, &object2->field_14, &local);
            exe::ConvexObject_ReadU16Array(self, &object2->field_18, &local);
            ++value5;
            value4 += 32;
            if (value5 >= s32(object->field_0.address)) break;
            to = local.field_4.get();
        }
    }
}

// 6FA910
// to polish: 2 places without a name
void Unknown_ConvexPayloadArrays_Read_6FA910(Unknown* self, s32* to, Object_9* object) {
    Object_9 local{};
    local.field_4.address = addressOf(to);
    exe::StructuredNode_ReadU32ToOutParam(self, object);
    auto* child_0 = object->field_0.get();
    const u32 value = (highProductUnsigned(addressOf(child_0), 32u) != 0u ? -1 : 0) | s32(addressOf(child_0)) * 32;
    const u32 value2 = value + 4;
    auto* new_ = as<Object_9>(exe::operator_new((value2 < value ? -1 : 0) | value2));
    local.field_0.address = addressOf(new_);
    s32 value3{};
    if (!new_) {
        value3 = 0;
    }
    else {
        value3 = addressOf(&new_->field_4);
        new_->field_0.address = addressOf(child_0);
        exe::function_BF7CD1(value3, 32, child_0, kFunction_ConvexHullArrays2_Construct, kFunction_ConvexHullArrays2_Destruct);
    }
    *to = value3;
    if (s32(object->field_0.address) > 0) {
        s32 value4 = 0;
        s32 value5 = 0;
        for (;;) {
            Object_17* object2 = pointer<Object_17>(*to + value4);
            const s32 value6 = addressOf(advance(object2, 4));
            exe::StructuredNodeHandle_ReadFloat(exe::StructuredNodeHandle_ReadFloat(exe::StructuredNodeHandle_ReadFloat(self, value6), value6 + 4), value6 + 8);
            exe::ConvexObject_ReadU16Array(self, advance(object2, 20), &local);
            object2->field_1C = part<u16>(local.field_0, 0);
            exe::ConvexObject_ReadU16Array(self, &object2->field_18, &local);
            ++value5;
            value4 += 32;
            if (value5 >= s32(object->field_0.address)) break;
            to = local.field_4.get();
        }
    }
}

// ---- functions whose arguments come in registers
void enter_40EEF0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_SetCapacity(incoming<s32>(c.eax), incoming<Object_2*>(c.esi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::Unwind_0040d810), "auto_physics", "Unwind_0040d810", GAME_MEMBER(Unwind_0040d810)},
    {s32(game::exe::fn::other::DYN_Vector4_SetCapacity_0040EEF0), "auto_physics", "DYN_Vector4_SetCapacity", enter_40EEF0},
    {EXE_ROW(fn::physics::function_446EF0), "auto_physics", "function_446EF0", GAME_MEMBER(function_446EF0)},
    {EXE_ROW(fn::other::BSP_ConvexObject_ReadU16Array), "auto_physics", "ConvexObject_ReadU16Array", GAME_REGISTERS(ConvexObject_ReadU16Array)},
    {EXE_ROW(fn::other::BSP_ConvexObject_ReadRecord14), "auto_physics", "ConvexObject_ReadRecord14", GAME_REGISTERS(ConvexObject_ReadRecord14)},
    {EXE_ROW(fn::physics::ConvexObject_Construct), "auto_physics", "ConvexObject_Construct", GAME_MEMBER(ConvexObject_Construct)},
    {EXE_ROW(fn::physics::ReturnZero_PopEight), "auto_physics", "ReturnZero_PopEight", GAME_STDCALL(ReturnZero_PopEight)},
    {EXE_ROW(fn::physics::ConvexObject_IsKindOf), "auto_physics", "ConvexObject_IsKindOf", GAME_STDCALL(ConvexObject_IsKindOf)},
    {EXE_ROW(fn::physics::ConvexObject_Destruct), "auto_physics", "ConvexObject_Destruct", GAME_MEMBER(ConvexObject_Destruct)},
    {EXE_ROW(fn::other::BSP_ConvexObject_ComputeBounds), "auto_physics", "ConvexObject_ComputeBounds", GAME_MEMBER(ConvexObject_ComputeBounds)},
    {EXE_ROW(fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa7f0), "auto_physics", "Unknown_ConvexPayloadArrays_Read_6FA7F0", GAME_REGISTERS(Unknown_ConvexPayloadArrays_Read_6FA7F0)},
    {EXE_ROW(fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa910), "auto_physics", "Unknown_ConvexPayloadArrays_Read_6FA910", GAME_REGISTERS(Unknown_ConvexPayloadArrays_Read_6FA910)},
};
extern "C" const x32::Fn k3a_006F9AC0 = GAME_REGISTERS(ConvexObject_ReadU16Array); extern "C" void k3_006F9AC0(x32::Cpu& c) { k3a_006F9AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F9B20 = GAME_REGISTERS(ConvexObject_ReadRecord14); extern "C" void k3_006F9B20(x32::Cpu& c) { k3a_006F9B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F9EE0 = GAME_MEMBER(ConvexObject_ComputeBounds); extern "C" void k3_006F9EE0(x32::Cpu& c) { k3a_006F9EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FA7F0 = GAME_REGISTERS(Unknown_ConvexPayloadArrays_Read_6FA7F0); extern "C" void k3_006FA7F0(x32::Cpu& c) { k3a_006FA7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006FA910 = GAME_REGISTERS(Unknown_ConvexPayloadArrays_Read_6FA910); extern "C" void k3_006FA910(x32::Cpu& c) { k3a_006FA910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
