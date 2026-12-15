// xscript8b1010e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8b1010e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaStateHolder;
struct LuaScriptOverrideList;
struct LuaVariantVector;
struct Object_6;
struct Session;
struct Object_7;
struct Object_9;
struct NarrativeList;
struct HudCounters;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaStateHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateHolder) == 0x4);
struct LuaScriptOverrideList {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
    s32 field_C;
};
static_assert(sizeof(LuaScriptOverrideList) == 0x10);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_6 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    Ref<String> field_8;
    u8 unknown_C[0x10];
    float field_1C;
    u8 unknown_20[0x10];
    float field_30;
    u8 unknown_34[0x10];
    Ref<String> field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x200];
    Ref<NarrativeList> narrativeList_21E8;
};
static_assert(sizeof(Object_7) == 0x21EC);
struct Object_9 {
    u8 unknown_0[0xC8];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_9) == 0xCC);
struct NarrativeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NarrativeList) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
#pragma pack(pop)
}
