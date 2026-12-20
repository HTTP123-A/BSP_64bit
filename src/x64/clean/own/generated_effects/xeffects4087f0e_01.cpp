// xeffects4087f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects4087f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects4087f0e {
namespace {
// 4087F0
// to polish: 5 places without a name
LegacySboString* LegacySboString_Erase(LegacySboString* self, s32 extra, u32 arg1, u32 arg2) {
    if (self->field_14 < arg1) exe::function_BF56D4(extra);
    const u32 value = self->field_14 - arg1;
    const u32 value2 = value < arg2 ? value : arg2;
    if (value2 == 0u) return self;
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_8>(at<s32>(object, 0));
    auto* object3 = value_18 < 16u ? object : pointer<Object_8>(at<s32>(object, 0));
    exe::memmove_s(&object3->items_0[s32(arg1)], value_18 - arg1, advance(object2, s32(arg1) + s32(value2)), value - value2);
    const u32 value3 = self->field_14 - value2;
    self->field_14 = value3;
    if (self->field_18 >= 16u) object = pointer<Object_8>(at<s32>(object, 0));
    object->items_0[s32(value3)] = 0;
    return self;
}

// 414130
float Math_Lerp(Math* self, float* b, float* t) {
    const float x_0 = self->field_0;
    return (*b - x_0) * *t + x_0;
}

// 414220
Vector3f* Vector3f_Assign(Vector3f* self, Vec3* source) {
    self->field_0 = source->x;
    self->field_4 = source->y;
    self->field_8 = source->z;
    return self;
}

// 419210
float Vector2f_Length(Vector2f* self) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    return std::sqrt(x_0 * x_0 + x_4 * x_4);
}

// 4256F0
Object_13* ClockTimestamp_AddInto(ClockTimestamp* self, Object_13* object, Object_14* object2) {
    const s32 value_8 = object2->field_8;
    const s32 frequency = self->frequency;
    const s32 value_C = self->field_C;
    const s32 value_C2 = object2->field_C;
    if (frequency == value_8 && value_C == value_C2) {
        const u32 value_0 = object2->field_0;
        const u32 value = value_0 + self->ticks;
        const s32 value2 = object2->field_4 + self->field_4 + (value < value_0);
        object->field_0 = value;
        object->field_4 = value2;
        object->field_8 = frequency;
        object->field_C = value_C;
        return object;
    }
    const u64 value3 = divide(at<u64>(object2, 0) * wide(frequency, value_C), wide(value_8, value_C2));
    const u32 value4 = u32(value3) + self->ticks;
    object->field_8 = frequency;
    const s32 value5 = s32(u32(value3 >> 32)) + self->field_4 + (value4 < u32(value3));
    object->field_C = value_C;
    object->field_0 = value4;
    object->field_4 = value5;
    return object;
}

// 425780
// to polish: 2 places without a name
bool ClockTimestamp_Less(ClockTimestamp* self, Object_15* right) {
    const s32 value_C = right->field_C;
    const s32 value_8 = right->field_8;
    const s32 value_C2 = self->field_C;
    const s32 frequency = self->frequency;
    bool yes{};
    if (frequency == value_8 && value_C2 == value_C) {
        const s32 value_4 = self->field_4;
        const s32 value_42 = right->field_4;
        if (value_4 > value_42) return false;
        if (value_4 < value_42) return true;
        yes = self->ticks >= right->field_0;
    }
    else {
        const u64 value = divide(at<u64>(right, 0), wide(value_8, value_C));
        const u64 value2 = divide(at<u64>(self, 0), wide(frequency, value_C2));
        if (s32(u32(value2 >> 32)) > s32(u32(value >> 32))) return false;
        if (s32(u32(value2 >> 32)) < s32(u32(value >> 32))) return true;
        yes = u32(value2) >= u32(value);
    }
    if (yes) return false;
    return true;
}

// 425A50
bool function_425A50(Object_16* self, Object_17* object) {
    const u32 owner = at<u32>(self, 0);
    checked::checkIterator(owner && owner == at<u32>(object, 0));
    return self->field_4 != object->field_4;
}

// BC8150
void LightningSegmentVector_Append(LightningSegmentVector* self, Object_2* segment) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::LightningSegmentVector_Reserve(self, value);
    }
    Object_3* object = pointer<Object_3>(self->field_4 * 48 + self->field_0);
    if (object) {
        object->field_0 = segment->field_0;
        object->field_4 = segment->field_4;
        object->field_8 = segment->field_8;
        object->field_C = segment->field_C;
        object->field_10 = segment->field_10;
        object->field_14 = segment->field_14;
        object->field_18 = segment->field_18;
        object->field_1C = segment->field_1C;
        object->field_20 = segment->field_20;
        object->field_24 = segment->field_24;
        object->field_28 = segment->field_28;
        object->field_2C = segment->field_2C;
    }
    ++self->field_4;
}

