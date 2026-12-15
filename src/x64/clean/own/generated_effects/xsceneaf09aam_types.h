// xsceneaf09aam_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneaf09aam {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct MaterialEffect;
struct Object_5;
struct ShaderDescriptor;
struct SizedStoragePool;
struct MaterialPass;
struct Object_9;
struct Object_10;
struct VFS;

struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_3 {
    Ref<Object_10> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MaterialEffect {
    u8 items_0[200];
    Object_2 field_C8;
    u8 unknown_C9[0x7];
    Ref<MaterialPass> materialPass_D0;
    u8 unknown_D4[0x2C];
    Object_3 field_100;
    u8 unknown_108[0x30];
    Ref<MaterialPass> materialPass_138;
};
static_assert(sizeof(MaterialEffect) == 0x13C);
struct Object_5 {
    u8 unknown_0[0xE];
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_5) == 0x10);
struct ShaderDescriptor {
    u8 table[256];
    String field_100;
    s32 field_108;
    Ref<ShaderDescriptor> shaderDescriptor_10C;
};
static_assert(sizeof(ShaderDescriptor) == 0x110);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MaterialPass {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(MaterialPass) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
