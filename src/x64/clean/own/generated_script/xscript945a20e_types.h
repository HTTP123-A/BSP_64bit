// xscript945a20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript945a20e {
#pragma pack(push, 1)
struct SpawnManager;
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_6;
struct Object_8;
struct Object_7;
struct SpawnMember;
struct ScenePropertyBag;
struct SpawnRequest;
struct SpawnRefFrame;
struct Matrix;
struct Object_11;
struct LuaReference;
struct Object_16;

struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(SpawnManager) == 0xC);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    float words;
    float kind;
    float index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Ref<Object_6>> field_4;
    Ref<Object_7> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    u8 unknown_0[0xB8];
    Object_8 field_B8;
};
static_assert(sizeof(Object_7) == 0xC0);
struct SpawnMember {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(SpawnMember) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SpawnRequest {
    float site;
};
static_assert(sizeof(SpawnRequest) == 0x4);
struct SpawnRefFrame {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnRefFrame) == 0x4);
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
    LuaObject field_40;
    LuaObject field_54;
    SpawnRefFrame field_68;
    u8 unknown_6C[0x54];
    SpawnRefFrame field_C0;
    u8 unknown_C4[0x54];
    SpawnRefFrame field_118;
    u8 unknown_11C[0x54];
    SpawnRefFrame field_170;
    u8 unknown_174[0x54];
    LuaStateOwner field_1C8;
};
static_assert(sizeof(Matrix) == 0x1CC);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<char> sizedStoragePool_8;
    s32 field_C;
    float field_10;
    String field_14;
    Ref<SpawnManager> spawnManager_1C;
    float field_20;
    LuaObject field_24;
    String field_38;
    float field_40;
    s32 field_44;
    float field_48;
    float field_4C;
    String field_50;
    LuaObject field_58;
    LuaObject field_6C;
    SpawnRequest field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    LuaObject field_9C;
    LuaObject field_B0;
    LuaObject field_C4;
    Matrix field_D8;
};
static_assert(sizeof(Object_11) == 0x2A4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_16 {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_16) == 0x10);
#pragma pack(pop)
}
