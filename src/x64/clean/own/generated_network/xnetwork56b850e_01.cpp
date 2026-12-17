// xnetwork56b850e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork56b850e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork56b850e {
namespace {
// 56B850
Object_2* SessionBrowser_FindSessionById(SessionBrowser* self, Object_2* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_4);
    local.sessionBrowser_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.sessionBrowser_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->sessionBrowser_0.address = object2->sessionBrowser_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 56B8C0
Object_6* function_56B8C0(Object_5* self, Object_6* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_7 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_7 local2{};
    Object_7* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 56D660
// to polish: long
void MultiSessionBrowserScreen_FillSessionSettings(MultiSessionBrowserScreen* self) {
    s32 value = 0;
    u32 value2 = 0u;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    char* p{};
    char* singleton{};
    s32 length2{};
    char* characters{};
    String* assign{};
    char* characters2{};
    char* p2{};
    char* singleton2{};
    char* characters3{};
    bool yes{};
    String* assign2{};
    char* p3{};
    char* singleton3{};
    s32 value3{};
    String* assign3{};
    char* characters4{};
    for (;;) {
        auto* inst = exe::STL_inst(part<s32>(self->items_19, 27), value);
        string.construct(pointer<char>(kText_setting_value_Text));
        auto* childByName = exe::GuiWidget_FindChildByName(inst, &string, 1);
        string.destroy();
        bool leave = false;
        bool leave2 = false;
        switch (value) {
        case 0: case 1: case 2: case 3: case 4: {
            yes = s32(self->items_10[value]) != 0;
            leave2 = true;
            break;
        }
        case 5: {
            if (self->field_15 == 0) {
                assign = exe::NativeString_Assign(&string2, kText_globals_no);
                value2 |= 2;
            }
            else {
                assign = exe::NativeString_FromInt(&string3, self->field_244);
                value2 |= 1;
            }
            exe::GuiText_SetLocalisedSource(childByName, value2, assign, 1);
            if (value2 & 2) {
                characters3 = string2.characters.get();
                value2 &= 0xFFFFFFFDu;
                if (characters3) {
                    p3 = pointer<char>(string2.length + 1);
                    singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, p3, 1);
                }
            }
            if (!(value2 & 1)) {
                leave = true;
                break;
            }
            characters2 = string3.characters.get();
            value2 &= 0xFFFFFFFEu;
            if (!characters2) {
                leave = true;
                break;
            }
            length2 = string3.length;
            break;
        }
        case 6: {
            if (self->field_16 == 0) {
                assign3 = exe::NativeString_Assign(&string4, kText_globals_no);
                value2 |= 8;
            }
            else {
                assign3 = exe::NativeString_FromInt(&string5, self->field_248);
                value2 |= 4;
            }
            exe::GuiText_SetLocalisedSource(childByName, value2, assign3, 1);
            if (value2 & 8) {
                characters = string4.characters.get();
                value2 &= 0xFFFFFFF7u;
                if (characters) {
                    p2 = pointer<char>(string4.length + 1);
                    singleton2 = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
                }
            }
            if (!(value2 & 4)) {
                leave = true;
                break;
            }
            characters2 = string5.characters.get();
            value2 &= 0xFFFFFFFBu;
            if (!characters2) {
                leave = true;
                break;
            }
            length2 = string5.length;
            break;
        }
        case 7: {
            if (self->field_17 == 0) {
                assign2 = exe::NativeString_Assign(&string6, kText_globals_no);
                value2 |= 0x20u;
            }
            else {
                assign2 = exe::NativeString_FromInt(&string7, self->field_24C);
                value2 |= 0x10u;
            }
            exe::GuiText_SetLocalisedSource(childByName, value2, assign2, 1);
            if (value2 & 0x20u) {
                characters4 = string6.characters.get();
                value2 &= 0xFFFFFFDFu;
                if (characters4) {
                    p = pointer<char>(string6.length + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(characters4);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters4, p, 1);
                }
            }
            if (!(value2 & 0x10u)) {
                leave = true;
                break;
            }
            characters2 = string7.characters.get();
            value2 &= 0xFFFFFFEFu;
            if (!characters2) {
                leave = true;
                break;
            }
            length2 = string7.length;
            break;
        }
        case 8: {
            yes = self->field_18 != 0;
            leave2 = true;
            break;
        }
        default: {
            value3 = kText_ERROR;
            exe::GuiText_SetLocalisedCString(childByName, value2, value3, 1);
            leave = true;
            break;
        }
        }
        if (!leave2 && !leave) {
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters2, length2 + 1, 1);
            leave = true;
        }
        if (!leave) {
            if (yes) {
                value3 = kText_globals_yes;
                exe::GuiText_SetLocalisedCString(childByName, value2, value3, 1);
            }
            else {
                value3 = kText_globals_no;
                exe::GuiText_SetLocalisedCString(childByName, value2, value3, 1);
            }
        }
        ++value;
        if (value >= 9) return;
    }
}

