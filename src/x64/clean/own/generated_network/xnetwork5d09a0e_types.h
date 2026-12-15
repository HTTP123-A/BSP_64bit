// xnetwork5d09a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5d09a0e {
#pragma pack(push, 1)
struct GuiText;
struct Object_2;
struct WideString;
struct Object_4;
struct SizedStoragePool;
struct TextEditor;
struct Object_9;
struct MultiChatScreen;
struct Session;
struct SoundRequestQueue;
struct Object_12;
struct Object_13;
struct GuiWidget;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct MultiMenu;
struct Object_22;
struct InGameInterfaceManager;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct PromptResult;
struct InputBackend;

struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct WideString {
    float length;
    s32 text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct TextEditor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextEditor) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct MultiChatScreen {
    u8 unknown_0[0x8];
    TextEditor part6c;
    u8 unknown_C[0xC];
    String part84;
    String field_20;
    s32 field_28;
    u8 unknown_2C[0x10];
    Ref<GuiWidget> guiWidget_3C;
    s32 field_40;
    Ref<GuiWidget> guiWidget_44;
    Ref<GuiWidget> guiWidget_48;
    Ref<GuiWidget> guiWidget_4C;
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> guiWidget_54;
    u8 unknown_58[0x4];
    Ref<GuiWidget> guiWidget_5C;
    Ref<GuiWidget> guiWidget_60;
    u8 field_64;
    u8 unknown_65[0x3];
    Object_9 field_68;
    s32 field_70;
    Object_9 field_74;
    u8 unknown_7C[0x4];
    Object_9 field_80;
    u8 unknown_88[0x4];
    u8 field_8C;
    u8 field_8D;
    u8 unknown_8E[0x2];
};
static_assert(sizeof(MultiChatScreen) == 0x90);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct SoundRequestQueue {
    u8 unknown_0[0x68C];
    s32 field_68C;
    u8 unknown_690[0x10];
    s32 field_6A0;
    u8 unknown_6A4[0x1228];
    Ref<Object_13> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0x298];
    u8 field_218C;
    u8 unknown_218D[0x5F];
    float field_21EC;
};
static_assert(sizeof(SoundRequestQueue) == 0x21F0);
struct Object_12 {
    u8 unknown_0[0x1A];
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_12) == 0x20);
struct Object_13 {
    u8 unknown_0[0x28];
    s32 field_28;
    u8 unknown_2C[0x54];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_13) == 0x88);
struct GuiWidget {
    u32 table;
    u8 unknown_4[0x60];
    u32 children;
    Ref<Ref<Object_27>> field_68;
};
static_assert(sizeof(GuiWidget) == 0x6C);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_18) == 0x5C);
struct Object_19 {
    s32 field_0;
    u8 unknown_4[0x4];
    WideString field_8;
    Object_2 field_10;
    u8 unknown_18[0x4];
    s32 field_1C;
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct MultiMenu {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x34];
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(MultiMenu) == 0x40);
struct Object_22 {
    Ref<void> field_0;
    Ref<Object_27> field_4;
    Ref<Object_9> field_8;
    s32 field_C;
    u32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    float field_1C;
    Object_20 field_20;
};
static_assert(sizeof(Object_22) == 0x30);
struct InGameInterfaceManager {
    u8 unknown_0[0xE4];
    Ref<Object_24> field_E4;
};
static_assert(sizeof(InGameInterfaceManager) == 0xE8);
struct Object_24 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    Ref<Object_27> field_0;
    u8 unknown_4[0x4];
    Ref<Object_29> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    Ref<Object_9> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
#pragma pack(pop)
}
