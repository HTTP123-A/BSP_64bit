#pragma once
#include "../auto/auto_support.h"

namespace game::h5b3470 {
#pragma pack(push, 1)
struct Object_2;
struct PointerArray;
struct HudMapScreen;
struct Node;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct GuiManager;
struct AwardTracker;
struct SizedStoragePool;
struct Object_14;
struct Object_15;
struct HudPanel;
struct HudHintsScreen;
struct HudCounters;
struct Object_19;
struct SoundManager;
struct TerrainRenderObject;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Node> node_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct PointerArray {
    Ref<Ref<Node>> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct HudMapScreen {
    u8 unknown_0[0xC];
    s32 scene;
    u8 unknown_10[0x7C];
    s32 field_8C;
    s32 field_90;
    s32 arrowLayer;
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    Object_2 field_D4;
    s32 field_DC;
    u8 unknown_E0[0x4];
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    u8 unknown_F0[0x10];
    s32 field_100;
    s32 field_104;
    u8 unknown_108[0x18];
    s32 field_120;
    s32 field_124;
    u8 unknown_128[0x4];
    float field_12C;
    u8 unknown_130[0x3F0];
    s32 field_520;
    s32 field_524;
    u8 field_528;
    u8 unknown_529[0x3];
    s32 field_52C;
    s32 field_530;
    s32 iconsChanged;
    s32 field_538;
    u8 unknown_53C[0x10];
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
    u8 unknown_55C[0x10];
    Ref<Object_14> hiddenRoot;
    PointerArray terrain;
    s32 field_578;
    u8 unknown_57C[0x10];
    float field_58C;
    float field_590;
    float field_594;
    u8 field_598;
    u8 unknown_599[0x3];
    s32 field_59C;
    u8 unknown_5A0[0x6C];
    float field_60C;
    s32 field_610;
};
static_assert(sizeof(HudMapScreen) == 0x614);
struct Node {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0x32];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
};
static_assert(sizeof(Node) == 0x40);
struct Object_6 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_6) == 0x60);
struct Object_7 {
    u8 unknown_0[0x58];
    Ref<HudPanel> hudPanel_58;
    u8 unknown_5C[0x4C];
    Ref<HudHintsScreen> hudHintsScreen_A8;
    u8 unknown_AC[0x1C];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(Object_7) == 0xCC);
struct Object_8 {
    u8 unknown_0[0x18CC];
    Ref<Object_19> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_8) == 0x19C8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_14 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct HudPanel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPanel) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_19 {
    u8 unknown_0[0x19];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_19) == 0x1C);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct TerrainRenderObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainRenderObject) == 0x4);
#pragma pack(pop)
}
