// xscene9287b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene9287b0e {
#pragma pack(push, 1)
struct GameEntity;
struct EntityIdTable;
struct BSP;
struct Object_6;
struct Landscape;
struct Object_7;
struct LuaObjectVector;
struct LuaReader;
struct Object_10;
struct UnitList;
struct Object_11;
struct TickableGameEntity;
struct Vector3f;
struct Object_15;
struct Dyn;
struct SpatialIndex;
struct Object_18;
struct Object_19;
struct Object_20;
struct Node;
struct CharacterString;
struct Logic_error_std;
struct Simple3dScene;
struct Lighting;
struct Scene;
struct Object_27;
struct RefCounted;
struct Camera;
struct Viewport;
struct Object_31;
struct SystemFogOwner;
struct SceneResource;
struct Object_34;
struct DYN;

struct GameEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u16 field_174;
    u8 unknown_176[0x2];
    String field_178;
};
static_assert(sizeof(GameEntity) == 0x180);
struct EntityIdTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityIdTable) == 0x4);
struct BSP {
    u8 unknown_0[0x2C];
    s32 field_2C;
    Ref<Object_11> field_30;
    u8 unknown_34[0x190];
    u32 field_1C4;
    u8 unknown_1C8[0x10];
    s32 field_1D8;
    u8 unknown_1DC[0xE0];
    s32 field_2BC;
    u8 unknown_2C0[0x7C];
    Ref<Object_20> field_33C;
    u8 unknown_340[0xC];
    Ref<Node> node_34C;
    u8 unknown_350[0x4];
    s32 field_354;
    u8 unknown_358[0x2C];
    u8 field_384;
    u8 unknown_385[0x3];
};
static_assert(sizeof(BSP) == 0x388);
struct Object_6 {
    Ref<s32> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Landscape {
    u8 unknown_0[0xC0];
    Ref<Object_10> spatialMatrix384;
    u8 unknown_C4[0xC4];
    Object_6 field_188;
    u8 unknown_190[0x4C];
    u8 field_1DC;
    u8 unknown_1DD[0x3];
    float field_1E0;
};
static_assert(sizeof(Landscape) == 0x1E4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    u32 table;
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaReader) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_11 {
    u8 unknown_0[0x438];
    UnitList field_438;
    Ref<Object_18> field_43C;
};
static_assert(sizeof(Object_11) == 0x440);
struct TickableGameEntity {
    u8 unknown_0[0x1E0];
    Ref<Object_34> field_1E0;
    s32 field_1E4;
    u8 unknown_1E8[0xC];
    u32 field_1F4;
};
static_assert(sizeof(TickableGameEntity) == 0x1F8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_15 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_15) == 0x3C);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    Ref<BSP> bsp_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x18];
    Ref<DYN> dyn_18;
    u8 unknown_1C[0x5E0];
    s32 field_5FC;
};
static_assert(sizeof(Object_19) == 0x600);
struct Object_20 {
    u8 unknown_0[0x33C];
    s32 field_33C;
};
static_assert(sizeof(Object_20) == 0x340);
struct Node {
    u8 unknown_0[0x1E0];
    Vector3f field_1E0;
};
static_assert(sizeof(Node) == 0x1EC);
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
struct Simple3dScene {
    s32 field_0;
    Ref<Scene> scene_4;
    Ref<Node> node_8;
    Ref<Lighting> lighting_C;
    Ref<Node> node_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    s32 field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Simple3dScene) == 0x30);
struct Lighting {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Lighting) == 0x8);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_27) == 0x40);
struct RefCounted {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefCounted) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Viewport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Viewport) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct SystemFogOwner {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(SystemFogOwner) == 0x8);
struct SceneResource {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0x6];
};
static_assert(sizeof(SceneResource) == 0x8);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
#pragma pack(pop)
}
