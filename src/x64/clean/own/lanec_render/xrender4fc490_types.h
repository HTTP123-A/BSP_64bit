// xrender4fc490_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender4fc490 {
#pragma pack(push, 1)
struct MaterialThirdStates;
struct Object_2;
struct Object_3;
struct BotApproachTargetRef;
struct BotTaskDiveBombApproach;
struct Vector2f;
struct Object_7;
struct WeaponController;
struct Object_9;
struct Object_10;
struct PropertyHash64Iterator;
struct Object_12;
struct Object_13;
struct BotTaskDiveBomb;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_27;
struct Object_26;
struct Object_25;
struct Unit;
struct Object_29;
struct Object_30;
struct Gun;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Bad_alloc_std;
struct Exception_std;
struct Object_38;
struct CharacterString;
struct Logic_error_std;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct BotTask;

struct MaterialThirdStates {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialThirdStates) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotTaskDiveBombApproach {
    u8 unknown_0[0x4];
    Ref<WeaponController> weaponController_4;
    u8 unknown_8[0x4];
    Ref<Object_7> field_C;
    u8 unknown_10[0x8];
    Ref<BotTask> botTask_18;
    u8 unknown_1C[0x14];
    BotApproachTargetRef field_30;
    u8 unknown_34[0x14];
    s32 field_48;
    u8 unknown_4C[0x28];
    float field_74;
    u8 unknown_78[0x30];
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x8];
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    u8 unknown_CC[0x4];
    u8 field_D0;
    u8 field_D1;
    u8 unknown_D2[0x6];
    float field_D8;
    float field_DC;
    float field_E0;
};
static_assert(sizeof(BotTaskDiveBombApproach) == 0xE4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector2f) == 0x18);
struct Object_7 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0x35D];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
    float field_39C;
    u8 unknown_3A0[0x30];
    Ref<WeaponController> weaponController_3D0;
};
static_assert(sizeof(Object_7) == 0x3D4);
struct WeaponController {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(WeaponController) == 0x108);
struct Object_9 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct PropertyHash64Iterator {
    Ref<Object_12> field_0;
    Ref<Object_13> field_4;
    u32 field_8;
};
static_assert(sizeof(PropertyHash64Iterator) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_13> items_8[1];
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0xC];
    Ref<Object_13> field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct BotTaskDiveBomb {
    u8 unknown_0[0x310];
    Ref<Object_15> field_310;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x314);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    Ref<Object_17> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_19> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_27 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_26 {
    u8 items_0[1];
};
static_assert(sizeof(Object_26) == 0x1);
struct Object_25 {
    u8 unknown_0[0x4];
    Object_26 field_4;
    u8 unknown_5[0xF];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct Unit {
    u8 unknown_0[0x48];
    Ref<Gun> firstChild;
    u8 unknown_4C[0x148];
    s32 field_194;
    s32 field_198;
    s32 field_19C;
    u8 unknown_1A0[0x4];
    s32 field_1A4;
};
static_assert(sizeof(Unit) == 0x1A8);
struct Object_29 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
};
static_assert(sizeof(Object_29) == 0x18F0);
struct Object_30 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Gun {
    u8 unknown_0[0x44];
    Ref<Gun> next;
    u8 unknown_48[0x3AC];
    Ref<Object_32> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_32 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_32) == 0x84);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_33) == 0x14);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_34) == 0x18);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_38 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_41) == 0x10);
struct Object_42 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_42) == 0x10);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_43) == 0x14);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_43> field_10;
    Ref<Object_43> field_14;
    Ref<Object_43> field_18;
    Ref<Object_42> field_1C;
};
static_assert(sizeof(Object_44) == 0x20);
struct Object_45 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_45) == 0x10);
struct Object_46 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_46) == 0x10);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
#pragma pack(pop)
}
