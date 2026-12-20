// xmenu5161c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5161c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5161c0e {
namespace {
// 5161C0
void TacticalLibraryScreen_ApplyNoseArt(TacticalLibraryScreen* self, s32 extra) {
    const s32 value_434 = self->field_434;
    checked::checkIndex<108>(advance(self, 0x444), value_434);
    const s32 value = at<s32>(self->field_448, value_434 * 108 + 72);
    auto* result = callVirtual<Object_6*>(exe::function_A9CA00(g_E198AC->field_70->field_B8), 10);
    s32 value_4 = result->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
    if (exe::function_BF8417(value_4) == 0) {
        g_E188A8->field_734 = value;
    }
    else {
        g_E188A8->field_730 = value;
    }
    Object_4 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    auto* object_10 = g_E188A8.get();
    local.field_0 = object_10->field_734;
    local.field_4 = object_10->field_730;
    exe::Session_SendMessageE3(&local);
    exe::TacticalLibraryScreen_Back(self, extra);
}

// 517280
void TacticalLibraryScreen_OnListboxActivate(TacticalLibraryScreen* self, s32 extra, Object_11* object, s32 arg2) {
    if (arg2 == self->field_54) {
        if (!exe::NativeString_EqualsCStringInsensitive(callVirtual<String*>(object, 10), kText__99999)) {
            const float x = float(self->field_3D0);
            if (x > self->field_3D4) self->field_3D4 = x - 0.0021f;
            if (self->field_3D4 > x) self->field_3D4 = x + 0.0021f;
        }
        else {
            exe::TacticalLibraryScreen_Back(advance(self, -100), extra);
        }
    }
}

// 517300
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: 9 places without a name, block left with break
void TacticalLibraryScreen_HandleGuiEvent(TacticalLibraryScreen* self, s32 extra, Object_13* object) {
    if (callVirtual<s32>(object, 23) == 3) {
        if ((object == exe::STL_inst(self->guiListbox_5C, 0) || object == exe::STL_inst(self->guiListbox_5C, 1) || object == exe::STL_inst(self->guiListbox_5C, 2)) && self->field_54C == -1.0f) {
            s32 value{};
            if (object == exe::STL_inst(self->guiListbox_5C, 1)) {
                value = 1;
            }
            else if (object == exe::STL_inst(self->guiListbox_5C, 2)) {
                value = 2;
            }
            else {
                value = 0;
            }
            exe::GuiListbox_SelectIndex(self->guiListbox_5C, value);
            self->field_54C = 0.5f;
            return;
        }
        callVirtual(object, 19, {1.0f});
        auto* child_F0 = object->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E18D7C);
        TacticalLibraryScreen* tacticalLibraryScreen{};
        if (*child_F0 == 162) {
            const s32 value2 = self->field_2C - 3;
            switch (value2) {
            case 0: {
                exe::TacticalLibraryScreen_PlayEntryMovie(advance(self, -104), extra);
                return;
            }
            case 2: {
                exe::FrontEnd_ShowDifficultySelect(advance(self, -104));
                return;
            }
            case 3: {
                tacticalLibraryScreen = advance(self, -104);
                if (!exe::TacticalLibraryScreen_IsEntryUnlocked(tacticalLibraryScreen)) return;
                break;
            }
            case 4: {
                if (self->field_54C == -1.0f) self->field_54C = 0.5f;
                return;
            }
            case 5: {
                exe::TacticalLibraryScreen_ApplyNoseArt(advance(self, -104));
                return;
            }
            default: {
                return;
            }
            }
        }
        else {
            auto* child_F02 = object->field_F0.get();
            if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E18D7C);
            if (*child_F02 == 167) {
                const s32 value_2C = self->field_2C;
                if (value_2C == 2 || (value_2C > 4 && value_2C <= 6)) exe::TacticalLibraryScreen_SwitchView(advance(self, -104), extra);
                return;
            }
            auto* child_F03 = object->field_F0.get();
            if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E18D7C);
            if (*child_F03 != 163) return;
            tacticalLibraryScreen = advance(self, -104);
            if (self->field_2C == 7) {
                exe::TacticalLibraryScreen_OpenOrderOfBattleView(tacticalLibraryScreen);
                return;
            }
        }
        exe::TacticalLibraryScreen_Back(tacticalLibraryScreen, extra);
        return;
    }
    do {
        if (object == self->field_554.get()) {
            exe::GuiScroller_SetAutoScroll(&self->field_64, 2, s32(floatBits(0.004f)), 1);
            if (callVirtual<s32>(object, 23) == 6) {
                callVirtual(object, 34, {2, 0, 1.0f});
                return;
            }
        }
        else if (object == self->field_550.get()) {
            exe::GuiScroller_SetAutoScroll(&self->field_64, 1, s32(floatBits(0.004f)), 1);
            if (callVirtual<s32>(object, 23) == 6) {
                callVirtual(object, 34, {2, 0, 1.0f});
                return;
            }
        }
        else if (object == self->field_558.get()) {
            exe::GuiScroller_BeginThumbDrag(&self->field_64);
            if (callVirtual<s32>(object, 23) == 6) {
                callVirtual(object, 34, {2, 0, 1.0f});
                return;
            }
        }
        else {
            s32 value3{};
            if (object != self->field_50C.get() && object != self->field_510.get()) {
                auto* object2 = &self->field_210;
                s32 value4 = 0;
                bool leave{};
                for (;;) {
                    leave = false;
                    if (addressOf(object) == u32(at<s32>(object2, -160)) || object == object2->field_0.get()) break;
                    ++value4;
                    object2 = advance(object2, 4);
                    if (value4 >= 40) {
                        leave = true;
                        break;
                    }
                }
                if (leave) {
                    if (callVirtual<s32>(object, 23) != 6) break;
                    callVirtual(object, 34, {2, 0, 1.0f});
                    return;
                }
                extra = (object != self->items_170[value4].get()) + 1;
                if (self->field_2C == 5) {
                    const s32 rowById = exe::TacticalLibraryScreen_FindRowById(advance(self, -104), value4);
                    exe::GuiListbox_SelectIndex(self->guiListbox_50, rowById);
                }
                if (extra == 0) {
                    if (callVirtual<s32>(object, 23) != 6) break;
                    callVirtual(object, 34, {2, 0, 1.0f});
                    return;
                }
                if (callVirtual<s32>(object, 23) != 6) return;
                const u32 result = callVirtual<u32>(object, 37);
                if (s16(result) >= 3) return;
                value3 = (result & 0xFFFFFF00u) | (extra == 1);
            }
            else {
                if (u16(callVirtual<s32>(object, 37)) == 3) return;
                value3 = object == self->field_50C.get();
            }
            exe::TacticalLibraryScreen_StepCarousel(advance(self, -104), extra, value3);
            if (callVirtual<s32>(object, 23) == 6) {
                callVirtual(object, 34, {2, 0, 1.0f});
                return;
            }
        }
    } while (false);
    if (callVirtual<s32>(object, 23) == 18) callVirtual(object, 33, {2});
}