// 56D9A0
void MultiSessionBrowserScreen_BuildFilterRows(MultiSessionBrowserScreen* self) {
    auto* object = as<Object_10>(self->items_10);
    self->field_240 = 0.0f;
    auto* object2 = &self->field_54;
    auto* object3 = pointer<Object_17>(game::exe::var::data::data_E086C4);
    float x = 0.0f;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    Vec3 place{};
    do {
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_F4, self->field_100);
        object2->guiWidget_0.address = addressOf(cloneSubtree);
        callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
        string.construct(pointer<char>(kText_setting_var_Text));
        auto* childByName = exe::GuiWidget_FindChildByName(object2->guiWidget_0, &string, 1);
        string.destroy();
        string2.construct(pointer<char>(kText_setting_2_Text));
        auto* childByName2 = exe::GuiWidget_FindChildByName(object2->guiWidget_0, &string2, 1);
        string2.destroy();
        callVirtual(childByName2, 13 /* SetVisible */, {1});
        string3.construct(pointer<char>(kText_nike_Icon));
        auto* childByName3 = exe::GuiWidget_FindChildByName(object2->guiWidget_0, &string3, 1);
        string3.destroy();
        callVirtual(childByName3, 13 /* SetVisible */, {object->field_0});
        const s32 value_0 = object3->field_0;
        string4.construct(pointer<char>(value_0));
        exe::GuiText_SetLocalisedSource(childByName, 0, &string4, 1);
        string4.destroy();
        const float x2 = x + self->field_108;
        place.x = self->field_104;
        const float x_10C = self->field_10C;
        place.y = x2;
        auto* guiWidget_0 = object2->guiWidget_0.get();
        place.z = x_10C;
        exe::GuiWidget_SetResolvedPosition(guiWidget_0, &place);
        object = advance(object, 1);
        object3 = advance(object3, 4);
        object2 = advance(object2, 4);
        x = self->refreshIn + x;
    } while (s32(addressOf(object3)) < s32(game::exe::var::data::data_E086E8));
    auto* guiScroller = &self->field_12C;
    exe::GuiScroller_AttachContent(guiScroller, 0);
    auto* size = exe::GuiWidget_GetSize(part<s32>(self->items_19, 43));
    exe::GuiScroller_SetScrollRange(guiScroller, self->field_240 - size->field_4);
}

// 56DCB0
s32 MultiSessionBrowserScreen_Exit(MultiSessionBrowserScreen* self) {
    g_E086C0 = -1;
    if (self->field_F0 != 0) {
        self->field_F1 = 1;
        exe::GuiListbox_ClearItems(part<s32>(self->items_19, 27));
        String string{};
        exe::NativeString_Assign(&string, kText_cucc_Group);
        exe::function_AA83F0(exe::GuiWidget_FindChildByName(part<s32>(self->items_19, 19), &string, 1));
        string.destroy();
    }
    g_E19698->field_4 = 0;
    callVirtual(pointer<void>(part<s32>(self->items_19, 19)), 13, {0});
    return callVirtual<s32>(pointer<void>(part<s32>(self->items_19, 19)), 24, {0});
}

