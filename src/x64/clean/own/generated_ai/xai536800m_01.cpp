// xai536800m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai536800m_calls.h"

namespace game::xai536800m {
namespace {
// 536800
Object_10* HudFormationScreen_Exit(HudFormationScreen* self) {
    exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
    exe::HudFormationScreen_HideAllWidgets(self);
    auto* child_0 = self->field_110.field_4->field_0.get();
    auto* object = &self->field_110;
    Object_6 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        local.field_C.address = object->field_4.address;
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == local.field_C.get()) break;
        checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        if (child_0->field_10->observer_4) {
            auto* callbackOwner = !self ? nullptr : &self->field_64;
            checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0, 4));
            exe::Observer_UnregisterPair(child_0->field_10->observer_4, callbackOwner);
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0, 4));
        auto* child_10 = child_0->field_10.get();
        if (child_10) callVirtual(child_10, 0, {1});
        exe::function_535110(&local);
        child_0 = local.field_4.get();
    }
    auto* child_4 = object->field_4->field_4.get();
    if (child_4->field_15 == 0) {
        for (;;) {
            exe::function_5356E0(object, child_4->field_8);
            auto* child_02 = child_4->field_0.get();
            exe::free(child_4);
            if (child_02->field_15 != 0) break;
            child_4 = child_02;
        }
    }
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    object->field_8 = 0;
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    child_44->field_8.address = addressOf(child_44);
    auto* child_03 = self->field_11C.field_4->field_0.get();
    auto* object2 = &self->field_11C;
    local.field_4.address = addressOf(child_03);
    local.field_0.address = addressOf(object2);
    for (;;) {
        local.field_C.address = object2->field_4.address;
        checked::checkIteratorOwner(local.field_0.address, addressOf(object2));
        if (child_03 == local.field_C.get()) break;
        checked::checkIteratorNode(local.field_0.address, addressOf(child_03));
        auto* child_102 = child_03->field_10.get();
        if (child_102) callVirtual(child_102, 0, {1});
        exe::function_535110(&local);
        child_03 = local.field_4.get();
    }
    auto* child_45 = object2->field_4->field_4.get();
    if (child_45->field_15 == 0) {
        for (;;) {
            exe::function_5356E0(object2, child_45->field_8);
            auto* child_04 = child_45->field_0.get();
            exe::free(child_45);
            if (child_04->field_15 != 0) break;
            child_45 = child_04;
        }
    }
    auto* child_46 = object2->field_4.get();
    child_46->field_4.address = addressOf(child_46);
    auto* child_47 = object2->field_4.get();
    object2->field_8 = 0;
    child_47->field_0.address = addressOf(child_47);
    auto* child_48 = object2->field_4.get();
    child_48->field_8.address = addressOf(child_48);
    auto* clearRows = exe::GuiListbox_ClearRows(self->guiListbox_AC);
    u32 value = 0u;
    for (;;) {
        auto* child_12C = self->field_12C.get();
        if (!child_12C) break;
        clearRows = pointer<Object_10>(s32(self->field_130.address - addressOf(child_12C)) >> 2);
        if (value >= addressOf(clearRows)) break;
        checked::checkIndex<4>(advance(self, 0x128), value);
        clearRows = self->field_12C.get();
        Object_11* child_05 = pointer<Object_11>(at<s32>(clearRows, s32(value << 2)));
        auto* p = &at<s32>(clearRows, s32(value << 2));
        if (child_05) {
            clearRows = callVirtual<Object_10*>(child_05, 1, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_130 = self->field_130.get();
    checked::checkIteratorRange(self->field_12C.address, addressOf(child_130));
    auto* child_12C2 = self->field_12C.get();
    checked::checkIteratorRange(addressOf(child_12C2), self->field_130.address);
    if (child_12C2 == child_130) return clearRows;
    Object_10* s = pointer<Object_10>(s32(self->field_130.address - addressOf(child_130)) >> 2);
    const s32 value2 = s32(addressOf(s)) * 4;
    auto* object3 = advance(child_12C2, value2);
    if (s32(addressOf(s)) > 0) s = exe::memmove_s(child_12C2, value2, child_130, value2);
    self->field_130.address = addressOf(object3);
    return s;
}

// 538A80
void HudFormationScreen_Destruct(HudFormationScreen* self) {
    self->field_0 = kTable_HudFormationScreen;
    self->field_8.field_0 = kTable_HudFormationScreen_;
    self->field_64.field_0 = kTable_HudFormationScreen__;
    self->field_78 = kTable_HudFormationScreen___;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_98);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_A4);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_9C);
    auto* orCreate4 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate4, self->field_A0);
    auto* orCreate5 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate5, self->field_A8);
    auto* child_0 = self->field_1A0.field_4->field_0.get();
    auto* object = &self->field_1A0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* child_8 = child_0->field_8.get();
        letGo(child_8);
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
    auto* child_198 = self->field_198.get();
    auto* child_04 = child_198->field_0.get();
    child_198->field_0.address = addressOf(child_198);
    auto* child_1982 = self->field_198.get();
    child_1982->field_4.address = addressOf(child_1982);
    self->field_19C = 0;
    if (child_04 != self->field_198.get()) {
        for (;;) {
            auto* child_05 = child_04->field_0.get();
            exe::free(child_04);
            if (child_05 == self->field_198.get()) break;
            child_04 = child_05;
        }
    }
    exe::free(self->field_198);
    self->field_198.address = 0;
    auto* child_12C = self->field_12C.get();
    if (child_12C) exe::free(child_12C);
    auto* object2 = &self->field_11C;
    self->field_12C.address = 0;
    self->field_130.address = 0;
    self->field_134 = 0;
    auto* child_44 = object2->field_4.get();
    u32 local[2]{};
    exe::function_538360(object2, local, object2, child_44->field_0, object2, child_44);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_45 = self->field_110.field_4.get();
    auto* object3 = &self->field_110;
    exe::function_538360(object3, local, object3, child_45->field_0, object3, child_45);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    self->field_78 = kTable_BriefingScreen;
    exe::CallbackOwner_Destroy(&self->field_64);
    exe::Simple3dScene_Destruct(&self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::HudFormationScreen_Exit), "auto_ai", "HudFormationScreen_Exit", GAME_MEMBER(HudFormationScreen_Exit)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_Destruct), "auto_ai", "HudFormationScreen_Destruct", GAME_MEMBER(HudFormationScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
