// xnetwork4ce860e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork4ce860e {
#pragma pack(push, 1)
struct WideString;
struct Object_1;
struct Object_3;
struct Object_4;
struct CharacterString;
struct Logic_error_std;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct ReferencePointerRange;
struct Object_14;
struct Bad_alloc_std;
struct Object_17;
struct Length_error_std;
struct SessionMessageE4;
struct Object_19;
struct BitCursor;
struct Object_21;
struct Object_22;
struct Game;
struct MultiMenu;
struct Object_26;
struct MenuPromptScreen;
struct Object_28;

struct WideString {
    s32 length;
    Ref<Object_4> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_1 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    WideString field_8;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
    u32 field_60;
};
static_assert(sizeof(Object_1) == 0x64);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    WideString field_8;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
    u32 field_60;
};
static_assert(sizeof(Object_3) == 0x64);
struct Object_4 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_7 {
    s32 field_0;
    u8 unknown_4[0x5C];
    u32 field_60;
};
static_assert(sizeof(Object_7) == 0x64);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    WideString field_8;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
    u32 field_60;
};
static_assert(sizeof(Object_9) == 0x64);
struct Object_10 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    WideString field_8;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x1C];
    u32 field_38;
    u8 unknown_3C[0x1C];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_10) == 0x60);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<ReferencePointerRange> referencePointerRange_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_17 {
    u8 field_0;
};
static_assert(sizeof(Object_17) == 0x1);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct SessionMessageE4 {
    u8 unknown_0[0x10];
    Object_17 field_10;
    u8 unknown_11[0x7];
    Object_17 field_18;
    u8 unknown_19[0x3];
    Length_error_std field_1C;
};
static_assert(sizeof(SessionMessageE4) == 0x24);
struct Object_19 {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
};
static_assert(sizeof(Object_19) == 0x34);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_22>> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Game {
    u8 unknown_0[0x608];
    u8 field_608;
    u8 unknown_609[0x1B];
    s32 field_624;
    u8 unknown_628[0x19BC];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct MultiMenu {
    u8 unknown_0[0x20];
    s32 board;
};
static_assert(sizeof(MultiMenu) == 0x24);
struct Object_26 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_26) == 0x8);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
