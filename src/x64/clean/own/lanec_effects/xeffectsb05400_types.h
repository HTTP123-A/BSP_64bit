// xeffectsb05400_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb05400 {
#pragma pack(push, 1)
struct Particle;
struct ParticleTypeDefinition;
struct Object_3;
struct Object_4;
struct ParticleCurve;
struct Vector3f;
struct Vector4f;
struct Object_8;
struct Object_9;
struct Object_10;
struct CharacterString;
struct Logic_error_std;
struct RendererRecord;

struct Particle {
    u8 items_0[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(Particle) == 0x4);
struct ParticleTypeDefinition {
    u8 unknown_0[0x88];
    Ref<ParticleCurve> size;
};
static_assert(sizeof(ParticleTypeDefinition) == 0x8C);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4C];
    float field_58;
};
static_assert(sizeof(Object_4) == 0x5C);
struct ParticleCurve {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x2];
    u16 field_A;
};
static_assert(sizeof(ParticleCurve) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    Ref<Object_9> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct RendererRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererRecord) == 0x4);
#pragma pack(pop)
}