// BC8300
void LightningSegmentVector_Destroy(LightningSegmentVector* self) {
    if (self->field_8 < 0) exe::LightningSegmentVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// BC93C0
LightningModel* LightningModel_DeletingDestructor(LightningModel* self, u32 arg1) {
    exe::LightningModel_DestructBody(self);
    if (arg1 & 1) exe::NativeModelPool_ReturnCanonicalSlot(self);
    return self;
}

// C37F10
Vec3* function_C37F10(Object_5* self, Vec3* to) {
    auto* child_4 = self->field_4.get();
    to->x = 1.0f / child_4->field_54;
    to->y = 1.0f / child_4->field_58;
    to->z = 1.0f / child_4->field_5C;
    return to;
}

// CDEB00
s32 GameplayEffectNameIndex_AtExit() {
    auto* global_F87674 = g_F87674.get();
    u32 local[2]{};
    exe::STL_NativeStringIntTree_EraseRange(game::exe::var::effects::tree, local, game::exe::var::effects::tree, *global_F87674, game::exe::var::effects::tree, global_F87674);
    exe::free_BF65AC(g_F87674);
    g_F87674.address = 0;
    g_F87678 = 0;
    return 0;
}

// ---- functions whose arguments come in registers
void enter_4087F0(Cpu& c) { enterPrivate(c, 2, [&] { return LegacySboString_Erase(incoming<LegacySboString*>(c.ecx), incoming<s32>(c.ebp), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_LegacySboString_Erase), "auto_effects", "LegacySboString_Erase", enter_4087F0},
    {EXE_ROW(fn::other::BSP_Math_Lerp), "auto_effects", "Math_Lerp", GAME_REGISTERS(Math_Lerp)},
    {EXE_ROW(fn::other::BSP_Vector3f_Assign_00414220), "auto_effects", "Vector3f_Assign", GAME_MEMBER(Vector3f_Assign)},
    {EXE_ROW(fn::effects::Vector2f_Length), "auto_effects", "Vector2f_Length", GAME_MEMBER(Vector2f_Length)},
    {EXE_ROW(fn::app::BSP_ClockTimestamp_AddInto), "auto_effects", "ClockTimestamp_AddInto", GAME_MEMBER(ClockTimestamp_AddInto)},
    {EXE_ROW(fn::app::BSP_ClockTimestamp_Less), "auto_effects", "ClockTimestamp_Less", GAME_MEMBER(ClockTimestamp_Less)},
    {EXE_ROW(fn::menu::fn_425A50), "auto_effects", "function_425A50", GAME_MEMBER(function_425A50)},
    {EXE_ROW(fn::effects::LightningSegmentVector_Append), "auto_effects", "LightningSegmentVector_Append", GAME_MEMBER(LightningSegmentVector_Append)},
    {EXE_ROW(fn::effects::LightningSegmentVector_Destroy), "auto_effects", "LightningSegmentVector_Destroy", GAME_MEMBER(LightningSegmentVector_Destroy)},
    {EXE_ROW(fn::effects::LightningModel_DeletingDestructor), "auto_effects", "LightningModel_DeletingDestructor", GAME_MEMBER(LightningModel_DeletingDestructor)},
    {EXE_ROW(fn::effects::function_C37F10), "auto_effects", "function_C37F10", GAME_MEMBER(function_C37F10)},
    {EXE_ROW(fn::effects::GameplayEffectNameIndex_AtExit), "auto_effects", "GameplayEffectNameIndex_AtExit", GAME_STDCALL(GameplayEffectNameIndex_AtExit)},
};
extern "C" const x32::Fn k3a_004256F0 = GAME_MEMBER(ClockTimestamp_AddInto); extern "C" void k3_004256F0(x32::Cpu& c) { k3a_004256F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425780 = GAME_MEMBER(ClockTimestamp_Less); extern "C" void k3_00425780(x32::Cpu& c) { k3a_00425780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00414130 = GAME_REGISTERS(Math_Lerp); extern "C" void k3_00414130(x32::Cpu& c) { k3a_00414130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004087F0 = &::game::xeffects4087f0e::enter_4087F0; extern "C" void k3_004087F0(x32::Cpu& c) { k3a_004087F0(c); }   // K3 direct target (batch 6: adapter of this module)
