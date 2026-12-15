// xai9d4e30e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9d4e30e {
#pragma pack(push, 1)
struct BotTask;
struct BotTaskTorpedo;
struct Object_4;
struct NamedObject;
struct LuaObject;
struct ShipAiPathNode;
struct Observer;
struct ShipAiObserverMember;
struct PassSideMessage;
struct Object_10;
struct ShipAi;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct ShipAiDebug;
struct DebugDraw;

struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskTorpedo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskTorpedo) == 0x4);
struct Object_4 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_4) == 0x30);
struct NamedObject {
    u8 items_0[36];
};
static_assert(sizeof(NamedObject) == 0x24);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct ShipAiPathNode {
    s32 table;
    u8 unknown_4[0x10];
    Ref<Observer> side;
    u8 unknown_18[0x8];
    Ref<Object_18> next;
    Ref<Object_19> other;
};
static_assert(sizeof(ShipAiPathNode) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ShipAiObserverMember {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ShipAiObserverMember) == 0x18);
struct PassSideMessage {
    s32 sender;
    s32 other;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u16 field_1C;
    u8 unknown_1E[0x2];
    s32 field_20;
};
static_assert(sizeof(PassSideMessage) == 0x24);
struct Object_10 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_10) == 0x178);
struct ShipAi {
    u8 unknown_0[0x44];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    u8 unknown_64[0x4];
    u8 field_68;
    u8 unknown_69[0x1F];
    s32 field_88;
};
static_assert(sizeof(ShipAi) == 0x8C);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_18) == 0x30);
struct Object_19 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_19) == 0x30);
struct ShipAiDebug {
    u8 unknown_0[0x18];
    float field_18;
    float field_1C;
    Ref<ShipAiDebug> shipAiDebug_20;
    Ref<ShipAiDebug> shipAiDebug_24;
    u8 unknown_28[0x9];
    u8 field_31;
    u8 field_32;
    u8 unknown_33[0x1];
};
static_assert(sizeof(ShipAiDebug) == 0x34);
struct DebugDraw {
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
};
static_assert(sizeof(DebugDraw) == 0x28);
#pragma pack(pop)
}
