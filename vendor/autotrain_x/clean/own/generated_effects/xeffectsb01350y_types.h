// xeffectsb01350y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsb01350y {
#pragma pack(push, 1)
struct ParticleTypeRecords;
struct ParticleType;
struct ParticleTexture;
struct ParticleUvRecord;
struct Object_6;
struct Object_7;
struct Object_8;
struct Stream;
struct MemoryStream;
struct Renderer;
struct D3D9Texture;
struct Object_13;
struct ReferenceSlot;
struct CubeTexture;
struct VolumeTexture;
struct TextureAtlas;
struct Object_18;

struct ParticleTypeRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticleTypeRecords) == 0x4);
struct ParticleType {
    u8 unknown_0[0x50];
    s32 field_50;
    s32 field_54;
    u8 unknown_58[0x10];
    ParticleTypeRecords field_68;
    s32 field_6C;
};
static_assert(sizeof(ParticleType) == 0x70);
struct ParticleTexture {
    u8 field_0;
    u8 unknown_1[0x3];
    Ref<ParticleTexture> particleTexture_4;
};
static_assert(sizeof(ParticleTexture) == 0x8);
struct ParticleUvRecord {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u32 field_10;
};
static_assert(sizeof(ParticleUvRecord) == 0x14);
struct Object_6 {
    u8 unknown_0[0x14];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    Ref<Object_13> field_8;
    Ref<MemoryStream> field_C;
    Ref<D3D9Texture> d3D9Texture_10;
    s32 field_14;
    s32 field_18;
    String field_1C;
    u8 field_24;
    u8 unknown_25[0x3];
    Ref<Renderer> renderer_28;
    String field_2C;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(Object_8) == 0x4C);
struct Stream {
    u8 unknown_0[0x4];
    s32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct MemoryStream {
    u8 unknown_0[0x4];
    s32 retainedMemory;
};
static_assert(sizeof(MemoryStream) == 0x8);
struct Renderer {
    u8 unknown_0[0x1A10];
    Ref<D3D9Texture> d3D9Texture_1A10;
    u8 unknown_1A14[0x370];
    u32 field_1D84;
};
static_assert(sizeof(Renderer) == 0x1D88);
struct D3D9Texture {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Texture) == 0x4);
struct Object_13 {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0x14];
    s32 field_3C;
};
static_assert(sizeof(Object_13) == 0x40);
struct ReferenceSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferenceSlot) == 0x4);
struct CubeTexture {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CubeTexture) == 0x4);
struct VolumeTexture {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VolumeTexture) == 0x4);
struct TextureAtlas {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextureAtlas) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
