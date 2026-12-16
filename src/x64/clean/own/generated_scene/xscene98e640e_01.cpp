// xscene98e640e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene98e640e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene98e640e {
namespace {
// 98E640
s32 function_98E640(StdBasicStreambuf* self) {
    if (*self->field_24.get() == 0) return 0;
    return *self->field_34.get();
}

// 98E6A0
s32 function_98E6A0(StdBasicStreambuf* self) {
    const s32 result = callVirtual<s32>(self, 4);
    if (result == -1) return result;
    auto* child_30 = self->field_30.get();
    --*child_30;
    auto* child_20 = self->field_20.get();
    auto* child_202 = (*child_20).get();
    (*child_20).address = addressOf(child_202 + 1);
    return *child_202;
}

// 98E770
s32 function_98E770(StdBasicStreambuf* self, Object_2* object, s32 arg2) {
    if (arg2 <= 0) return 0;
    s32 value = 0;
    do {
        const s32 result = exe::function_98E640(self);
        if (result <= 0) {
            if (callVirtual<s32>(self, 1, {object->field_0}) == -1) break;
            ++value;
            object = advance(object, 1);
            --arg2;
        }
        else {
            const s32 value2 = arg2 < result ? arg2 : result;
            exe::function_BF672C(*self->field_24.get(), result, object, value2);
            auto* child_34 = self->field_34.get();
            *child_34 -= value2;
            value += value2;
            auto* child_24 = self->field_24.get();
            object = advance(object, value2);
            arg2 -= value2;
            *child_24 += value2;
        }
    } while (arg2 > 0);
    return value;
}

// 98E810
Object_3* StdBasicStreambuf_SeekoffFailure(Object_3* object, u32, u32, u32) {
    object->field_0 = -1;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    return object;
}

// 98E830
Object_4* StdBasicStreambuf_SeekposFailure(Object_4* object, u32, u32, u32, u32, u32, u32, u32) {
    object->field_0 = -1;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    return object;
}

// 98F180
StdBasicStreambuf* function_98F180(StdBasicStreambuf* self) {
    Object_5 local{};
    local.stdBasicStreambuf_4.address = addressOf(self);
    self->table = kTable_StdBasicStreambuf;
    exe::function_BF5F01(&self->field_4);
    auto* allocate2 = as<s32>(allocate(4u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        *allocate2 = exe::function_BF5CC2();
        auto* result = exe::function_BF5ACC();
        exe::function_BF5993(&local, 0);
        const s32 value_4 = result->field_4;
        if (u32(value_4) < 0xFFFFFFFFu) result->field_4 = value_4 + 1;
        exe::function_BF59B4(&local);
    }
    self->field_38.address = addressOf(allocate2);
    exe::function_98E250(self);
    return self;
}

// 990740
Object_10* std_basic_filebuf_seekoff(StdBasicStreambuf* self, Object_10* object, s32 arg2, s32 arg3, u32) {
    auto* p = &self->field_40;
    if ((*self->field_20.get()).get() == p && arg3 == 1 && !self->field_3C) arg2 -= arg3;
    Object_11 local{};
    if ((self->field_4C == 0 || !exe::function_98FFE0(self) || (arg2 != 0 || arg3 != 1) && exe::function_BFB72B(self->field_4C, arg2, arg3) != 0) || exe::function_BFCF65(self->field_4C, &local) != 0) {
        object->field_0 = -1;
        object->field_8 = 0;
        object->field_C = 0;
        object->field_10 = 0;
        return object;
    }
    if ((*self->field_20.get()).get() == p) {
        (*self->field_10.get()).address = addressOf(p);
        auto* p2 = &self->field_41;
        (*self->field_20.get()).address = addressOf(p2);
        *self->field_30.get() = s32(addressOf(self) - addressOf(p2)) + 65;
    }
    const s32 value_4 = local.field_4;
    object->field_8 = local.field_0;
    const s32 value_44 = self->field_44;
    object->field_0 = 0;
    object->field_C = value_4;
    object->field_10 = value_44;
    return object;
}

// 990820
Object_12* std_basic_filebuf_seekpos(StdBasicStreambuf* self, Object_12* object, s32 arg2, u32, s32 arg4, s32 arg5, s32 arg6, u32, u32) {
    const s32 value_4C = self->field_4C;
    Object_11 local{};
    local.field_0 = arg4;
    local.field_4 = arg5;
    if ((value_4C == 0 || !exe::function_98FFE0(self) || exe::function_BFCFD0(self->field_4C, &local) != 0 || (arg2 != 0 && exe::function_BFB72B(self->field_4C, arg2, 1) != 0)) || exe::function_BFCF65(self->field_4C, &local) != 0) {
        object->field_0 = -1;
        object->field_8 = 0;
        object->field_C = 0;
        object->field_10 = 0;
        return object;
    }
    self->field_44 = arg6;
    auto* p = &self->field_40;
    if ((*self->field_20.get()).get() == p) {
        (*self->field_10.get()).address = addressOf(p);
        auto* p2 = &self->field_41;
        (*self->field_20.get()).address = addressOf(p2);
        *self->field_30.get() = s32(addressOf(self) - addressOf(p2)) + 65;
    }
    const s32 value_4 = local.field_4;
    object->field_8 = local.field_0;
    const s32 value_44 = self->field_44;
    object->field_0 = 0;
    object->field_C = value_4;
    object->field_10 = value_44;
    return object;
}

// 990910
Vtable_D1D46C* std_runtime_error_ctor(Vtable_D1D46C* self, s32 arg1) {
    exe::AllocatorExceptionBase_DefaultConstruct(self);
    auto* legacySboString = &self->field_C;
    self->field_0 = kTable_vtable_D1D46C;
    legacySboString->field_14 = 0;
    legacySboString->field_18 = 15;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, arg1, 0, -1);
    return self;
}

// 990A70
void std_basic_filebuf_dtor(StdBasicStreambuf* self) {
    self->table = kTable_StdBasicStreambuf_;
    if (self->field_48 != 0) exe::std_basic_filebuf_close(self);
    exe::function_98E4E0(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_98E640), "auto_scene", "function_98E640", GAME_MEMBER(function_98E640)},
    {EXE_ROW(fn::scene::function_98E6A0), "auto_scene", "function_98E6A0", GAME_MEMBER(function_98E6A0)},
    {EXE_ROW(fn::scene::function_98E770), "auto_scene", "function_98E770", GAME_MEMBER(function_98E770)},
    {EXE_ROW(fn::scene::StdBasicStreambuf_SeekoffFailure), "auto_scene", "StdBasicStreambuf_SeekoffFailure", GAME_STDCALL(StdBasicStreambuf_SeekoffFailure)},
    {EXE_ROW(fn::scene::StdBasicStreambuf_SeekposFailure), "auto_scene", "StdBasicStreambuf_SeekposFailure", GAME_STDCALL(StdBasicStreambuf_SeekposFailure)},
    {EXE_ROW(fn::scene::fn_98F180), "auto_scene", "function_98F180", GAME_MEMBER(function_98F180)},
    {EXE_ROW(fn::scene::std_basic_filebuf_seekoff), "auto_scene", "std_basic_filebuf_seekoff", GAME_MEMBER(std_basic_filebuf_seekoff)},
    {EXE_ROW(fn::scene::std_basic_filebuf_seekpos), "auto_scene", "std_basic_filebuf_seekpos", GAME_MEMBER(std_basic_filebuf_seekpos)},
    {EXE_ROW(fn::other::std_runtime_error_ctor_00990910), "auto_scene", "std_runtime_error_ctor", GAME_MEMBER(std_runtime_error_ctor)},
    {EXE_ROW(fn::scene::std_basic_filebuf_dtor), "auto_scene", "std_basic_filebuf_dtor", GAME_MEMBER(std_basic_filebuf_dtor)},
};
extern "C" const x32::Fn k3a_0098F180 = GAME_MEMBER(function_98F180); extern "C" void k3_0098F180(x32::Cpu& c) { k3a_0098F180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00990910 = GAME_MEMBER(std_runtime_error_ctor); extern "C" void k3_00990910(x32::Cpu& c) { k3a_00990910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E640 = GAME_MEMBER(function_98E640); extern "C" void k3_0098E640(x32::Cpu& c) { k3a_0098E640(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
