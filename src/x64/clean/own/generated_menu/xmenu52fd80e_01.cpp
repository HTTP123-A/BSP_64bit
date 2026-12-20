// xmenu52fd80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu52fd80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu52fd80e {
namespace {
// 52FD80
void CreditsScreen_Destruct(CreditsScreen* self) {
    self->field_0 = kTable_CreditsScreen;
    self->field_8 = kTable_CreditsScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_C);
    const s32 value_4 = self->field_4C.field_4;
    auto* object = &self->field_4C;
    if (value_4 != 0) {
        exe::function_52EB00(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8.address = 0;
    object->field_C = 0;
    const s32 value_28 = self->field_28;
    if (value_28 != 0) exe::free(value_28);
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    exe::FrontEndScreen_Destruct(self);
}

// 52FFC0
// to polish: 52 places without a name
void CreditsScreen_Register(CreditsScreen* self) {
    exe::FrontEndScreen_Register(self);
    struct { String part; u8 rest[1324]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_FE_credits));
    self->guiWidget_C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_category_template_Text));
    self->guiWidget_10.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_C, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_10.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_person_template_Text));
    self->guiWidget_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_C, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_14.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_clipbox_Clipbox));
    self->guiWidget_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_moving_Group));
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_18, &string, 1));
    string.destroy();
    exe::LuaStateOwner_Construct(advance(&string, 108));
    exe::LuaStateOwner_Open(advance(&string, 108), 4);
    string.construct(pointer<char>(kText_Scripts_datatables_Credits_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(advance(&string, 108), &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 52), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(advance(&string, 108), advance(&string, 52)), advance(&string, 88), kText_Credits));
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    exe::LuaObject_CopyConstruct(&luaObject, advance(&string, 88));
    const s32 construct = exe::LuaReader_Construct_placed(advance(&string, 32), &luaObject);
    at<s32>(&string, 12) = kTable_LuaReader;
    exe::STL_inst(advance(&string, 16), construct + 4);
    at<s32>(&string, 32) = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(advance(&string, 36));
    at<s32>(&string, 32) = kTable_LuaReader_;
    if (exe::LuaReader_HasKey(advance(&string, 12), 0, kText_Speed)) {
        exe::LuaReader_ReadField(advance(&string, 12), 0, kText_Speed, 2, &self->field_3C);
    }
    if (exe::LuaReader_HasKey(advance(&string, 12), 0, kText_StartY)) {
        exe::LuaReader_ReadField(advance(&string, 12), 0, kText_StartY, 2, &self->field_40);
    }
    if (exe::LuaReader_HasKey(advance(&string, 12), 0, kText_RowSpace)) {
        exe::LuaReader_ReadField(advance(&string, 12), 0, kText_RowSpace, 2, &self->field_44);
    }
    exe::LuaReader_EnterKey(advance(&string, 12), 0, kText_Credits_Items);
    at<s32>(&string, 8) = 1;
    while (exe::LuaReader_HasKey(advance(&string, 12), 1, at<s32>(&string, 8))) {
        at<s32>(&string, 56) = 0;
        at<s32>(&string, 60) = 0;
        auto* object = &self->field_4C;
        exe::function_52FF10(object, advance(&string, 52));
        advance(&string, 56)->destroy();
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        string.characters.address = addressOf(child_8);
        checked::checkIteratorPoint(object, addressOf(child_8) - 36u);
        auto* creditsScreen = as<CreditsScreen>(child_8 - 36);
        checked::checkIterator(addressOf(creditsScreen) < at<u32>(object, 8));
        const s32 value = at<s32>(&string, 8);
        callVirtual(advance(&string, 12), 1, {1, value});
        exe::CreditsScreen_ReadItemStyle(creditsScreen, advance(&string, 12));
        callVirtual(advance(&string, 12), 2);
        at<s32>(&string, 8) = value + 1;
    }
    s32 leaveKeyThunk = exe::LuaReader_LeaveKeyThunk(advance(&string, 12));
    at<s32>(&string, 12) = kTable_LuaReader;
    LuaObject* luaObject2 = pointer<LuaObject>(at<s32>(&string, 20));
    if (luaObject2) {
        LuaObject* luaObject3 = pointer<LuaObject>(at<s32>(&string, 24));
        if (luaObject2 != luaObject3) {
            do {
                leaveKeyThunk = exe::LuaObject_Destruct(luaObject2, leaveKeyThunk);
                luaObject2 = advance(luaObject2, 20);
            } while (luaObject2 != luaObject3);
            luaObject2 = pointer<LuaObject>(at<s32>(&string, 20));
        }
        leaveKeyThunk = exe::free(luaObject2);
    }
    at<s32>(&string, 20) = 0;
    at<s32>(&string, 24) = 0;
    at<s32>(&string, 28) = 0;
    at<s32>(&string, 12) = kTable_LuaReader_;
    exe::LuaObject_Destruct(advance(&string, 88), leaveKeyThunk);
    exe::LuaStateOwner_Close(advance(&string, 108));
}

