// xsharedb0d1e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedb0d1e0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct RenderSingleton0108FED8;
struct CockpitHelper;
struct Node;
struct Object_7;
struct LogicalIndexBufferPool;
struct Object_9;
struct Object_11;
struct Object_10;
struct SystemConstants;
struct SingletonLifetimeClient;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct AnimatorRegistry;

struct Object_1 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0xC];
    Ref<Object_2> field_30;
    u8 unknown_34[0x190];
    u8 field_1C4;
    u8 unknown_1C5[0x3];
};
static_assert(sizeof(Object_1) == 0x1C8);
struct Object_2 {
    u8 unknown_0[0x3C];
    Ref<Object_3> field_3C;
    u8 unknown_40[0x210];
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
};
static_assert(sizeof(Object_2) == 0x254);
struct Object_3 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct RenderSingleton0108FED8 {
    s32 field_0;
};
static_assert(sizeof(RenderSingleton0108FED8) == 0x4);
struct CockpitHelper {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Node> node_8;
    Ref<Node> node_C;
    u8 unknown_10[0x8];
    Ref<Object_7> field_18;
};
static_assert(sizeof(CockpitHelper) == 0x1C);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct LogicalIndexBufferPool {
    u8 unknown_0[0x28];
    Ref<Object_9> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(LogicalIndexBufferPool) == 0x38);
struct Object_9 {
    Ref<Object_10> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_11 {
    u32 field_0;
    u8 unknown_4[0x24];
    u32 field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_10 {
    u8 unknown_0[0x24];
    Object_11 field_24;
    u8 unknown_50[0x4F0];
    u16 field_540;
    u8 unknown_542[0x2];
};
static_assert(sizeof(Object_10) == 0x544);
struct SystemConstants {
    s32 vtable00;
    s32 field_4;
};
static_assert(sizeof(SystemConstants) == 0x8);
struct SingletonLifetimeClient {
    s32 field_0;
};
static_assert(sizeof(SingletonLifetimeClient) == 0x4);
struct Object_14 {
    u8 unknown_0[0x130];
    Ref<AnimatorRegistry> animatorRegistry_130;
};
static_assert(sizeof(Object_14) == 0x134);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct AnimatorRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AnimatorRegistry) == 0x4);
#pragma pack(pop)
}
