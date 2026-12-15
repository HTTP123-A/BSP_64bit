#pragma once
#include "../auto/auto_support.h"

namespace game::h89bef0 {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaStateOwner;
struct LuaObject;
struct Object_5;
struct ObjectHandle;
struct Matrix;
struct MissionEntity;
struct Entity;
struct EntityPose;
struct Object_11;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaObject {
    u8 unknown_0[0x50];
    u32 field_50;
    u8 unknown_54[0x3C];
    LuaStateOwner field_90;
};
static_assert(sizeof(LuaObject) == 0x94);
struct Object_5 {
    u8 unknown_0[0x48];
    Ref<MissionEntity> missionEntity_48;
};
static_assert(sizeof(Object_5) == 0x4C);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct MissionEntity {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x4];
    Ref<MissionEntity> missionEntity_44;
    u8 unknown_48[0x2C];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x3C];
    u8 field_10C;
    u8 unknown_10D[0x27F];
    s32 field_38C;
};
static_assert(sizeof(MissionEntity) == 0x390);
struct Entity {
    s32 vtable;
    u8 unknown_4[0x30C];
    Ref<Object_11> field_310;
};
static_assert(sizeof(Entity) == 0x314);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_11 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
#pragma pack(pop)
}
