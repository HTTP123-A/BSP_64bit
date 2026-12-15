// xscript9426d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9426d0e {
#pragma pack(push, 1)
struct LuaSpawn;
struct Object_2;
struct Vector3f;
struct Object_3;
struct World;
struct Object_6;
struct Matrix;
struct Object_7;
struct EntityPose;
struct SpawnRequest;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct SpawnMember;
struct LuaTable;
struct SceneProperty;
struct ScenePropertyBag;
struct VehicleClass;

struct LuaSpawn {
    float field_0;
    float field_4;
    float field_8;
    Ref<LuaSpawn> luaSpawn_C;
    float field_10;
};
static_assert(sizeof(LuaSpawn) == 0x14);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_3 {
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
    Vector3f field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0x4];
    Ref<LuaSpawn> luaSpawn_40;
    float field_44;
    float field_48;
    float field_4C;
    u32 field_50;
    u8 unknown_54[0xFC];
    u32 field_150;
};
static_assert(sizeof(Object_3) == 0x154);
struct World {
    u8 unknown_0[0x58];
    Ref<Object_6> commandUnits;
    u8 unknown_5C[0x1970];
    Ref<World> world_19CC;
    u8 unknown_19D0[0x574C];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(World) == 0x7134);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_7 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x14];
    s32 field_54;
    u8 unknown_58[0x1C];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_7) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct SpawnRequest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnRequest) == 0x4);
struct Object_12 {
    u8 field_0;
    float field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x3];
    u8 items_3[5];
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    s32 items_0[6];
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 items_0[28];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_14 field_34;
    float field_4C;
    Ref<SpawnRequest> spawnRequest_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    u32 field_70;
    u8 unknown_74[0x8];
    u32 field_7C;
};
static_assert(sizeof(Object_15) == 0x80);
struct SpawnMember {
    s32 field_0;
    String field_4;
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SpawnMember) == 0x10);
struct LuaTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTable) == 0x4);
struct SceneProperty {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
