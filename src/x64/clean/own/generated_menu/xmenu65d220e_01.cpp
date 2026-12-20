// xmenu65d220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu65d220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu65d220e {
namespace {
// 65E870
void HudRadialIcon_SetLargeIconAlpha(GuiWidget* guiWidget, float x2) {
    String string{};
    string.construct(pointer<char>(kText_icon_L_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(guiWidget, &string, 1), 19 /* SetAlpha */, {x2});
    string.destroy();
    string.construct(pointer<char>(kText_circle_HL_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(guiWidget, &string, 1), 19 /* SetAlpha */, {x2});
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_circle_L_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(guiWidget, &string2, 1), 19 /* SetAlpha */, {x2});
    string2.destroy();
}

// 65EE90
// to polish: 13 places without a name
void HudSupportManagerScreen_SyncCatalogCursor(HudSupportManagerScreen* self) {
    if (self->field_5C == 0) return;
    if (self->field_58 == 0) {
        Object_8* object = pointer<Object_8>(at<s32>(&self->field_15C, 548));
        auto* child_0 = object->field_0.get();
        checked::checkIterator(child_0 != object);
        const s32 value_8 = child_0->field_8;
        at<s32>(&self->field_15C, 584) = value_8;
        exe::HudSupportManagerScreen_SelectValue(self, value_8);
        return;
    }
    at<s32>(&self->field_15C, 584) = self->field_4C;
    Object_8* child_02 = pointer<Object_8>(at<s32>(pointer<u8>(at<s32>(&self->field_15C, 548)), 0));
    auto* object2 = as<Object_9>(advance(&self->field_15C, 544));
    s32 value = 0;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_02 == child_4) break;
        checked::checkIterator(child_02 != object2->field_4.get());
        if (child_02->field_8 == at<s32>(&self->field_15C, 584)) {
            self->field_15C.field_1B4 = value;
            if (value >= 3) {
                self->field_15C.field_1B8 = 3;
                exe::HudSupportManagerScreen_SelectValue(self, at<s32>(&self->field_15C, 584));
                return;
            }
            self->field_15C.field_1B8 = value;
            exe::HudSupportManagerScreen_SelectValue(self, at<s32>(&self->field_15C, 584));
            return;
        }
        ++value;
        checked::checkIterator(child_02 != object2->field_4.get());
        child_02 = child_02->field_0.get();
    }
    auto* child_42 = object2->field_4.get();
    auto* child_03 = child_42->field_0.get();
    checked::checkIterator(child_03 != child_42);
    const s32 value_82 = child_03->field_8;
    at<s32>(&self->field_15C, 584) = value_82;
    exe::HudSupportManagerScreen_SelectValue(self, value_82);
}

