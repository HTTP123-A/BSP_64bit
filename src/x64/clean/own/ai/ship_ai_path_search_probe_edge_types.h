#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_path_search_probe_edge {
#pragma pack(push, 1)
struct Object_2;
struct ShipAiPathSearch;
struct ShipAiPathNode;
struct Object_4;
struct Object_5;
struct Geometry;
struct Object_6;
struct Object_8;
struct Object_9;
struct AvoidZoneManager;
struct Object_11;
struct AvoidZone;
struct Game;

struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct ShipAiPathSearch {
    u8 unknown_0[0x8];
    Ref<AvoidZone> avoidZone_8;
    s16 field_C;
    u8 unknown_E[0xA];
    Object_2 field_18;
    Ref<Object_9> field_20;
    Ref<Object_9> field_24;
    u8 unknown_28[0x8];
    u8 field_30;
    u8 unknown_31[0xF];
    s32 field_40;
};
static_assert(sizeof(ShipAiPathSearch) == 0x44);
struct ShipAiPathNode {
    u8 unknown_0[0x8];
    Ref<AvoidZone> zone;
    u16 corner;
    u8 unknown_E[0x6];
    u8 side;
    u8 unknown_15[0x3F];
};
static_assert(sizeof(ShipAiPathNode) == 0x54);
struct Object_4 {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    Ref<float> field_18;
    Ref<float> field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Geometry {
    float field_0;
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_6 {
    Ref<AvoidZone> avoidZone_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Geometry field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct Object_8 {
    s32 field_0;
    Ref<Ref<ShipAiPathNode>> field_4;
    Ref<Ref<ShipAiPathNode>> field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x8];
    Ref<AvoidZone> avoidZone_8;
    u8 unknown_C[0x8];
    s8 field_14;
    u8 unknown_15[0x3];
    Object_2 field_18;
};
static_assert(sizeof(Object_9) == 0x20);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneManager) == 0x4);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct AvoidZone {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZone) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
