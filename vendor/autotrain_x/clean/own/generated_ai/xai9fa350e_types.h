// xai9fa350e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9fa350e {
#pragma pack(push, 1)
struct Vector3f;
struct BotApproachTargetRef;
struct Vector2f;
struct BotTaskGun;
struct CriticalSection;
struct BotPathLegLock;
struct BotPathLegManager;
struct Bot;
struct Object_9;
struct ArchiveWriterRef;
struct Object_11;
struct Observer;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct BotApproachTargetRef {
    u8 unknown_0[0x14];
    Ref<Object_11> field_14;
    Ref<Observer> observer_18;
    float field_1C;
    float field_20;
    float field_24;
    Vector3f field_28;
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x1];
    u8 field_41;
    u8 unknown_42[0x2];
    s32 field_44;
    u32 field_48;
    u8 unknown_4C[0x8];
    u32 field_54;
    u8 unknown_58[0x8];
    float field_60;
};
static_assert(sizeof(BotApproachTargetRef) == 0x64);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector2f) == 0x10);
struct BotTaskGun {
    float owner00;
    float field_4;
    float field_8;
    Vector2f field_C;
    float field_1C;
    float field_20;
    u8 unknown_24[0x18];
    float f3c;
};
static_assert(sizeof(BotTaskGun) == 0x40);
struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct BotPathLegLock {
    s32 vtable00;
    CriticalSection field_4;
};
static_assert(sizeof(BotPathLegLock) == 0x8);
struct BotPathLegManager {
    s32 vtable00;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(BotPathLegManager) == 0x10);
struct Bot {
    u8 unknown_0[0x68];
    Vector3f field_68;
};
static_assert(sizeof(Bot) == 0x74);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct ArchiveWriterRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_9> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct Object_11 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_11) == 0x60);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
#pragma pack(pop)
}
