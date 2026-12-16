// foliage.h - bushes and trees on the ground. Both stand in cells, a tree of four; a cell that is in the picture becomes one section of a mesh.
#pragma once
#include "camera.h"
#include "mesh.h"
#include "terrain.h"

namespace game {
struct BushCell {
    Vec3 middle, half;
    u32 colour;                                                           // only for looking at the cells
    Ref<BushCell> quarters[4];
    s32 firstIndex, lastIndex;
    s32 quarterCount;
};
static_assert(sizeof(BushCell) == 0x38);
struct BushGroup {                                                        // all bushes of one kind on one ground
    Ref<HeightField> ground;
    String picture, normals;
    s32 bushes;
    Ref<BushCell> cells;
    Ref<void> scene;
    Ref<SceneNode> node;
    float brightness;
    Counted<CountedObject> vertices, unused2C;
    u32 unused30;
    s32 drawn;
    Counted<CountedObject> nearMaterial, farMaterial;
    u8 isShown;
    u8 a[3];
    Array<Ref<SceneNode>> models;                                         // made for this picture
    Counted<CountedObject> layout;
    Lock lock;
};
static_assert(offsetof(BushGroup, cells) == 0x18 && offsetof(BushGroup, nearMaterial) == 0x38 && offsetof(BushGroup, models) == 0x44 && offsetof(BushGroup, lock) == 0x54 && sizeof(BushGroup) == 0x70);

struct Area { float lowX, lowZ, highX, highZ; };
struct TreeCell {
    Area area;
    u32 unused10;
    Ref<void> list;
    u32 listEnd[2], unused20;
    s32 quarterCount;
    u32 unused28;
    Ref<TreeCell> quarters[4];
    u32 unused3C;
    float low, high;
    s32 firstTree, lastTree;
    u32 unused50;
    Ref<CountedObject> places;                                            // only while a picture is made
};
static_assert(offsetof(TreeCell, quarterCount) == 0x24 && offsetof(TreeCell, low) == 0x40 && offsetof(TreeCell, firstTree) == 0x48 && sizeof(TreeCell) == 0x58);
struct TreeKind { u8 a[0xC]; s32 vertices, triangles; };
struct TreeGroup {
    Ref<HeightField> ground;
    Ref<TreeKind> kind;
    u8 a[8];
    Ref<TreeCell> cells;
    u8 b[8];
    Ref<CountedObject> places, shape, layout;
    Ref<Mesh> mesh;
    u8 c[4];
    s32 drawn;
    Ref<CountedObject> material;
    u8 isShown;
};
static_assert(offsetof(TreeGroup, places) == 0x1C && offsetof(TreeGroup, mesh) == 0x28 && offsetof(TreeGroup, isShown) == 0x38);

struct Foliage {
    u8 a[4];
    u8 picturesChanged, showsCells, isShown, b;
    float sight, nearSight;                                               // metres
    u8 bushShadows;
    u8 c[0x43];
    Vector<Ref<BushGroup>> bushes;
    Vector<Ref<TreeGroup>> trees;
    u8 d[4];
    float brightness;
    String pictureName, normalsName, pictureAtlas, normalsAtlas;
    Ref<void> picture, normals;
    Ref<CountedObject> effect;
};
static_assert(offsetof(Foliage, bushes) == 0x54 && offsetof(Foliage, trees) == 0x64 && offsetof(Foliage, brightness) == 0x78 && offsetof(Foliage, effect) == 0xA4);
inline Foliage& foliage() { return *x32::gp<Foliage>(x32::m32(::game::exe::var::hotScene::detailOptions)); }
}  // namespace game
