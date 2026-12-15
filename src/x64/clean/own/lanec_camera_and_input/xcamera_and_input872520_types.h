// xcamera_and_input872520_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input872520 {
#pragma pack(push, 1)
struct GamepadForce;
struct EffectFlareInstance;
struct ConstantForceEvent;
struct FadingForceEvent;
struct AlternatingForceEvent;
struct Bad_alloc_std;
struct Exception_std;
struct UnitTickableEntity;
struct CharacterString;
struct Logic_error_std;
struct Object_11;
struct Object_12;
struct DamageableClass;
struct MissionLuaPendingResults;
struct Object_15;
struct Object_16;
struct LuaMachine;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct MissionLua;

struct GamepadForce {
    s32 field_0;
};
static_assert(sizeof(GamepadForce) == 0x4);
struct EffectFlareInstance {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(EffectFlareInstance) == 0xC);
struct ConstantForceEvent {
    s32 channel20;
    u8 unknown_4[0x4];
    s32 amplitude2c;
};
static_assert(sizeof(ConstantForceEvent) == 0xC);
struct FadingForceEvent {
    s32 channel20;
    u8 unknown_4[0x4];
    s32 radius28;
};
static_assert(sizeof(FadingForceEvent) == 0xC);
struct AlternatingForceEvent {
    s32 channel20;
    u8 unknown_4[0x4];
    s32 secondFirst2c;
};
static_assert(sizeof(AlternatingForceEvent) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct UnitTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTickableEntity) == 0x4);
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
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<DamageableClass> damageableClass_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct DamageableClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DamageableClass) == 0x4);
struct MissionLuaPendingResults {
    s32 vtable;
    Ref<MissionLua> sink;
    s32 stackIndex;
    u8 armed;
    u8 unknown_D[0x3];
};
static_assert(sizeof(MissionLuaPendingResults) == 0x10);
struct Object_15 {
    u8 unknown_0[0x1A08];
    Ref<Object_16> field_1A08;
};
static_assert(sizeof(Object_15) == 0x1A0C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
#pragma pack(pop)
}
