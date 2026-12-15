// xscript871d00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript871d00e {
#pragma pack(push, 1)
struct ParticleComponentResourcePointers;
struct EffectParticle;
struct LuaObject;
struct ParticleResource;
struct SizedStoragePool;
struct Object_7;
struct DamageableClass;
struct Object_9;
struct Object_10;
struct Object_11;
struct Bad_alloc_std;
struct Object_13;

struct ParticleComponentResourcePointers {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ParticleComponentResourcePointers) == 0xC);
struct EffectParticle {
    u8 unknown_0[0x28];
    ParticleComponentResourcePointers field_28;
};
static_assert(sizeof(EffectParticle) == 0x34);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct ParticleResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticleResource) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<DamageableClass> damageableClass_4;
    Ref<DamageableClass> damageableClass_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct DamageableClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DamageableClass) == 0x4);
struct Object_9 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_11> field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    float field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_11> field_C;
    Ref<DamageableClass> damageableClass_10;
    Ref<Object_7> field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<DamageableClass> damageableClass_4;
};
static_assert(sizeof(Object_13) == 0x8);
#pragma pack(pop)
}