// 517D90
// to polish: 3 places without a name
void FrontEndFrame_Destruct(FrontEndFrame* self) {
    at<s32>(&self->backdrops[0], 0) = kText__0_Q;
    at<s32>(&self->backdrops[2], 0) = kText_P_Q;
    auto* object = &self->set;
    s32 value = 13;
    s32 value2{};
    GuiManager* orCreate{};
    for (;;) {
        auto* object2 = object;
        s32 value3 = 5;
        for (;;) {
            if (object2->field_0) {
                orCreate = exe::GuiManager_GetOrCreate(0);
                exe::GuiManager_RemoveAndDestroyPage(orCreate, object2->field_0);
            }
            object2 = advance(object2, 52);
            value2 = value3 - 1;
            if (value3 == 1) break;
            value3 = value2;
        }
        object = advance(object, 4);
        const s32 value4 = value - 1;
        if (value == 1) break;
        value = value4;
    }
    auto* object3 = &self->field_110;
    s32 value5 = value2 + 2;
    s32 value6{};
    GuiManager* orCreate2{};
    for (;;) {
        auto* object4 = object3;
        s32 value7 = 5;
        for (;;) {
            if (object4->field_0) {
                orCreate2 = exe::GuiManager_GetOrCreate(0);
                exe::GuiManager_RemoveAndDestroyPage(orCreate2, object4->field_0);
            }
            object4 = advance(object4, 8);
            value6 = value7 - 1;
            if (value7 == 1) break;
            value7 = value6;
        }
        object3 = advance(object3, 4);
        const s32 value8 = value5 - 1;
        if (value5 == 1) break;
        value5 = value8;
    }
    auto* object5 = &self->field_138;
    s32 value9 = value6 + 2;
    GuiManager* orCreate3{};
    s32 value10{};
    s32 value11{};
    for (;;) {
        auto* object6 = object5;
        s32 value12 = 5;
        for (;;) {
            if (object6->field_0) {
                orCreate3 = exe::GuiManager_GetOrCreate(0);
                exe::GuiManager_RemoveAndDestroyPage(orCreate3, object6->field_0);
            }
            object6 = advance(object6, 8);
            value11 = value12 - 1;
            if (value12 == 1) break;
            value12 = value11;
        }
        object5 = advance(object5, 4);
        value10 = value9 - 1;
        if (value9 == 1) break;
        value9 = value10;
    }
    g_E18D80 = value10;
    at<s32>(&self->backdrops[2], 0) = kText_A;
    exe::FrontEndScreen_Destruct(self);
}