// 56DD80
// to polish: 19 places without a name, block left with break
void MultiSessionBrowserScreen_RefreshFilterRows(MultiSessionBrowserScreen* self) {
    s32 value = 0;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    String string11{};
    String string12{};
    String string13{};
    String string14{};
    String* fromInt{};
    s32 value2{};
    s32 value3{};
    char* characters{};
    String* fromInt2{};
    s32 length2{};
    char* characters2{};
    String* fromInt3{};
    GuiText* childByName{};
    char* p{};
    for (;;) {
        string.construct(pointer<char>(kText_nike_Icon));
        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string, 1), 13 /* SetVisible */, {0});
        string.destroy();
        string2.construct(pointer<char>(kText_setting_2_Text));
        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string2, 1), 13 /* SetVisible */, {0});
        string2.destroy();
        bool leave = false;
        do {
            if (value > 4) {
                if (value == 8) {
                    string4.construct(pointer<char>(kText_nike_Icon));
                    childByName = exe::GuiWidget_FindChildByName(self->guiWidget_74, &string4, 1);
                    callVirtual(childByName, 13 /* SetVisible */, {self->field_18});
                    characters2 = string4.characters.get();
                    if (!characters2) {
                        leave = true;
                        break;
                    }
                    length2 = string4.length;
                }
                else {
                    string5.construct(pointer<char>(kText_setting_2_Text));
                    callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string5, 1), 13 /* SetVisible */, {1});
                    string5.destroy();
                    if (s32(self->items_10[value]) != 0) {
                        exe::NativeString_Assign(&string6, kText_nike_Icon);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string6, 1), 13 /* SetVisible */, {0});
                        string6.destroy();
                        exe::NativeString_Assign(&string7, kText_setting_2_Text);
                        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string7, 1), 13 /* SetVisible */, {1});
                        string7.destroy();
                        value3 = value - 5;
                        if (value == 5) {
                            exe::NativeString_Assign(&string10, kText_setting_2_Text);
                            fromInt = exe::NativeString_FromInt(&string14, self->field_244);
                            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_68, &string10, 1), 0, fromInt, 1);
                            string14.destroy();
                            characters = string10.characters.get();
                            if (!characters) {
                                leave = true;
                                break;
                            }
                            p = pointer<char>(string10.length + 1);
                            characters2 = characters;
                            break;
                        }
                        value2 = value3 - 1;
                        if (value3 == 1) {
                            exe::NativeString_Assign(&string9, kText_setting_2_Text);
                            fromInt3 = exe::NativeString_FromInt(&string13, self->field_248);
                            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->thirdThumb, &string9, 1), 0, fromInt3, 1);
                            string13.destroy();
                            characters = string9.characters.get();
                            if (!characters) {
                                leave = true;
                                break;
                            }
                            p = pointer<char>(string9.length + 1);
                            characters2 = characters;
                            break;
                        }
                        if (value2 != 1) {
                            leave = true;
                            break;
                        }
                        exe::NativeString_Assign(&string8, kText_setting_2_Text);
                        fromInt2 = exe::NativeString_FromInt(&string12, self->field_24C);
                        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->thirdArrows, &string8, 1), 0, fromInt2, 1);
                        string12.destroy();
                        characters = string8.characters.get();
                        if (!characters) {
                            leave = true;
                            break;
                        }
                        p = pointer<char>(string8.length + 1);
                        characters2 = characters;
                        break;
                    }
                    exe::NativeString_Assign(&string11, kText_setting_2_Text);
                    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string11, 1), 0, kText_globals_no, 1);
                    characters2 = string11.characters.get();
                    if (!characters2) {
                        leave = true;
                        break;
                    }
                    length2 = string11.length;
                }
            }
            else {
                if (s32(self->items_10[value]) == 0) {
                    leave = true;
                    break;
                }
                string3.construct(pointer<char>(kText_nike_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&self->field_54, value * 4), &string3, 1), 13 /* SetVisible */, {1});
                characters2 = string3.characters.get();
                if (!characters2) {
                    leave = true;
                    break;
                }
                length2 = string3.length;
            }
            characters = pointer<char>(length2 + 1);
            p = characters;
        } while (false);
        if (!leave) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
        }
        ++value;
        if (value >= 9) return;
    }
}

