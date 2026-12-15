// xnetwork42ed80_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork42ed80 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct SettingsKeyedString;
struct DirectionalLight;
struct Object_11;
struct Object_12;
struct Object_13;
struct Length_error_std;
struct HudPlaneSpawnScreen;
struct Observer;
struct Object_17;
struct Object_18;
struct CameraMover;
struct Game;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct SizedStoragePool;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct PlaneUnitInstance;
struct PlaneNeighbours;
struct TickSubnode;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct StationaryProp;
struct Object_49;
struct OceanSpectrum;
struct RandomState;
struct Object_52;
struct Object_53;
struct Object_54;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    u32 field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct SettingsKeyedString {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x8];
    u8 field_14;
    u8 unknown_15[0x3];
    Ref<Object_8> field_18;
};
static_assert(sizeof(SettingsKeyedString) == 0x1C);
struct DirectionalLight {
    u8 unknown_0[0x174];
    Ref<Object_11> field_174;
};
static_assert(sizeof(DirectionalLight) == 0x178);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct HudPlaneSpawnScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    Ref<CameraMover> cameraMover_1C;
    Ref<Observer> observer_20;
    Ref<Object_18> field_24;
};
static_assert(sizeof(HudPlaneSpawnScreen) == 0x28);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_17 {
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
static_assert(sizeof(Object_17) == 0x40);
struct Object_18 {
    u8 unknown_0[0x7C];
    s32 field_7C;
};
static_assert(sizeof(Object_18) == 0x80);
struct CameraMover {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
};
static_assert(sizeof(CameraMover) == 0x174);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
};
static_assert(sizeof(Game) == 0x19D0);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_23) == 0x18);
struct Object_24 {
    Ref<Object_21> field_0;
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_27) == 0x18);
struct Object_28 {
    Ref<Object_25> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<s32> field_14;
    s32 field_18;
};
static_assert(sizeof(Object_31) == 0x1C);
struct Object_32 {
    Ref<Object_32> field_0;
    Ref<Object_32> field_4;
    Ref<Object_32> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x9];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_32) == 0x20);
struct Object_33 {
    Ref<Object_33> field_0;
    Ref<Object_33> field_4;
    Ref<Object_33> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_33) == 0x18);
struct Object_34 {
    Ref<Object_30> field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_35) == 0x1C);
struct PlaneUnitInstance {
    u8 unknown_0[0x40];
    u8 field_40;
    u8 unknown_41[0x7];
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    s32 field_AC;
};
static_assert(sizeof(PlaneUnitInstance) == 0xB0);
struct PlaneNeighbours {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    u8 field_6C;
    u8 unknown_6D[0x3];
    s32 field_70;
    s32 field_74;
    s32 field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    u8 field_AC;
    u8 unknown_AD[0x3];
    s32 field_B0;
    u8 unknown_B4[0x4];
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(PlaneNeighbours) == 0xCC);
struct TickSubnode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnode) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    Ref<Object_39> field_0;
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    Ref<Object_39> field_0;
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
    u16 field_C;
    u8 unknown_E[0x7];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_42) == 0x18);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    Ref<Object_43> field_0;
    Ref<Object_46> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_45 {
    Ref<Object_43> field_0;
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    Ref<Object_46> field_0;
    Ref<Object_46> field_4;
    Ref<Object_46> field_8;
    u16 field_C;
    u8 unknown_E[0x7];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_46) == 0x18);
struct Object_47 {
    Ref<Object_43> field_0;
    Ref<Object_46> field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct StationaryProp {
    u8 unknown_0[0x48];
    Ref<Object_49> field_48;
    u8 unknown_4C[0x104];
    float field_150;
};
static_assert(sizeof(StationaryProp) == 0x154);
struct Object_49 {
    u8 unknown_0[0x44];
    Ref<Object_49> field_44;
};
static_assert(sizeof(Object_49) == 0x48);
struct OceanSpectrum {
    u8 unknown_0[0x10];
    s32 smallestWave7c;
    u8 unknown_14[0x3C];
    Ref<float> field_50;
    u8 unknown_54[0xC];
    Ref<float> field_60;
    u8 unknown_64[0x10];
    float windSpeed;
    float longest;
    float shortest;
    u8 unknown_80[0xC];
    float field_8C;
};
static_assert(sizeof(OceanSpectrum) == 0x90);
struct RandomState {
    s32 index;
    u8 unknown_4[0x9C0];
    u8 guardAllowed;
    u8 guardEnabled;
    u8 unknown_9C6[0x2];
};
static_assert(sizeof(RandomState) == 0x9C8);
struct Object_52 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct Object_54 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_54) == 0x8);
#pragma pack(pop)
}
