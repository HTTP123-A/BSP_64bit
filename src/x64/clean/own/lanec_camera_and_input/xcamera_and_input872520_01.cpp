// xcamera_and_input872520_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xcamera_and_input872520_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input872520 {
namespace {
// 872520
GamepadForce* GamepadForce_AlternatingRequestDeletingDestructor(GamepadForce* self, u32 arg1) {
    self->field_0 = kTable_GamepadForce;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 873060
EffectFlareInstance* function_873060(EffectFlareInstance* self, u32 arg1) {
    self->field_0 = kTable_CG;
    self->field_8 = kTable_CG_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 873420
EffectFlareInstance* function_873420(EffectFlareInstance* self, u32 arg1) {
    self->field_0 = kTable_CG;
    self->field_8 = kTable_CG_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 873530
ConstantForceEvent* CG_scalar_deleting_dtor_873530(ConstantForceEvent* self, u32 arg1) {
    self->channel20 = kTable_CG;
    self->amplitude2c = kTable_CG_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 873720
FadingForceEvent* CG_scalar_deleting_dtor_873720(FadingForceEvent* self, u32 arg1) {
    self->channel20 = kTable_CG;
    self->radius28 = kTable_CG_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 873860
AlternatingForceEvent* CG_scalar_deleting_dtor_873860(AlternatingForceEvent* self, u32 arg1) {
    self->channel20 = kTable_CG;
    self->secondFirst2c = kTable_CG_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8746F0
void function_8746F0(u32) {

}

// 874700
void function_874700(u32) {

}

// 8769B0
s32 allocate_native_damageable_fake_effect_rows(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 87A4E0
s32 function_87A4E0(UnitTickableEntity* self, s32 arg1) {
    return exe::UnitTickableEntity_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 87A4F0
s32 function_87A4F0(UnitTickableEntity* self, s32 arg1) {
    return exe::UnitTickableEntity_ScalarDeletingDtor(advance(self, -784), arg1);
}

// 87A500
s32 function_87A500(UnitTickableEntity* self, s32 arg1) {
    return exe::UnitTickableEntity_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 87A510
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 87B8F0
Object_12* STL_DamageableFakeEffectVector_Erase(Object_11* self, Object_12* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* rows2 = exe::copy_native_damageable_fake_effect_rows(arg5, self->damageableClass_8, arg3);
        exe::DamageableClass_ReleaseOwnerRows(rows2, self->damageableClass_8, self, object);
        self->damageableClass_8.address = addressOf(rows2);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 87C6F0
s32 function_87C6F0() {
    return 4;
}

// 87F9F0
void Landscape_SetMatrixNoOp() {

}

// 87FE80
void Landscape_VSlot198_NoOp() {

}

// 887500
MissionLuaPendingResults* function_887500(MissionLuaPendingResults* self, u32 arg1) {
    self->vtable = kTable_MissionLuaPendingResults;
    if (self->armed != 0) {
        auto* luaMachine_4 = g_E188A8->field_1A08->luaMachine_4.get();
        exe::MissionLua_CollectStackResults(self->sink, -1 - self->stackIndex, 4);
        exe::LuaMachine_Pop(luaMachine_4, -self->stackIndex);
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8898C0
// to polish: 9 places without a name
void scored_push_heap(Object_18* self, s32 extra, s32 arg1, s32 arg2, float x3) {
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 < extra) {
        while (x3 > at<float>(self, value2 * 8 + 4)) {
            at<s32>(self, extra * 8) = at<s32>(self, value2 * 8);
            at<s32>(self, extra * 8 + 4) = at<s32>(self, value2 * 8 + 4);
            const s32 value3 = value2 - 1;
            const s32 value4 = value3 - (value3 >> 31) >> 1;
            if (arg1 >= value2) {
                at<s32>(self, value2 * 8) = arg2;
                at<float>(self, value2 * 8 + 4) = x3;
                return;
            }
            extra = value2;
            value2 = value4;
        }
    }
    value2 = extra;
    at<s32>(self, value2 * 8) = arg2;
    at<float>(self, value2 * 8 + 4) = x3;
}

// 88A0C0
void scored_med3(Object_19* self, Object_19* b, Object_19* c) {
    if (floatOf(self->field_4) > floatOf(b->field_4)) {
        const s32 value_0 = b->field_0;
        const s32 value_4 = b->field_4;
        b->field_0 = self->field_0;
        b->field_4 = self->field_4;
        self->field_0 = value_0;
        self->field_4 = value_4;
    }
    if (floatOf(b->field_4) > floatOf(c->field_4)) {
        const s32 value_02 = c->field_0;
        const s32 value_42 = c->field_4;
        c->field_0 = b->field_0;
        c->field_4 = b->field_4;
        b->field_0 = value_02;
        b->field_4 = value_42;
    }
    if (!(floatOf(self->field_4) > floatOf(b->field_4))) return;
    const s32 value_03 = b->field_0;
    const s32 value_43 = b->field_4;
    b->field_0 = self->field_0;
    b->field_4 = self->field_4;
    self->field_0 = value_03;
    self->field_4 = value_43;
}

// 88A130
// to polish: 11 places without a name
void scored_adjust_heap(Object_18* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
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
    exe::scored_push_heap(self, value2, extra, arg2, arg3);
}

// 88A1E0
Object_21* scored_uninitialized_copy(Object_20* self, Object_20* object, Object_21* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 88A5C0
void scored_uninitialized_fill_n(Object_22* self, s32 i, Object_23* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 88A650
// to polish: 3 places without a name
void scored_median(Object_19* self, Object_19* mid, Object_19* last) {
    const s32 value = s32(addressOf(last) - addressOf(self)) >> 3;
    if (value <= 40) {
        exe::scored_med3(self, mid, last);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 16;
    auto* object = advance(self, value4);
    exe::scored_med3(self, object, advance(self, value5));
    exe::scored_med3(s32(addressOf(mid)) - value4, mid, advance(mid, value4));
    Object_19* object2 = pointer<Object_19>(s32(addressOf(last)) - value4);
    exe::scored_med3(s32(addressOf(last)) - value5, object2, last);
    exe::scored_med3(object, mid, object2);
}

// 88A6D0
// to polish: 4 places without a name
void scored_make_heap(Object_18* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 3;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        auto* object = as<Object_24>(advance(self, value2 * 8));
        for (;;) {
            auto* object2 = advance(object, -8);
            --value2;
            exe::scored_adjust_heap(self, value2, value, at<s32>(object, -8), at<s32>(object, -4));
            if (value2 <= 0) break;
            object = object2;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::GamepadForce_AlternatingRequestDeletingDestructo), "lanec_camera_and_input", "GamepadForce_AlternatingRequestDeletingDestructor", GAME_MEMBER(GamepadForce_AlternatingRequestDeletingDestructor)},
    {EXE_ROW(fn::camera_and_input::function_873060), "lanec_camera_and_input", "function_873060", GAME_MEMBER(function_873060)},
    {EXE_ROW(fn::camera_and_input::function_873420), "lanec_camera_and_input", "function_873420", GAME_MEMBER(function_873420)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_873530), "lanec_camera_and_input", "CG_scalar_deleting_dtor_873530", GAME_MEMBER(CG_scalar_deleting_dtor_873530)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_873720), "lanec_camera_and_input", "CG_scalar_deleting_dtor_873720", GAME_MEMBER(CG_scalar_deleting_dtor_873720)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor_873860), "lanec_camera_and_input", "CG_scalar_deleting_dtor_873860", GAME_MEMBER(CG_scalar_deleting_dtor_873860)},
    {EXE_ROW(fn::AI::fn_8746F0), "lanec_camera_and_input", "function_8746F0", GAME_STDCALL(function_8746F0)},
    {EXE_ROW(fn::AI::fn_874700), "lanec_camera_and_input", "function_874700", GAME_STDCALL(function_874700)},
    {EXE_ROW(fn::other::allocate_native_damageable_fake_effect_rows_0087), "lanec_camera_and_input", "allocate_native_damageable_fake_effect_rows", GAME_MEMBER(allocate_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::camera_and_input::function_87A4E0), "lanec_camera_and_input", "function_87A4E0", GAME_MEMBER(function_87A4E0)},
    {EXE_ROW(fn::camera_and_input::function_87A4F0), "lanec_camera_and_input", "function_87A4F0", GAME_MEMBER(function_87A4F0)},
    {EXE_ROW(fn::camera_and_input::function_87A500), "lanec_camera_and_input", "function_87A500", GAME_MEMBER(function_87A500)},
    {EXE_ROW(fn::other::STL_xlen_throw_0087a510), "lanec_camera_and_input", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::other::STL_DamageableFakeEffectVector_Erase_0087B8F0), "lanec_camera_and_input", "STL_DamageableFakeEffectVector_Erase", GAME_MEMBER(STL_DamageableFakeEffectVector_Erase)},
    {EXE_ROW(fn::camera_and_input::function_87C6F0), "lanec_camera_and_input", "function_87C6F0", GAME_STDCALL(function_87C6F0)},
    {EXE_ROW(fn::camera_and_input::Landscape_SetMatrixNoOp), "lanec_camera_and_input", "Landscape_SetMatrixNoOp", GAME_STDCALL(Landscape_SetMatrixNoOp)},
    {EXE_ROW(fn::camera_and_input::Landscape_VSlot198_NoOp), "lanec_camera_and_input", "Landscape_VSlot198_NoOp", GAME_STDCALL(Landscape_VSlot198_NoOp)},
    {EXE_ROW(fn::camera_and_input::function_887500), "lanec_camera_and_input", "function_887500", GAME_MEMBER(function_887500)},
    {EXE_ROW(fn::other::scored_push_heap_008898c0), "lanec_camera_and_input", "scored_push_heap", GAME_REGISTERS(scored_push_heap)},
    {EXE_ROW(fn::other::scored_med3_0088a0c0), "lanec_camera_and_input", "scored_med3", GAME_REGISTERS(scored_med3)},
    {EXE_ROW(fn::other::scored_adjust_heap_0088a130), "lanec_camera_and_input", "scored_adjust_heap", GAME_REGISTERS(scored_adjust_heap)},
    {EXE_ROW(fn::camera_and_input::scored_uninitialized_copy), "lanec_camera_and_input", "scored_uninitialized_copy", GAME_REGISTERS(scored_uninitialized_copy)},
    {EXE_ROW(fn::camera_and_input::scored_uninitialized_fill_n), "lanec_camera_and_input", "scored_uninitialized_fill_n", GAME_REGISTERS(scored_uninitialized_fill_n)},
    {EXE_ROW(fn::other::scored_median_0088a650), "lanec_camera_and_input", "scored_median", GAME_REGISTERS(scored_median)},
    {EXE_ROW(fn::other::scored_make_heap_0088a6d0), "lanec_camera_and_input", "scored_make_heap", GAME_REGISTERS(scored_make_heap)},
};
extern "C" const x32::Fn k3a_008746F0 = GAME_STDCALL(function_8746F0); extern "C" void k3_008746F0(x32::Cpu& c) { k3a_008746F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00874700 = GAME_STDCALL(function_874700); extern "C" void k3_00874700(x32::Cpu& c) { k3a_00874700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008769B0 = GAME_MEMBER(allocate_native_damageable_fake_effect_rows); extern "C" void k3_008769B0(x32::Cpu& c) { k3a_008769B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087A510 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_0087A510(x32::Cpu& c) { k3a_0087A510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087B8F0 = GAME_MEMBER(STL_DamageableFakeEffectVector_Erase); extern "C" void k3_0087B8F0(x32::Cpu& c) { k3a_0087B8F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008898C0 = GAME_REGISTERS(scored_push_heap); extern "C" void k3_008898C0(x32::Cpu& c) { k3a_008898C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A0C0 = GAME_REGISTERS(scored_med3); extern "C" void k3_0088A0C0(x32::Cpu& c) { k3a_0088A0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A130 = GAME_REGISTERS(scored_adjust_heap); extern "C" void k3_0088A130(x32::Cpu& c) { k3a_0088A130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A650 = GAME_REGISTERS(scored_median); extern "C" void k3_0088A650(x32::Cpu& c) { k3a_0088A650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A6D0 = GAME_REGISTERS(scored_make_heap); extern "C" void k3_0088A6D0(x32::Cpu& c) { k3a_0088A6D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
