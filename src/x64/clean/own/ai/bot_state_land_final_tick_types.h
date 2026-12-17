#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_land_final_tick {
#pragma pack(push, 1)
struct BotApproachLand;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct AirOpsHolder;
struct Object_7;
struct Object_8;

struct BotApproachLand {
    u8 unknown_0[0x4];
    Ref<BotApproachLand> botApproachLand_4;
    u8 unknown_8[0x10];
    Ref<Object_5> field_18;
    Ref<Object_2> field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    u8 unknown_28[0x8];
    Ref<Object_8> field_30;
    u8 unknown_34[0x18];
    float field_4C;
    u8 unknown_50[0xC];
    float field_5C;
    u8 unknown_60[0x34];
    float field_94;
    u8 unknown_98[0x10];
    s32 field_A8;
    u8 unknown_AC[0x8];
    s32 field_B4;
    u8 unknown_B8[0x10];
    u8 field_C8;
    u8 unknown_C9[0x33];
    u32 field_FC;
    u8 unknown_100[0x438];
    Ref<Object_7> field_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_3> field_72C;
    u8 unknown_730[0x4C4];
    Ref<AirOpsHolder> airOpsHolder_BF4;
    u8 field_BF8;
    u8 unknown_BF9[0x3];
};
static_assert(sizeof(BotApproachLand) == 0xBFC);
struct Object_2 {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct Object_3 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_3) == 0x3C);
struct Object_4 {
    u8 unknown_0[0x4EC];
    float field_4EC;
    float field_4F0;
};
static_assert(sizeof(Object_4) == 0x4F4);
struct Object_5 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x1F];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0xC];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(Object_5) == 0x2DC);
struct AirOpsHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsHolder) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1FC];
    float field_1FC;
};
static_assert(sizeof(Object_7) == 0x200);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
