// xships9741e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9741e0e {
#pragma pack(push, 1)
struct ReconWarning;
struct EntityPose;
struct Object_4;
struct Object_5;
struct Recon;
struct Object_7;
struct SizedStoragePool;
struct WarningManager;
struct Unit;
struct Object_11;

struct ReconWarning {
    s32 field_0;
    String field_4;
    u8 unknown_C[0x60];
    s32 field_6C;
    u8 unknown_70[0x14];
    s32 field_84;
    s32 field_88;
    float field_8C;
    float field_90;
    float field_94;
    u8 field_98;
    u8 unknown_99[0x3];
};
static_assert(sizeof(ReconWarning) == 0x9C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_4 {
    u8 unknown_0[0x18CC];
    Ref<Object_5> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_4) == 0x18F0);
struct Object_5 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_5) == 0x2C);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_7 {
    u8 unknown_0[0x9D4];
    Ref<Object_7> field_9D4;
};
static_assert(sizeof(Object_7) == 0x9D8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_11> field_24;
    u8 unknown_28[0xA8];
    u8 field_D0;
    u8 unknown_D1[0x3];
    u32 field_D4;
};
static_assert(sizeof(WarningManager) == 0xD8);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Unit) == 0x64);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
#pragma pack(pop)
}
