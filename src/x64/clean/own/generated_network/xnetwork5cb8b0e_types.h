// xnetwork5cb8b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5cb8b0e {
#pragma pack(push, 1)
struct Object_1;
struct TextListenerBase;
struct Object_4;
struct Object_5;
struct MultiChatScreen;
struct GuiManager;
struct Session;
struct Object_9;
struct Object_10;
struct Object_11;
struct SizedStoragePool;
struct GuiText;

struct Object_1 {
    u8 unknown_0[0x8D];
    u8 field_8D;
    u8 unknown_8E[0x2];
};
static_assert(sizeof(Object_1) == 0x90);
struct TextListenerBase {
    s32 field_0;
};
static_assert(sizeof(TextListenerBase) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct MultiChatScreen {
    u32 table;
    u8 unknown_4[0x4];
    TextListenerBase part6c;
    u8 unknown_C[0x14];
    u32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 unknown_2C[0x10];
    s32 field_3C;
    u8 unknown_40[0x1C];
    Ref<GuiText> guiText_5C;
    Ref<GuiText> guiText_60;
    u8 unknown_64[0x4];
    Object_4 field_68;
    Object_5 field_74;
    Object_5 field_80;
    u8 field_8C;
    u8 field_8D;
    u8 unknown_8E[0x2];
};
static_assert(sizeof(MultiChatScreen) == 0x90);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_9 {
    u8 unknown_0[0x68C];
    String field_68C;
    u8 unknown_694[0xC];
    String field_6A0;
    u8 unknown_6A8[0x1848];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_9) == 0x1FE8);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
#pragma pack(pop)
}
