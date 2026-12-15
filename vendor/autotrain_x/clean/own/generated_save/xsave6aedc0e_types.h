// xsave6aedc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave6aedc0e {
#pragma pack(push, 1)
struct MissionSave;
struct LuaObject;
struct Object_4;
struct MMultipleBombPlatform;
struct Object_6;
struct SkillLevel;
struct Object_8;
struct DummyTargetVehicle;
struct Object_10;
struct TaggedValue;
struct Object_12;
struct VoiceLine;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct MessageRefMap;

struct MissionSave {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionSave) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    String owned;
};
static_assert(sizeof(LuaObject) == 0x1C);
struct Object_4 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_4) == 0x178);
struct MMultipleBombPlatform {
    u8 unknown_0[0x484];
    s32 field_484;
    s32 field_488;
    u8 unknown_48C[0x8];
    s32 field_494;
    u8 field_498;
    u8 unknown_499[0x3];
};
static_assert(sizeof(MMultipleBombPlatform) == 0x49C);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct SkillLevel {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(SkillLevel) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct DummyTargetVehicle {
    u8 unknown_0[0x730];
    float field_730;
    u32 field_734;
};
static_assert(sizeof(DummyTargetVehicle) == 0x738);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct TaggedValue {
    s32 tag;
    float value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_12 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct VoiceLine {
    u8 unknown_0[0x4];
    s32 speaker;
    s32 field_8;
};
static_assert(sizeof(VoiceLine) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x21DC];
    Ref<MessageRefMap> messageRefMap_21DC;
};
static_assert(sizeof(Object_17) == 0x21E0);
struct MessageRefMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MessageRefMap) == 0x4);
#pragma pack(pop)
}