// 517ED0
s32 FrontEndFrame_Register(FrontEndFrame* self) {
    exe::FrontEndScreen_Register(self);
    auto* object = &self->set;
    self->field_160 = 4;
    s32 value = 0;
    u32 value2 = 0u;
    String string{};
    Object_19* page{};
    s32 value3{};
    char* singleton{};
    char* characters{};
    do {
        const s32 entry_E08500 = table_E08500[self->field_160 * 13 + value];
        s32 value4 = 0;
        auto* object2 = object;
        do {
            if (value4 == self->field_160 && entry_E08500 != 0) {
                string.construct(pointer<char>(entry_E08500));
                value2 |= 1;
                page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value2, &string, 1, 0);
            }
            else {
                page = nullptr;
            }
            object2->field_0.address = addressOf(page);
            if (value2 & 1) {
                characters = string.characters.get();
                value2 &= 0xFFFFFFFEu;
                if (characters) {
                    value3 = string.length + 1;
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
                }
            }
            ++value4;
            object2 = advance(object2, 52);
        } while (value4 < 5);
        ++value;
        object = advance(object, 4);
    } while (value < 13);
    auto* object3 = &self->field_110;
    s32 value5 = 0;
    char* characters2{};
    Object_19* page2{};
    s32 value6{};
    char* singleton2{};
    do {
        const s32 entry_E08604 = table_E08604[value5 + self->field_160 * 2];
        s32 value7 = 0;
        auto* object4 = object3;
        do {
            if (value7 == self->field_160 && entry_E08604 != 0) {
                string.construct(pointer<char>(entry_E08604));
                value2 |= 2;
                page2 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value2, &string, 1, 0);
            }
            else {
                page2 = nullptr;
            }
            object4->field_0.address = addressOf(page2);
            if (value2 & 2) {
                characters2 = string.characters.get();
                value2 &= 0xFFFFFFFDu;
                if (characters2) {
                    value6 = string.length + 1;
                    singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value6, 1);
                }
            }
            ++value7;
            object4 = advance(object4, 8);
        } while (value7 < 5);
        ++value5;
        object3 = advance(object3, 4);
    } while (value5 < 2);
    auto* object5 = &self->field_138;
    s32 value8 = 0;
    String string2{};
    Object_19* page3{};
    s32 value9{};
    char* singleton3{};
    char* characters3{};
    for (;;) {
        const s32 entry_E0862C = table_E0862C[value8 + self->field_160 * 2];
        s32 value10 = 0;
        auto* object6 = object5;
        do {
            if (value10 == self->field_160 && entry_E0862C != 0) {
                string2.construct(pointer<char>(entry_E0862C));
                value2 |= 4;
                page3 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value2, &string2, 1, 0);
            }
            else {
                page3 = nullptr;
            }
            object6->field_0.address = addressOf(page3);
            if (value2 & 4) {
                characters3 = string2.characters.get();
                value2 &= 0xFFFFFFFBu;
                if (characters3) {
                    value9 = string2.length + 1;
                    singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value9, 1);
                }
            }
            ++value10;
            object6 = advance(object6, 8);
        } while (value10 < 5);
        ++value8;
        object5 = advance(object5, 4);
        if (value8 >= 2) return value8;
    }
}

