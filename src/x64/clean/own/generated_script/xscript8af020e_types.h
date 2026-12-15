// xscript8af020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8af020e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct Object_3;
struct LuaStateOwner;
struct LuaValue;
struct EntityPose;
struct Object_9;
struct Game;
struct Object_10;
struct SessionMessageE4;
struct Object_12;
struct Object_13;
struct MenuPromptScreen;
struct LuaStateHolder;
struct LuaScriptOverrideList;
struct LuaVariantVector;
struct Object_18;
struct NarrativeList;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    LuaObject field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct EntityPose {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0xBC];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_9 {
    u8 field_0;
    u8 field_1;
    u8 unknown_2[0x115];
    u8 field_117;
    u8 field_118;
    u8 field_119;
    u8 unknown_11A[0x115];
    u8 field_22F;
    u8 field_230;
    u8 field_231;
    u8 unknown_232[0x115];
    u8 field_347;
    u8 field_348;
    u8 field_349;
    u8 unknown_34A[0x116];
    u32 field_460;
};
static_assert(sizeof(Object_9) == 0x464);
struct Game {
    u8 unknown_0[0x650];
    u32 profile;
    u8 unknown_654[0xFD];
    Object_9 field_751;
    u8 unknown_BB5[0xD13];
    s32 localSlot;
    u8 unknown_18CC[0x624];
    u32 session;
    u8 field_1EF4;
    u8 unknown_1EF5[0xEF];
    s32 sessionMode;
    u8 unknown_1FE8[0x1B0];
    u32 field_2198;
    u8 unknown_219C[0x4];
    Ref<Object_13> scoring;
    u8 unknown_21A4[0x44];
    Ref<NarrativeList> subtitles;
};
static_assert(sizeof(Game) == 0x21EC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct SessionMessageE4 {
    s32 field_0;
    u8 unknown_4[0x14];
    u8 field_18;
    u8 unknown_19[0x3];
    u32 field_1C;
};
static_assert(sizeof(SessionMessageE4) == 0x20);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x1424];
    s32 field_1424;
};
static_assert(sizeof(Object_13) == 0x1428);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct LuaStateHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateHolder) == 0x4);
struct LuaScriptOverrideList {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
    s32 field_C;
};
static_assert(sizeof(LuaScriptOverrideList) == 0x10);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_18 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    s32 field_8;
    u8 unknown_C[0x10];
    Ref<String> field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct NarrativeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NarrativeList) == 0x4);
#pragma pack(pop)
}
