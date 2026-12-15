// xmixed8b4270r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixed8b4270r {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaStateHolder;
struct LuaObject;
struct LuaStateOwner;
struct LuaValue;
struct LuaVariantVector;
struct MovCam;
struct Object_9;
struct Session;
struct Object_10;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaStateHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateHolder) == 0x4);
struct LuaObject {
    u8 unknown_0[0x8];
    s32 index;
    s32 accuracy20percentRange;
    u8 unknown_10[0x4];
    float owned;
    u8 unknown_18[0x14];
    u8 accuracy100percentRange;
    u8 unknown_2D[0x3];
    Ref<char> accuracy10percentRange;
    LuaStateHolder field_34;
};
static_assert(sizeof(LuaObject) == 0x38);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MovCam {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovCam) == 0x4);
struct Object_9 {
    u8 unknown_0[0x98];
    Ref<MovCam> movCam_98;
};
static_assert(sizeof(Object_9) == 0x9C);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_10 {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_10) == 0x1FE8);
#pragma pack(pop)
}
