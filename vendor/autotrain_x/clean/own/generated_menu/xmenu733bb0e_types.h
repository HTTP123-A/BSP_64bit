// xmenu733bb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu733bb0e {
#pragma pack(push, 1)
struct MissionNarrative;
struct LuaVariantVector;
struct Object_4;
struct NarrativeEntry;
struct CountdownCallbackHolder;
struct NarrativeCallbackHolder;
struct Session;
struct Object_8;
struct Object_10;
struct Object_12;
struct NarrativeList;
struct SessionMessage;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct HudNarrativeScreen;

struct MissionNarrative {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
    String field_18;
    float field_20;
    float field_24;
    float field_28;
    String field_2C;
    Ref<LuaVariantVector> luaVariantVector_34;
};
static_assert(sizeof(MissionNarrative) == 0x38);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct Object_4 {
    u8 unknown_0[0xA4];
    Ref<HudNarrativeScreen> hudNarrativeScreen_A4;
};
static_assert(sizeof(Object_4) == 0xA8);
struct NarrativeEntry {
    s32 field_0;
    String field_4;
    String field_C;
    s32 field_14;
};
static_assert(sizeof(NarrativeEntry) == 0x18);
struct CountdownCallbackHolder {
    s32 field_0;
    u8 unknown_4[0x18];
    String field_1C;
    Ref<LuaVariantVector> luaVariantVector_24;
};
static_assert(sizeof(CountdownCallbackHolder) == 0x28);
struct NarrativeCallbackHolder {
    s32 field_0;
    u8 unknown_4[0x10];
    String field_14;
    Ref<LuaVariantVector> luaVariantVector_1C;
};
static_assert(sizeof(NarrativeCallbackHolder) == 0x20);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_8 {
    u8 unknown_0[0x18CC];
    Ref<Object_14> items_18CC[393];
    Session field_1EF0;
    u8 unknown_1EF4[0x2F4];
    Ref<NarrativeList> narrativeList_21E8;
};
static_assert(sizeof(Object_8) == 0x21EC);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    NarrativeEntry field_8;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_12 {
    Ref<Object_15> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct NarrativeList {
    u8 unknown_0[0x4];
    Object_12 field_4;
    s32 field_C;
};
static_assert(sizeof(NarrativeList) == 0x10);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_14 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x46];
    s32 field_50;
};
static_assert(sizeof(Object_14) == 0x54);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    NarrativeEntry field_8;
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    s32 field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_19> field_0;
    Ref<Ref<Object_19>> field_4;
    NarrativeEntry field_8;
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_19>> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct HudNarrativeScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudNarrativeScreen) == 0x4);
#pragma pack(pop)
}
