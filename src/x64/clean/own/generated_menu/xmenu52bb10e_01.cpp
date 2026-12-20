// xmenu52bb10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu52bb10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu52bb10e {
namespace {
// 52BB10
// to polish: long
void HudCounter_LayoutScore(HudCounter* self, Object_3* object, Object_4* object2, char* to) {
    String& string = argumentObject<String>(2);
    self->mode = 0;
    exe::GuiWidget_SetVisibilityRecursive(self->root, 1);
    callVirtual(self->root.get(), 13 /* SetVisible */, {1});
    exe::GuiWidget_SetVisibilityRecursive(self->root, 0);
    callVirtual(self->field_14.get(), 13, {0});
    callVirtual(self->secondText.get(), 13, {0});
    auto* firstText = self->firstText.get();
    Object_5 local{};
    local.field_0 = 0.5f;
    local.field_4 = 0.5f;
    callVirtual(firstText, 22 /* SetSizeAndRebuild */, {&local});
    self->firstText->alignment = 0;
    exe::TMPL_Rec18Array_Resize(&self->units, 0);
    self->fullHealth = 0.0f;
    const s32 value_4 = object->field_4;
    local.field_0 = 0.0f;
    s32 value_0{};
    if (value_4 <= 0) {
        value_0 = 0;
    }
    else {
        value_0 = 0;
        s32 value = 0;
        s32 value2{};
        s32 value3{};
        Object_9* child_0{};
        Object_11* child_8{};
        Object_12* child_02{};
        s32 value4{};
        Object_14* object5{};
        Object_15* child_4{};
        s32 value_42{};
        do {
            auto* child_03 = object->field_0.get();
            auto* p = as<Ref<Observer>>(child_03 + value_0);
            if (child_03[value_0]) {
                auto* p2 = (*p).get();
                local.field_2C = 0;
                local.field_30 = 0;
                local.field_34 = 0;
                local.field_28.field_0 = kTable_ObserverHandle;
                local.observer_3C.address = addressOf(p2);
                local.field_38 = 1;
                if (p2) exe::Observer_RegisterPair(p2, &local.field_28);
                local.field_28.field_0 = kTable_ObserverHandleDerived;
                auto* observerHandleDerived = &self->units;
                exe::TMPL_Rec18Array_PushBack(observerHandleDerived, &local.field_28);
                local.field_28.field_0 = kTable_ObserverHandle;
                auto* observer_3C = local.observer_3C.get();
                if (observer_3C) exe::Observer_UnregisterPair(observer_3C, &local.field_28);
                exe::CallbackOwner_Destroy(&local.field_28);
                if (!callVirtual<bool>(object->field_0.get()[value_0].get(), 23, {4})) {
                    if (callVirtual<bool>(object->field_0.get()[value_0].get(), 23, {24})) {
                        Object_19* object6 = pointer<Object_19>(at<s32>(observerHandleDerived->field_0, value + 20));
                        const s32 value_3CC = object6->field_3CC;
                        s32 value5{};
                        if (value_3CC < 4) {
                            value5 = 0;
                        }
                        else {
                            const s32 value6 = value_3CC - 3;
                            auto* object3 = &object6->field_3D4;
                            value5 = 0;
                            do {
                                if (u32(value5) <= 4u) {
                                    object5 = pointer<Object_14>(at<s32>(object3, -4));
                                    if (object5) self->fullHealth = object5->field_370 + self->fullHealth;
                                }
                                if (value5 >= -1 && value5 < 4) {
                                    child_0 = object3->field_0.get();
                                    if (child_0) self->fullHealth = child_0->field_370 + self->fullHealth;
                                }
                                value4 = value5 + 2;
                                if (value4 >= 0 && value4 < 5) {
                                    child_4 = object3->field_4.get();
                                    if (child_4) self->fullHealth = child_4->field_370 + self->fullHealth;
                                }
                                value3 = value5 + 3;
                                if (value3 >= 0 && value3 < 5) {
                                    child_8 = object3->field_8.get();
                                    if (child_8) self->fullHealth = child_8->field_370 + self->fullHealth;
                                }
                                value5 += 4;
                                object3 = advance(object3, 16);
                            } while (value5 < value6);
                            value_0 = bitsOf(local.field_0);
                        }
                        if (value5 < value_3CC) {
                            auto* object4 = as<Object_13>(advance(object6, value5 * 4 + 976));
                            s32 value7 = value_3CC - value5;
                            for (;;) {
                                if (u32(value5) <= 4u) {
                                    child_02 = object4->field_0.get();
                                    if (child_02) self->fullHealth = child_02->field_370 + self->fullHealth;
                                }
                                object4 = advance(object4, 4);
                                ++value5;
                                value2 = value7 - 1;
                                if (value7 == 1) break;
                                value7 = value2;
                            }
                        }
                    }
                }
                else {
                    local.field_0 = at<float>(pointer<u8>(at<s32>(observerHandleDerived->field_0, value + 20)), 876);
                    self->fullHealth = local.field_0 + self->fullHealth;
                }
            }
            value += 24;
            ++value_0;
            value_42 = object->field_4;
            local.field_0 = floatOf(value_0);
        } while (value_0 < value_42);
    }
    callVirtual(self->field_10.get(), 13, {1});
    callVirtual(self->field_10.get(), 34, {self->units.field_0->field_14->field_58, 0, 1.0f});
    if (string.length == 0) {
        const s32 result = callVirtual<s32>(self->units.field_0->field_14.get(), 5);
        exe::GuiText_SetLocalisedCString(self->firstText, value_0, result, 1);
    }
    else {
        exe::GuiText_SetLocalisedSource(self->firstText, value_0, &string, 1);
    }
    float x = self->firstText->width / 9.6e+02f;
    if (!(x > 0.1f)) x = 0.1f;
    auto* frame = self->frame.get();
    auto* p3 = &self->place;
    *p3 = self->margin + x;
    exe::GuiWidget_SetLocalPositionAndBounds(frame, p3);
    exe::GuiWidget_SetLocalPositionAndBounds(self->edge, p3);
    const float x2 = *p3 - self->origin;
    auto* background = self->background.get();
    local.field_C = 1.0f;
    local.field_8 = x2 / self->fullWidth;
    callVirtual(background, 18 /* SetScale */, {&local.field_8});
    exe::GuiWidget_GetResolvedPosition(self->edge, &local.field_1C);
    const float x_20 = local.field_20;
    const float x_24 = local.field_24;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->background, &local.field_28);
    local.field_0 = *resolvedPosition;
    auto* edge = self->edge.get();
    local.field_18 = x_24;
    local.field_10 = local.field_0 - 0.02f;
    local.field_14 = x_20 - 0.002f;
    exe::GuiWidget_SetResolvedPosition(edge, &local.field_10);
    auto* size = exe::GuiWidget_GetSize(self->edge);
    auto* edge2 = self->edge.get();
    local.field_4 = size->field_4;
    local.field_0 = x + 0.07f;
    callVirtual(edge2, 22 /* SetSize */, {&local});
    callVirtual(self->frame.get(), 13 /* SetVisible */, {0});
    callVirtual(self->bar.get(), 13, {0});
    callVirtual(self->background.get(), 13 /* SetVisible */, {0});
    string.destroy();
}

