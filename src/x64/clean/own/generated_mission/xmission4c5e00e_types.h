// xmission4c5e00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission4c5e00e {
#pragma pack(push, 1)
struct StorageManager;
struct PlayerProfile;
struct Game;
struct FileBlock;
struct FrontEndFrame;
struct AttractScreen;
struct Object_8;
struct TitleScreen;
struct Object_10;
struct Object_11;
struct FrontEndScreen;
struct LegacySboString;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct PointerCell;
struct Object_20;
struct Object_21;
struct PropertyTreeLibrary;
struct PropTreeLibrary;
struct Length_error_std;
struct GameRecord;
struct NarrativeList;
struct MissionPlayerRecords;
struct XenonSystemManager;
struct TextureAtlas;

struct StorageManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageManager) == 0x4);
struct PlayerProfile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlayerProfile) == 0x4);
struct Game {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    u8 unknown_18[0x5BC];
    s32 state;
    u8 unknown_5D8[0x78];
    PlayerProfile profile;
    u8 unknown_654[0x1B94];
    Ref<NarrativeList> subtitles;
};
static_assert(sizeof(Game) == 0x21EC);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct FrontEndFrame {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndFrame) == 0x4);
struct AttractScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AttractScreen) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct TitleScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TitleScreen) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x21A0];
    Ref<MissionPlayerRecords> missionPlayerRecords_21A0;
};
static_assert(sizeof(Object_11) == 0x21A4);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    s32 field_0;
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_17> field_0;
    Ref<Ref<Object_17>> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_17>> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    LegacySboString field_8;
};
static_assert(sizeof(Object_18) == 0x24);
struct PointerCell {
    Ref<Object_20> field_0;
};
static_assert(sizeof(PointerCell) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct PropertyTreeLibrary {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PropertyTreeLibrary) == 0x4);
struct PropTreeLibrary {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PropTreeLibrary) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Ref<Object_18>> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct GameRecord {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    u8 unknown_74[0x4];
    s32 field_78;
    s32 field_7C;
    s32 field_80;
};
static_assert(sizeof(GameRecord) == 0x84);
struct NarrativeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NarrativeList) == 0x4);
struct MissionPlayerRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionPlayerRecords) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
#pragma pack(pop)
}
