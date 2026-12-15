// xmenu45f110e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu45f110e {
#pragma pack(push, 1)
struct MovieRecord;
struct EngineMovie;
struct Scene;
struct LuaObject;
struct FileBlock;
struct SoundManager;
struct SceneDatabase;
struct LuaStateOwner;
struct Game;
struct Object_11;
struct LuaMachine;
struct Object_13;
struct Object_14;
struct CharacterString;
struct Logic_error_std;
struct SceneRecord;
struct Object_18;
struct Object_19;
struct MovieAction;
struct MovieTrack;
struct PanelOwner;
struct Object_23;
struct Object_24;
struct StreamedDialogManager;

struct MovieRecord {
    s32 field_0;
    s32 field_4;
    String field_8;
    u8 field_10;
    u8 unknown_11[0x3];
    String field_14;
    u8 field_1C;
    u8 unknown_1D[0x3];
    String field_20;
    u8 field_28;
    u8 unknown_29[0x3];
    String field_2C;
    u8 field_34;
    u8 unknown_35[0x3];
    String field_38;
    String field_40;
    u8 field_48;
    u8 unknown_49[0x3];
    String field_4C;
    u8 field_54;
    u8 unknown_55[0x3];
};
static_assert(sizeof(MovieRecord) == 0x58);
struct EngineMovie {
    float field_0;
    s32 field_4;
    u8 unknown_8[0x58];
    s32 field_60;
};
static_assert(sizeof(EngineMovie) == 0x64);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4C];
    s32 field_4C;
    u8 unknown_50[0x1C];
    float field_6C;
};
static_assert(sizeof(SoundManager) == 0x70);
struct SceneDatabase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneDatabase) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Game {
    u8 unknown_0[0x38];
    Ref<EngineMovie> engineMovie_38;
    u8 unknown_3C[0x5C0];
    s32 mission;
    u8 unknown_600[0x133C];
    u8 controlsUnit;
    u8 unknown_193D[0xAF];
    Ref<Scene> effects;
    u8 unknown_19F0[0x18];
    Ref<Object_11> scriptHost;
    LuaStateOwner lua;
    u8 unknown_1A10[0x7D4];
    Ref<PanelOwner> dialogue;
};
static_assert(sizeof(Game) == 0x21E8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_13 {
    u8 unknown_0[0x84];
    Ref<Object_14> field_84;
};
static_assert(sizeof(Object_13) == 0x88);
struct Object_14 {
    u8 unknown_0[0x20];
    Ref<Object_23> field_20;
    u8 unknown_24[0x4C];
    Ref<Object_24> field_70;
};
static_assert(sizeof(Object_14) == 0x74);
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
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    Ref<Object_18> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct MovieAction {
    u8 unknown_0[0x14];
    s32 entity;
    u8 unknown_18[0x8];
    float num;
    u8 unknown_24[0x10];
    float offsetX;
    float offsetZ;
    float offsetY;
};
static_assert(sizeof(MovieAction) == 0x40);
struct MovieTrack {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieTrack) == 0x4);
struct PanelOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PanelOwner) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
#pragma pack(pop)
}