// 65FBF0
// to polish: 14 places without a name, block left with break
void HudSupportManagerScreen_UpdateSlotHighlights(HudSupportManagerScreen* self, float x1) {
    const s32 value_8 = self->field_15C.field_8;
    struct { String part; u8 rest[4]; } string7_{};
    String& string7 = string7_.part;
    at<s32>(&string7, 8) = addressOf(self);
    String string{};
    String string2{};
    String string3{};
    struct { String part; u8 rest[4]; } string4_{};
    String& string4 = string4_.part;
    String string5{};
    String string6{};
    struct { Object_10 part; u8 rest[12]; } local_{};
    Object_10& local = local_.part;
    if (value_8 != 0) {
        auto* child_0 = self->field_15C.field_4->field_0.get();
        auto* hudSupportManager = &self->field_15C;
        at<s32>(&string4, 8) = addressOf(hudSupportManager);
        bool leave = false;
        for (;;) {
            auto* child_4 = self->field_15C.field_4.get();
            auto* hudSupportManager2 = &self->field_15C;
            checked::checkIteratorOwner(addressOf(hudSupportManager), addressOf(hudSupportManager2));
            if (child_0 == child_4) {
                leave = true;
                break;
            }
            auto* child_02 = hudSupportManager2->field_4->field_0.get();
            checked::checkIteratorOwner(addressOf(hudSupportManager), addressOf(hudSupportManager2));
            if (child_0 != child_02) {
                local.field_4.address = addressOf(child_0);
                checked::checkIterator(hudSupportManager != nullptr);
                auto* child_42 = child_0->field_4.get();
                checked::checkIterator(addressOf(child_42) != hudSupportManager->field_4.address);
                string5.construct(pointer<char>(kText_circle_HL_Icon));
                checked::checkIterator(addressOf(child_42) != hudSupportManager->field_4.address);
                auto* result = callVirtual<Object_13*>(exe::GuiWidget_FindChildByName(child_42->guiWidget_8, &string5, 1), 21 /* GetCurrentColor */, {&local.field_10});
                const bool yes = 0.5f > result->field_C;
                string5.destroy();
                if (yes) break;
            }
            string6.construct(pointer<char>(kText_circle_HL_Icon));
            checked::checkIterator(hudSupportManager != nullptr);
            checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
            auto* result2 = callVirtual<Object_14*>(exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string6, 1), 21 /* GetCurrentColor */, {&local.field_20});
            const bool yes2 = result2->field_C != 1.0f;
            string6.destroy();
            if (yes2) {
                string4.construct(pointer<char>(kText_circle_HL_Icon));
                checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
                auto* result3 = callVirtual<Object_15*>(exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string4, 1), 21 /* GetCurrentColor */, {&local.field_30});
                auto* characters = string4.characters.get();
                string.length = bitsOf(result3->field_C);
                if (characters) {
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string4.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                }
                local.field_0 = x1 * 4.0f + floatOf(string.length);
                if (local.field_0 > 1.0f) local.field_0 = 1.0f;
                string2.construct(pointer<char>(kText_circle_HL_Icon));
                checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
                auto* childByName = exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string2, 1);
                callVirtual(childByName, 19 /* SetAlpha */, {local.field_0});
                string2.destroy();
                string3.construct(pointer<char>(kText_circle_s_Icon));
                checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
                auto* childByName2 = exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string3, 1);
                callVirtual(childByName2, 19 /* SetAlpha */, {local.field_0});
                string3.destroy();
                string7.construct(pointer<char>(kText_icon_s_Icon));
                checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
                auto* childByName3 = exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string7, 1);
                callVirtual(childByName3, 19 /* SetAlpha */, {local.field_0});
                string7.destroy();
            }
            checked::checkIterator(addressOf(child_0) != hudSupportManager->field_4.address);
            child_0 = child_0->field_0.get();
            self = pointer<HudSupportManagerScreen>(at<s32>(&string7, 8));
            hudSupportManager = pointer<HudSupportManager>(at<s32>(&string4, 8));
        }
        if (!leave) {
            self = pointer<HudSupportManagerScreen>(at<s32>(&string7, 8));
            hudSupportManager = pointer<HudSupportManager>(at<s32>(&string4, 8));
        }
        checked::checkIterator(hudSupportManager != nullptr);
        auto* child_43 = child_0->field_4.get();
        checked::checkIterator(addressOf(child_43) != hudSupportManager->field_4.address);
        string.construct(pointer<char>(kText_circle_HL_Icon));
        checked::checkIterator(addressOf(child_43) != hudSupportManager->field_4.address);
        auto* result4 = callVirtual<Object_16*>(exe::GuiWidget_FindChildByName(child_43->guiWidget_8, &string, 1), 21 /* GetCurrentColor */, {&local});
        const bool yes3 = result4->field_C == 1.0f;
        string.destroy();
        if (!yes3) return;
    }
    self->field_15C.field_154 = 0;
}