// 518250
// to polish: long
void FrontEndFrame_SelectLayoutSet(FrontEndFrame* self, s32 arg1, s32 arg2) {
    if (arg1 != self->field_160) {
        if (u8(arg2) != 0) {
            auto* object = &self->set;
            s32 value = 13;
            Object_19* child_0{};
            GuiManager* orCreate{};
            Object_19* child_02{};
            GuiManager* guiManager_4{};
            for (;;) {
                s32 value2 = 0;
                auto* object2 = object;
                do {
                    if (value2 != arg1) {
                        child_02 = object2->field_0.get();
                        if (child_02) {
                            guiManager_4 = child_02->guiManager_4.get();
                            if (guiManager_4 == pointer<GuiManager>(0x1)) {
                                orCreate = exe::GuiManager_GetOrCreate(guiManager_4);
                                exe::GuiManager_RemoveAndDestroyPage(orCreate, object2->field_0);
                            }
                            else {
                                child_0 = object2->field_0.get();
                                letGo(child_0);
                            }
                            object2->field_0.address = 0;
                        }
                    }
                    ++value2;
                    object2 = advance(object2, 52);
                } while (value2 < 5);
                object = advance(object, 4);
                const s32 value3 = value - 1;
                if (value == 1) break;
                value = value3;
            }
            auto* object3 = &self->field_110;
            s32 value4 = 2;
            GuiManager* guiManager_42{};
            Object_19* child_04{};
            GuiManager* orCreate2{};
            Object_19* child_03{};
            for (;;) {
                s32 value5 = 0;
                auto* object4 = object3;
                do {
                    if (value5 != arg1) {
                        child_03 = object4->field_0.get();
                        if (child_03) {
                            guiManager_42 = child_03->guiManager_4.get();
                            if (guiManager_42 == pointer<GuiManager>(0x1)) {
                                orCreate2 = exe::GuiManager_GetOrCreate(guiManager_42);
                                exe::GuiManager_RemoveAndDestroyPage(orCreate2, object4->field_0);
                            }
                            else {
                                child_04 = object4->field_0.get();
                                letGo(child_04);
                            }
                            object4->field_0.address = 0;
                        }
                    }
                    ++value5;
                    object4 = advance(object4, 8);
                } while (value5 < 5);
                object3 = advance(object3, 4);
                const s32 value6 = value4 - 1;
                if (value4 == 1) break;
                value4 = value6;
            }
            auto* object5 = &self->field_138;
            s32 value7 = 2;
            GuiManager* guiManager_43{};
            Object_19* child_06{};
            GuiManager* orCreate3{};
            Object_19* child_05{};
            for (;;) {
                s32 value8 = 0;
                auto* object6 = object5;
                do {
                    if (value8 != arg1) {
                        child_05 = object6->field_0.get();
                        if (child_05) {
                            guiManager_43 = child_05->guiManager_4.get();
                            if (guiManager_43 == pointer<GuiManager>(0x1)) {
                                orCreate3 = exe::GuiManager_GetOrCreate(guiManager_43);
                                exe::GuiManager_RemoveAndDestroyPage(orCreate3, object6->field_0);
                            }
                            else {
                                child_06 = object6->field_0.get();
                                letGo(child_06);
                            }
                            object6->field_0.address = 0;
                        }
                    }
                    ++value8;
                    object6 = advance(object6, 8);
                } while (value8 < 5);
                object5 = advance(object5, 4);
                const s32 value9 = value7 - 1;
                if (value7 == 1) break;
                value7 = value9;
            }
        }
        const s32 value10 = arg1 * 52;
        auto* object7 = as<Object_20>(advance(self, value10 + 12));
        Object_21* object8 = pointer<Object_21>(value10 + game::exe::var::data::data_E08500);
        u32 value11 = 0u;
        s32 value12 = 13;
        String string{};
        for (;;) {
            const s32 value_0 = object8->field_0;
            if (!object7->field_0) {
                Object_19* page{};
                if (value_0 == 0) {
                    page = nullptr;
                }
                else {
                    string.construct(pointer<char>(value_0));
                    value11 |= 1;
                    page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value11, &string, 1, 1);
                }
                object7->field_0.address = addressOf(page);
                if (value11 & 1) {
                    auto* characters = string.characters.get();
                    value11 &= 0xFFFFFFFEu;
                    if (characters) {
                        const s32 value13 = string.length + 1;
                        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value13, 1);
                    }
                }
            }
            object8 = advance(object8, 4);
            object7 = advance(object7, 4);
            const s32 value14 = value12 - 1;
            if (value12 == 1) break;
            value12 = value14;
        }
        auto* object9 = as<Object_22>(advance(self, arg1 * 8 + 272));
        Object_23* object10 = pointer<Object_23>(arg1 * 8 + game::exe::var::data::data_E08604);
        s32 value15 = 2;
        String string2{};
        for (;;) {
            const s32 value_02 = object10->field_0;
            if (!object9->field_0) {
                Object_19* page2{};
                if (value_02 == 0) {
                    page2 = nullptr;
                }
                else {
                    string2.construct(pointer<char>(value_02));
                    value11 |= 2;
                    page2 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value11, &string2, 1, 1);
                }
                object9->field_0.address = addressOf(page2);
                if (value11 & 2) {
                    auto* characters2 = string2.characters.get();
                    value11 &= 0xFFFFFFFDu;
                    if (characters2) {
                        const s32 value16 = string2.length + 1;
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value16, 1);
                    }
                }
            }
            object10 = advance(object10, 4);
            object9 = advance(object9, 4);
            const s32 value17 = value15 - 1;
            if (value15 == 1) break;
            value15 = value17;
        }
        auto* object11 = as<Object_24>(advance(self, arg1 * 8 + 312));
        Object_25* object12 = pointer<Object_25>(arg1 * 8 + game::exe::var::data::data_E0862C);
        s32 value18 = 2;
        String string3{};
        for (;;) {
            const s32 value_03 = object12->field_0;
            if (!object11->field_0) {
                Object_19* page3{};
                if (value_03 == 0) {
                    page3 = nullptr;
                }
                else {
                    string3.construct(pointer<char>(value_03));
                    value11 |= 4;
                    page3 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), value11, &string3, 1, 1);
                }
                object11->field_0.address = addressOf(page3);
                if (value11 & 4) {
                    auto* characters3 = string3.characters.get();
                    value11 &= 0xFFFFFFFBu;
                    if (characters3) {
                        const s32 value19 = string3.length + 1;
                        auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
                        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value19, 1);
                    }
                }
            }
            object12 = advance(object12, 4);
            object11 = advance(object11, 4);
            const s32 value20 = value18 - 1;
            if (value18 == 1) break;
            value18 = value20;
        }
        if (u8(arg2) != 0) self->field_160 = arg1;
    }
}

