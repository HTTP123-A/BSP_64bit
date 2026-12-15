// xrenderb25fe0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb25fe0e {
#pragma pack(push, 1)
struct RendererSingletonSubobject;
struct SingletonLifetime;
struct Object_3;
struct CriticalSection;
struct RendererRecordGuard;
struct D3D9Renderer;
struct Camera;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct RenderCache;
struct Object_14;
struct HardwareLayoutPair;
struct Object_16;
struct RendererBase;
struct Object_18;

struct RendererSingletonSubobject {
    s32 field_0;
};
static_assert(sizeof(RendererSingletonSubobject) == 0x4);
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
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct RendererRecordGuard {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(RendererRecordGuard) == 0x8);
struct D3D9Renderer {
    u8 unknown_0[0x1A10];
    Ref<Object_8> field_1A10;
    u8 unknown_1A14[0x376];
    u8 field_1D8A;
    u8 unknown_1D8B[0x5];
    s32 field_1D90;
};
static_assert(sizeof(D3D9Renderer) == 0x1D94);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_8 {
    u32 table;
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0xB0];
    s32 field_B0;
};
static_assert(sizeof(Object_9) == 0xB4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_10) == 0x60);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_11) == 0x60);
struct Object_13 {
    Ref<Object_14> field_0;
    u8 unknown_4[0xA8];
    u32 field_AC;
};
static_assert(sizeof(Object_13) == 0xB0);
struct RenderCache {
    u8 unknown_0[0xA8];
    Object_13 field_A8;
};
static_assert(sizeof(RenderCache) == 0x158);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct HardwareLayoutPair {
    s32 items_0[1];
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(HardwareLayoutPair) == 0x18);
struct Object_16 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct RendererBase {
    s32 field_0;
    u8 unknown_4[0x8];
    RendererSingletonSubobject field_C;
    u8 field_10;
    u8 unknown_11[0x7];
    s32 field_18;
};
static_assert(sizeof(RendererBase) == 0x1C);
struct Object_18 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
