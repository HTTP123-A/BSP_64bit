#pragma once
#include "../auto/auto_support.h"

namespace game::h551440 {
#pragma pack(push, 1)
struct IdleCamera;
struct Object_2;
struct IdleCameraShot;
struct ScenePropertyBag;
struct IdleCameraShotVector;
struct Object_5;
struct SceneProperty;
struct Object_8;
struct Object_9;
struct Object_11;
struct Object_12;

struct IdleCamera {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(IdleCamera) == 0x10);
struct Object_2 {
    Ref<ScenePropertyBag> scenePropertyBag_0;
    Ref<ScenePropertyBag> field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
    Ref<ScenePropertyBag> scenePropertyBag_C;
    Ref<ScenePropertyBag> scenePropertyBag_10;
    Ref<ScenePropertyBag> scenePropertyBag_14;
    Ref<ScenePropertyBag> scenePropertyBag_18;
    Ref<ScenePropertyBag> scenePropertyBag_1C;
    u8 unknown_20[0x4];
    s32 field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct IdleCameraShot {
    u8 unknown_0[0x8];
    s32 eyeName;
    s32 field_C;
    s32 targetName;
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    u32 field_38;
};
static_assert(sizeof(IdleCameraShot) == 0x3C);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct IdleCameraShotVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(IdleCameraShotVector) == 0x4);
struct Object_5 {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0xE19314];
    IdleCameraShotVector field_E19328;
    s32 field_E1932C;
    s32 field_E19330;
    u8 unknown_E19334[0x74];
    IdleCameraShotVector field_E193A8;
    s32 field_E193AC;
    s32 field_E193B0;
};
static_assert(sizeof(Object_5) == 0xE193B4);
struct SceneProperty {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_8 {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0xE1931C];
    s32 field_E19330;
    u8 unknown_E19334[0x74];
    IdleCameraShotVector field_E193A8;
    u8 unknown_E193AC[0x4];
    s32 field_E193B0;
};
static_assert(sizeof(Object_8) == 0xE193B4);
struct Object_9 {
    u8 unknown_0[0x8];
    String field_8;
    String field_10;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
    Ref<char> sizedStoragePool_C;
    s32 field_10;
    Ref<char> sizedStoragePool_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
#pragma pack(pop)
}
