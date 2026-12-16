// xsharedc301f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc301f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedc301f0e {
namespace {
// C301F0
s32 function_C301F0() {
    return g_109E9D4;
}

// C30200
s32 function_C30200() {
    return g_109E9E4;
}

// C30900
s32* zero_word(s32* word2) {
    *word2 = 0;
    return word2;
}

// C31F40
Object_2* function_C31F40(Object_1* self, Object_2* object) {
    auto* child_4 = self->field_4.get();
    object->field_0 = child_4->field_0;
    const s32 value_8 = child_4->field_8;
    object->field_4 = child_4->field_4;
    object->field_8 = value_8;
    return object;
}

// C336C0
void function_C336C0(Object_4* self, Object_5* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_10;
    self->field_10 = object->field_14;
    self->field_14 = object->field_18;
    self->field_18 = object->field_20;
    self->field_1C = object->field_24;
    self->field_20 = object->field_28;
    self->field_24 = object->field_30;
    self->field_28 = object->field_34;
    self->field_2C = object->field_38;
}

// C36800
Object_6* function_C36800(Object_6* object, s32 arg1, s32 arg2, s32 arg3) {
    object->field_0 = arg2;
    object->field_4 = arg3;
    object->field_8 = arg1;
    return object;
}

// C36850
Vec3* function_C36850(Vec3* self, Vec3* to, Vec3* to2) {
    const float z = to->z;
    float z2 = self->z;
    if (z > z2) z2 = z;
    const float y = to->y;
    float y2 = self->y;
    if (y > y2) y2 = y;
    const float x = to->x;
    const float x2 = self->x;
    if (!(x > x2)) {
        to2->x = x2;
        to2->y = y2;
        to2->z = z2;
        return to2;
    }
    to2->x = x;
    to2->y = y2;
    to2->z = z2;
    return to2;
}

// C38970
Object_8* function_C38970(SphereShape_Dyn* self, Object_8* object, Object_9* object2, Object_10* object3) {
    const double value_210 = self->field_210;
    const double value = object2->field_8 * value_210 + object3->field_28;
    const double value2 = value_210 * object2->field_10 + object3->field_2C;
    object->field_0 = object3->field_24 + object2->field_0 * value_210;
    object->field_8 = value;
    object->field_10 = value2;
    return object;
}

// C43EA0
Object_12* function_C43EA0(Object_11* self, Object_12* out, float t) {
    auto* child_4 = self->field_4.get();
    auto* object = as<Object_14>(&child_4->field_84);
    const float x_84 = child_4->field_84;
    out->field_0 = x_84 + (self->field_8 - x_84) * t;
    const float x_4 = object->field_4;
    out->field_4 = (self->field_C - x_4) * t + x_4;
    const float x_8 = object->field_8;
    out->field_8 = (self->field_10 - x_8) * t + x_8;
    const float x_C = object->field_C;
    out->field_C = (self->field_14 - x_C) * t + x_C;
    const float x_10 = object->field_10;
    out->field_10 = (self->field_18 - x_10) * t + x_10;
    const float x_14 = object->field_14;
    out->field_14 = (self->field_1C - x_14) * t + x_14;
    const float x_18 = object->field_18;
    out->field_18 = (self->field_20 - x_18) * t + x_18;
    const float x_1C = object->field_1C;
    out->field_1C = (self->field_24 - x_1C) * t + x_1C;
    const float x_20 = object->field_20;
    out->field_20 = (self->field_28 - x_20) * t + x_20;
    const float x_24 = object->field_24;
    out->field_24 = (self->field_2C - x_24) * t + x_24;
    const float x_28 = object->field_28;
    out->field_28 = (self->field_30 - x_28) * t + x_28;
    const float x_2C = object->field_2C;
    out->field_2C = t * (self->field_34 - x_2C) + x_2C;
    return out;
}

// C48080
Vec3* function_C48080(SphereShape_Dyn* self, Vec3* to, Vec3* to2, Object_15* object) {
    const float x_210 = self->field_210;
    const float x = object->field_28 + to2->y * x_210;
    const float x2 = object->field_2C + x_210 * to2->z;
    to->x = object->field_24 + to2->x * x_210;
    to->y = x;
    to->z = x2;
    return to;
}

// C48100
void function_C48100(Object_16* object, Object_17* object2) {
    exe::DYN_ConvexHull_SpliceBackToBack(object, object2);
    if (object) {
        g_109EA00.get()[object->field_18] = 0;
        exe::Mit_PoolAllocator_36_128_Free(object);
    }
    if (object2) {
        g_109EA00.get()[object2->field_18] = 0;
        exe::Mit_PoolAllocator_36_128_Free(object2);
    }
}

// ---- functions whose arguments come in registers
void enter_C30900(Cpu& c) { enterPrivate(c, 0, [&] { return zero_word(incoming<s32*>(c.eax)); }); }
void enter_C36800(Cpu& c) { enterPrivate(c, 3, [&] { return function_C36800(incoming<Object_6*>(c.eax), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }
void enter_C36850(Cpu& c) { enterPrivate(c, 0, [&] { return function_C36850(incoming<Vec3*>(c.ecx), incoming<Vec3*>(c.edx), incoming<Vec3*>(c.esi)); }); }
void enter_C48100(Cpu& c) { enterPrivate(c, 0, [&] { return function_C48100(incoming<Object_16*>(c.eax), incoming<Object_17*>(c.esi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_C301F0), "auto_mixed", "function_C301F0", GAME_STDCALL(function_C301F0)},
    {EXE_ROW(fn::mixed::function_C30200), "auto_mixed", "function_C30200", GAME_STDCALL(function_C30200)},
    {s32(game::exe::fn::other::BSP_zero_word_00c30900), "auto_mixed", "zero_word", enter_C30900},
    {EXE_ROW(fn::ship::velocity), "auto_mixed", "function_C31F40", GAME_MEMBER(function_C31F40)},
    {EXE_ROW(fn::planes::makePhysicsPose), "auto_mixed", "function_C336C0", GAME_MEMBER(function_C336C0)},
    {s32(game::exe::fn::shared::fn_C36800), "auto_mixed", "function_C36800", enter_C36800},
    {s32(game::exe::fn::shared::fn_C36850), "auto_mixed", "function_C36850", enter_C36850},
    {EXE_ROW(fn::motion::shapeCall), "auto_mixed", "function_C38970", GAME_MEMBER(function_C38970)},
    {EXE_ROW(fn::shared::fn_C43EA0), "auto_mixed", "function_C43EA0", GAME_MEMBER(function_C43EA0)},
    {EXE_ROW(fn::mixed::function_C48080), "auto_mixed", "function_C48080", GAME_MEMBER(function_C48080)},
    {s32(game::exe::fn::shared::fn_C48100), "auto_mixed", "function_C48100", enter_C48100},
};
extern "C" const x32::Fn k3a_00C31F40 = GAME_MEMBER(function_C31F40); extern "C" void k3_00C31F40(x32::Cpu& c) { k3a_00C31F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C336C0 = GAME_MEMBER(function_C336C0); extern "C" void k3_00C336C0(x32::Cpu& c) { k3a_00C336C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C43EA0 = GAME_MEMBER(function_C43EA0); extern "C" void k3_00C43EA0(x32::Cpu& c) { k3a_00C43EA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