// 52C0C0
void HudCounterEntry_Destruct(HudCounterEntry* self) {
    if (self->field_A4 != 0) {
        auto* guiWidget_0 = self->guiWidget_0.get();
        if (guiWidget_0) callVirtual(guiWidget_0, 1 /* Provisional */, {1});
    }
    self->field_90.destroy();
    self->field_88.destroy();
    self->field_7C.destroy();
    auto* observerHandleDerived = &self->field_70;
    exe::TMPL_Rec18Array_Resize(observerHandleDerived, 0);
    exe::free(observerHandleDerived->field_0);
}

// 52C1B0
HudCounterEntry* HudCounterEntry_Construct(HudCounterEntry* self, GuiWidget* guiWidget, Object_24* object) {
    self->field_70.field_0.address = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_7C.length = 0;
    self->field_7C.characters.address = 0;
    self->field_88.length = 0;
    self->field_88.characters.address = 0;
    self->field_90.length = 0;
    self->field_90.characters.address = 0;
    self->field_A4 = 0;
    self->field_9C = 3;
    self->field_A5 = 0;
    self->field_A6 = 0;
    self->field_A8 = 0;
    self->field_A7 = 0;
    self->field_A9 = 0;
    String string{};
    exe::NativeString_Assign(&string, object->field_0);
    self->guiWidget_0.address = addressOf(exe::GuiWidget_FindChildByName(guiWidget, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_4);
    self->guiWidget_4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_C);
    self->guiWidget_8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_8);
    self->guiWidget_C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_10);
    self->guiWidget_10.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_14);
    self->guiWidget_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_20);
    self->guiWidget_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_28);
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_24);
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_2C);
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_18);
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    exe::NativeString_Assign(&string, object->field_1C);
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, &string, 1));
    string.destroy();
    auto* localPosition = exe::GuiWidget_GetLocalPosition(self->guiWidget_4);
    self->field_3C = localPosition->x;
    self->field_40 = localPosition->y;
    self->field_44 = localPosition->z;
    auto* localPosition2 = exe::GuiWidget_GetLocalPosition(self->guiWidget_8);
    self->field_30 = localPosition2->x;
    self->field_34 = localPosition2->y;
    self->field_38 = localPosition2->z;
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_C);
    self->field_60 = size->field_0;
    self->field_64 = size->field_4;
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_18);
    self->field_68 = size2->field_0;
    self->field_6C = size2->field_4;
    auto* localPosition3 = exe::GuiWidget_GetLocalPosition(self->guiWidget_18);
    self->field_48 = localPosition3->x;
    self->field_4C = localPosition3->y;
    self->field_50 = localPosition3->z;
    auto* localPosition4 = exe::GuiWidget_GetLocalPosition(self->guiWidget_24);
    self->field_54 = localPosition4->x;
    self->field_58 = localPosition4->y;
    self->field_5C = localPosition4->z;
    callVirtual(self->guiWidget_0.get(), 13 /* SetVisible */, {0});
    return self;
}