// 5189B0
// to polish: 6 places without a name
void FrontEndFrame_SetTitle(FrontEndFrame* self) {
    auto* orCreate = exe::FrontEndFrame_GetOrCreate(self);
    auto* orCreate2 = exe::FrontEndFrame_GetOrCreate(0);
    GuiWidget* guiWidget = pointer<GuiWidget>(at<s32>(orCreate, (g_E18D8C + orCreate2->field_160 * 2 + 78) * 4));
    if (!guiWidget) return;
    String string{};
    exe::NativeString_Assign(&string, kText_title_Text);
    auto* orCreate3 = exe::FrontEndFrame_GetOrCreate(0);
    auto* orCreate4 = exe::FrontEndFrame_GetOrCreate(0);
    GuiWidget* guiWidget2 = pointer<GuiWidget>(at<s32>(orCreate3, (g_E18D8C + orCreate4->field_160 * 2 + 78) * 4));
    auto* childByName = exe::GuiWidget_FindChildByName(guiWidget2, &string, 1);
    string.destroy();
    String string2{};
    exe::NativeString_Assign(&string2, kText_szarnyas_FrameBox);
    auto* orCreate5 = exe::FrontEndFrame_GetOrCreate(0);
    auto* orCreate6 = exe::FrontEndFrame_GetOrCreate(0);
    GuiWidget* guiWidget3 = pointer<GuiWidget>(at<s32>(orCreate5, (g_E18D8C + orCreate6->field_160 * 2 + 78) * 4));
    auto* childByName2 = exe::GuiWidget_FindChildByName(guiWidget3, &string2, 1);
    string2.destroy();
    exe::GuiText_SetLocalisedSource(childByName, childByName, self, 1);
    auto* object_10 = g_E188A8.get();
    Object_26 local{};
    Object_26 local2{};
    Object_26* object{};
    float x_4{};
    if (object_10->field_61F == 0 && object_10->field_634 == 0) {
        string.length = bitsOf(childByName->width / 9.6e+02f);
        const float length2 = floatOf(string.length);
        if (!(length2 > 0.26666666666666666)) {
            auto* size2 = exe::GuiWidget_GetSize(childByName2);
            const float x_42 = size2->field_4;
            local2.field_0 = 0.53333336f;
            local2.field_4 = x_42;
            object = &local2;
            callVirtual(childByName2, 22 /* SetSizeAndRebuild */, {object});
            return;
        }
        string.length = bitsOf(length2);
        auto* size = exe::GuiWidget_GetSize(childByName2);
        x_4 = size->field_4;
        local.field_0 = floatOf(string.length) + 0.26666667f;
    }
    else {
        auto* size3 = exe::GuiWidget_GetSize(childByName2);
        x_4 = size3->field_4;
        local.field_0 = 0.7f;
    }
    local.field_4 = x_4;
    object = &local;
    callVirtual(childByName2, 22 /* SetSizeAndRebuild */, {object});
}

