#pragma once
#include <cstddef>
#include <cstdint>
namespace rr_clean {
using GamePtr = std::uint32_t;
struct WaveJob {
    GamePtr vtable;
    std::uint8_t unk_04[0x24];
    GamePtr owner;
};
struct Matrix4 { float values[16]; };
struct WaveOwner {
    std::uint8_t unk_00[0xcc];
    Matrix4 source;
    std::uint8_t initialized;
    std::uint8_t unk_10d[3];
    Matrix4 destination;
};
struct Spectrum {
    GamePtr vtable;
    std::uint32_t unk_04;
    GamePtr slot;
};
struct TypeTable { std::uint32_t ids[4]; };
static_assert(sizeof(GamePtr)==4 && sizeof(WaveJob)==0x2c && offsetof(WaveJob,owner)==0x28);
static_assert(sizeof(Matrix4)==0x40 && sizeof(WaveOwner)==0x150 && offsetof(WaveOwner,source)==0xcc &&
              offsetof(WaveOwner,initialized)==0x10c && offsetof(WaveOwner,destination)==0x110);
static_assert(sizeof(Spectrum)==12 && offsetof(Spectrum,slot)==8 && sizeof(TypeTable)==16);
struct SceneNode {
    GamePtr vtable;
    std::uint8_t unk_04[0x30];
    GamePtr first_child;
    std::uint32_t unk_38;
    GamePtr next;
    std::uint8_t unk_40[8];
    std::uint32_t mask;
    std::uint8_t unk_4c[0x60];
    float scale;
};
struct Group {
    SceneNode node;
    std::uint8_t unk_b0[0x88];
    std::uint8_t flags;
    std::uint8_t unk_139[0x4b];
    float threshold;
};
struct RenderContext { std::uint32_t unk_00[2]; GamePtr camera, view; };
struct Sphere { float x,y,z,radius; };
static_assert(sizeof(SceneNode)==0xb0 && offsetof(SceneNode,first_child)==0x34 &&
              offsetof(SceneNode,next)==0x3c && offsetof(SceneNode,mask)==0x48 && offsetof(SceneNode,scale)==0xac);
static_assert(sizeof(Group)==0x188 && offsetof(Group,flags)==0x138 && offsetof(Group,threshold)==0x184);
static_assert(sizeof(RenderContext)==16 && offsetof(RenderContext,camera)==8 && offsetof(RenderContext,view)==12);
static_assert(sizeof(Sphere)==16 && offsetof(Sphere,z)==8 && offsetof(Sphere,radius)==12);
struct WaterWorld { std::uint8_t unk_00[0xa8]; GamePtr field; };
struct WaveField {
    std::uint8_t unk_00[0x24]; float amplitude;
    std::uint8_t unk_28[0x8c]; float frequency; std::uint32_t unk_b8; GamePtr spectrum;
    std::uint8_t unk_c0[0x39]; std::uint8_t disabled;
    std::uint8_t unk_fa[0x526]; GamePtr regions; std::uint32_t count;
};
struct Region {
    std::uint32_t unk_00; GamePtr pixels; std::uint32_t unk_08[2];
    float x0,z0,x1,z1,scale_x,scale_z,width,height;
};
struct HeightGrid { std::uint8_t unk_00[0x20]; GamePtr begin,end; };
struct HeightCell { float height; std::uint32_t unk_04; };
static_assert(sizeof(WaterWorld)==0xac && offsetof(WaterWorld,field)==0xa8);
static_assert(sizeof(WaveField)==0x628 && offsetof(WaveField,amplitude)==0x24 &&
              offsetof(WaveField,frequency)==0xb4 && offsetof(WaveField,spectrum)==0xbc &&
              offsetof(WaveField,disabled)==0xf9 && offsetof(WaveField,regions)==0x620 && offsetof(WaveField,count)==0x624);
static_assert(sizeof(Region)==0x30 && offsetof(Region,pixels)==4 && offsetof(Region,x0)==0x10 && offsetof(Region,width)==0x28);
static_assert(sizeof(HeightGrid)==0x28 && offsetof(HeightGrid,begin)==0x20 && sizeof(HeightCell)==8);
struct Vec3 { float x,y,z; };
struct TerrainRay {
    Vec3 origin; std::uint8_t unk_0c[12]; Vec3 direction;
    Vec3 hit; float limit; std::uint32_t reflection;
};
struct TerrainNode { float low,high; std::int32_t children,tile_x,tile_z; };
struct TerrainTree {
    std::uint32_t unk_00; Vec3 minimum,maximum;
    std::uint8_t unk_1c[0x20]; GamePtr nodes;
    std::uint8_t unk_40[8]; GamePtr landscape;
};
struct TileTable {
    std::uint8_t unk_00[0x38]; std::int32_t width,height; GamePtr tiles;
};
static_assert(sizeof(Vec3)==12 && sizeof(TerrainRay)==0x38 && offsetof(TerrainRay,direction)==0x18 &&
              offsetof(TerrainRay,hit)==0x24 && offsetof(TerrainRay,limit)==0x30);
static_assert(sizeof(TerrainNode)==20 && offsetof(TerrainNode,children)==8);
static_assert(sizeof(TerrainTree)==0x4c && offsetof(TerrainTree,nodes)==0x3c && offsetof(TerrainTree,landscape)==0x48);
static_assert(sizeof(TileTable)==0x44 && offsetof(TileTable,width)==0x38 && offsetof(TileTable,tiles)==0x40);
struct OceanVertex { Vec3 position,normal; };
static_assert(sizeof(OceanVertex)==24 && offsetof(OceanVertex,normal)==12);
}

