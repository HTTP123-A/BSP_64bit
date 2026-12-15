// xsave813dc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave813dc0e {
#pragma pack(push, 1)
struct SessionMessage;
struct BitCursor;
struct SingleTurningGun;
struct Object_4;
struct LuaReader;
struct Object_6;
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct ProfileManager;
struct InputManager;
struct Settings;
struct LanguageCatalog;
struct TextScanner;
struct DownloadManager;
struct XenonSystemManager;
struct Object_18;
struct Object_19;
struct MatrixInterpolator;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct EntityWarning;
struct Object_26;
struct StringListWarning;
struct Object_28;
struct Object_29;
struct Localization;

struct SessionMessage {
    u8 unknown_0[0x20];
    s32 entries;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    u8 field_48;
    u8 field_49;
    u8 field_4A;
    u8 unknown_4B[0x1];
};
static_assert(sizeof(SessionMessage) == 0x4C);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SingleTurningGun {
    u8 unknown_0[0xC0];
    Ref<Object_6> field_C0;
    u8 unknown_C4[0x40C];
    u32 field_4D0;
    u32 field_4D4;
};
static_assert(sizeof(SingleTurningGun) == 0x4D8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct ProfileManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileManager) == 0x4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Settings {
    u8 unknown_0[0x40];
    u8 hasNoRumble;
    u8 unknown_41[0x57];
    u32 downloadedContent;
};
static_assert(sizeof(Settings) == 0x9C);
struct LanguageCatalog {
    Ref<TextScanner> textScanner_0;
};
static_assert(sizeof(LanguageCatalog) == 0x4);
struct TextScanner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextScanner) == 0x4);
struct DownloadManager {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(DownloadManager) == 0x20);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x24];
    s32 field_30;
    u8 unknown_34[0x4];
    LuaStateOwner field_38;
};
static_assert(sizeof(Object_19) == 0x3C);
struct MatrixInterpolator {
    s32 entity;
    u32 translation;
    u8 unknown_8[0x8];
    u32 rotation;
    u8 unknown_14[0x8];
    s32 duration;
    u32 base;
    u8 unknown_24[0x3C];
    s32 startTime;
};
static_assert(sizeof(MatrixInterpolator) == 0x64);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
    u8 unknown_24[0x3C];
    float field_60;
};
static_assert(sizeof(Object_22) == 0x64);
struct Object_23 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
    u8 unknown_24[0x3C];
    float field_60;
};
static_assert(sizeof(Object_23) == 0x64);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 unknown_F[0x1];
};
static_assert(sizeof(Object_24) == 0x10);
struct EntityWarning {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(EntityWarning) == 0x84);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct StringListWarning {
    u8 unknown_0[0x70];
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(StringListWarning) == 0x78);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
#pragma pack(pop)
}
