// xai9e4a00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9e4a00e {
#pragma pack(push, 1)
struct ShipAiObserverMember;
struct ShipAiSubAttack;
struct ShipAiBrain;
struct ShipAiListOwner;
struct ShipAiPlanner;
struct Object_6;
struct Object_9;
struct CriticalSection;
struct ObserverMember9348;
struct Object_11;
struct ShipAi;
struct Observer;
struct Object_13;

struct ShipAiObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipAiObserverMember) == 0x4);
struct ShipAiSubAttack {
    s32 intervalC8;
    u8 unknown_4[0x4];
    ShipAiObserverMember seeded;
};
static_assert(sizeof(ShipAiSubAttack) == 0xC);
struct ShipAiBrain {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipAiBrain) == 0x4);
struct ShipAiListOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    u32 field_8;
};
static_assert(sizeof(ShipAiListOwner) == 0xC);
struct ShipAiPlanner {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    u8 unknown_14[0x14AC];
    s32 field_14C0;
    u8 unknown_14C4[0x8];
    s32 field_14CC;
    u8 unknown_14D0[0x10];
    s32 field_14E0;
    u8 unknown_14E4[0x10];
    s32 field_14F4;
    u8 unknown_14F8[0xC];
    s32 field_1504;
    Ref<Object_6> field_1508;
};
static_assert(sizeof(ShipAiPlanner) == 0x150C);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    float field_20;
    u8 unknown_24[0x28];
    u32 field_4C;
};
static_assert(sizeof(Object_9) == 0x50);
struct CriticalSection {
    s32 field_0;
    u8 unknown_4[0x24];
    Object_9 field_28;
};
static_assert(sizeof(CriticalSection) == 0x78);
struct ObserverMember9348 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember9348) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ShipAi {
    s32 turnBudget08;
    CriticalSection field_4;
    float field_7C;
    float field_80;
    float field_84;
    s32 field_88;
    s32 valueA18;
    u8 unknown_90[0x78];
    float lookAheadFloor318;
    u8 unknown_10C[0x14];
    float field_120;
    u8 unknown_124[0x9A0];
    s32 field_AC4;
    u8 unknown_AC8[0x8];
    s32 field_AD0;
    s32 field_AD4;
    s32 field_AD8;
    u8 unknown_ADC[0x4];
    s32 field_AE0;
    s32 field_AE4;
    s32 field_AE8;
    u8 unknown_AEC[0xC];
    ObserverMember9348 field_AF8;
    u8 unknown_AFC[0x6D8];
    u8 field_11D4;
    u8 field_11D5;
    u8 field_11D6;
    u8 unknown_11D7[0x1];
    float field_11D8;
    u8 unknown_11DC[0xC];
    s32 field_11E8;
    u8 unknown_11EC[0x4];
    float field_11F0;
    u8 unknown_11F4[0x8];
    float field_11FC;
    s32 field_1200;
    u8 unknown_1204[0x4];
    u8 field_1208;
    u8 field_1209;
    u8 unknown_120A[0x6];
    float field_1210;
    float field_1214;
    float field_1218;
    float field_121C;
    float field_1220;
    float field_1224;
    u8 unknown_1228[0x278];
    Object_11 field_14A0;
};
static_assert(sizeof(ShipAi) == 0x14AC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_13) == 0x44);
#pragma pack(pop)
}
