// xscript8c6990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8c6990e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct InputManager;
struct WarningManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct WarningManager {
    u8 unknown_0[0xD0];
    u8 field_D0;
    u8 unknown_D1[0x3];
};
static_assert(sizeof(WarningManager) == 0xD4);
struct Object_7 {
    u8 unknown_0[0xDDC];
    Ref<Object_8> field_DDC;
    u8 unknown_DE0[0x8];
    Ref<Object_11> field_DE8;
    u8 unknown_DEC[0x8];
    Ref<Object_14> field_DF4;
};
static_assert(sizeof(Object_7) == 0xDF8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_9> field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_10) == 0x60);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_13) == 0x60);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_15> field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_16) == 0x60);
#pragma pack(pop)
}
