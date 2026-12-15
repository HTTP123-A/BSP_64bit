// xscript884460e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript884460e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct MissionLuaHost;
struct LuaMachine;
struct Object_5;
struct Object_6;
struct Object_7;
struct MissionLuaVariant;
struct LuaFundamentals;
struct Object_10;
struct Object_11;

struct Object_1 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct MissionLuaHost {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine;
};
static_assert(sizeof(MissionLuaHost) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x15];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_7) == 0x34);
struct MissionLuaVariant {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(MissionLuaVariant) == 0x14);
struct LuaFundamentals {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaFundamentals) == 0x4);
struct Object_10 {
    u8 unknown_0[0xE0B7B8];
    s32 field_E0B7B8;
    Ref<LuaFundamentals> luaFundamentals_E0B7BC;
};
static_assert(sizeof(Object_10) == 0xE0B7C0);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
