// xplanes6ceb70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6ceb70e {
#pragma pack(push, 1)
struct FollowObserverMember;
struct CallbackOwner;
struct AirOpsSite;
struct Object_4;
struct SaveReader;
struct AirFieldSite;
struct AirOpsBlock;
struct AirField;
struct CollisionNode;
struct HitRecord;
struct Object_11;
struct Object_13;
struct Object_12;
struct Object_14;
struct VehicleClass;
struct SpatialIndex;
struct Object_17;
struct Object_18;
struct Object_19;
struct ScenePropertyBag;
struct AirFieldRunwayShape;
struct Object_22;
struct Object_23;
struct UnitGunneryAi;
struct Object_25;

struct FollowObserverMember {
    s32 field_0;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct AirOpsSite {
    s32 field_0;
    FollowObserverMember field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    CallbackOwner field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    float field_40;
    Ref<AirFieldSite> airFieldSite_44;
};
static_assert(sizeof(AirOpsSite) == 0x48);
struct Object_4 {
    s32 field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct SaveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveReader) == 0x4);
struct AirFieldSite {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirFieldSite) == 0x4);
struct AirOpsBlock {
    s32 field_0;
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct AirField {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x30];
    s32 field_58;
    u8 unknown_5C[0x64];
    Ref<Object_18> field_C0;
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x40];
    Ref<VehicleClass> vehicleClass_354;
    u8 unknown_358[0x34];
    s32 field_38C;
    u8 unknown_390[0x1A8];
    Ref<Object_17> field_538;
    u8 unknown_53C[0x1A0];
    Ref<Object_25> field_6DC;
    u8 unknown_6E0[0x4C];
    AirOpsBlock hangar;
    u8 unknown_730[0x7C];
    Ref<Object_22> field_7AC;
    u8 unknown_7B0[0x78];
    Ref<CollisionNode> collisionNode_828;
    s32 field_82C;
    s32 field_830;
    s32 field_834;
    s32 field_838;
    u8 unknown_83C[0x48];
    s32 field_884;
};
static_assert(sizeof(AirField) == 0x888);
struct CollisionNode {
    u32 table;
    u8 unknown_4[0x48];
    Ref<AirField> airField_4C;
    u8 unknown_50[0x80];
    s32 items_D0[1];
    u8 unknown_D4[0x24];
    s32 field_F8;
};
static_assert(sizeof(CollisionNode) == 0xFC);
struct HitRecord {
    u8 unknown_0[0x3C];
    Ref<Object_12> field_3C;
    u32 field_40;
    u32 field_44;
};
static_assert(sizeof(HitRecord) == 0x48);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_12 {
    Object_13 items_0[1];
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_17 {
    u8 unknown_0[0x138];
    s32 field_138;
    s32 field_13C;
};
static_assert(sizeof(Object_17) == 0x140);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0xB8];
    s32 field_B8;
    u8 unknown_BC[0x8];
    u8 field_C4;
    u8 unknown_C5[0x7B];
    s32 field_140;
    s32 field_144;
};
static_assert(sizeof(ScenePropertyBag) == 0x148);
struct AirFieldRunwayShape {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirFieldRunwayShape) == 0x4);
struct Object_22 {
    u8 unknown_0[0xB0];
    float field_B0;
    float field_B4;
};
static_assert(sizeof(Object_22) == 0xB8);
struct Object_23 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_23) == 0x1FE8);
struct UnitGunneryAi {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