// 530630
void function_530630(Object_7* self, s32 value) {
    self->field_3C = u8(value);
}

// 530800
s32 function_530800(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 80u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 80)));
}

// 530970
FrontEndScreen* MenuPromptScreen_Exit(MenuPromptScreen* self) {
    callVirtual(self->guiWidget_18.get(), 13 /* SetVisible */, {0});
    callVirtual(self->buttonList.get(), 13 /* SetVisible */, {0});
    auto* object_11 = g_E198AC.get();
    FrontEndScreen* frontEndScreen{};
    if (!object_11 || object_11->field_3C == 0) {
        auto* object_13 = g_E198B4.get();
        if (!object_13 || object_13->field_3C == 0) {
            auto* object_14 = g_E198B8.get();
            if (!object_14 || object_14->field_3C == 0) {
                frontEndScreen = g_E198C8.get();
                if (!frontEndScreen || frontEndScreen->field_3C == 0) {
                    self->field_288 = 0;
                    self->field_284 = -1;
                    return frontEndScreen;
                }
            }
        }
    }
    frontEndScreen = g_E1930C.get();
    if (!frontEndScreen) {
        self->field_288 = 0;
        self->field_284 = -1;
        return frontEndScreen;
    }
    frontEndScreen->field_4 = 1;
    self->field_288 = 0;
    self->field_284 = -1;
    return frontEndScreen;
}

// 5309F0
s32 MenuPromptWidgetListener_SetToggle(Object_15* object, s32 arg2) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 3) return result;
    const s32 value = u8(arg2);
    if (g_E188A8->field_5D4 == 2) {
        auto* child_70 = object->field_70.get();
        if (child_70) child_70->field_D8 = u8(value);
    }
    const float x = u8(value) == 0 ? 1.0f : 0.5f;
    const s32 result2 = callVirtual<s32>(object, 19, {x});
    return result2;
}

// 531030
String* NativeString_ConstructByte(String* self, s32 value) {
    self->length = 0;
    self->characters.address = 0;
    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(self), 2, 1);
    const s32 length2 = self->length;
    if (length2 == 0) {
        std::memcpy(allocateBlock, self->characters.get(), u32(length2));
    }
    else {
        *allocateBlock = *self->characters.get();
    }
    self->destroy();
    self->characters.address = addressOf(allocateBlock);
    self->length = 1;
    allocateBlock[1] = 0;
    *self->characters.get() = u8(value);
    return self;
}

// 531130
// to polish: 3 places without a name
void TextContext_SetGlyphReference(TextContext* self, WideString* wideString, void* to, GuiWidget* guiWidget) {
    auto* wideString2 = &self->field_1A4;
    if (wideString2 != wideString) {
        exe::WideString_Resize(wideString2, wideString->length, 1);
        if (wideString->length) {
            auto* text2 = wideString->text.get();
            auto* text3 = wideString2->text.get();
            s32 value{};
            do {
                value = at<u16>(text2, 0);
                at<u16>(text3, 0) = u16(value);
                text2 += 2;
                text3 += 2;
            } while (u16(value) != 0);
        }
    }
    self->field_1AC.address = addressOf(to);
    self->guiWidget_1B0.address = addressOf(guiWidget);
}

// 5311C0
s32 MenuPromptScreen_Register(MenuPromptScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_DialogueBox));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    callVirtual(self->page.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_dialog_BG_FrameBox));
    self->guiWidget_38.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_DialogueFarBlackPlane));
    self->guiWidget_18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    const s32 result = callVirtual<s32>(self->guiWidget_18.get(), 13 /* SetVisible */, {0});
    self->slot = -1;
    self->field_25C = 0;
    return result;
}

