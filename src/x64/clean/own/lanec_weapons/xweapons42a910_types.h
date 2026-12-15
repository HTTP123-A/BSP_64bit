// xweapons42a910_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons42a910 {
#pragma pack(push, 1)
struct SubmarineUnit;
struct LuaObject;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Bad_alloc_std;
struct Exception_std;
struct BSP;
struct Object_14;
struct CString;
struct Gun;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Record54;
struct Object_22;
struct MMultipleBombPlatform;
struct Matrix;
struct Vector3f;
struct Object_26;
struct Object_27;
struct Entity;
struct Object_29;
struct Object_30;
struct Projectile;
struct Object_32;
struct Object_33;
struct WeaponDirector;
struct SessionMessage;
struct MovieAction;
struct CameraMover;
struct Object_38;
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskDiveBomb;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_54;
struct Object_53;
struct Object_55;
struct Object_56;
struct Object_57;
struct Object_58;
struct Object_59;
struct Session;

struct SubmarineUnit {
    u8 unknown_0[0x48];
    Ref<Gun> gun_48;
    u8 unknown_4C[0x6EC];
    Ref<Object_58> field_738;
    u8 unknown_73C[0x910];
    s32 field_104C;
};
static_assert(sizeof(SubmarineUnit) == 0x1050);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct BSP {
    s32 model;
    s32 order;
    s32 field_8;
    String particles;
    u8 unknown_14[0x4];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(BSP) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct Gun {
    u8 unknown_0[0x44];
    Ref<Gun> next;
    u8 unknown_48[0x3AC];
    Ref<Object_17> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_17 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_17) == 0x84);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<s32> field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Ref<Object_20>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Record54 {
    s32 field_0;
    s32 field_4;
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
    float field_40;
    float field_44;
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
};
static_assert(sizeof(Record54) == 0x54);
struct Object_22 {
    s32 field_0;
    s32 field_4;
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
    float field_40;
    float field_44;
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
};
static_assert(sizeof(Object_22) == 0x54);
struct MMultipleBombPlatform {
    u8 unknown_0[0x3C];
    Ref<Object_30> field_3C;
    u8 unknown_40[0x1D];
    u8 field_5D;
    u8 field_5E;
    u8 field_5F;
    u8 field_60;
    u8 unknown_61[0x32B];
    s32 field_38C;
    u8 unknown_390[0x60];
    Ref<Object_27> field_3F0;
    Ref<Object_29> field_3F4;
    Ref<Object_32> field_3F8;
    u8 unknown_3FC[0x1B8];
    float items_5B4[1];
    u8 unknown_5B8[0x9C];
    u8 items_654[1];
    u8 unknown_655[0x2B];
    float field_680;
};
static_assert(sizeof(MMultipleBombPlatform) == 0x684);
struct Matrix {
    u8 unknown_0[0x30];
    u32 place;
};
static_assert(sizeof(Matrix) == 0x34);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_26 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_26) == 0x1FE8);
struct Object_27 {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4DC];
    Ref<Entity> entity_538;
};
static_assert(sizeof(Object_27) == 0x53C);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_29 {
    u8 unknown_0[0xE8];
    s32 items_E8[1];
};
static_assert(sizeof(Object_29) == 0xEC);
struct Object_30 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_30) == 0x58);
struct Projectile {
    u8 unknown_0[0xCC];
    Ref<Object_33> field_CC;
    u8 unknown_D0[0x80];
    s32 field_150;
};
static_assert(sizeof(Projectile) == 0x154);
struct Object_32 {
    u8 unknown_0[0x34];
    Ref<Object_59> field_34;
};
static_assert(sizeof(Object_32) == 0x38);
struct Object_33 {
    u8 unknown_0[0x54];
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(Object_33) == 0x5C);
struct WeaponDirector {
    u8 unknown_0[0x34];
    Ref<Session> session_34;
};
static_assert(sizeof(WeaponDirector) == 0x38);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    s32 field_24;
};
static_assert(sizeof(SessionMessage) == 0x28);
struct MovieAction {
    s32 vtable;
    u8 unknown_4[0xC];
    s32 type;
};
static_assert(sizeof(MovieAction) == 0x14);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct Object_38 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_38) == 0xC);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct FollowObserverMember {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    s32 field_0;
    Ref<BotTaskDiveBomb> botTaskDiveBomb_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    FollowObserverMember field_18;
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x70];
    float field_98;
    u8 field_9C;
    u8 unknown_9D[0x3];
};
static_assert(sizeof(LandSharedState) == 0xA0);
struct BotTaskDiveBomb {
    s32 side18;
    u8 unknown_4[0x2C];
    CallbackOwner field_30;
    u8 unknown_34[0x74];
    float field_A8;
    u8 unknown_AC[0x8];
    float field_B4;
    u8 unknown_B8[0x2C];
    BotStateRegistry field_E4;
    u8 unknown_E8[0x10];
    LandMoveToState field_F8;
    u8 unknown_FC[0x38];
    u8 items_134[157];
    u8 unknown_1D1[0x9B];
    u8 items_26C[157];
    u8 unknown_309[0x3];
    u8 items_30C[157];
    u8 unknown_3A9[0x1B];
    u8 items_3C4[157];
    u8 unknown_461[0x3];
};
static_assert(sizeof(BotTaskDiveBomb) == 0x464);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    Ref<Object_45> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    Ref<Object_45> field_0;
    Ref<Object_48> field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    Ref<Object_48> field_0;
    Ref<Object_48> field_4;
    Ref<Object_48> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_48) == 0x18);
struct Object_49 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_49) == 0x54);
struct Object_50 {
    u8 unknown_0[0x4];
    Ref<Object_51> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_50) == 0xC);
struct Object_51 {
    Ref<Object_51> field_0;
    Ref<Object_51> field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_52) == 0xC);
struct Object_54 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_54) == 0xC);
struct Object_53 {
    s32 field_0;
    s32 field_4;
    Object_54 field_8;
};
static_assert(sizeof(Object_53) == 0x14);
struct Object_55 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_55) == 0x8);
struct Object_56 {
    Ref<Object_57> field_0;
    float field_4;
};
static_assert(sizeof(Object_56) == 0x8);
struct Object_57 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_57) == 0x8);
struct Object_58 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_58) == 0x4);
struct Object_59 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_59) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
#pragma pack(pop)
}