// 52C640
HudCounterEntry* HudCounterEntry_ConstructClone(HudCounterEntry* self, HudCounterEntry* hudCounterEntry) {
    self->field_70.field_0.address = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_7C.length = 0;
    self->field_7C.characters.address = 0;
    self->field_88.length = 0;
    self->field_88.characters.address = 0;
    self->field_90.length = 0;
    self->field_90.characters.address = 0;
    self->field_A4 = 1;
    self->field_9C = 3;
    self->field_A5 = 0;
    self->field_A6 = 0;
    self->field_A8 = 0;
    self->guiWidget_0.address = addressOf(exe::GuiWidget_CloneSubtree(hudCounterEntry->guiWidget_0, 0));
    auto* result = callVirtual<String*>(hudCounterEntry->guiWidget_4.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result, 1));
    auto* result2 = callVirtual<String*>(hudCounterEntry->guiWidget_8.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result2, 1));
    auto* result3 = callVirtual<String*>(hudCounterEntry->guiWidget_C.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result3, 1));
    auto* result4 = callVirtual<String*>(hudCounterEntry->guiWidget_2C.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result4, 1));
    auto* result5 = callVirtual<String*>(hudCounterEntry->guiWidget_10.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_10.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result5, 1));
    auto* result6 = callVirtual<String*>(hudCounterEntry->guiWidget_14.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result6, 1));
    auto* result7 = callVirtual<String*>(hudCounterEntry->guiWidget_18.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result7, 1));
    auto* result8 = callVirtual<String*>(hudCounterEntry->guiWidget_1C.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result8, 1));
    auto* result9 = callVirtual<String*>(hudCounterEntry->guiWidget_20.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result9, 1));
    auto* result10 = callVirtual<String*>(hudCounterEntry->guiWidget_24.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result10, 1));
    auto* result11 = callVirtual<String*>(hudCounterEntry->guiWidget_28.get(), 10 /* GetCurrentNodeName */);
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_0, result11, 1));
    self->field_3C = hudCounterEntry->field_3C;
    self->field_40 = hudCounterEntry->field_40;
    self->field_44 = hudCounterEntry->field_44;
    self->field_30 = hudCounterEntry->field_30;
    self->field_34 = hudCounterEntry->field_34;
    self->field_38 = hudCounterEntry->field_38;
    self->field_60 = hudCounterEntry->field_60;
    self->field_64 = hudCounterEntry->field_64;
    self->field_68 = hudCounterEntry->field_68;
    self->field_6C = hudCounterEntry->field_6C;
    self->field_48 = hudCounterEntry->field_48;
    self->field_4C = hudCounterEntry->field_4C;
    self->field_50 = hudCounterEntry->field_50;
    self->field_54 = hudCounterEntry->field_54;
    self->field_58 = hudCounterEntry->field_58;
    self->field_5C = hudCounterEntry->field_5C;
    callVirtual(self->guiWidget_0.get(), 13 /* SetVisible */, {0});
    return self;
}