// 518B90
// to polish: 4 places without a name
void FrontEndFrame_SetFlag(FrontEndFrame* self) {
    g_E08654.address = addressOf(self);
    if (g_E18D88 >= 0) {
        auto* orCreate = exe::FrontEndFrame_GetOrCreate(self);
        auto* orCreate2 = exe::FrontEndFrame_GetOrCreate(0);
        GuiWidget* guiWidget = pointer<GuiWidget>(at<s32>(orCreate, (g_E18D88 + orCreate2->field_160 * 2 + 68) * 4));
        if (guiWidget) {
            String string{};
            exe::NativeString_Assign(&string, kText_frame_flag_Icon);
            auto* orCreate3 = exe::FrontEndFrame_GetOrCreate(0);
            auto* orCreate4 = exe::FrontEndFrame_GetOrCreate(0);
            GuiWidget* guiWidget2 = pointer<GuiWidget>(at<s32>(orCreate3, (g_E18D88 + orCreate4->field_160 * 2 + 68) * 4));
            auto* childByName = exe::GuiWidget_FindChildByName(guiWidget2, &string, 1);
            callVirtual(childByName, 34, {global<u16>(game::exe::var::data::data_E08654), 0, 1.0f});
            string.destroy();
        }
    }
}

// 518C80
// to be polished: plain form, because: plain form asked for
void enter_518C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    esi = ecx;
    edi = 0;
    goto at518C90;
at518C90:
    eax = memory<u32>(esi + 0x160);
    ecx = edi + eax * 2 + 0x44;
    if (memory<u32>(esi + ecx * 4) == 0) goto at518CBA;
    { const u32 left = edi, right = memory<u32>(game::exe::var::menu::frameSelectWithTitleValue), result = u32(left - right); zero = result == 0; }
    edx = eax;
    eax = edi + edx * 2 + 0x44;
    ecx = memory<u32>(esi + eax * 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (zero) ? 1 : 0);
    wordC = eax;
    enter(c, entry - 0xC, edx, game::exe::fn::menu::applyFrame + 0x3A);
at518CBA:
    edi += 1;
    if (s32(edi) < 2) goto at518C90;
    edi = 0;
    goto at518CD0;
at518CD0:
    eax = memory<u32>(esi + 0x160);
    ecx = edi + eax * 2 + 0x4E;
    if (memory<u32>(esi + ecx * 4) == 0) goto at518CFA;
    { const u32 left = edi, right = memory<u32>(game::exe::var::menu::frameSelectWithTitleValue2), result = u32(left - right); zero = result == 0; }
    edx = eax;
    eax = edi + edx * 2 + 0x4E;
    ecx = memory<u32>(esi + eax * 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (zero) ? 1 : 0);
    wordC = eax;
    enter(c, entry - 0xC, edx, game::exe::fn::menu::applyFrame + 0x7A);
