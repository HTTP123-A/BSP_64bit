// xeffects53f250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects53f250e {
#pragma pack(push, 1)
struct Object_1;
struct FreeCameraEffectRecord;
struct Object_4;
struct HudFreeCameraScreen;
struct GeneratedModel;
struct Object_6;
struct MeshObject;
struct Object_8;
struct Object_9;
struct Object_10;
struct CallbackOwner;
struct TargetObserver;
struct HudPlaneEffectsScreen;
struct Object_14;
struct Object_15;
struct Object_16;
struct PointEffect;
struct Object_18;
struct Object_19;
struct AxisFilter;
struct ResponseCurve;
struct Object_22;
struct EffectHandle;
struct Object_25;
struct Object_26;
struct Observer;
struct Object_28;
struct BitFlagSet;
struct HudUnitView;
struct HudBinoculars;
struct Transform;
struct Object_33;
struct Effect;
struct Game;
struct RenderService;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_4;
    Ref<FreeCameraEffectRecord> freeCameraEffectRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct FreeCameraEffectRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FreeCameraEffectRecord) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct HudFreeCameraScreen {
    u8 unknown_0[0x4];
    Object_1 field_4;
    Object_4 field_14;
    s32 field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x2C);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_8 {
    u8 unknown_0[0x20];
    Ref<Object_9> field_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct Object_9 {
    u8 unknown_0[0x7C];
    Ref<Effect> effect_7C;
};
static_assert(sizeof(Object_9) == 0x80);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct TargetObserver {
    s32 vtable;
    s32 observerLinks;
    s32 field_8;
    s32 field_C;
    u8 active;
    u8 unknown_11[0x3];
    Ref<Observer> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct HudPlaneEffectsScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x47];
    Ref<Object_19> field_60;
    Ref<PointEffect> pointEffect_64;
    Ref<Object_19> field_68;
    Ref<PointEffect> pointEffect_6C;
    Ref<PointEffect> pointEffect_70;
    Ref<Object_19> field_74;
    Ref<Object_18> field_78;
    u8 unknown_7C[0xC];
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    Ref<Object_25> field_94;
    Ref<Object_26> field_98;
    u8 unknown_9C[0x1C];
    Ref<Object_16> field_B8;
    u8 unknown_BC[0x1];
    u8 field_BD;
    u8 unknown_BE[0x6];
    s32 field_C4;
    s32 field_C8;
    float field_CC;
    TargetObserver field_D0;
    Ref<Object_14> field_E8;
    Ref<Object_15> field_EC;
    u8 unknown_F0[0xC];
    s32 field_FC;
    u8 unknown_100[0x4];
    u8 field_104;
    u8 unknown_105[0x3];
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(HudPlaneEffectsScreen) == 0x110);
struct Object_14 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct PointEffect {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct AxisFilter {
    u8 field_0;
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(AxisFilter) == 0x14);
struct ResponseCurve {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(ResponseCurve) == 0xC);
struct Object_22 {
    u8 unknown_0[0x688];
    float field_688;
    float field_68C;
    float field_690;
    float field_694;
    float field_698;
    float field_69C;
};
static_assert(sizeof(Object_22) == 0x6A0);
struct EffectHandle {
    Ref<Object_28> field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct BitFlagSet {
    u8 unknown_0[0xC4];
    u32 field_C4;
};
static_assert(sizeof(BitFlagSet) == 0xC8);
struct HudUnitView {
    u8 unknown_0[0x2C];
    Ref<HudBinoculars> hudBinoculars_2C;
    u8 unknown_30[0x2C];
    s32 field_5C;
    u8 unknown_60[0x14];
    s32 field_74;
    u32 field_78;
};
static_assert(sizeof(HudUnitView) == 0x7C);
struct HudBinoculars {
    u8 unknown_0[0x1BC];
    Ref<Transform> transform_1BC;
};
static_assert(sizeof(HudBinoculars) == 0x1C0);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC7];
    float field_124;
};
static_assert(sizeof(Transform) == 0x128);
struct Object_33 {
    u8 unknown_0[0x598];
    float field_598;
    float field_59C;
    float field_5A0;
    float field_5A4;
    float field_5A8;
};
static_assert(sizeof(Object_33) == 0x5AC);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
struct RenderService {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderService) == 0x4);
#pragma pack(pop)
}