// 56E360
void MultiSessionBrowserScreen_BeginFilterEdit(MultiSessionBrowserScreen* self) {
    self->field_254 = self->field_248;
    self->field_250 = self->field_244;
    self->field_258 = self->field_24C;
    self->items_19[1] = u8(self->items_10[1]);
    self->items_19[0] = u8(self->items_10[0]);
    self->items_19[2] = u8(self->items_10[2]);
    self->items_19[4] = u8(self->items_10[4]);
    self->items_19[3] = u8(self->items_10[3]);
    self->items_19[5] = self->field_15;
    self->items_19[7] = self->field_17;
    self->items_19[6] = self->field_16;
    self->items_19[8] = self->field_18;
    exe::MultiSessionBrowserScreen_FillSessionSettings(self);
    exe::GuiListbox_SelectIndex(part<s32>(self->items_19, 27), 0);
}

// 56E3E0
// to polish: 101 places without a name
void MultiSessionBrowserScreen_UpdateCommandBar(MultiSessionBrowserScreen* self) {
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    char* characters{};
    s32 length2{};
    char* singleton{};
    if (pointer<u8>(part<s32>(self->items_19, 27))[133] != 0) {
        exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 24), kText_globals_cancel);
        exe::NativeString_Assign(advance(&string, 16), kText_globals_change);
        exe::NativeString_Assign(advance(&string, 8), kText_globals_navigate);
        exe::NativeString_Assign(&string, kText_globals_accept);
        auto* mainMenuCommandBar = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, -77, advance(&string, 8), 1, -81, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
        string.destroy();
        advance(&string, 8)->destroy();
        advance(&string, 16)->destroy();
        advance(&string, 24)->destroy();
        characters = pointer<char>(at<s32>(&string, 36));
        if (characters) {
            length2 = at<s32>(&string, 32);
            singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        return;
    }
    if (self->items_19[55] == 0) {
        MultiSessionBrowserScreen* multiSessionBrowserScreen = pointer<MultiSessionBrowserScreen>(part<s32>(self->items_19, 23));
        if (multiSessionBrowserScreen->field_85 == 0) {
            if (self->items_19[56] == 0) return;
            exe::NativeString_Assign(advance(&string, 72), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 64), kText_globals_refresh);
            exe::NativeString_Assign(advance(&string, 56), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 48), kText_globals_scroll_menu);
            exe::NativeString_Assign(advance(&string, 40), kText_globals_navigate);
            auto* mainMenuCommandBar2 = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -77, advance(&string, 40), 1, -78, advance(&string, 48), 1, 0, advance(&string, 56), 1, -89, advance(&string, 64), 1, -93, advance(&string, 72), 2);
            advance(&string, 40)->destroy();
            advance(&string, 48)->destroy();
            advance(&string, 56)->destroy();
            advance(&string, 64)->destroy();
            characters = pointer<char>(at<s32>(&string, 76));
            if (characters) {
                length2 = at<s32>(&string, 72);
                singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            return;
        }
        if (g_E188A8->field_1FE4 != 0) {
            void* p = &self->field_2A0;
            if (exe::function_566310(p) != 0u && exe::MultiSessionBrowserScreen_GetSelectedSessionIndex(multiSessionBrowserScreen) >= 0) {
                const s32 selectedSessionIndex = exe::MultiSessionBrowserScreen_GetSelectedSessionIndex(part<s32>(self->items_19, 23));
                if (u32(selectedSessionIndex) < exe::function_566310(p)) {
                    if (!callVirtual<bool>(g_F8A2FC.get(), 102)) {
                        if (self->field_264 == 0) {
                            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                            exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                            exe::NativeString_Assign(advance(&string, 16), kText_globals_refresh);
                            exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
                            exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
                            auto* mainMenuCommandBar3 = g_E1930C.get();
                            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, -77, advance(&string, 32), 1, 0, advance(&string, 24), 1, -89, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                            exe::NativeString_DestroyStorage(advance(&string, 32));
                            exe::NativeString_DestroyStorage(advance(&string, 24));
                            exe::NativeString_DestroyStorage(advance(&string, 16));
                        }
                        else {
                            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                            exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                            exe::NativeString_Assign(advance(&string, 16), kText_globals_refresh);
                            exe::NativeString_Assign(advance(&string, 24), kText_globals_join);
                            exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
                            auto* mainMenuCommandBar4 = g_E1930C.get();
                            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar4, -77, advance(&string, 32), 1, -94, advance(&string, 24), 1, -89, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                            exe::NativeString_DestroyStorage(advance(&string, 32));
                            exe::NativeString_DestroyStorage(advance(&string, 24));
                            exe::NativeString_DestroyStorage(advance(&string, 16));
                        }
                    }
                    else if (self->field_264 == 0) {
                        exe::NativeString_Assign(&string, kText_globals_back);
                        exe::NativeString_Assign(advance(&string, 8), kText_globals_refresh);
                        exe::NativeString_Assign(advance(&string, 16), kText_globals_showgamercard);
                        exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
                        exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
                        auto* mainMenuCommandBar5 = g_E1930C.get();
                        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar5, -77, advance(&string, 32), 1, 0, advance(&string, 24), 1, -91, advance(&string, 16), 1, -89, advance(&string, 8), 1, -93, &string, 2);
                        exe::NativeString_DestroyStorage(advance(&string, 32));
                        exe::NativeString_DestroyStorage(advance(&string, 24));
                        exe::NativeString_DestroyStorage(advance(&string, 16));
                    }
                    else {
                        exe::NativeString_Assign(&string, kText_globals_back);
                        exe::NativeString_Assign(advance(&string, 8), kText_globals_refresh);
                        exe::NativeString_Assign(advance(&string, 16), kText_globals_showgamercard);
                        exe::NativeString_Assign(advance(&string, 24), kText_globals_join);
                        exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
                        auto* mainMenuCommandBar6 = g_E1930C.get();
                        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar6, -77, advance(&string, 32), 1, -94, advance(&string, 24), 1, -91, advance(&string, 16), 1, -89, advance(&string, 8), 1, -93, &string, 2);
                        exe::NativeString_DestroyStorage(advance(&string, 32));
                        exe::NativeString_DestroyStorage(advance(&string, 24));
                        exe::NativeString_DestroyStorage(advance(&string, 16));
                    }
                    exe::NativeString_DestroyStorage(advance(&string, 8));
                    exe::NativeString_DestroyStorage(&string);
                    return;
                }
            }
        }
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 16), kText_globals_refresh);
        exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
        auto* mainMenuCommandBar7 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar7, -77, advance(&string, 32), 1, 0, advance(&string, 24), 1, -89, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
        advance(&string, 32)->destroy();
        advance(&string, 24)->destroy();
        advance(&string, 16)->destroy();
    }
    else {
        exe::NativeString_Assign(&string, kText_globals_back);
        exe::NativeString_Assign(advance(&string, 8), kText_globals_refresh);
        exe::NativeString_Assign(advance(&string, 16), kText_FE_change_filter);
        exe::NativeString_Assign(advance(&string, 24), kText_globals_scroll_menu);
        exe::NativeString_Assign(advance(&string, 32), kText_globals_navigate);
        auto* mainMenuCommandBar8 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar8, -77, advance(&string, 32), 1, -78, advance(&string, 24), 1, -94, advance(&string, 16), 1, -89, advance(&string, 8), 1, -93, &string, 2);
        advance(&string, 32)->destroy();
        advance(&string, 24)->destroy();
        advance(&string, 16)->destroy();
    }
    advance(&string, 8)->destroy();
    characters = string.characters.get();
    if (characters) {
        length2 = string.length;
        singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 56ED20
void MultiSessionBrowserScreen_SetFilterValueText(MultiSessionBrowserScreen* self, s32 arg1, char* to) {
    String& string2 = argumentObject<String>(1);
    auto* inst = exe::STL_inst_425E50(part<s32>(self->items_19, 27));
    String string{};
    string.construct(pointer<char>(kText_setting_value_Text));
    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(inst, &string, 1), 0, &string2, 1);
    string.destroy();
    string2.destroy();
}

