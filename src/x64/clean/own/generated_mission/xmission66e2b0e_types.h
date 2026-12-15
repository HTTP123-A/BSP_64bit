// xmission66e2b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission66e2b0e {
#pragma pack(push, 1)
struct SupportSites;
struct Object_2;
struct Length_error_std;
struct Object_4;
struct Object_5;
struct Object_6;
struct SupportSite;
struct Object_8;
struct Object_9;
struct XenonSystemManager;
struct SessionRecord;
struct InputBackend;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct LogoSequence;
struct Object_19;
struct Timestamp;
struct LuaObject;
struct LuaStateOwner;
struct FrontEnd;
struct Object_25;
struct Object_26;
struct Object_27;

struct SupportSites {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSites) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    Ref<Object_5> field_8;
    u8 unknown_C[0x4];
    Ref<Ref<Object_6>> field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x54];
    Ref<SupportSites> supportSites_54;
};
static_assert(sizeof(Object_5) == 0x58);
struct Object_6 {
    u8 unknown_0[0x8];
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct SupportSite {
    u8 unknown_0[0x54];
    Ref<SupportSites> supportSites_54;
};
static_assert(sizeof(SupportSite) == 0x58);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_9>> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct SessionRecord {
    Ref<Object_15> kind04;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
    s32 field_C;
    u8 unknown_10[0x10];
    u32 field_20;
    s32 field_24;
};
static_assert(sizeof(SessionRecord) == 0x28);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_16 {
    u8 unknown_0[0x14];
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    u8 unknown_20[0x20];
    s32 field_40;
};
static_assert(sizeof(Object_16) == 0x44);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct LogoSequence {
    s32 entries;
    u8 unknown_4[0x40];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u8 unknown_60[0x8];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    float field_78;
};
static_assert(sizeof(LogoSequence) == 0x7C);
struct Object_19 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_19) == 0x10);
struct Timestamp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Timestamp) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    String owned;
};
static_assert(sizeof(LuaObject) == 0x1C);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x1A0C];
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(FrontEnd) == 0x1A10);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
    Ref<String> field_8;
    s32 field_C;
    u32 field_10;
    Ref<String> field_14;
    Ref<String> field_18;
    s32 field_1C;
    LuaObject field_20;
    s32 field_3C;
    s32 field_40;
    LuaObject field_44;
    s32 field_60;
    s32 field_64;
    String field_68;
    LuaObject field_70;
};
static_assert(sizeof(Object_25) == 0x8C);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
