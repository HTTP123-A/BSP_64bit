// xscript8cc850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8cc850e {
#pragma pack(push, 1)
struct LuaBinding;
struct Object_3;
struct LuaValue;
struct LuaObject;
struct LuaStateOwner;
struct Object_6;
struct Session;
struct Game;
struct EffectManager;
struct LuaObjectives;
struct LuaObjectVector;
struct Object_13;
struct MissionLua;
struct Interface;
struct HudNarrativeScreen;
struct PleaseWaitScreen;
struct WarningManager;
struct Object_19;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct LuaObject {
    u8 words[20];
    Ref<char> owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    u8 unknown_0[0x40];
    LuaStateOwner field_40;
};
static_assert(sizeof(Object_6) == 0x44);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x644];
    s32 running;
    u8 unknown_648[0x1284];
    Ref<char> players[393];
    Session session;
};
static_assert(sizeof(Game) == 0x1EF4);
struct EffectManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectManager) == 0x4);
struct LuaObjectives {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectives) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
    Ref<LuaObject> luaObject_4;
    Ref<LuaObject> luaObject_8;
    s32 field_C;
    String field_10;
    LuaObject field_18;
    u8 unknown_30[0x4];
    LuaObject field_34;
};
static_assert(sizeof(LuaObjectVector) == 0x4C);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<char> sizedStoragePool_10;
    LuaObject field_14;
    u8 unknown_2C[0x14];
    Ref<char> sizedStoragePool_40;
    Ref<char> sizedStoragePool_44;
    LuaObject field_48;
    u8 unknown_60[0x10];
    LuaObject field_70;
    u8 unknown_88[0x8];
    LuaStateOwner field_90;
};
static_assert(sizeof(Object_13) == 0x94);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Interface {
    u8 unknown_0[0xA4];
    Ref<HudNarrativeScreen> hudNarrativeScreen_A4;
};
static_assert(sizeof(Interface) == 0xA8);
struct HudNarrativeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudNarrativeScreen) == 0x4);
struct PleaseWaitScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PleaseWaitScreen) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
#pragma pack(pop)
}
