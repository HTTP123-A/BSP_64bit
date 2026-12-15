// xeffectsbbe4b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbbe4b0e {
#pragma pack(push, 1)
struct CloudInstance;
struct SkyBox;
struct Color;
struct Rgba;
struct SkyGradient;
struct CloudRenderModel;
struct Atmosphere;

struct CloudInstance {
    s32 cloudClass184;
    u8 unknown_4[0x1B0];
    u8 field_1B4;
    u8 unknown_1B5[0x3];
    float field_1B8;
    float field_1BC;
    float field_1C0;
    float field_1C4;
    u8 unknown_1C8[0x20];
    u8 field_1E8;
    u8 unknown_1E9[0x3];
};
static_assert(sizeof(CloudInstance) == 0x1EC);
struct SkyBox {
    u8 unknown_0[0xC];
    Ref<Atmosphere> atmosphere_C;
    u8 unknown_10[0x8];
    u32 field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
};
static_assert(sizeof(SkyBox) == 0x28);
struct Color {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Color) == 0x4);
struct Rgba {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Rgba) == 0x4);
struct SkyGradient {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x10];
    Rgba field_20;
};
static_assert(sizeof(SkyGradient) == 0x24);
struct CloudRenderModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudRenderModel) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
#pragma pack(pop)
}
