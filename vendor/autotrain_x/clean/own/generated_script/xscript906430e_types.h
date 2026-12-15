// xscript906430e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript906430e {
#pragma pack(push, 1)
struct MissionResult;
struct Object_2;
struct BSP;
struct Object_4;
struct Object_5;
struct Object_7;
struct ScenePropertyBag;
struct MissionLuaHost;

struct MissionResult {
    u8 unknown_0[0x147C];
    s32 field_147C;
};
static_assert(sizeof(MissionResult) == 0x1480);
struct Object_2 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
};
static_assert(sizeof(Object_2) == 0x1A0C);
struct BSP {
    s32 model;
    s32 order;
    Ref<ScenePropertyBag> scenePropertyBag_8;
    u8 unknown_C[0x278];
    s32 field_284;
};
static_assert(sizeof(BSP) == 0x288);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
