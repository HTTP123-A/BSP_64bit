// xplanes7f3500e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7f3500e {
#pragma pack(push, 1)
struct SessionMessage;
struct PlaneSquadronTickableEntity;
struct Object_3;
struct Matrix;
struct CommandTarget;
struct LuaReader;
struct LuaObjectVector;
struct Object_7;
struct PlaneSquadron;
struct World;
struct EntityRegistry;
struct FrontEndManager;
struct VehicleClass;
struct ReconPlaneUnitInstance;
struct Unit;
struct UnitOrderRing;
struct Object_20;
struct Shipyard;
struct Object_21;
struct Object_22;
struct SmallReconPlaneUnitInstance;
struct MSmallReconPlane;
struct Object_26;
struct PlaneSquadronCommandBlock;
struct SceneNode;
struct Object_28;
struct HudLimboScreen;
struct ScenePropertyBag;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u16 direction;
    u8 unknown_1E[0xA2];
    s32 field_C0;
    u8 unknown_C4[0x60];
    u8 field_124;
    u8 unknown_125[0x3];
};
static_assert(sizeof(SessionMessage) == 0x128);
struct PlaneSquadronTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadronTickableEntity) == 0x4);
struct Object_3 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_3) == 0x36C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct CommandTarget {
    float isUnit;
    float unit;
};
static_assert(sizeof(CommandTarget) == 0x8);
struct LuaReader {
    u32 table;
};
static_assert(sizeof(LuaReader) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    Ref<PlaneSquadronCommandBlock> planeSquadronCommandBlock_8;
    CommandTarget field_C;
    float field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    u8 unknown_20[0x4];
    LuaReader field_24;
    LuaObjectVector field_28;
    u8 unknown_2C[0xC];
    CommandTarget field_38;
};
static_assert(sizeof(Object_7) == 0x40);
struct PlaneSquadron {
    u8 unknown_0[0x48];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x24];
    s32 cause;
    Matrix localPose;
    u8 unknown_78[0x48];
    Ref<Object_28> scene;
    u8 unknown_C4[0x4];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    u32 worldPosition;
    u8 unknown_100[0xC];
    u8 inverseIsFresh;
    u8 unknown_10D[0x43];
    float field_150;
    u8 unknown_154[0x1F0];
    s32 field_344;
    s32 field_348;
    s32 field_34C;
    s32 field_350;
    Ref<PlaneSquadronCommandBlock> planeSquadronCommandBlock_354;
    u8 unknown_358[0x9];
    Object_7 field_361;
    u8 unknown_3A1[0x1B];
    Object_7 field_3BC;
    u8 unknown_3FC[0xC];
    Object_7 field_408;
};
static_assert(sizeof(PlaneSquadron) == 0x448);
struct World {
    u8 unknown_0[0x19CC];
    Ref<EntityRegistry> entityRegistry_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
};
static_assert(sizeof(World) == 0x1FE8);
struct EntityRegistry {
    u8 unknown_0[0x4AC];
    u8 movedActive;
    u8 unknown_4AD[0x3];
};
static_assert(sizeof(EntityRegistry) == 0x4B0);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0xAC];
    Ref<HudLimboScreen> hudLimboScreen_E8;
};
static_assert(sizeof(FrontEndManager) == 0xEC);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct ReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct UnitOrderRing {
    u8 unknown_0[0x140];
    s32 readCursor;
    s32 writeCursor;
    float currentParamA;
};
static_assert(sizeof(UnitOrderRing) == 0x14C);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Shipyard {
    u8 unknown_0[0x71C];
    s32 field_71C;
    u8 unknown_720[0x60];
    Object_20 field_780;
};
static_assert(sizeof(Shipyard) == 0x78C);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_22 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_22) == 0x64);
struct SmallReconPlaneUnitInstance {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x78];
    s32 field_38C;
    u8 unknown_390[0x39C];
    s32 field_72C;
    u8 unknown_730[0x37C];
    s32 field_AAC;
};
static_assert(sizeof(SmallReconPlaneUnitInstance) == 0xAB0);
struct MSmallReconPlane {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(MSmallReconPlane) == 0xC8);
struct Object_26 {
    u32 table;
};
static_assert(sizeof(Object_26) == 0x4);
struct PlaneSquadronCommandBlock {
    u8 unknown_0[0x170];
    Object_26 field_170;
    u8 unknown_174[0x78C];
    s32 field_900;
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x904);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct HudLimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudLimboScreen) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
