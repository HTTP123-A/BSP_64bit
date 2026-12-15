// xplanes7ec490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7ec490e {
#pragma pack(push, 1)
struct PodArray4;
struct EffectVector;
struct LiveEffectReferences;
struct PlaneFxComponent;
struct Object_5;
struct Object_6;
struct Entity;
struct EffectHandle;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct UnitTickElement;
struct ObserverMember9348;
struct PlaneSquadron;
struct SessionMessage;
struct Object_22;
struct Object_23;
struct ObserverMember;
struct Observer;
struct SquadronLaunchTask;
struct TickSubnode;
struct ObserverEndpoint;
struct TickRegistration;
struct PilotBotSettings;
struct PlaneSquadronTickableEntity;

struct PodArray4 {
    Ref<Ref<Object_5>> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PodArray4) == 0xC);
struct EffectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectVector) == 0x4);
struct LiveEffectReferences {
    s32 field_0;
};
static_assert(sizeof(LiveEffectReferences) == 0x4);
struct PlaneFxComponent {
    s32 field_0;
    Ref<Entity> entity_4;
    PodArray4 field_8;
    u8 field_14;
    u8 unknown_15[0x7];
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    float field_2C;
    float field_30;
    u8 unknown_34[0xC];
    float field_40;
    float field_44;
    EffectVector field_48;
    s32 field_4C;
    Ref<Object_13> field_50;
    u8 unknown_54[0xC];
    float field_60;
    u8 unknown_64[0x4];
    float field_68;
    float field_6C;
    float field_70;
    EffectVector field_74;
    u8 unknown_78[0x1C];
    float field_94;
    u8 unknown_98[0x4];
    float field_9C;
    EffectVector field_A0;
    u8 unknown_A4[0x1C];
    float field_C0;
    u8 unknown_C4[0x4];
    float field_C8;
    EffectVector field_CC;
    u8 unknown_D0[0x1C];
    float field_EC;
    u8 unknown_F0[0x4];
    float field_F4;
    LiveEffectReferences field_F8;
};
static_assert(sizeof(PlaneFxComponent) == 0xFC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Entity {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_11> unitClass;
    u8 unknown_53C[0x1B8];
    Ref<Object_17> field_6F4;
    u8 unknown_6F8[0x4D0];
    u8 field_BC8;
    u8 unknown_BC9[0x5B];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Entity) == 0xC28);
struct EffectHandle {
    Ref<Object_14> field_0;
    float field_4;
};
static_assert(sizeof(EffectHandle) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0xE8];
    Ref<Object_13> field_E8;
    u8 unknown_EC[0x4];
    s32 field_F0;
    u8 unknown_F4[0x4];
    s32 field_F8;
    u8 unknown_FC[0x44];
    s32 field_140;
    u8 field_144;
    u8 unknown_145[0x3];
};
static_assert(sizeof(Object_11) == 0x148);
struct Object_12 {
    u8 unknown_0[0x6B8];
    float field_6B8;
    float field_6BC;
    float field_6C0;
};
static_assert(sizeof(Object_12) == 0x6C4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x160];
    s32 field_160;
};
static_assert(sizeof(Object_17) == 0x164);
struct UnitTickElement {
    s32 field_0;
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct ObserverMember9348 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember9348) == 0x4);
struct PlaneSquadron {
    s32 vtable;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    UnitTickElement field_310;
    u8 unknown_314[0xBC];
    Ref<Object_22> carrier;
    u8 unknown_3D4[0x1C];
    ObserverMember9348 field_3F0;
    u8 unknown_3F4[0x10];
    s32 field_404;
    u8 field_408;
    u8 unknown_409[0x3];
};
static_assert(sizeof(PlaneSquadron) == 0x40C);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x114];
    s32 field_118;
};
static_assert(sizeof(SessionMessage) == 0x11C);
struct Object_22 {
    u8 unknown_0[0x538];
    Ref<Object_23> field_538;
};
static_assert(sizeof(Object_22) == 0x53C);
struct Object_23 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_23) == 0x74);
struct ObserverMember {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct SquadronLaunchTask {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    float field_1C;
    ObserverMember field_20;
};
static_assert(sizeof(SquadronLaunchTask) == 0x38);
struct TickSubnode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnode) == 0x4);
struct ObserverEndpoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverEndpoint) == 0x4);
struct TickRegistration {
    s32 field_0;
};
static_assert(sizeof(TickRegistration) == 0x4);
struct PilotBotSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotBotSettings) == 0x4);
struct PlaneSquadronTickableEntity {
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
    TickRegistration field_310;
    u8 unknown_314[0x38];
    s32 field_34C;
    s32 field_350;
    s32 field_354;
    u8 field_358;
    u8 unknown_359[0x3];
    s32 field_35C;
    u8 field_360;
    u8 field_361;
    u8 unknown_362[0x2];
    s32 field_364;
    u8 field_368;
    u8 field_369;
    u8 field_36A;
    u8 unknown_36B[0x1];
    float field_36C;
    s32 field_370;
    u8 unknown_374[0x4];
    u8 field_378;
    u8 field_379;
    u8 unknown_37A[0x2];
    PilotBotSettings field_37C;
    u8 unknown_380[0x30];
    u8 field_3B0;
    u8 unknown_3B1[0x3];
    s32 field_3B4;
    u8 field_3B8;
    u8 unknown_3B9[0x3];
    s32 field_3BC;
    float field_3C0;
    float field_3C4;
    s32 field_3C8;
    s32 field_3CC;
    s32 field_3D0;
    s32 field_3D4;
    s32 field_3D8;
    s32 field_3DC;
    s32 field_3E0;
    s32 field_3E4;
    float field_3E8;
    u8 unknown_3EC[0x4];
    s32 field_3F0;
    s32 field_3F4;
    s32 field_3F8;
    s32 field_3FC;
    u8 field_400;
    u8 unknown_401[0x3];
    s32 field_404;
};
static_assert(sizeof(PlaneSquadronTickableEntity) == 0x408);
#pragma pack(pop)
}
