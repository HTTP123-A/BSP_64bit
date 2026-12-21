// xscript77d270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript77d270e {
#pragma pack(push, 1)
struct Object_2;
struct Unit;
struct SpawnPoint;
struct LuaObject;
struct Object_6;
struct Recon;
struct Object_8;
struct Object_9;
struct MParatrooper;
struct Object_11;
struct ScenePropertyBag;

struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x4];
    u8 field_8;
    u8 unknown_9[0x2B];
    u32 field_34;
};
static_assert(sizeof(Object_2) == 0x38);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct SpawnPoint {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x17C];
    Object_2 field_1F0;
    u8 unknown_228[0x88];
    Unit field_2B0;
    u8 unknown_2B4[0x14];
    u16 field_2C8;
    u8 unknown_2CA[0x2];
};
static_assert(sizeof(SpawnPoint) == 0x2CC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_6 {
    u8 unknown_0[0x193C];
    u8 field_193C;
    u8 unknown_193D[0x3];
};
static_assert(sizeof(Object_6) == 0x1940);
struct Recon {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Recon) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct MParatrooper {
    u8 unknown_0[0xC0];
    Ref<Object_11> field_C0;
    u8 unknown_C4[0x240];
    u8 movedCost[4];   // +304: units::RoleState::cost
};
static_assert(sizeof(MParatrooper) == 0x308);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
