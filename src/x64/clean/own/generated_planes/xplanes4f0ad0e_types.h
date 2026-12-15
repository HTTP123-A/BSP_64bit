// xplanes4f0ad0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes4f0ad0e {
#pragma pack(push, 1)
struct ScenePropertyBag;
struct PlaneSquadronTickableEntity;
struct SceneUnit;
struct Object_5;
struct Game;
struct AirfieldCamera;
struct PlanePilotView;
struct Object_9;
struct UnitInstance;
struct InGameInterface;
struct InputManager;
struct PlaneClass;
struct Object_14;
struct Object_15;
struct Plane;
struct HudPlaneScreen;
struct Object_18;
struct PlaneHudScreen;
struct PlaneChaseCamera;
struct VehicleClass;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;

struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct PlaneSquadronTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadronTickableEntity) == 0x4);
struct SceneUnit {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(SceneUnit) == 0x15C);
struct Object_5 {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
static_assert(sizeof(Game) == 0x19D0);
struct AirfieldCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
};
static_assert(sizeof(AirfieldCamera) == 0x174);
struct PlanePilotView {
    u8 unknown_0[0x1C];
    Ref<UnitInstance> unitInstance_1C;
    u8 unknown_20[0x4];
    float field_24;
};
static_assert(sizeof(PlanePilotView) == 0x28);
struct Object_9 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct UnitInstance {
    u8 unknown_0[0x538];
    Ref<PlaneClass> planeClass_538;
    u8 unknown_53C[0x4B4];
    float field_9F0;
    u8 unknown_9F4[0x270];
    s32 field_C64;
    s32 field_C68;
};
static_assert(sizeof(UnitInstance) == 0xC6C);
struct InGameInterface {
    u8 unknown_0[0x4C];
    Ref<InputManager> inputManager_4C;
};
static_assert(sizeof(InGameInterface) == 0x50);
struct InputManager {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 field_34;
    u8 field_35;
    u8 unknown_36[0x2];
};
static_assert(sizeof(InputManager) == 0x38);
struct PlaneClass {
    u8 unknown_0[0x1AC];
    float pitchRate;
    u8 unknown_1B0[0xAC];
    float field_25C;
    u8 unknown_260[0x14];
    float field_274;
};
static_assert(sizeof(PlaneClass) == 0x278);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x2064];
    float field_2064;
    u8 unknown_2068[0x2C];
    float field_2094;
};
static_assert(sizeof(Object_15) == 0x2098);
struct Plane {
    u8 unknown_0[0xBF4];
    s32 base;
    u8 hasAuxiliary;
    u8 unknown_BF9[0x3];
};
static_assert(sizeof(Plane) == 0xBFC);
struct HudPlaneScreen {
    u8 unknown_0[0xE0];
    Ref<Object_22> field_E0;
    u8 unknown_E4[0x1C];
    Ref<Object_23> field_100;
    Ref<Object_24> field_104;
    u8 unknown_108[0x8];
    Ref<Object_25> field_110;
    u8 unknown_114[0x28];
    float field_13C;
    u8 field_140;
    u8 unknown_141[0x27];
    Ref<Object_18> field_168;
};
static_assert(sizeof(HudPlaneScreen) == 0x16C);
struct Object_18 {
    u8 unknown_0[0x970];
    s32 field_970;
};
static_assert(sizeof(Object_18) == 0x974);
struct PlaneHudScreen {
    u8 unknown_0[0x8C];
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x1C];
    s32 field_B0;
    u8 unknown_B4[0x4];
    Ref<UnitInstance> unitInstance_B8;
    u8 unknown_BC[0x40];
    s32 field_FC;
    u8 unknown_100[0x4];
    u8 field_104;
    u8 unknown_105[0x3];
};
static_assert(sizeof(PlaneHudScreen) == 0x108);
struct PlaneChaseCamera {
    s32 pose;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x210];
    float field_384;
    u8 unknown_388[0x70];
    s32 field_3F8;
};
static_assert(sizeof(PlaneChaseCamera) == 0x3FC);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
