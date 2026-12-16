// xshared408720e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared408720e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared408720e {
namespace {
// 408720
// to polish: 9 places without a name
CharacterString* CharacterString_AssignCounted(CharacterString* self, u32 arg1, s32 arg2) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_2>(at<s32>(object, 0));
    if (arg1 >= addressOf(object2)) {
        auto* object3 = value_18 < 16u ? object : pointer<Object_2>(at<s32>(object, 0));
        if (addressOf(&object3->items_0[self->field_14]) > arg1) {
            if (value_18 >= 16u) object = pointer<Object_2>(at<s32>(object, 0));
            return exe::LegacySboString_AssignSubstring(self, self, s32(arg1) - s32(addressOf(object)), arg2);
        }
    }
    if (u32(arg2) > u32(-2)) exe::function_BF5695(arg1);
    const u32 value_182 = self->field_18;
    if (value_182 >= u32(arg2)) {
        if (arg2 == 0) {
            self->field_14 = arg2;
            if (value_182 >= 16u) object = pointer<Object_2>(at<s32>(object, 0));
            object->items_0[0] = 0;
            return self;
        }
    }
    else {
        exe::LegacySboString_GrowAllocation(self, arg2, self->field_14);
    }
    if (arg2 == 0) return self;
    const u32 value_183 = self->field_18;
    auto* object4 = value_183 < 16u ? object : pointer<Object_2>(at<s32>(object, 0));
    exe::function_BF672C(object4, value_183, arg1, arg2);
    self->field_14 = arg2;
    if (self->field_18 >= 16u) object = pointer<Object_2>(at<s32>(object, 0));
    object->items_0[arg2] = 0;
    return self;
}

// 410610
LuaReader* function_410610(LuaReader* self, u32 arg1) {
    self->vtable = kTable_LuaReader;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 411700
Logic_error_std* NativeLegacyLogicError_Construct(Logic_error_std* self, CharacterString* characterString) {
    exe::AllocatorExceptionBase_DefaultConstruct(self);
    auto* legacySboString = &self->field_C;
    self->field_0 = kTable_logic_error_std;
    legacySboString->field_14 = 0;
    legacySboString->field_18 = 15;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, characterString, 0, -1);
    return self;
}

// 411EB0
ScopedCriticalSection* ScopedCriticalSection_Construct(ScopedCriticalSection* self, Object_7* criticalSection) {
    self->field_0 = kTable_WarningManager;
    self->field_4.address = addressOf(criticalSection);
    if (criticalSection) {
        call(imported(kImport_EnterCriticalSection), 0, {criticalSection});
        ++criticalSection->field_18;
    }
    return self;
}

// 411EE0
void SystemSingletonGuard_Destroy(SystemSingletonGuard* self) {
    auto* child_4 = self->field_4.get();
    self->field_0 = kTable_WarningManager;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 411F00
WarningManager* CG_scalar_deleting_dtor(WarningManager* self, u32 arg1) {
    auto* child_4 = self->field_4.get();
    self->periodicAccumulator = kTable_WarningManager;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 412430
void SingletonBase_ResetProfile(SingletonBase* self) {
    self->vtable = kText_A;
}

// 412440
SingletonBase* SingletonBase_ScalarDelete(SingletonBase* self, u32 arg1) {
    self->vtable = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 412DC0
void TMPL_FreeAndClear(s32* self) {
    const s32 value = *self;
    if (value != 0) {
        exe::free_BF6989(value);
        *self = 0;
    }
}

// 414260
Vec3* Vector3f_ScaleTo(Vector3f* self, Vec3* out, float scale) {
    out->x = self->field_0 * scale;
    out->y = self->field_4 * scale;
    out->z = scale * self->field_8;
    return out;
}

// 4142A0
Vec3* Vector3f_AddTo(Vector3f* self, Vec3* out, Vec3* v) {
    out->x = v->x + self->field_0;
    out->y = v->y + self->field_4;
    out->z = v->z + self->field_8;
    return out;
}

// 414C60
float Vector2f_LengthWithCutoff(Vector2f* self) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    const float x = x_4 * x_4 + x_0 * x_0;
    if (!(x > 1e-10)) return 0.0f;
    return std::sqrt(x);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_CharacterString_AssignCounted), "auto_mixed", "CharacterString_AssignCounted", GAME_MEMBER(CharacterString_AssignCounted)},
    {EXE_ROW(fn::mixed::function_410610), "auto_mixed", "function_410610", GAME_MEMBER(function_410610)},
    {EXE_ROW(fn::other::BSP_NativeLegacyLogicError_Construct), "auto_mixed", "NativeLegacyLogicError_Construct", GAME_MEMBER(NativeLegacyLogicError_Construct)},
    {EXE_ROW(fn::mixed::ScopedCriticalSection_Construct), "auto_mixed", "ScopedCriticalSection_Construct", GAME_MEMBER(ScopedCriticalSection_Construct)},
    {EXE_ROW(fn::app::BSP_SystemSingletonGuard_Destroy), "auto_mixed", "SystemSingletonGuard_Destroy", GAME_MEMBER(SystemSingletonGuard_Destroy)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor), "auto_mixed", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::mixed::SingletonBase_ResetProfile), "auto_mixed", "SingletonBase_ResetProfile", GAME_MEMBER(SingletonBase_ResetProfile)},
    {EXE_ROW(fn::mixed::SingletonBase_ScalarDelete), "auto_mixed", "SingletonBase_ScalarDelete", GAME_MEMBER(SingletonBase_ScalarDelete)},
    {EXE_ROW(fn::mixed::TMPL_FreeAndClear), "auto_mixed", "TMPL_FreeAndClear", GAME_MEMBER(TMPL_FreeAndClear)},
    {EXE_ROW(fn::other::BSP_Vector3f_ScaleTo), "auto_mixed", "Vector3f_ScaleTo", GAME_MEMBER(Vector3f_ScaleTo)},
    {EXE_ROW(fn::other::BSP_Vector3f_AddTo), "auto_mixed", "Vector3f_AddTo", GAME_MEMBER(Vector3f_AddTo)},
    {EXE_ROW(fn::other::BSP_Vector2f_LengthWithCutoff), "auto_mixed", "Vector2f_LengthWithCutoff", GAME_MEMBER(Vector2f_LengthWithCutoff)},
};
extern "C" const x32::Fn k3a_00408720 = GAME_MEMBER(CharacterString_AssignCounted); extern "C" void k3_00408720(x32::Cpu& c) { k3a_00408720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411700 = GAME_MEMBER(NativeLegacyLogicError_Construct); extern "C" void k3_00411700(x32::Cpu& c) { k3a_00411700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00411EE0 = GAME_MEMBER(SystemSingletonGuard_Destroy); extern "C" void k3_00411EE0(x32::Cpu& c) { k3a_00411EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00414260 = GAME_MEMBER(Vector3f_ScaleTo); extern "C" void k3_00414260(x32::Cpu& c) { k3a_00414260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004142A0 = GAME_MEMBER(Vector3f_AddTo); extern "C" void k3_004142A0(x32::Cpu& c) { k3a_004142A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00414C60 = GAME_MEMBER(Vector2f_LengthWithCutoff); extern "C" void k3_00414C60(x32::Cpu& c) { k3a_00414C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