// 531380
void MenuPromptScreen_Enter(MenuPromptScreen* self) {
    if (self->wanted != 0) callVirtual(self->guiWidget_18.get(), 13 /* SetVisible */, {1});
    String string{};
    string.construct(pointer<char>(kText_Gamertag_Text));
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Message_Text));
    self->text.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Options_Listbox));
    self->buttonList.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_38, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Yes_Text));
    self->buttons.address = addressOf(exe::GuiWidget_FindChildByName(self->buttonList, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_No_Text));
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->buttonList, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Accept_Text));
    self->guiWidget_30.address = addressOf(exe::GuiWidget_FindChildByName(self->buttonList, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Checkpoint_Text));
    self->guiWidget_34.address = addressOf(exe::GuiWidget_FindChildByName(self->buttonList, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_background_Icon));
    auto* childByName = exe::GuiWidget_FindChildByName(self->page, &string, 1);
    callVirtual(childByName, 13 /* SetVisible */, {self->field_288});
    string.destroy();
    self->field_288 = 0;
    callVirtual(self->buttonList.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_38.get(), 33, {g_E198C4 != 0});
    auto* frontEndScreen = g_E1930C.get();
    if (frontEndScreen) {
        auto* p = &frontEndScreen->field_5;
        if (frontEndScreen->field_5 != 0) callVirtual(frontEndScreen, 7 /* BaseExit */);
        frontEndScreen->field_4 = 0;
        *p = 0;
        exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    }
    auto* object_13 = g_E198B4.get();
    if (object_13) {
        auto* child_54 = object_13->field_54.get();
        if (child_54->field_5 != 0) call(u32(child_54->field_8->field_C), &child_54->field_8);
    }
    self->buttonCount = 1;
    if (g_F88A30 == 0) {
        self->buttonCount = 0;
    }
    else {
        exe::GuiManager_ResetScreens(exe::GuiManager_GetOrCreate(0));
    }
    String string6{};
    auto* constructByte = exe::NativeString_ConstructByte(&string6, -89);
    String string5{};
    auto* constructByte2 = exe::NativeString_ConstructByte(&string5, -93);
    String string2{};
    String string3{};
    String string4{};
    auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConstructByte(&string4, -94), &string3, constructByte2), &string2, constructByte);
    auto* characters = concat->characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_E18E70);
    WideString wideString{};
    exe::WideString_ConstructFromCString(&wideString, characters);
    string2.destroy();
    string3.destroy();
    string4.destroy();
    string5.destroy();
    string6.destroy();
    auto* buttons = self->buttons.get();
    void* p2 = &self->listener;
    exe::TextContext_SetGlyphReference(buttons, &wideString, p2, buttons);
    exe::GuiWidget_SetListenerFields(self->buttons, 0, 0);
    auto* buttons2 = self->buttons.get();
    buttons2->field_1B4 = 1;
    string.length = bitsOf(0.0f / 9.6e+02f);
    buttons2->field_1B8 = floatOf(string.length);
    buttons2->field_1BC = 0.011111111f;
    auto* buttons3 = self->buttons.get();
    struct { Object_21 part; u8 rest[4]; } local_{};
    Object_21& local = local_.part;
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(buttons3, 20 /* SetColor */, {&local});
    auto* guiWidget_2C = self->guiWidget_2C.get();
    exe::TextContext_SetGlyphReference(guiWidget_2C, &wideString, p2, guiWidget_2C);
    exe::GuiWidget_SetListenerFields(self->guiWidget_2C, 0, 0);
    auto* guiWidget_2C2 = self->guiWidget_2C.get();
    const float length2 = floatOf(string.length);
    guiWidget_2C2->field_1B4 = 1;
    guiWidget_2C2->field_1B8 = length2;
    guiWidget_2C2->field_1BC = 0.011111111f;
    auto* guiWidget_2C3 = self->guiWidget_2C.get();
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(guiWidget_2C3, 20 /* SetColor */, {&local});
    auto* guiWidget_30 = self->guiWidget_30.get();
    exe::TextContext_SetGlyphReference(guiWidget_30, &wideString, p2, guiWidget_30);
    exe::GuiWidget_SetListenerFields(self->guiWidget_30, 0, 0);
    auto* guiWidget_302 = self->guiWidget_30.get();
    const float length3 = floatOf(string.length);
    guiWidget_302->field_1B4 = 1;
    guiWidget_302->field_1B8 = length3;
    guiWidget_302->field_1BC = 0.011111111f;
    auto* guiWidget_303 = self->guiWidget_30.get();
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(guiWidget_303, 20 /* SetColor */, {&local});
    auto* guiWidget_34 = self->guiWidget_34.get();
    exe::TextContext_SetGlyphReference(guiWidget_34, &wideString, p2, guiWidget_34);
    exe::GuiWidget_SetListenerFields(self->guiWidget_34, 0, 0);
    auto* guiWidget_342 = self->guiWidget_34.get();
    const float length4 = floatOf(string.length);
    guiWidget_342->field_1B4 = 1;
    guiWidget_342->field_1B8 = length4;
    guiWidget_342->field_1BC = 0.011111111f;
    auto* guiWidget_343 = self->guiWidget_34.get();
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(guiWidget_343, 20 /* SetColor */, {&local});
    auto* text2 = wideString.text.get();
    if (text2) {
        auto* length5 = wideString.length.get();
        auto* singleton = exe::SizedStoragePool_GetSingleton(length5);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, s32(addressOf(length5)) * 2 + 2, 1);
    }
}

