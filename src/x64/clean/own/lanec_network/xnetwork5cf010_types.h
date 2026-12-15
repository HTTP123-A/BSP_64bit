// xnetwork5cf010_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork5cf010 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct ChatOverlayLine;
struct Object_10;
struct ChatHistoryLine;
struct Object_12;
struct MultiErrorScreen;
struct PromptResult;
struct HudPauseMultiScreen;
struct Object_17;
struct Length_error_std;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct MultiGameLobbyScreen;
struct HudObjectivesScreen;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_5> field_0;
    Ref<Ref<Object_5>> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_5>> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_9> field_0;
    Ref<Ref<Object_9>> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_9>> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct ChatOverlayLine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ChatOverlayLine) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    ChatOverlayLine field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct ChatHistoryLine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ChatHistoryLine) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    ChatHistoryLine field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct MultiErrorScreen {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(MultiErrorScreen) == 0x14);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct HudPauseMultiScreen {
    u8 unknown_0[0x10];
    u32 page;
};
static_assert(sizeof(HudPauseMultiScreen) == 0x14);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_21> field_10;
    u32 field_14;
};
static_assert(sizeof(Length_error_std) == 0x18);
struct Object_19 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Ref<Object_21>> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct MultiGameLobbyScreen {
    u8 unknown_0[0x14];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(MultiGameLobbyScreen) == 0x1C);
struct HudObjectivesScreen {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(HudObjectivesScreen) == 0x14);
#pragma pack(pop)
}
