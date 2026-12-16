// xmenu54c050f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu54c050f_calls.h"

namespace game::xmenu54c050f {
namespace {
// 54C050
// to polish: 75 places without a name, long
void MainMenuCommandOwner_BindPages(MainMenuCommandOwner* self) {
    exe::FrontEndScreen_Register(self);
    struct { String part; u8 rest[180]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_FE_helpline));
    self->guiWidget_24.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_Buttonhelp));
    self->guiWidget_28.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    callVirtual(self->guiWidget_24.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_28.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_button_FrameBox));
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1), 13 /* SetVisible */, {0});
    string.destroy();
    string.construct(pointer<char>(kText_content_helpline_Text));
    self->guiText_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_24, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_content_helpline2_Text));
    self->guiText_30.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_24, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_CenterText_Text));
    self->guiText_34.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_CenterIcon_Text));
    self->field_48.textContext_0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left1Text_Text));
    self->guiText_38.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left1Icon_Text));
    self->field_48.field_4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right1Text_Text));
    self->guiText_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right1Icon_Text));
    self->field_48.guiText_8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left2Text_Text));
    self->guiText_40.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left2Icon_Text));
    self->field_48.guiText_C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right2Text_Text));
    self->guiText_44.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right2Icon_Text));
    self->field_48.guiText_10.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_CenterText_pc_Text));
    auto* object = as<Object_7>(&self->field_48.guiWidget_3C);
    object->guiText_0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left1Text_pc_Text));
    at<s32>(&self->field_48, 64) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right1Text_pc_Text));
    at<s32>(&self->field_48, 68) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left2Text_pc_Text));
    at<s32>(&self->field_48, 72) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right2Text_pc_Text));
    at<s32>(&self->field_48, 76) = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Center_pc_FrameBox));
    self->field_48.guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left1_pc_FrameBox));
    self->guiText_9C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right1_pc_FrameBox));
    self->guiText_A0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Left2_pc_FrameBox));
    self->guiText_A4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Right2_pc_FrameBox));
    self->guiText_A8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_28, &string, 1));
    string.destroy();
    s32 value = 5;
    for (;;) {
        pointer<u8>(at<s32>(object, -80))[252] = 0;
        GuiText* guiText = pointer<GuiText>(at<s32>(object, -80));
        guiText->glyphScale = 0.75f;
        exe::GuiText_SetLocalisedCString(guiText, value, s32(game::exe::var::rdata::rdata_CE3A90), 1);
        object->guiText_0->field_FC = 0;
        auto* guiText_0 = object->guiText_0.get();
        guiText_0->glyphScale = 0.75f;
        exe::GuiText_SetLocalisedCString(guiText_0, value, s32(game::exe::var::rdata::rdata_CE3A90), 1);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* constructByte = exe::NativeString_ConstructByte(advance(&string, 176), -79);
    auto* constructByte2 = exe::NativeString_ConstructByte(advance(&string, 160), -72);
    auto* constructByte3 = exe::NativeString_ConstructByte(advance(&string, 144), -73);
    string.length = addressOf(exe::NativeString_ConstructByte(advance(&string, 128), -74));
    at<s32>(&string, 16) = addressOf(exe::NativeString_ConstructByte(advance(&string, 112), -76));
    at<s32>(&string, 8) = addressOf(exe::NativeString_ConstructByte(advance(&string, 96), -89));
    at<s32>(&string, 24) = addressOf(exe::NativeString_ConstructByte(advance(&string, 80), -91));
    at<s32>(&string, 32) = addressOf(exe::NativeString_ConstructByte(advance(&string, 64), -93));
    auto* constructByte4 = exe::NativeString_ConstructByte(advance(&string, 56), -94);
    auto* concat = exe::NativeString_Concat(constructByte4, advance(&string, 168), at<s32>(&string, 32));
    auto* concat2 = exe::NativeString_Concat(concat, advance(&string, 104), at<s32>(&string, 24));
    auto* concat3 = exe::NativeString_Concat(concat2, advance(&string, 48), at<s32>(&string, 8));
    auto* concat4 = exe::NativeString_Concat(concat3, advance(&string, 88), at<s32>(&string, 16));
    auto* concat5 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(concat4, advance(&string, 152), string.length), advance(&string, 72), constructByte3), advance(&string, 120), constructByte2), advance(&string, 136), constructByte);
    auto* characters = concat5->characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_E19310);
    exe::WideString_ConstructFromCString(advance(&string, 40), characters);
    advance(&string, 136)->destroy();
    advance(&string, 120)->destroy();
    advance(&string, 72)->destroy();
    advance(&string, 152)->destroy();
    advance(&string, 88)->destroy();
    advance(&string, 48)->destroy();
    advance(&string, 104)->destroy();
    advance(&string, 168)->destroy();
    advance(&string, 56)->destroy();
    advance(&string, 64)->destroy();
    advance(&string, 80)->destroy();
    advance(&string, 96)->destroy();
    advance(&string, 112)->destroy();
    advance(&string, 128)->destroy();
    advance(&string, 144)->destroy();
    advance(&string, 160)->destroy();
    advance(&string, 176)->destroy();
    void* p = &self->field_1C;
    auto* object2 = &self->field_48;
    s32 value3 = 5;
    for (;;) {
        auto* textContext_0 = object2->textContext_0.get();
        exe::TextContext_SetGlyphReference(textContext_0, advance(&string, 40), p, textContext_0);
        exe::GuiWidget_SetListenerFields(object2->textContext_0, 0, 0);
        exe::GuiWidget_SetListenerFields(object2->guiWidget_50, p, 0);
        exe::GuiWidget_SetListenerFields(object2->guiWidget_3C, p, 0);
        object2 = advance(object2, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 16)->construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 32)->construct(pointer<char>(game::exe::var::strings::empty));
    const s32 value5 = at<s32>(&string, 36);
    advance(&string, 24)->construct(pointer<char>(game::exe::var::strings::empty));
    const s32 value6 = at<s32>(&string, 28);
    exe::MainMenuCommandBar_Rebuild(self, 0, advance(&string, 24), 1, 0, advance(&string, 32), 1, 0, &string, 1, 0, advance(&string, 16), 1, 0, advance(&string, 8), 1);
    if (value6 != 0) {
        void* p2 = pointer<void>(at<s32>(&string, 24) + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value6, p2, 1);
    }
    if (value5 != 0) {
        void* p3 = pointer<void>(at<s32>(&string, 32) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value5, p3, 1);
    }
    string.destroy();
    advance(&string, 16)->destroy();
    advance(&string, 8)->destroy();
    const s32 value7 = at<s32>(&string, 44);
    self->field_20 = 0;
    if (value7 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 40));
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value7, s32(addressOf(sizedStoragePool)) * 2 + 2, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenuCommandOwner_BindPages), "auto_menu", "MainMenuCommandOwner_BindPages", GAME_MEMBER(MainMenuCommandOwner_BindPages)},
};
const bool installed = install(rows);
}  // namespace
}