at518CFA:
    edi += 1;
    if (s32(edi) < 2) goto at518CD0;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x5D4) == 0xDu) goto at518D59;
    edi = 0;
at518D12:
    ecx = memory<u32>(esi + 0x160);
    ecx = ecx * 0xDu;
    ecx += edi;
    if (memory<u32>(esi + ecx * 4 + 0xC) == 0) goto at518D44;
    edx = memory<u32>(esi + 0x160);
    edx = edx * 0xDu;
    edx += edi;
    { const u32 left = edi, right = memory<u32>(game::exe::var::menu::frameSelectValue), result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + edx * 4 + 0xC);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    setLow(edx, (zero) ? 1 : 0);
    wordC = edx;
    enter(c, entry - 0xC, eax, game::exe::fn::menu::applyFrame + 0xC4);
at518D44:
    edi += 1;
    if (s32(edi) < 13) goto at518D12;
    ecx = memory<u32>(game::exe::var::data::data_E08654);
    edi = word8;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::app::BSP_FrontEndFrame_SetFlag); return; }  // FrontEndFrame_SetFlag
at518D59:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// 518E00
// to polish: 4 places without a name
void* FrontEndFrame_CollectChildren(FrontEndFrame* self, s32 arg1) {
    const s32 value = self->field_160 * 13 + g_E18D84;
    void* p = as<void>(advance(self, value * 4 + 12));
    if (at<s32>(&self->set, value * 4) != 0) exe::function_4D6790(arg1, p);
    const s32 value2 = g_E18D88 + self->field_160 * 2 + 68;
    void* p2 = &self->backdrops[value2];
    if (at<s32>(&self->backdrops[value2], 0) != 0) exe::function_4D6790(arg1, p2);
    const s32 value3 = g_E18D8C + self->field_160 * 2 + 78;
    void* p3 = &self->backdrops[value3];
    if (at<s32>(&self->backdrops[value3], 0) == 0) return p3;
    void* result = pointer<void>(exe::function_4D6790(arg1, p3));
    return result;
}

// 519BB0
// to polish: block left with break
u8 HudPilotScreen_Update(HudPilotScreen* self, s32 extra, float x1) {
    auto* object_10 = g_E188A8.get();
    s32 value_61F = object_10->field_61F;
    String string{};
    String string2{};
    if (u8(value_61F) == 0 && object_10->field_620 == u8(value_61F)) {
        do {
            s32 length2{};
            char* characters{};
            if (!exe::UnitInstance_IsLocalPlayerRole(self->unitInstance_1C, 1)) {
                exe::NativeString_Assign(&string2, kText_role_Text);
                exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string2, 1), extra, kText_ingame_pilotai, 1);
                characters = string2.characters.get();
                if (!characters) break;
                length2 = string2.length;
            }
            else {
                exe::NativeString_Assign(&string, kText_role_Text);
                exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1), extra, kText_ingame_pilotplayer, 1);
                characters = string.characters.get();
                if (!characters) break;
                length2 = string.length;
            }
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        } while (false);
        if (!exe::Plane_IsLocalInputEnabled(self->unitInstance_1C)) {
            exe::InGameHudRoot_SetSpectatedUnit(g_E198C4->screens, self->unitInstance_1C->field_9D4);
            return u8(exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 36, self->unitInstance_1C));
        }
        exe::HudPilotScreen_UpdateBinocularView(x1);
        exe::PlanePilotView_BuildPlayerCommand(self, x1);
        exe::HudPilotScreen_PulseAttachedKind25(self);
        exe::HudMarkersScreen_SetViewCentre(g_E198C4->hudMarkersScreen_48, 0.5f, 0.5f);
        value_61F = exe::HudWeaponGroupScreen_Update(g_E198C4->hudWeaponGroupScreen_50);
    }
    return u8(value_61F);
}