// 661240
// to polish: 15 places without a name
void HudSupportManagerScreen_BeginScrollBack(HudSupportManagerScreen* self) {
    part<u8>(self->field_15C.field_164, 1) = 1;
    callVirtual(pointer<void>(part<s32>(self->icon, 60)), 13, {0});
    callVirtual(pointer<void>(part<s32>(self->icon, 64)), 13, {0});
    String string{};
    String string2{};
    GuiWidget* section{};
    if (s32(self->icon[152]) == 0) {
        part<s32>(self->icon, 144) = part<s32>(self->icon, 12);
        part<s32>(self->icon, 148) = part<s32>(self->icon, 44);
        part<s32>(self->icon, 140) = self->guiWidget_B8.address;
        callVirtual(pointer<void>(part<s32>(self->icon, 32)), 13, {0});
        self->guiWidget_B8.address = self->guiWidget_B4.address;
        part<s32>(self->icon, 44) = part<s32>(self->icon, 40);
        part<s32>(self->icon, 12) = part<s32>(self->icon, 8);
        self->guiWidget_B4.address = self->guiWidget_B0.address;
        part<s32>(self->icon, 40) = part<s32>(self->icon, 36);
        part<s32>(self->icon, 8) = part<s32>(self->icon, 4);
        self->guiWidget_B0.address = self->section.address;
        part<s32>(self->icon, 36) = part<s32>(self->icon, 32);
        part<s32>(self->icon, 4) = part<s32>(self->icon, 0);
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(part<s32>(self->icon, 124), 0);
        self->section.address = addressOf(cloneSubtree);
        callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
        string.construct(pointer<char>(kText_icon_L_Icon));
        part<s32>(self->icon, 0) = addressOf(exe::GuiWidget_FindChildByName(self->section, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_number_Text));
        callVirtual(exe::GuiWidget_FindChildByName(part<s32>(self->icon, 0), &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        callVirtual(pointer<void>(part<s32>(self->icon, 0)), 34, {3, 0, 1.0f});
        string.construct(pointer<char>(kText_circle_small_01_Group));
        callVirtual(exe::GuiWidget_FindChildByName(self->section, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string.construct(pointer<char>(kText_circle_small_02_Group));
        callVirtual(exe::GuiWidget_FindChildByName(self->section, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string.construct(pointer<char>(kText_circle_HL_Icon));
        part<s32>(self->icon, 32) = addressOf(exe::GuiWidget_FindChildByName(self->section, &string, 1));
        string.destroy();
        callVirtual(pointer<void>(part<s32>(self->icon, 32)), 13, {1});
        callVirtual(pointer<void>(part<s32>(self->icon, 0)), 17, {-0.0f - self->field_15C.field_148});
        callVirtual(self->section.get(), 17 /* SetRotate */, {self->field_15C.field_148});
        section = self->section.get();
    }
    else {
        part<s32>(self->icon, 140) = self->section.address;
        part<s32>(self->icon, 148) = part<s32>(self->icon, 32);
        part<s32>(self->icon, 144) = part<s32>(self->icon, 0);
        callVirtual(pointer<void>(part<s32>(self->icon, 44)), 13, {0});
        self->section.address = self->guiWidget_B0.address;
        part<s32>(self->icon, 32) = part<s32>(self->icon, 36);
        part<s32>(self->icon, 0) = part<s32>(self->icon, 4);
        self->guiWidget_B0.address = self->guiWidget_B4.address;
        part<s32>(self->icon, 36) = part<s32>(self->icon, 40);
        part<s32>(self->icon, 4) = part<s32>(self->icon, 8);
        self->guiWidget_B4.address = self->guiWidget_B8.address;
        part<s32>(self->icon, 40) = part<s32>(self->icon, 44);
        part<s32>(self->icon, 8) = part<s32>(self->icon, 12);
        auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(part<s32>(self->icon, 124), 0);
        self->guiWidget_B8.address = addressOf(cloneSubtree2);
        callVirtual(cloneSubtree2, 13 /* SetVisible */, {1});
        string.construct(pointer<char>(kText_icon_L_Icon));
        part<s32>(self->icon, 12) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_number_Text));
        callVirtual(exe::GuiWidget_FindChildByName(part<s32>(self->icon, 12), &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        callVirtual(pointer<void>(part<s32>(self->icon, 12)), 34, {3, 0, 1.0f});
        string.construct(pointer<char>(kText_circle_small_01_Group));
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string.construct(pointer<char>(kText_circle_small_02_Group));
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string2.construct(pointer<char>(kText_circle_HL_Icon));
        part<s32>(self->icon, 44) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
        string2.destroy();
        callVirtual(pointer<void>(part<s32>(self->icon, 44)), 13, {1});
        GuiWidget* guiWidget = pointer<GuiWidget>(part<s32>(self->icon, 12));
        string.length = bitsOf(self->field_15C.field_14C * 5.0f - self->field_15C.field_148);
        callVirtual(guiWidget, 17 /* SetRotate */, {string.length});
        auto* guiWidget_B8 = self->guiWidget_B8.get();
        string.length = bitsOf(self->field_15C.field_14C * 5.0f + self->field_15C.field_148);
        callVirtual(guiWidget_B8, 17 /* SetRotate */, {string.length});
        section = self->guiWidget_B8.get();
    }
    exe::HudRadialIcon_SetLargeIconAlpha(section, 0);
    self->field_15C.field_160 = 1.0f;
}

// 6619E0
// to polish: 13 places without a name
void HudSupportManagerScreen_LayoutScrollRows(HudSupportManagerScreen* self) {
    const s32 value_17C = self->field_15C.field_17C;
    float x = (float(value_17C + 1) + self->field_15C.field_184) * self->field_15C.field_14C;
    if (value_17C < 4) {
        auto* object = as<Object_7>(advance(self, value_17C * 4 + 188));
        s32 value = 4 - value_17C;
        for (;;) {
            callVirtual(pointer<void>(at<s32>(object, -16)), 17, {self->field_15C.field_148 + x});
            callVirtual(object->field_0.get(), 17, {-self->field_15C.field_148 - x});
            object = advance(object, 4);
            const s32 value2 = value - 1;
            x += self->field_15C.field_14C;
            if (value == 1) break;
            value = value2;
        }
    }
    exe::HudRadialIcon_SetLargeIconAlpha(self->guiWidget_B8, 1.0f - self->field_15C.field_184);
    u32 local[4]{};
    auto* result = callVirtual<Object_17*>(pointer<void>(at<s32>(self, self->field_15C.field_1C8 * 4 + 220)), 21, {local});
    if (result->field_C != 1.0f) {
        callVirtual(pointer<void>(at<s32>(self, self->field_15C.field_1C8 * 4 + 220)), 19, {1.0f - self->field_15C.field_184});
    }
    if (self->field_15C.field_184 != 0.0f) return;
    part<u8>(self->field_15C.field_164, 1) = 0;
    self->field_15C.field_180 = 0;
    self->field_15C.field_181 = 0;
    callVirtual(pointer<void>(part<s32>(self->icon, 64)), 13, {1});
    callVirtual(pointer<void>(at<s32>(self, self->field_15C.field_1C8 * 4 + 220)), 19, {1.0f});
}

// 662020
// to polish: block left with break
void HudSupportManager_HighlightLoadout(HudSupportManager* self) {
    if (self->field_164 == 0u) {
        exe::SupportManager_PlayUnavailableSound(self);
        return;
    }
    Object_18* child_0 = pointer<Object_18>(at<s32>(pointer<u8>(bitsOf(self->field_160)), 0));
    u32 value = 0u;
    String string{};
    String string2{};
    s32 length2{};
    SizedStoragePool* sizedStoragePool{};
    GuiWidget* childByName{};
    char* characters{};
    u32 value2{};
    SizedStoragePool* singleton{};
    while (!callVirtual<bool>(self->field_3A4.get(), 6, {16}) || value != exe::function_951F10(self->field_3A4)) {
        do {
            if (!callVirtual<bool>(self->field_3A4.get(), 6, {16})) {
                string2.construct(pointer<char>(kText_circle_HL_Icon));
                checked::checkIterator(addressOf(child_0) != bitsOf(self->field_160));
                childByName = exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string2, 1);
                callVirtual(childByName, 13 /* SetVisible */, {value == self->field_334});
                characters = string2.characters.get();
                if (!characters) break;
                length2 = string2.length;
            }
            else {
                value2 = self->field_334 - 1;
                string.construct(pointer<char>(kText_circle_HL_Icon));
                checked::checkIterator(addressOf(child_0) != bitsOf(self->field_160));
                callVirtual(exe::GuiWidget_FindChildByName(child_0->guiWidget_8, &string, 1), 13 /* SetVisible */, {value == value2});
                characters = string.characters.get();
                if (!characters) break;
                length2 = string.length;
            }
            sizedStoragePool = pointer<SizedStoragePool>(length2 + 1);
            singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        } while (false);
        checked::checkIterator(addressOf(child_0) != bitsOf(self->field_160));
        child_0 = child_0->field_0.get();
        ++value;
        if (value >= self->field_164) break;
    }
}

// 665D20
void function_665D20(Object_19* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_5A69B0(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 667C90
Object_21* function_667C90(Object_21* self, Object_21* object) {
    if (self != object) {
        auto* child_4 = self->field_4.get();
        u32 local[2]{};
        exe::function_6641B0(self, local, self, *child_4, self, child_4);
        exe::function_65CE20(self, object);
    }
    return self;
}

// 667D30
Object_22* function_667D30(Object_22* self) {
    auto* result = exe::function_659B40();
    self->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    return self;
}

// 667D60
void* function_667D60(Object_24* self, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_25 part; u8 rest[4]; } local_{};
    Object_25& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_665530(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return advance(child_4, 16);
}

// 667E30
void* function_667E30(Object_28* self, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_29 part; u8 rest[4]; } local_{};
    Object_29& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_665710(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return advance(child_4, 16);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha), "auto_menu", "HudRadialIcon_SetLargeIconAlpha", GAME_STDCALL(HudRadialIcon_SetLargeIconAlpha)},
    {EXE_ROW(fn::menu::HudSupportManagerScreen_SyncCatalogCursor), "auto_menu", "HudSupportManagerScreen_SyncCatalogCursor", GAME_MEMBER(HudSupportManagerScreen_SyncCatalogCursor)},
    {EXE_ROW(fn::render::BSP_HudSupportManagerScreen_UpdateSlotHighlights), "auto_menu", "HudSupportManagerScreen_UpdateSlotHighlights", GAME_MEMBER(HudSupportManagerScreen_UpdateSlotHighlights)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_BeginScrollBack), "auto_menu", "HudSupportManagerScreen_BeginScrollBack", GAME_MEMBER(HudSupportManagerScreen_BeginScrollBack)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_LayoutScrollRows), "auto_menu", "HudSupportManagerScreen_LayoutScrollRows", GAME_MEMBER(HudSupportManagerScreen_LayoutScrollRows)},
    {EXE_ROW(fn::render::BSP_HudSupportManager_HighlightLoadout), "auto_menu", "HudSupportManager_HighlightLoadout", GAME_MEMBER(HudSupportManager_HighlightLoadout)},
    {EXE_ROW(fn::menu::fn_665D20), "auto_menu", "function_665D20", GAME_MEMBER(function_665D20)},
    {EXE_ROW(fn::menu::fn_667C90), "auto_menu", "function_667C90", GAME_MEMBER(function_667C90)},
    {EXE_ROW(fn::menu::fn_667D30), "auto_menu", "function_667D30", GAME_MEMBER(function_667D30)},
    {EXE_ROW(fn::menu::fn_667D60), "auto_menu", "function_667D60", GAME_MEMBER(function_667D60)},
    {EXE_ROW(fn::menu::function_667E30), "auto_menu", "function_667E30", GAME_MEMBER(function_667E30)},
};
extern "C" const x32::Fn k3a_0065E870 = GAME_STDCALL(HudRadialIcon_SetLargeIconAlpha); extern "C" void k3_0065E870(x32::Cpu& c) { k3a_0065E870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006619E0 = GAME_MEMBER(HudSupportManagerScreen_LayoutScrollRows); extern "C" void k3_006619E0(x32::Cpu& c) { k3a_006619E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00665D20 = GAME_MEMBER(function_665D20); extern "C" void k3_00665D20(x32::Cpu& c) { k3a_00665D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00667C90 = GAME_MEMBER(function_667C90); extern "C" void k3_00667C90(x32::Cpu& c) { k3a_00667C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00667D30 = GAME_MEMBER(function_667D30); extern "C" void k3_00667D30(x32::Cpu& c) { k3a_00667D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00667D60 = GAME_MEMBER(function_667D60); extern "C" void k3_00667D60(x32::Cpu& c) { k3a_00667D60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
