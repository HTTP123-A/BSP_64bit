// xplanes84dc50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes84dc50e {
#pragma pack(push, 1)
struct CommandTarget;
struct PlaneSquadronCommandBlock;
struct Object_3;
struct Object_4;
struct Object_5;
struct SessionMessage;
struct EntityPose;
struct PlaneClass;
struct Object_9;
struct World;
struct Vector3f;
struct Matrix;
struct Frame;
struct Object_14;
struct PowerUpManager;
struct Observer;
struct Object_17;
struct SessionMessage67;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct HudPowerupManagerScreen;
struct Object_27;
struct MissionScoring;
struct Object_28;
struct Object_29;
struct Object_30;

struct CommandTarget {
    u8 isUnit;
    u8 unknown_1[0x1];
    u16 unitId;
    s32 unit;
    float place;
    float field_C;
    float field_10;
    float radius;
};
static_assert(sizeof(CommandTarget) == 0x18);
struct PlaneSquadronCommandBlock {
    u8 unknown_0[0x34];
    Ref<Object_4> field_34;
    u8 unknown_38[0x10];
    s32 field_48;
    u8 unknown_4C[0x8];
    Ref<Object_3> field_54;
    CommandTarget field_58;
    u8 unknown_70[0x118];
    Ref<Object_3> field_188;
    u8 unknown_18C[0x98];
    Ref<Object_4> field_224;
    u8 unknown_228[0x4];
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x22C);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x35C];
    Ref<PlaneClass> planeClass_35C;
    u8 unknown_360[0x6C];
    s32 field_3CC;
    Ref<EntityPose> entityPose_3D0;
};
static_assert(sizeof(Object_4) == 0x3D4);
struct Object_5 {
    double field_0;
};
static_assert(sizeof(Object_5) == 0x8);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct EntityPose {
    u8 unknown_0[0x184];
    u8 field_184;
    u8 unknown_185[0x77B];
    s32 field_900;
};
static_assert(sizeof(EntityPose) == 0x904);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
struct Object_9 {
    u8 unknown_0[0x53C];
    float field_53C;
};
static_assert(sizeof(Object_9) == 0x540);
struct World {
    u8 unknown_0[0x1EF0];
    u32 field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(World) == 0x1FE8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    Vector3f up;
    float w1;
    Vector3f forward;
    float w2;
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Frame {
    u8 unknown_0[0x4];
    float ecx;
    float edx;
    u8 unknown_C[0x4];
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    u8 unknown_1C[0x4];
    float objects;
    float field_24;
    u8 unknown_28[0x8];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Frame) == 0x3C);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct PowerUpManager {
    u8 unknown_0[0x140];
    Ref<Object_21> field_140;
    s32 field_144;
    u8 unknown_148[0x4];
    u8 items_14C[12];
};
static_assert(sizeof(PowerUpManager) == 0x158);
struct Observer {
    u8 unknown_0[0x30C];
    u8 unknown_30C[0x4];                     // the power-up player: units::RoleState::powerUpPlayer (own/ships/role_state.h)
};
static_assert(sizeof(Observer) == 0x310);
struct Object_17 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct SessionMessage67 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage67) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Observer> observer_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_21 {
    u8 items_0[1];
};
static_assert(sizeof(Object_21) == 0x1);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Observer> observer_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0xB8];
    Ref<Object_30> field_B8;
    u8 unknown_BC[0x4];
    Ref<HudPowerupManagerScreen> hudPowerupManagerScreen_C0;
};
static_assert(sizeof(Object_24) == 0xC4);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
    u8 unknown_8[0x27C];
};
static_assert(sizeof(Object_27) == 0x284);
struct MissionScoring {
    u8 unknown_0[0x40];
    Object_27 items_40[1];
};
static_assert(sizeof(MissionScoring) == 0x2C4);
struct Object_28 {
    u8 unknown_0[0x4];
    Ref<Object_29> field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_29) == 0x18);
struct Object_30 {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_30) == 0x18);
#pragma pack(pop)
}