// 51A590
void BriefingScreen_CountPages(BriefingScreen* self) {
    auto* historyPage = self->historyPage.get();
    const s32 value = historyPage ? self->field_118 - s32(addressOf(historyPage)) >> 2 : 0;
    const u32 value2 = historyPage ? u32(self->field_118 - s32(addressOf(historyPage)) >> 2) : 0u;
    self->currentPage = u32(s32(self->currentPage) + value) % value2;
    u32 value3 = 0u;
    for (;;) {
        auto* historyPage2 = self->historyPage.get();
        if (!historyPage2 || value3 >= u32(self->field_118 - s32(addressOf(historyPage2)) >> 2)) return;
        checked::checkIndex<4>(advance(self, 0x110), value3);
        auto* historyPage3 = self->historyPage.get();
        callVirtual(historyPage3[s32(value3)].get(), 13, {(addressOf(historyPage3) & 0xFFFFFF00u) | (value3 == self->currentPage)});
        ++value3;
    }
}

// ---- functions whose arguments come in registers
void enter_5161C0(Cpu& c) { enterPrivate(c, 0, [&] { return TacticalLibraryScreen_ApplyNoseArt(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_517280(Cpu& c) { enterPrivate(c, 2, [&] { return TacticalLibraryScreen_OnListboxActivate(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_11*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_517300(Cpu& c) { enterPrivate(c, 1, [&] { return TacticalLibraryScreen_HandleGuiEvent(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_13*>(c, 0)); }); }
void enter_519BB0(Cpu& c) { enterPrivate(c, 1, [&] { return HudPilotScreen_Update(incoming<HudPilotScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_ApplyNoseArt), "auto_menu", "TacticalLibraryScreen_ApplyNoseArt", enter_5161C0},
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_OnListboxActivate), "auto_menu", "TacticalLibraryScreen_OnListboxActivate", enter_517280},
    {s32(game::exe::fn::hud::BSP_TacticalLibraryScreen_HandleGuiEvent), "auto_menu", "TacticalLibraryScreen_HandleGuiEvent", enter_517300},
    {EXE_ROW(fn::app::BSP_FrontEndFrame_Destruct), "auto_menu", "FrontEndFrame_Destruct", GAME_MEMBER(FrontEndFrame_Destruct)},
    {EXE_ROW(fn::menu::FrontEndFrame_Register), "auto_menu", "FrontEndFrame_Register", GAME_MEMBER(FrontEndFrame_Register)},
    {EXE_ROW(fn::app::BSP_FrontEndFrame_SelectLayoutSet), "auto_menu", "FrontEndFrame_SelectLayoutSet", GAME_MEMBER(FrontEndFrame_SelectLayoutSet)},
    {EXE_ROW(fn::frontEndFrame::setTitle), "auto_menu", "FrontEndFrame_SetTitle", GAME_MEMBER(FrontEndFrame_SetTitle)},
    {EXE_ROW(fn::app::BSP_FrontEndFrame_SetFlag), "auto_menu", "FrontEndFrame_SetFlag", GAME_MEMBER(FrontEndFrame_SetFlag)},
    {s32(game::exe::fn::menu::applyFrame), "auto_menu", "FrontEndFrame_ApplySelection", enter_518C80},
    {EXE_ROW(fn::menu::FrontEndFrame_CollectChildren), "auto_menu", "FrontEndFrame_CollectChildren", GAME_MEMBER(FrontEndFrame_CollectChildren)},
    {s32(game::exe::fn::planes::BSP_HudPilotScreen_Update), "auto_menu", "HudPilotScreen_Update", enter_519BB0},
    {EXE_ROW(fn::other::BSP_BriefingScreen_CountPages), "auto_menu", "BriefingScreen_CountPages", GAME_MEMBER(BriefingScreen_CountPages)},
};
extern "C" const x32::Fn k3a_00518250 = GAME_MEMBER(FrontEndFrame_SelectLayoutSet); extern "C" void k3_00518250(x32::Cpu& c) { k3a_00518250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0051A590 = GAME_MEMBER(BriefingScreen_CountPages); extern "C" void k3_0051A590(x32::Cpu& c) { k3a_0051A590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00518B90 = GAME_MEMBER(FrontEndFrame_SetFlag); extern "C" void k3_00518B90(x32::Cpu& c) { k3a_00518B90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005161C0 = &::game::xmenu5161c0e::enter_5161C0; extern "C" void k3_005161C0(x32::Cpu& c) { k3a_005161C0(c); }   // K3 direct target (batch 6: adapter of this module)
