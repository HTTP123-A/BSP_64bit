// xnetwork4bb8a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork4bb8a0e {
#pragma pack(push, 1)
struct Object_2;
struct Game;
struct Object_3;
struct Object_4;
struct MultiplayerInterface;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_10;
struct OnlineStats;
struct Object_11;
struct Object_12;
struct Object_13;
struct SingletonLifetime;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct WideString;
struct Object_22;
struct XenonSystemManager;
struct Object_24;
struct RenderResources;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Game {
    u8 unknown_0[0x5FC];
    Ref<Object_6> mission;
    u8 unknown_600[0x12CC];
    s32 players[4096];
    u8 unknown_58CC[0x176C];
    Object_2 field_7038;
    s32 field_7054;
    s32 request;
};
static_assert(sizeof(Game) == 0x705C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct MultiplayerInterface {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x14];
    s32 field_38;
};
static_assert(sizeof(MultiplayerInterface) == 0x3C);
struct Object_6 {
    u8 items_0[1];
};
static_assert(sizeof(Object_6) == 0x1);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 unknown_0[0x22A0];
    s32 field_22A0;
    u8 unknown_22A4[0x4];
    Ref<s32> field_22A8;
};
static_assert(sizeof(Object_10) == 0x22AC);
struct OnlineStats {
    u8 items_0[8712];
    u8 unknown_2208[0x8];
    s32 field_2210;
    u8 unknown_2214[0x4];
    u8 field_2218;
    u8 unknown_2219[0x7];
    s32 field_2220;
    s32 field_2224;
    s32 field_2228;
    u8 unknown_222C[0x4];
    u8 field_2230;
    u8 unknown_2231[0x7];
    s32 field_2238;
    s32 field_223C;
    s32 field_2240;
    u8 unknown_2244[0x4];
    u8 field_2248;
    u8 unknown_2249[0x7];
    s32 field_2250;
    s32 field_2254;
    s32 field_2258;
    u8 unknown_225C[0x4];
    u8 field_2260;
    u8 unknown_2261[0x7];
    s32 field_2268;
    s32 field_226C;
    s32 field_2270;
    u8 unknown_2274[0x4];
    u8 field_2278;
    u8 unknown_2279[0x7];
    s32 field_2280;
    u8 unknown_2284[0x4];
    s32 field_2288;
    u8 unknown_228C[0x4];
    u8 field_2290;
    u8 unknown_2291[0x7];
    s32 field_2298;
    u8 unknown_229C[0x4];
    s32 field_22A0;
    s32 field_22A4;
    Ref<s32> field_22A8;
    u8 unknown_22AC[0x31];
    u8 field_22DD;
    u8 unknown_22DE[0x4D5A];
    Object_9 field_7038;
};
static_assert(sizeof(OnlineStats) == 0x7054);
struct Object_11 {
    s32 items_0[2];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_12) == 0x58);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_15> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_15 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_19> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct WideString {
    s32 length;
    Ref<Object_22> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_22 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_22) == 0x8);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct RenderResources {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderResources) == 0x4);
#pragma pack(pop)
}
