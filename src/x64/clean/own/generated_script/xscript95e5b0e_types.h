// xscript95e5b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript95e5b0e {
#pragma pack(push, 1)
struct SkillLevel;
struct UnitGameObject;
struct UnitGunneryAi;
struct Object_3;
struct LuaReader;
struct Object_5;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct SceneNode;
struct ScenePropertyBag;

struct SkillLevel {
    Ref<s32> field_0;
};
static_assert(sizeof(SkillLevel) == 0x4);
struct UnitGameObject {
    u8 unknown_0[0xC0];
    Ref<Object_7> field_C0;
    u8 unknown_C4[0x22C];
    u8 unknown_2F0[0x8];                     // forced visibility and visibility: units::RoleState (own/ships/role_state.h)
    u8 unknown_2F8[0x18];
    Ref<Object_11> field_310;
    u8 unknown_314[0x78];
    SkillLevel field_38C;
    s32 field_390;
    u8 unknown_394[0x110];
    Ref<SceneNode> sceneNode_4A4;
    u8 unknown_4A8[0x88];
    s32 field_530;
    s32 field_534;
    Ref<Object_10> field_538;
    u8 unknown_53C[0xFC];
    s32 field_638;
    u8 unknown_63C[0x8C];
    u32 field_6C8;
    u8 unknown_6CC[0x8];
    u32 field_6D4;
    u8 unknown_6D8[0x4];
    Ref<Object_8> field_6DC;
    u8 unknown_6E0[0x4];
    s32 field_6E4;
    u8 unknown_6E8[0x8];
    u32 field_6F0;
    u8 unknown_6F4[0xC];
    u32 field_700;
    u32 field_704;
};
static_assert(sizeof(UnitGameObject) == 0x708);
struct UnitGunneryAi {
    s32 field_0;
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_3 {
    s32 field_0;
    UnitGunneryAi field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_5 {
    s32 field_0;
    LuaReader field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0xC8];
    s32 field_C8;
};
static_assert(sizeof(Object_10) == 0xCC);
struct Object_11 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
