// xmenu57c090e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu57c090e {
#pragma pack(push, 1)
struct SingletonCEF260;
struct SingletonLifetime;
struct Object_3;
struct LoadingScreen;
struct GuiManager;
struct OnlineStats;
struct Object_8;
struct Object_9;
struct SizedStoragePool;
struct Object_11;
struct Timestamp;
struct Object_13;
struct Object_14;
struct BSP;
struct Object_16;
struct Object_18;
struct Object_17;
struct Localization;
struct Object_20;

struct SingletonCEF260 {
    s32 field_0;
};
static_assert(sizeof(SingletonCEF260) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_3> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct LoadingScreen {
    s32 vtable;
    s32 field_4;
    s32 singletonVtable;
    s32 page;
    String radarGroup;
    u8 hintText;
    u8 unknown_19[0x13];
    s32 blackMovieIcon;
    float refresh;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(LoadingScreen) == 0x54);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct OnlineStats {
    u8 unknown_0[0x719E];
    u8 field_719E;
    u8 unknown_719F[0x1];
};
static_assert(sizeof(OnlineStats) == 0x71A0);
struct Object_8 {
    s32 field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_11 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_11) == 0x10);
struct Timestamp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Timestamp) == 0x4);
struct Object_13 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct BSP {
    u8 unknown_0[0x9C];
    s32 field_9C;
    s32 field_A0;
    u8 field_A4;
    u8 unknown_A5[0x3];
};
static_assert(sizeof(BSP) == 0xA8);
struct Object_16 {
    u8 unknown_0[0x5C];
    Ref<Object_17> field_5C;
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_17 {
    u8 unknown_0[0x14];
    Object_18 field_14;
};
static_assert(sizeof(Object_17) == 0x1C);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
