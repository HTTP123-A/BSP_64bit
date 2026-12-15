// xeffects42b570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects42b570e {
#pragma pack(push, 1)
struct ContactPointList;
struct PointEffect;
struct Object_3;
struct Vector3f;
struct LensFlare;
struct MovieAction;
struct Object_7;
struct WreckEffectItem;
struct CloudEntity;
struct Object_10;
struct CloudManager;
struct CloudClass;
struct ClassEntity37;
struct Atmosphere;
struct RenderService;

struct ContactPointList {
    u8 pointNormal[8];
    u8 unknown_8[0x4];
    u8 items_C[24];
    u8 unknown_24[0x9C];
    u32 field_C0;
};
static_assert(sizeof(ContactPointList) == 0xC4);
struct PointEffect {
    Ref<Object_3> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct LensFlare {
    u8 value04;
    u8 unknown_1[0x3];
    float value08;
};
static_assert(sizeof(LensFlare) == 0x8);
struct MovieAction {
    s32 vtable;
    u8 unknown_4[0xC];
    s32 type;
    u8 unknown_14[0x1C];
    s32 field_30;
    u8 unknown_34[0x10];
    Ref<WreckEffectItem> wreckEffectItem_44;
};
static_assert(sizeof(MovieAction) == 0x48);
struct Object_7 {
    u8 unknown_0[0x96A];
    u8 field_96A;
    u8 unknown_96B[0x1];
};
static_assert(sizeof(Object_7) == 0x96C);
struct WreckEffectItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WreckEffectItem) == 0x4);
struct CloudEntity {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xDC];
    s32 field_1A4;
};
static_assert(sizeof(CloudEntity) == 0x1A8);
struct Object_10 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
};
static_assert(sizeof(Object_10) == 0x19EC);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct CloudClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudClass) == 0x4);
struct ClassEntity37 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xC0];
    Ref<CloudClass> cloudClass_188;
    u8 unknown_18C[0x18];
    s32 field_1A4;
    u8 field_1A8;
    u8 unknown_1A9[0x3];
};
static_assert(sizeof(ClassEntity37) == 0x1AC);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
