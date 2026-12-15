// xeffectsbbd770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbbd770e {
#pragma pack(push, 1)
struct CloudClassVector;
struct CloudInstanceVector;
struct CloudManager;
struct Node;
struct Object_5;
struct Atmosphere;
struct Group;
struct FogReceiver;
struct Object_10;
struct Object_11;
struct CloudInstance;
struct Object_13;

struct CloudClassVector {
    Ref<Ref<Object_5>> field_0;
};
static_assert(sizeof(CloudClassVector) == 0x4);
struct CloudInstanceVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(CloudInstanceVector) == 0x8);
struct CloudManager {
    s32 refcount04;
    s32 owner08;
    Ref<Atmosphere> atmosphere_8;
    CloudClassVector field_C;
    s32 field_10;
    s32 field_14;
    CloudInstanceVector field_18;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    Ref<Node> node_30;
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
    u8 unknown_5C[0x4];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    u8 unknown_90[0x4];
    s32 field_94;
    u8 field_98;
    u8 field_99;
    u8 unknown_9A[0x2];
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
};
static_assert(sizeof(CloudManager) == 0xA8);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Atmosphere {
    u8 unknown_0[0x20];
    float windDirection2c;
    u8 unknown_24[0x8];
    u32 windSpeed38;
    u8 unknown_30[0xC];
    Ref<CloudManager> cloudManager_3C;
};
static_assert(sizeof(Atmosphere) == 0x40);
struct Group {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Group) == 0x4);
struct FogReceiver {
    u8 unknown_0[0x10];
    Ref<Object_10> field_10;
};
static_assert(sizeof(FogReceiver) == 0x14);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct CloudInstance {
    s32 cloudClass184;
    u8 unknown_4[0x1C4];
    float field_1C8;
};
static_assert(sizeof(CloudInstance) == 0x1CC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
