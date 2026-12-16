// xshared8890b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8890b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared8890b0e {
namespace {
// 8890B0
void singleton_destruct(s32* self) {
    g_F87908 = 0;
    *self = kText_A;
}

// 8D4470
MemoryBacking* MemoryBacking_DeleteScalar(MemoryBacking* self, u32 arg1) {
    self->field_0 = kTable_MemoryBacking;
    exe::free(self->field_8);
    --g_109DB98;
    g_109DB9C -= self->field_C;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8D44C0
void Settings_SetXboxCompatibilityMode(Settings* self, s32 value) {
    const s32 value2 = u8(value);
    self->isXboxCompatible = u8(value2);
    g_108FF20 = u8(value2);
    auto* game2 = g_E188A8.get();
    if (game2 && game2->scriptHost) {
        auto* luaMachine_4 = game2->scriptHost->luaMachine_4.get();
        if (luaMachine_4) {
            if (self->isXboxCompatible == 0) {
                exe::LuaMachine_RunString(luaMachine_4, kText_X360COMP_false, 0, 0, 2);
            }
            else {
                exe::LuaMachine_RunString(luaMachine_4, kText_X360COMP_true, 0, 0, 2);
            }
        }
    }
}

// 8D4870
// to polish: 2 places without a name
s32 GameSettings_GetLanguageName(GameSettings* self) {
    const s32 value = at<s32>(g_F88974, self->width * 32 + 4);
    if (value != 0) return value;
    return s32(game::exe::var::data::data_F88A3C);
}

// 8D5AA0
void LanguageEntryVector_Resize(LanguageEntryVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::LanguageEntryVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 32;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_9* object = pointer<Object_9>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_14 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
            }
            value += 32;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::LanguageEntry_Destruct(self->field_4 * 32 + self->field_0);
    }
    self->field_4 = arg1;
}

// 8D6B70
StorageOperation* Settings_CompleteProfileSave() {
    if (g_109CECC->field_8 != 2) {
        auto* storageOperation = g_F88958.get();
        g_F88958.address = 0;
        if (!storageOperation) return storageOperation;
        auto* result = call<StorageOperation*>(addressOf(storageOperation), 0);
        return result;
    }
    Object_23 local{};
    local.field_0 = kText_VC;
    local.field_4 = 0;
    exe::Settings_WriteToStore(&g_F88980, &local);
    auto* storageOperation2 = g_F88958.get();
    g_F88958.address = 0;
    return exe::StorageOperation_RunContinuation(storageOperation2);
}

// 8DEBC0
void Receive28Range_Destroy_Forward(Receive28Range* self, s32 arg1, s32 arg2) {
    exe::STL_Receive28Range_Destroy(arg1, arg2, self, arg2);
}

// 8E0100
void Receive28Vector_Tidy(Receive28Vector* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::STL_Receive28Range_Destroy(value_4, self->field_8, self, self);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 8E8DE0
void function_8E8DE0(Object_28* self) {
    exe::function_8E7DA0(self);
    exe::free(self->field_4);
    self->field_4 = 0;
}

// 8E8E00
void function_8E8E00(Object_29* self) {
    exe::STL_List_Clear(self);
    exe::free(self->field_4);
    self->field_4 = 0;
}

// 8F0DE0
void PropertyRecord_PublishPhaseThenRelease_Provisional(PropertyRecord* self) {
    self->field_0 = kText__0gN;
    exe::SceneProperty_ReleaseValue(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::singleton_destruct), "auto_mixed", "singleton_destruct", GAME_MEMBER(singleton_destruct)},
    {EXE_ROW(fn::mixed::MemoryBacking_DeleteScalar), "auto_mixed", "MemoryBacking_DeleteScalar", GAME_MEMBER(MemoryBacking_DeleteScalar)},
    {EXE_ROW(fn::mission::setXboxCompatible), "auto_mixed", "Settings_SetXboxCompatibilityMode", GAME_MEMBER(Settings_SetXboxCompatibilityMode)},
    {EXE_ROW(fn::other::BSP_GameSettings_GetLanguageName), "auto_mixed", "GameSettings_GetLanguageName", GAME_MEMBER(GameSettings_GetLanguageName)},
    {EXE_ROW(fn::other::BSP_LanguageEntryVector_Resize), "auto_mixed", "LanguageEntryVector_Resize", GAME_MEMBER(LanguageEntryVector_Resize)},
    {EXE_ROW(fn::other::BSP_Settings_CompleteProfileSave), "auto_mixed", "Settings_CompleteProfileSave", GAME_STDCALL(Settings_CompleteProfileSave)},
    {EXE_ROW(fn::mixed::Receive28Range_Destroy_Forward), "auto_mixed", "Receive28Range_Destroy_Forward", GAME_MEMBER(Receive28Range_Destroy_Forward)},
    {EXE_ROW(fn::mixed::Receive28Vector_Tidy), "auto_mixed", "Receive28Vector_Tidy", GAME_MEMBER(Receive28Vector_Tidy)},
    {EXE_ROW(fn::shared::fn_8E8DE0), "auto_mixed", "function_8E8DE0", GAME_MEMBER(function_8E8DE0)},
    {EXE_ROW(fn::shared::fn_8E8E00), "auto_mixed", "function_8E8E00", GAME_MEMBER(function_8E8E00)},
    {EXE_ROW(fn::mixed::PropertyRecord_PublishPhaseThenRelease_Provision), "auto_mixed", "PropertyRecord_PublishPhaseThenRelease_Provisional", GAME_MEMBER(PropertyRecord_PublishPhaseThenRelease_Provisional)},
};
extern "C" const x32::Fn k3a_008D44C0 = GAME_MEMBER(Settings_SetXboxCompatibilityMode); extern "C" void k3_008D44C0(x32::Cpu& c) { k3a_008D44C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D5AA0 = GAME_MEMBER(LanguageEntryVector_Resize); extern "C" void k3_008D5AA0(x32::Cpu& c) { k3a_008D5AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4870 = GAME_MEMBER(GameSettings_GetLanguageName); extern "C" void k3_008D4870(x32::Cpu& c) { k3a_008D4870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
