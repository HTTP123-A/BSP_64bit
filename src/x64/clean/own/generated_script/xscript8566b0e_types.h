// xscript8566b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8566b0e {
#pragma pack(push, 1)
struct TorpedoClass;
struct LuaObject;
struct EffectHandle;
struct Object_4;
struct EffectTracer;
struct ParticleTexture;
struct SizedStoragePool;
struct TextureAtlas;
struct WaterMineClass;
struct Object_12;
struct FlagGridCC;
struct EffectComponent;
struct EffectShake;
struct Object_15;

struct TorpedoClass {
    u8 unknown_0[0xD8];
    Ref<Object_4> field_D8;
    float axisY;
    float field_E0;
    float field_E4;
    float field_E8;
    u8 unknown_EC[0x4];
    float field_F0;
    float field_F4;
};
static_assert(sizeof(TorpedoClass) == 0xF8);
struct LuaObject {
    u32 table;
    u32 kind;
};
static_assert(sizeof(LuaObject) == 0x8);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct EffectTracer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectTracer) == 0x4);
struct ParticleTexture {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticleTexture) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct WaterMineClass {
    u8 unknown_0[0xD8];
    float field_D8;
    float field_DC;
    Ref<Object_4> field_E0;
    float field_E4;
    float field_E8;
};
static_assert(sizeof(WaterMineClass) == 0xEC);
struct Object_12 {
    u8 field_0;
    u8 unknown_1[0x60];
    u32 field_61;
    u8 unknown_65[0x3];
};
static_assert(sizeof(Object_12) == 0x68);
struct FlagGridCC {
    u8 unknown_0[0xCC];
    u8 items_CC[1];
    u8 unknown_CD[0x3];
};
static_assert(sizeof(FlagGridCC) == 0xD0);
struct EffectComponent {
    u8 unknown_0[0x10];
    u8 atStart;
    u8 unknown_11[0x3];
    Ref<LuaObject> startStep;
    float range;
};
static_assert(sizeof(EffectComponent) == 0x1C);
struct EffectShake {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
    float field_24;
    float field_28;
};
static_assert(sizeof(EffectShake) == 0x2C);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