// 52C850
// to polish: 6 places without a name
HudCounterEntry* HudCountersScreen_EnsureEntry(HudCountersScreen* self, s32 arg1) {
    const s32 value = arg1 + 1;
    auto* object = &self->scores;
    while (self->scores.field_4 < value) {
        const s32 value_8 = object->field_8;
        if (object->field_4 == value_8) {
            s32 value2 = value_8 * 2;
            if (value2 <= 1) value2 = 1;
            exe::TMPL_PtrArray_Reserve(object, value2);
        }
        auto* p = as<s32>(advance(object->field_0.get(), object->field_4 * 4));
        if (p) *p = 0;
        ++object->field_4;
    }
    auto* child_0 = self->scores.field_0.get();
    const s32 value3 = arg1 * 4;
    if (at<s32>(child_0, value3) != 0) return pointer<HudCounterEntry>(at<s32>(child_0, value3));
    auto* new_ = exe::operator_new(172);
    std::memset(new_, 0, 172u);
    HudCounterEntry* constructClone{};
    if (!new_) {
        constructClone = nullptr;
    }
    else {
        constructClone = exe::HudCounterEntry_ConstructClone(new_, self->unitCounter);
    }
    at<s32>(self->scores.field_0, value3) = addressOf(constructClone);
    const s32 value_82 = self->shown.field_8;
    auto* object2 = &self->shown;
    auto* p2 = as<Ref<HudCounterEntry>>(&self->scores.field_0->items_0[value3]);
    if (object2->field_4 == value_82) {
        s32 value4 = value_82 * 2;
        if (value4 <= 1) value4 = 1;
        exe::TMPL_PtrArray_Reserve(object2, value4);
    }
    auto* p3 = as<Ref<HudCounterEntry>>(advance(object2->field_0.get(), object2->field_4 * 4));
    if (p3) (*p3).address = (*p2).address;
    ++object2->field_4;
    return pointer<HudCounterEntry>(at<s32>(self->scores.field_0, value3));
}

// 52C990
void HudCounters_ShowScore(HudCounters* self, s32 arg1, Object_4* object, char* to, Object_4* object2, char* to2) {
    String& string3 = argumentObject<String>(2);
    String& string4 = argumentObject<String>(4);
    self->field_4 = 1;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    if (&string2 != &string4) {
        Object_4* length2 = pointer<Object_4>(string4.length);
        exe::NativeString_Resize(&string2, length2, 1);
        if (length2) std::memcpy(string2.characters.get(), string4.characters.get(), u32(string2.length));
    }
    Object_4* length3 = pointer<Object_4>(string3.length);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    auto* characters = string3.characters.get();
    if (&string != &string3) {
        exe::NativeString_Resize(&string, length3, 1);
        if (length3) std::memcpy(string.characters.get(), characters, u32(string.length));
    }
    auto* ensureEntry = exe::HudCountersScreen_EnsureEntry(self, arg1);
    exe::HudCounter_LayoutTimer(ensureEntry, string.length, string.characters, string2.length, string2.characters);
    exe::HudCounters_Relayout(self);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length3->field_1, 1);
    }
    string4.destroy();
}

// 52CAC0
// to polish: 6 places without a name
void HudCounters_ShowScorePair(HudCounters* self, s32 arg1, Object_4* object, char* to, Object_4* object2, char* to2, s32 arg6, s32 arg7) {
    String& string3 = argumentObject<String>(2);
    String& string4 = argumentObject<String>(4);
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 12) = at<s32>(&string4, 12);
    at<s32>(&string2, 8) = at<s32>(&string4, 8);
    self->field_4 = 1;
    string2.length = 0;
    string2.characters.address = 0;
    if (&string2 != &string4) {
        Object_4* length2 = pointer<Object_4>(string4.length);
        exe::NativeString_Resize(&string2, length2, 1);
        if (length2) std::memcpy(string2.characters.get(), string4.characters.get(), u32(string2.length));
    }
    Object_4* length3 = pointer<Object_4>(string3.length);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    auto* characters = string3.characters.get();
    if (&string != &string3) {
        exe::NativeString_Resize(&string, length3, 1);
        if (length3) std::memcpy(string.characters.get(), characters, u32(string.length));
    }
    auto* ensureEntry = exe::HudCountersScreen_EnsureEntry(self, arg1);
    exe::HudCounter_LayoutValue(ensureEntry, string.length, string.characters, string2.length, string2.characters, at<s32>(&string2, 8), at<s32>(&string2, 12));
    exe::HudCounters_Relayout(self);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length3->field_1, 1);
    }
    string4.destroy();
}

