// xocean4eb9b0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean4eb9b0f {
#pragma pack(push, 1)
struct SceneRecord;
struct Color;
struct Object_2;
struct SceneProperty;
struct Object_6;

struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Color {
    float field_0;
};
static_assert(sizeof(Color) == 0x4);
struct Object_2 {
    u8 unknown_0[0x990];
    float field_990;
    float field_994;
    float field_998;
    u8 field_99C;
    u8 unknown_99D[0x3];
    float field_9A0;
    float field_9A4;
    float field_9A8;
    String field_9AC;
    String field_9B4;
    float field_9BC;
    float field_9C0;
    float field_9C4;
    float field_9C8;
    float field_9CC;
    float field_9D0;
    String field_9D4;
    float field_9DC;
    float field_9E0;
    float field_9E4;
    float field_9E8;
    float field_9EC;
    u8 unknown_9F0[0xA4];
    float field_A94;
    float field_A98;
    float field_A9C;
    float field_AA0;
    float field_AA4;
    Color field_AA8;
    float field_AAC;
    float field_AB0;
    float field_AB4;
    float field_AB8;
    Color field_ABC;
    float field_AC0;
    float field_AC4;
    u8 unknown_AC8[0x4];
    String field_ACC;
    float field_AD4;
    float field_AD8;
    float field_ADC;
    float field_AE0;
    Color field_AE4;
    float field_AE8;
    float field_AEC;
    u8 unknown_AF0[0x4];
    Color field_AF4;
    float field_AF8;
    float field_AFC;
    u8 unknown_B00[0x4];
    Color field_B04;
    float field_B08;
    float field_B0C;
    u8 unknown_B10[0x4];
    Color field_B14;
    float field_B18;
    float field_B1C;
    u8 unknown_B20[0x4];
    float field_B24;
    float field_B28;
    float field_B2C;
    Color field_B30;
    float field_B34;
    float field_B38;
    u8 unknown_B3C[0x4];
    float field_B40;
    float field_B44;
    float field_B48;
    float field_B4C;
    float field_B50;
    float field_B54;
    float field_B58;
    float field_B5C;
    float field_B60;
    float field_B64;
    float field_B68;
    float field_B6C;
    float field_B70;
    Color field_B74;
    float field_B78;
    float field_B7C;
    u8 unknown_B80[0x4];
    float field_B84;
    u8 unknown_B88[0x34];
    float field_BBC;
    float field_BC0;
    u8 unknown_BC4[0x2C];
    float field_BF0;
    float field_BF4;
    float field_BF8;
    u8 unknown_BFC[0x4];
    float field_C00;
    float field_C04;
    float field_C08;
    u8 unknown_C0C[0x4];
    String field_C10;
    u8 unknown_C18[0x8];
    u8 field_C20;
    u8 unknown_C21[0x3];
};
static_assert(sizeof(Object_2) == 0xC24);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_6 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
#pragma pack(pop)
}