// 56EE00
void MultiSessionBrowserScreen_FilterValueDown(MultiSessionBrowserScreen* self) {
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(part<s32>(self->items_19, 27));
    String string{};
    if (selectedIndex > 4) {
        if (selectedIndex == 5) {
            const s32 value_250 = self->field_250;
            if (value_250 == 0) {
                self->field_250 = 7;
            }
            else {
                self->field_250 = value_250 - 1;
            }
            if (self->field_250 == 0) {
                self->items_19[5] = 0;
            }
            else {
                self->items_19[5] = 1;
            }
            if (self->items_19[5] != 0) {
                exe::NativeString_FromInt(&string, self->field_250);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else if (selectedIndex == 6) {
            const s32 value_254 = self->field_254;
            if (value_254 == 0) {
                self->field_254 = 7;
            }
            else {
                self->field_254 = value_254 - 1;
            }
            if (self->field_254 == 0) {
                self->items_19[6] = 0;
            }
            else {
                self->items_19[6] = 1;
            }
            if (self->items_19[6] != 0) {
                exe::NativeString_FromInt(&string, self->field_254);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else if (selectedIndex == 7) {
            const s32 value_258 = self->field_258;
            if (value_258 == 0) {
                self->field_258 = 500;
            }
            else {
                self->field_258 = value_258 - 100;
            }
            if (self->field_258 == 0) {
                self->items_19[7] = 0;
            }
            else {
                self->items_19[7] = 1;
            }
            if (self->items_19[7] != 0) {
                exe::NativeString_FromInt(&string, self->field_258);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else {
            if (selectedIndex != 8) return;
            const bool yes = self->items_19[8] == 0;
            self->items_19[8] = yes;
            if (yes) {
                exe::NativeString_Assign(&string, kText_globals_yes);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
    }
    else {
        self->items_19[selectedIndex] = self->items_19[selectedIndex] == 0;
        g_E086C0 = -1;
        if (self->items_19[selectedIndex] != 0) {
            exe::NativeString_Assign(&string, kText_globals_yes);
            exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
            return;
        }
    }
    exe::NativeString_Assign(&string, kText_globals_no);
    exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
}

// 56EFB0
void MultiSessionBrowserScreen_FilterValueUp(MultiSessionBrowserScreen* self) {
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(part<s32>(self->items_19, 27));
    String string{};
    if (selectedIndex > 4) {
        if (selectedIndex == 5) {
            const s32 value_250 = self->field_250;
            if (value_250 == 7) {
                self->field_250 = 0;
            }
            else {
                self->field_250 = value_250 + 1;
            }
            if (self->field_250 == 0) {
                self->items_19[5] = 0;
            }
            else {
                self->items_19[5] = 1;
            }
            if (self->items_19[5] != 0) {
                exe::NativeString_FromInt(&string, self->field_250);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else if (selectedIndex == 6) {
            const s32 value_254 = self->field_254;
            if (value_254 == 7) {
                self->field_254 = 0;
            }
            else {
                self->field_254 = value_254 + 1;
            }
            if (self->field_254 == 0) {
                self->items_19[6] = 0;
            }
            else {
                self->items_19[6] = 1;
            }
            if (self->items_19[6] != 0) {
                exe::NativeString_FromInt(&string, self->field_254);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else if (selectedIndex == 7) {
            const s32 value_258 = self->field_258;
            if (value_258 >= 500) {
                self->field_258 = 0;
            }
            else {
                self->field_258 = value_258 + 100;
            }
            if (self->field_258 == 0) {
                self->items_19[7] = 0;
            }
            else {
                self->items_19[7] = 1;
            }
            if (self->items_19[7] != 0) {
                exe::NativeString_FromInt(&string, self->field_258);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
        else {
            if (selectedIndex != 8) return;
            const bool yes = self->items_19[8] == 0;
            self->items_19[8] = yes;
            if (yes) {
                exe::NativeString_Assign(&string, kText_globals_yes);
                exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
                return;
            }
        }
    }
    else {
        self->items_19[selectedIndex] = self->items_19[selectedIndex] == 0;
        g_E086C0 = -1;
        if (self->items_19[selectedIndex] != 0) {
            exe::NativeString_Assign(&string, kText_globals_yes);
            exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
            return;
        }
    }
    exe::NativeString_Assign(&string, kText_globals_no);
    exe::MultiSessionBrowserScreen_SetFilterValueText(self, string.length, string.characters);
}

// 570300
// to polish: 3 places without a name
void MultiSessionBrowserScreen_PrepareEnter(MultiSessionBrowserScreen* self) {
    s32 value = 0;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    struct { Object_22 part; u8 rest[4]; } local_{};
    Object_22& local = local_.part;
    do {
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_EC, 0);
        exe::GuiListbox_InsertRow(part<s32>(self->items_19, 27), cloneSubtree, 0, 0);
        string.construct(pointer<char>(kText_setting_name_Text));
        auto* childByName = exe::GuiWidget_FindChildByName(exe::STL_inst(part<s32>(self->items_19, 27), value), &string, 1);
        string.destroy();
        const s32 entry_E086C4 = table_E086C4[value];
        string2.construct(pointer<char>(entry_E086C4));
        exe::GuiText_SetLocalisedSource(childByName, 0, &string2, 1);
        string2.destroy();
        childByName->field_1F0 = 0;
        auto* size = exe::GuiWidget_GetSize(childByName);
        const float x_4 = size->field_4;
        local.field_0 = 0.484375f;
        local.field_4 = x_4;
        callVirtual(childByName, 22 /* SetSizeAndRebuild */, {&local});
        childByName->hitOffset = -0.013541667f;
        childByName->field_34 = 0.0f;
        string3.construct(pointer<char>(kText_scroll_right_Icon));
        void* p = &self->field_C;
        exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(exe::STL_inst(part<s32>(self->items_19, 27), value), &string3, 1), p, 0);
        string3.destroy();
        string4.construct(pointer<char>(kText_scroll_right_Icon));
        exe::GuiWidget_FindChildByName(exe::STL_inst(part<s32>(self->items_19, 27), value), &string4, 1)->field_D8 = value;
        string4.destroy();
        string5.construct(pointer<char>(kText_scroll_left_Icon));
        exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(exe::STL_inst(part<s32>(self->items_19, 27), value), &string5, 1), p, 0);
        string5.destroy();
        string6.construct(pointer<char>(kText_scroll_left_Icon));
        exe::GuiWidget_FindChildByName(exe::STL_inst(part<s32>(self->items_19, 27), value), &string6, 1)->field_D8 = value;
        string6.destroy();
        ++value;
    } while (value < 9);
    exe::GuiListbox_SetField124(part<s32>(self->items_19, 27), 0.484375f, 0);
    Vec3* p2 = pointer<Vec3>(part<s32>(self->items_19, 27) + 300);
    p2->x = 0.0f;
    p2->y = 0.0027777778f;
    p2->z = 0.0f;
    exe::GuiListbox_SetListener(part<s32>(self->items_19, 27), &self->field_8);
    at<float>(pointer<u8>(part<s32>(self->items_19, 27)), 296) = 0.008333334f;
    self->field_F0 = 1;
    self->field_F1 = 0;
    exe::MultiSessionBrowserScreen_FillSessionSettings(self);
    callVirtual(self->guiWidget_EC.get(), 13 /* SetVisible */, {0});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionBrowser_FindSessionById), "auto_network", "SessionBrowser_FindSessionById", GAME_MEMBER(SessionBrowser_FindSessionById)},
    {EXE_ROW(fn::network::fn_56B8C0), "auto_network", "function_56B8C0", GAME_MEMBER(function_56B8C0)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_FillSessionSetting), "auto_network", "MultiSessionBrowserScreen_FillSessionSettings", GAME_MEMBER(MultiSessionBrowserScreen_FillSessionSettings)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_BuildFilterRows), "auto_network", "MultiSessionBrowserScreen_BuildFilterRows", GAME_MEMBER(MultiSessionBrowserScreen_BuildFilterRows)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_Exit), "auto_network", "MultiSessionBrowserScreen_Exit", GAME_MEMBER(MultiSessionBrowserScreen_Exit)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_RefreshFilterRows), "auto_network", "MultiSessionBrowserScreen_RefreshFilterRows", GAME_MEMBER(MultiSessionBrowserScreen_RefreshFilterRows)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_BeginFilterEdit), "auto_network", "MultiSessionBrowserScreen_BeginFilterEdit", GAME_MEMBER(MultiSessionBrowserScreen_BeginFilterEdit)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_UpdateCommandBar), "auto_network", "MultiSessionBrowserScreen_UpdateCommandBar", GAME_MEMBER(MultiSessionBrowserScreen_UpdateCommandBar)},
    {EXE_ROW(fn::hud::BSP_MultiSessionBrowserScreen_SetFilterValueText), "auto_network", "MultiSessionBrowserScreen_SetFilterValueText", GAME_MEMBER(MultiSessionBrowserScreen_SetFilterValueText)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_FilterValueDown), "auto_network", "MultiSessionBrowserScreen_FilterValueDown", GAME_MEMBER(MultiSessionBrowserScreen_FilterValueDown)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_FilterValueUp), "auto_network", "MultiSessionBrowserScreen_FilterValueUp", GAME_MEMBER(MultiSessionBrowserScreen_FilterValueUp)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_PrepareEnter), "auto_network", "MultiSessionBrowserScreen_PrepareEnter", GAME_MEMBER(MultiSessionBrowserScreen_PrepareEnter)},
};
extern "C" const x32::Fn k3a_0056D660 = GAME_MEMBER(MultiSessionBrowserScreen_FillSessionSettings); extern "C" void k3_0056D660(x32::Cpu& c) { k3a_0056D660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056DD80 = GAME_MEMBER(MultiSessionBrowserScreen_RefreshFilterRows); extern "C" void k3_0056DD80(x32::Cpu& c) { k3a_0056DD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056E3E0 = GAME_MEMBER(MultiSessionBrowserScreen_UpdateCommandBar); extern "C" void k3_0056E3E0(x32::Cpu& c) { k3a_0056E3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00570300 = GAME_MEMBER(MultiSessionBrowserScreen_PrepareEnter); extern "C" void k3_00570300(x32::Cpu& c) { k3a_00570300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056D9A0 = GAME_MEMBER(MultiSessionBrowserScreen_BuildFilterRows); extern "C" void k3_0056D9A0(x32::Cpu& c) { k3a_0056D9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056E360 = GAME_MEMBER(MultiSessionBrowserScreen_BeginFilterEdit); extern "C" void k3_0056E360(x32::Cpu& c) { k3a_0056E360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056ED20 = GAME_MEMBER(MultiSessionBrowserScreen_SetFilterValueText); extern "C" void k3_0056ED20(x32::Cpu& c) { k3a_0056ED20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056B850 = GAME_MEMBER(SessionBrowser_FindSessionById); extern "C" void k3_0056B850(x32::Cpu& c) { k3a_0056B850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056B8C0 = GAME_MEMBER(function_56B8C0); extern "C" void k3_0056B8C0(x32::Cpu& c) { k3a_0056B8C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
