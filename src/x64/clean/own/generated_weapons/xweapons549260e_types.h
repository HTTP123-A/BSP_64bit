// xweapons549260e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons549260e {
#pragma pack(push, 1)
struct ObserverRef;
struct PlaneHudScreen;
struct Object_3;
struct Vector3f;
struct Math;
struct PlaneBombFireMessageC4;
struct Unit;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct HudSupportManagerScreen;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_25;
struct HudBombView;
struct Observer;
struct Object_28;
struct BSP;
struct BombViewCamera;
struct Game;
struct TorpedoViewCamera;
struct HudTorpedoBoatView;
struct UnitInstance;
struct Object_35;
struct ShipCaptainCamera;
struct Object_37;
struct HudBinoculars;
struct HudWeaponGroupScreen;

struct ObserverRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverRef) == 0x4);
struct PlaneHudScreen {
    u8 unknown_0[0x94];
    Ref<Object_11> field_94;
    u8 unknown_98[0x4];
    u8 field_9C;
    u8 unknown_9D[0x1B];
    Ref<Unit> unit_B8;
    u8 field_BC;
    u8 field_BD;
    u8 unknown_BE[0xE];
    float field_CC;
    ObserverRef field_D0;
    u8 unknown_D4[0x28];
    s32 field_FC;
    u8 unknown_100[0x4];
    u8 field_104;
    u8 unknown_105[0x3];
};
static_assert(sizeof(PlaneHudScreen) == 0x108);
struct Object_3 {
    u8 unknown_0[0x16];
    u8 field_16;
    u8 unknown_17[0x1];
};
static_assert(sizeof(Object_3) == 0x18);
struct Vector3f {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct PlaneBombFireMessageC4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneBombFireMessageC4) == 0x4);
struct Unit {
    u8 unknown_0[0x72C];
    Ref<Object_8> field_72C;
    u8 unknown_730[0x240];
    s32 field_970;
};
static_assert(sizeof(Unit) == 0x974);
struct Object_8 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_8) == 0x3C);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_10) == 0x2C);
struct Object_11 {
    u8 unknown_0[0x3E4];
    float field_3E4;
    float field_3E8;
    u8 unknown_3EC[0x4];
    u8 field_3F0;
    u8 unknown_3F1[0x3];
};
static_assert(sizeof(Object_11) == 0x3F4);
struct Object_12 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_12) == 0x2C);
struct Object_13 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_13) == 0x2C);
struct Object_14 {
    u8 unknown_0[0x24];
    float field_24;
    u8 field_28;
    u8 unknown_29[0x3];
};
static_assert(sizeof(Object_14) == 0x2C);
struct Object_15 {
    u8 unknown_0[0x74];
    s32 field_74;
};
static_assert(sizeof(Object_15) == 0x78);
struct HudSupportManagerScreen {
    u8 unknown_0[0x2A0];
    Ref<Object_25> field_2A0;
    u8 unknown_2A4[0x60];
    Ref<Object_20> selectedNode;
    u8 unknown_308[0x2C];
    s32 field_334;
    u8 unknown_338[0xD0];
    u32 field_408;
    Ref<Object_22> field_40C;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x410);
struct Object_17 {
    Ref<void> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_23> field_0;
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x8];
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_21) == 0x178);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x8];
    u16 field_C;
    u8 unknown_E[0x2];
    Object_23 field_10;
};
static_assert(sizeof(Object_22) == 0x18);
struct Object_24 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x8];
    Ref<Object_25> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_25) == 0x138);
struct HudBombView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x1C];
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0x18];
    Ref<BSP> bsp_4C;
    Ref<BSP> bsp_50;
};
static_assert(sizeof(HudBombView) == 0x54);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_28 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_28) == 0x40);
struct BSP {
    u8 unknown_0[0xA8];
    float field_A8;
    u8 unknown_AC[0x1C];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x27C];
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    u8 unknown_39C[0x10];
    Ref<UnitInstance> unitInstance_3AC;
    u8 unknown_3B0[0x38];
    s32 field_3E8;
    float field_3EC;
    float field_3F0;
};
static_assert(sizeof(BSP) == 0x3F4);
struct BombViewCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BombViewCamera) == 0x4);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
static_assert(sizeof(Game) == 0x19D0);
struct TorpedoViewCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TorpedoViewCamera) == 0x4);
struct HudTorpedoBoatView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    float field_1C;
    u8 unknown_20[0x4];
    Ref<UnitInstance> unitInstance_24;
    u8 unknown_28[0x4];
    Ref<BSP> bsp_2C;
};
static_assert(sizeof(HudTorpedoBoatView) == 0x30);
struct UnitInstance {
    u8 unknown_0[0xA8];
    float field_A8;
    u8 unknown_AC[0x48C];
    Ref<Object_37> field_538;
    u8 unknown_53C[0x444];
    float field_980;
};
static_assert(sizeof(UnitInstance) == 0x984);
struct Object_35 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_35) == 0x54);
struct ShipCaptainCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipCaptainCamera) == 0x4);
struct Object_37 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_37) == 0xA4);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