// 52CDF0
// to polish: 3 places without a name
void HudCountersScreen_Destruct(HudCountersScreen* self, HudCounterEntry* hudCounterEntry) {
    self->vtable = kTable_HudCountersScreen;
    exe::TMPL_PtrArray_Resize(&self->shown, 0);
    auto* unitCounter = self->unitCounter.get();
    if (unitCounter) {
        exe::HudCounterEntry_Destruct(unitCounter, hudCounterEntry);
        exe::free(unitCounter);
    }
    for (HudCounterEntry* hudCounterEntry2 = nullptr; s32(addressOf(hudCounterEntry2)) < self->scores.field_4; hudCounterEntry2 = advance(hudCounterEntry2, 1)) {
        auto* child_0 = self->scores.field_0.get();
        HudCounterEntry* hudCounterEntry3 = pointer<HudCounterEntry>(at<s32>(child_0, s32(addressOf(hudCounterEntry2)) * 4));
        auto* p = as<s32>(advance(child_0, s32(addressOf(hudCounterEntry2)) * 4));
        if (hudCounterEntry3) {
            exe::HudCounterEntry_Destruct(hudCounterEntry3, hudCounterEntry2);
            exe::free(hudCounterEntry3);
            *p = 0;
        }
    }
    auto* otherCounter = self->otherCounter.get();
    if (otherCounter) {
        exe::HudCounterEntry_Destruct(otherCounter, hudCounterEntry);
        exe::free(otherCounter);
    }
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    auto* object = &self->shown;
    exe::TMPL_PtrArray_Resize(object, 0);
    exe::free(object->field_0);
    auto* object2 = &self->scores;
    exe::TMPL_PtrArray_Resize(object2, 0);
    exe::free(object2->field_0);
    exe::FrontEndScreen_Destruct(self);
}

// 52CF00
void HudCountersScreen_RemoveEntryWidget(HudCountersScreen* self, s32 arg1) {
    if (self->scores.field_4 > arg1) {
        const s32 value = arg1 * 4;
        auto* p = as<Ref<HudCounterEntry>>(&self->scores.field_0->items_0[value]);
        if (*p) {
            auto* object = &self->shown;
            exe::TMPL_PtrArray_EraseAt(object, exe::TMPL_PtrArray_IndexOf(object, p));
            auto* p2 = as<Ref<HudCounterEntry>>(&self->scores.field_0->items_0[value]);
            auto* p22 = (*p2).get();
            if (p22) {
                exe::HudCounterEntry_Destruct(p22, p22);
                exe::free(p22);
                (*p2).address = 0;
            }
        }
    }
    exe::HudCounters_Relayout(self);
}

// 52D290
s32 function_52D290(Object_31* self, s32 arg1) {
    checked::checkIndex<36>(self, arg1);
    return self->field_4 + arg1 * 36;
}

// 52E0F0
WideString* WideString_ConstructFromWide(WideString* self, Object_33* object) {
    self->length = 0;
    self->text.address = 0;
    const s32 value = addressOf(&object->field_2);
    auto* object2 = object;
    Object_33* object3{};
    for (;;) {
        object3 = as<Object_33>(&object2->field_2);
        if (object2->field_0 == 0) break;
        object2 = object3;
    }
    exe::WideString_Resize(self, s32(addressOf(object3)) - value >> 1, 1);
    auto* text2 = self->text.get();
    if (text2) {
        s32 value_0{};
        do {
            value_0 = object->field_0;
            text2->field_0 = u16(value_0);
            object = advance(object, 2);
            text2 = advance(text2, 2);
        } while (u16(value_0) != 0);
    }
    return self;
}

