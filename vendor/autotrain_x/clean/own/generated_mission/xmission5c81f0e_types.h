// xmission5c81f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission5c81f0e {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct MissionRecord;
struct Object_5;
struct Object_6;
struct Object_7;
struct Session;
struct Object_9;
struct WarningManager;
struct Game;
struct CommandWithTarget;
struct PromptResult;
struct Object_14;
struct Object_15;
struct CharacterString;
struct Logic_error_std;
struct Object_19;
struct SpawnRequest;
struct Entity;
struct CommandTarget;
struct Observer;
struct IntStringIntRecord;
struct Object_24;
struct Object_25;
struct HudPauseScreen;

struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct MissionRecord {
    s32 playTime;
    s32 completed;
    String ranking;
    String difficulty;
    String field_18;
    String scene;
    String field_28;
    String mission;
    String ship;
    String command;
    String total;
    String field_50;
    String actionPoints;
    s32 briefingWord0;
    s32 planePoints;
    s32 briefingWord2;
    float field_6C;
    float shipPoints;
    float field_74;
    Object_3 unlockRequirements;
    u32 actionMedals;
    s32 field_8C;
    s32 field_90;
    s32 missionMedals;
    String field_98;
    Ref<Object_5> field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    s32 field_B4;
    u32 sides;
    u8 unknown_BC[0x2A4];
    u8 field_360;
    u8 unknown_361[0x3];
    float field_364;
    float field_368;
    float field_36C;
    float field_370;
    float field_374;
    float field_378;
    float field_37C;
    float field_380;
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    float field_3AC;
    float field_3B0;
    float field_3B4;
    float field_3B8;
    float field_3BC;
    float field_3C0;
    float field_3C4;
    float field_3C8;
    float field_3CC;
    float field_3D0;
    float field_3D4;
    float field_3D8;
    float field_3DC;
    float field_3E0;
    float field_3E4;
    float field_3E8;
    float field_3EC;
    float field_3F0;
    float field_3F4;
    float field_3F8;
    float field_3FC;
    float field_400;
    float field_404;
    float field_408;
    float field_40C;
    float field_410;
    float field_414;
    float field_418;
    float field_41C;
    float field_420;
    u8 field_424;
    u8 unknown_425[0x3];
    Object_4 field_428;
};
static_assert(sizeof(MissionRecord) == 0x434);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x11];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_7) == 0x20);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Session field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct WarningManager {
    u8 unknown_0[0x4];
    Object_9 field_4;
    u8 unknown_C[0x4];
};
static_assert(sizeof(WarningManager) == 0x10);
struct Game {
    u8 unknown_0[0x18CC];
    s32 players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
};
static_assert(sizeof(Game) == 0x18F0);
struct CommandWithTarget {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(CommandWithTarget) == 0x1C);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Object_14 {
    u8 unknown_0[0xA8];
    Ref<Object_15> field_A8;
    u8 unknown_AC[0x2C];
    Ref<HudPauseScreen> hudPauseScreen_D8;
};
static_assert(sizeof(Object_14) == 0xDC);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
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
struct Object_19 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct SpawnRequest {
    u8 unknown_0[0x208];
    Object_19 field_208;
};
static_assert(sizeof(SpawnRequest) == 0x220);
struct Entity {
    u8 unknown_0[0x54];
    s32 side;
};
static_assert(sizeof(Entity) == 0x58);
struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    Ref<Observer> unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct Observer {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x11C];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Observer) == 0x178);
struct IntStringIntRecord {
    s32 field_0;
    String field_4;
    s32 field_C;
};
static_assert(sizeof(IntStringIntRecord) == 0x10);
struct Object_24 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct HudPauseScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPauseScreen) == 0x4);
#pragma pack(pop)
}
