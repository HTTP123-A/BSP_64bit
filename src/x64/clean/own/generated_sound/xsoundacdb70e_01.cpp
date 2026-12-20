// xsoundacdb70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsoundacdb70e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsoundacdb70e {
namespace {
// ACDB70
bool GuiSound_IsKindOf(s32 arg1) {
    auto* object = pointer<Object_1>(game::exe::var::data::data_F8C124);
    for (;;) {
        if (object->field_0 == arg1) return true;
        object = advance(object, 4);
        if (object == pointer<Object_1>(game::exe::var::data::data_F8C130)) return false;
    }
}

// ACDBA0
GuiSound* GuiSound_CopyConstruct(GuiSound* self, Object_5* object) {
    exe::UIContext_Construct(self, 14);
    auto* guiSoundRefPtr = &self->field_EC;
    self->field_0 = kTable_GuiSound;
    guiSoundRefPtr->field_0.address = 0;
    auto* guiSound = as<GuiSound>(&self->field_F0);
    guiSound->field_0 = 0;
    self->field_F8.length = 0;
    self->field_F8.characters.address = 0;
    self->field_100.length = 0;
    self->field_100.characters.address = 0;
    self->field_F4 = object->field_F4;
    exe::GuiSoundRefPtr_CopyAssign(guiSoundRefPtr, &object->field_EC);
    exe::GuiSound_Assign(guiSound, &object->field_F0);
    return self;
}

// ACDC40
void GuiSound_Destroy(GuiSound* self) {
    self->field_0 = kTable_GuiSound;
    auto* child_0 = self->field_EC.field_0.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_0) {
        if (call<s32>(u32(global_CE2220), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        self->field_EC.field_0.address = 0;
    }
    self->field_EC.field_0.address = 0;
    auto* child_F0 = self->field_F0.get();
    if (child_F0) callVirtual(child_F0, 2, {0});
    auto* child_F02 = self->field_F0.get();
    if (child_F02) {
        if (call<s32>(u32(global_CE2220), 0, {&child_F02->field_4}) == 0) callVirtual(child_F02, 0);
        self->field_F0.address = 0;
    }
    self->field_F0.address = 0;
    self->field_100.destroy();
    self->field_F8.destroy();
    auto* child_F03 = self->field_F0.get();
    if (child_F03) {
        if (call<s32>(u32(global_CE2220), 0, {&child_F03->field_4}) == 0) callVirtual(child_F03, 0);
        self->field_F0.address = 0;
    }
    auto* child_02 = self->field_EC.field_0.get();
    if (child_02) {
        if (call<s32>(u32(global_CE2220), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
        self->field_EC.field_0.address = 0;
    }
    exe::GuiWidget_DestroyBase(self);
}

// ACDDB0
s32 GuiSound_ReadProperties(GuiSound* self, Object_8* host) {
    Ref<Object_8> local{};
    local.address = addressOf(host);
    auto* local2 = local.get();
    exe::GuiWidget_ReadPropertiesAndChildren(self, local2);
    auto* string = &self->field_F8;
    callVirtual(local2, 4, {0, kText_SoundEfx, 0, string});
    auto* string2 = &self->field_100;
    callVirtual(local2, 4, {0, kText_Category, 0, string2});
    auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, string);
    auto* acquireByName2 = (*acquireByName).get();
    auto* child_0 = self->field_EC.field_0.get();
    if (child_0 != acquireByName2) {
        self->field_EC.field_0.address = addressOf(acquireByName2);
        hold(acquireByName2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    auto* local3 = local.get();
    if (local3) {
        letGo(local3);
        local.address = 0;
    }
    const s32 classByName = exe::SoundManager_FindClassByName(g_F8BBD8, string2);
    self->field_F4 = classByName;
    return classByName;
}

// ACDEF0
GuiSound* GuiSound_ScalarDeletingDestructor(GuiSound* self, u32 arg1) {
    exe::GuiSound_Destroy(self);
    if (arg1 & 1) exe::GuiSoundPool_Free(game::exe::var::data::data_F8C0EC, self);
    return self;
}

// BD0400
void SingletonLifetime_Destroy(SingletonLifetime* self) {
    while (exe::PointerVector_Count(self) != 0) {
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(self->field_4, value_8);
        Ref<Object_11>* p = pointer<Ref<Object_11>>(u32(value_8) - 4);
        checked::checkIteratorPoint(self, addressOf(p));
        checked::checkIterator(addressOf(p) < u32(self->field_8));
        const s32 value_4 = self->field_4;
        auto* p2 = (*p).get();
        if (value_4 != 0) {
            const s32 value_82 = self->field_8;
            if (value_82 - value_4 >> 2 != 0) self->field_8 = value_82 - 4;
        }
        if (p2) callVirtual(p2, 0, {1});
    }
    exe::CriticalSection_DestroyOwned(&self->field_10);
    const s32 value_42 = self->field_4;
    if (value_42 != 0) exe::free(value_42);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::GuiSound_IsKindOf), "auto_sound", "GuiSound_IsKindOf", GAME_STDCALL(GuiSound_IsKindOf)},
    {EXE_ROW(fn::hud::BSP_GuiSound_CopyConstruct), "auto_sound", "GuiSound_CopyConstruct", GAME_MEMBER(GuiSound_CopyConstruct)},
    {EXE_ROW(fn::hud::BSP_GuiSound_Destroy), "auto_sound", "GuiSound_Destroy", GAME_MEMBER(GuiSound_Destroy)},
    {EXE_ROW(fn::sound::GuiSound_ReadProperties), "auto_sound", "GuiSound_ReadProperties", GAME_MEMBER(GuiSound_ReadProperties)},
    {EXE_ROW(fn::sound::GuiSound_ScalarDeletingDestructor), "auto_sound", "GuiSound_ScalarDeletingDestructor", GAME_MEMBER(GuiSound_ScalarDeletingDestructor)},
    {EXE_ROW(fn::app::BSP_SingletonLifetime_Destroy), "auto_sound", "SingletonLifetime_Destroy", GAME_MEMBER(SingletonLifetime_Destroy)},
};
extern "C" const x32::Fn k3a_00ACDBA0 = GAME_MEMBER(GuiSound_CopyConstruct); extern "C" void k3_00ACDBA0(x32::Cpu& c) { k3a_00ACDBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACDC40 = GAME_MEMBER(GuiSound_Destroy); extern "C" void k3_00ACDC40(x32::Cpu& c) { k3a_00ACDC40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