// 531B00
// to polish: 11 places without a name
void MenuPromptScreen_Raise(MenuPromptScreen* self, s32 arg1, String* string, s32 arg3, s32 arg4, u32, String* string2, float x7, s32 arg8, s32 arg9, char* to, s32 arg11) {
    String& string3 = argumentObject<String>(9);
    s32 value = 0;
    do {
        exe::MenuPromptScreen_DismissSlot(self, value);
        ++value;
    } while (value < 7);
    auto* string4 = as<String>(advance(self, arg1 * 72 + 96));
    at<s32>(string4, 68) = arg1;
    string4->assign(*string);
    auto* string5 = advance(string4, 16);
    at<s32>(string4, 8) = arg3;
    at<s32>(string4, 12) = arg4;
    string5->assign(*string2);
    at<float>(string4, 48) = x7;
    const bool yes = x7 != 0.0f;
    auto* characters = string3.characters.get();
    const s32 length2 = string3.length;
    at<u8>(string4, 24) = yes;
    auto* string6 = advance(string4, 56);
    at<s32>(string4, 52) = arg8;
    if (string6 != &string3) {
        exe::NativeString_Resize(string6, length2, 1);
        if (length2 != 0) std::memcpy(string6->characters.get(), characters, u32(string6->length));
    }
    at<u8>(string4, 64) = at<u8>(&string3, 8);
    exe::MenuPromptScreen_Refresh(self);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 531F10
Object_25* function_531F10(Object_24* self, Object_25* object, s32 arg2, Object_26* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::MenuPromptRecord_Destroy(&object2->field_8);
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::CreditsScreen_Destruct), "auto_menu", "CreditsScreen_Destruct", GAME_MEMBER(CreditsScreen_Destruct)},
    {EXE_ROW(fn::menu::CreditsScreen_Register), "auto_menu", "CreditsScreen_Register", GAME_MEMBER(CreditsScreen_Register)},
    {EXE_ROW(fn::menu::fn_530630), "auto_menu", "function_530630", GAME_MEMBER(function_530630)},
    {EXE_ROW(fn::menu::function_530800), "auto_menu", "function_530800", GAME_MEMBER(function_530800)},
    {EXE_ROW(fn::menu::MenuPromptScreen_Exit), "auto_menu", "MenuPromptScreen_Exit", GAME_MEMBER(MenuPromptScreen_Exit)},
    {EXE_ROW(fn::hud::BSP_MenuPromptWidgetListener_SetToggle), "auto_menu", "MenuPromptWidgetListener_SetToggle", GAME_STDCALL(MenuPromptWidgetListener_SetToggle)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructByte), "auto_menu", "NativeString_ConstructByte", GAME_MEMBER(NativeString_ConstructByte)},
    {EXE_ROW(fn::hud::BSP_TextContext_SetGlyphReference), "auto_menu", "TextContext_SetGlyphReference", GAME_MEMBER(TextContext_SetGlyphReference)},
    {EXE_ROW(fn::menu::MenuPromptScreen_Register), "auto_menu", "MenuPromptScreen_Register", GAME_MEMBER(MenuPromptScreen_Register)},
    {EXE_ROW(fn::menu::MenuPromptScreen_Enter), "auto_menu", "MenuPromptScreen_Enter", GAME_MEMBER(MenuPromptScreen_Enter)},
    {EXE_ROW(fn::menuPromptScreen::raise), "auto_menu", "MenuPromptScreen_Raise", GAME_MEMBER(MenuPromptScreen_Raise)},
    {EXE_ROW(fn::menu::fn_531F10), "auto_menu", "function_531F10", GAME_MEMBER(function_531F10)},
};
extern "C" const x32::Fn k3a_00531030 = GAME_MEMBER(NativeString_ConstructByte); extern "C" void k3_00531030(x32::Cpu& c) { k3a_00531030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00531130 = GAME_MEMBER(TextContext_SetGlyphReference); extern "C" void k3_00531130(x32::Cpu& c) { k3a_00531130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00531B00 = GAME_MEMBER(MenuPromptScreen_Raise); extern "C" void k3_00531B00(x32::Cpu& c) { k3a_00531B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00530630 = GAME_MEMBER(function_530630); extern "C" void k3_00530630(x32::Cpu& c) { k3a_00530630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