// 52E150
u32 CreditsScreen_Exit(CreditsScreen* self) {
    exe::SoundStream_RequestStop(g_E198AC->soundStream_54);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    auto* object = pointer<Object_37>(game::exe::var::data::data_E18E64);
    Object_37* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&string, advance(object2, -0xE18E65), 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::data::data_E18E64), u32(string.length + 1));
    exe::SoundStream_Start(g_E198AC->soundStream_50, &string);
    string.destroy();
    auto* soundStream_50 = g_E198AC->soundStream_50.get();
    exe::SoundStream_RequestFadeIn(soundStream_50);
    u32 result = exe::function_AA33A0(exe::GuiManager_GetOrCreate(soundStream_50), 0);
    u32 value = 0u;
    for (;;) {
        auto* child_28 = self->field_28.get();
        if (!child_28) return result;
        const u32 value2 = self->field_2C - s32(addressOf(child_28)) >> 2;
        if (value >= value2) return value2;
        checked::checkIndex<4>(advance(self, 0x24), value);
        result = self->field_2C - s32(addressOf(child_28)) >> 2;
        auto* child_282 = self->field_28.get();
        auto* child_2822 = child_282[s32(value)].get();
        auto* p = as<s32>(child_282 + s32(value));
        if (child_2822) {
            result = callVirtual<u32>(child_2822, 1, {1});
            *p = 0;
        }
        ++value;
    }
}

// ---- functions whose arguments come in registers
void enter_52CDF0(Cpu& c) { enterPrivate(c, 0, [&] { return HudCountersScreen_Destruct(incoming<HudCountersScreen*>(c.ecx), incoming<HudCounterEntry*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudCounter_LayoutScore), "auto_menu", "HudCounter_LayoutScore", GAME_MEMBER(HudCounter_LayoutScore)},
    {EXE_ROW(fn::hud::BSP_HudCounterEntry_Destruct), "auto_menu", "HudCounterEntry_Destruct", GAME_MEMBER(HudCounterEntry_Destruct)},
    {EXE_ROW(fn::menu::HudCounterEntry_Construct), "auto_menu", "HudCounterEntry_Construct", GAME_MEMBER(HudCounterEntry_Construct)},
    {EXE_ROW(fn::hud::BSP_HudCounterEntry_ConstructClone), "auto_menu", "HudCounterEntry_ConstructClone", GAME_MEMBER(HudCounterEntry_ConstructClone)},
    {EXE_ROW(fn::hud::BSP_HudCountersScreen_EnsureEntry), "auto_menu", "HudCountersScreen_EnsureEntry", GAME_MEMBER(HudCountersScreen_EnsureEntry)},
    {EXE_ROW(fn::menu::HudCounters_ShowScore), "auto_menu", "HudCounters_ShowScore", GAME_MEMBER(HudCounters_ShowScore)},
    {EXE_ROW(fn::menu::HudCounters_ShowScorePair), "auto_menu", "HudCounters_ShowScorePair", GAME_MEMBER(HudCounters_ShowScorePair)},
    {s32(game::exe::fn::hud::BSP_HudCountersScreen_Destruct), "auto_menu", "HudCountersScreen_Destruct", enter_52CDF0},
    {EXE_ROW(fn::menu::HudCountersScreen_RemoveEntryWidget), "auto_menu", "HudCountersScreen_RemoveEntryWidget", GAME_MEMBER(HudCountersScreen_RemoveEntryWidget)},
    {EXE_ROW(fn::menu::fn_52D290), "auto_menu", "function_52D290", GAME_MEMBER(function_52D290)},
    {EXE_ROW(fn::other::BSP_WideString_ConstructFromWide_0052e0f0), "auto_menu", "WideString_ConstructFromWide", GAME_MEMBER(WideString_ConstructFromWide)},
    {EXE_ROW(fn::menu::CreditsScreen_Exit), "auto_menu", "CreditsScreen_Exit", GAME_MEMBER(CreditsScreen_Exit)},
};
extern "C" const x32::Fn k3a_0052C640 = GAME_MEMBER(HudCounterEntry_ConstructClone); extern "C" void k3_0052C640(x32::Cpu& c) { k3a_0052C640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052C850 = GAME_MEMBER(HudCountersScreen_EnsureEntry); extern "C" void k3_0052C850(x32::Cpu& c) { k3a_0052C850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052D290 = GAME_MEMBER(function_52D290); extern "C" void k3_0052D290(x32::Cpu& c) { k3a_0052D290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052E0F0 = GAME_MEMBER(WideString_ConstructFromWide); extern "C" void k3_0052E0F0(x32::Cpu& c) { k3a_0052E0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
