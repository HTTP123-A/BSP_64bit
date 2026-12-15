// xmenu451c90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu451c90e {
#pragma pack(push, 1)
struct PanelCharacterMap;
struct PanelSequenceMap;
struct PanelSequence;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_9;
struct VoicePanel;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct PanelOwner;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_25;
struct MovieTrack;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_30;
struct MovieEntityTrack;
struct Object_31;
struct ShakeChannel;
struct Object_33;
struct MovieList;
struct Object_35;
struct Object_36;
struct MissionLuaHost;
struct Object_38;

struct PanelCharacterMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelCharacterMap) == 0x4);
struct PanelSequenceMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelSequenceMap) == 0x4);
struct PanelSequence {
    u8 unknown_0[0x4];
    PanelCharacterMap priority;
    u8 unknown_8[0x14];
    PanelSequenceMap field_1C;
    u8 unknown_20[0x8];
    u32 states;
};
static_assert(sizeof(PanelSequence) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_5 {
    u8 unknown_0[0xC];
    float field_C;
    u8 unknown_10[0x8];
    Ref<Ref<Object_12>> field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    u32 field_24;
    Object_6 field_28;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_7 {
    u8 unknown_0[0xA4];
    Ref<VoicePanel> voicePanel_A4;
};
static_assert(sizeof(Object_7) == 0xA8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct VoicePanel {
    u8 unknown_0[0x88];
    float field_88;
    u8 unknown_8C[0x4];
    Object_9 field_90;
};
static_assert(sizeof(VoicePanel) == 0x9C);
struct Object_10 {
    u8 unknown_0[0x4];
    u8 items_4[20];
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 field_0;
    u8 unknown_1[0x3];
    String field_4;
    u32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    u32 field_4;
    String field_8;
    String field_10;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_13) == 0x1A0C);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct PanelOwner {
    s32 field_0;
    Object_15 field_4;
    Object_16 field_10;
    Object_17 sequences;
    s32 current;
    s32 field_2C;
};
static_assert(sizeof(PanelOwner) == 0x30);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u8 unknown_C[0x15];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_19) == 0x24);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u8 unknown_C[0x49];
    u8 field_55;
    u8 unknown_56[0x2];
};
static_assert(sizeof(Object_20) == 0x58);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct MovieTrack {
    u8 unknown_0[0x108];
    Object_25 actions;
    u8 unknown_110[0xC];
    Ref<Object_28> entity;
    u8 unknown_120[0x24];
    Ref<Object_26> field_144;
};
static_assert(sizeof(MovieTrack) == 0x148);
struct Object_26 {
    Ref<Object_26> field_0;
    u8 unknown_4[0x4];
    Ref<Object_27> field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_28) == 0x60);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct MovieEntityTrack {
    u8 unknown_0[0x108];
    Object_30 field_108;
    u8 unknown_110[0x4];
    Ref<Object_30> field_114;
    Ref<Object_31> field_118;
    u8 unknown_11C[0x24];
    Ref<Object_30> field_140;
    Ref<Object_31> field_144;
    u8 unknown_148[0x4];
    s32 field_14C;
};
static_assert(sizeof(MovieEntityTrack) == 0x150);
struct Object_31 {
    Ref<Object_31> field_0;
    u8 unknown_4[0x4];
    Ref<Object_38> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct ShakeChannel {
    float values00;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    float field_10;
    float field_14;
    float field_18;
    float curves;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(ShakeChannel) == 0x2C);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct MovieList {
    u8 unknown_0[0x4];
    Ref<Object_35> field_4;
    s32 field_8;
};
static_assert(sizeof(MovieList) == 0xC);
struct Object_35 {
    Ref<Object_35> field_0;
    Ref<Object_35> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    ShakeChannel field_8;
};
static_assert(sizeof(Object_36) == 0x34);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
#pragma pack(pop)
}
