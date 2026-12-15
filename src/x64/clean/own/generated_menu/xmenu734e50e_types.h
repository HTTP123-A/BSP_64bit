// xmenu734e50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu734e50e {
#pragma pack(push, 1)
struct NarrativeList;
struct NarrativeEntry;
struct Object_4;
struct Object_5;
struct CountdownCallbackHolder;
struct NarrativeCallbackHolder;
struct MissionNarrative;
struct LuaArgsHolder;
struct Object_10;
struct Object_11;
struct HudPanel;
struct SizedStoragePool;
struct Object_14;
struct SingletonLifetime;
struct Object_16;
struct Object_17;
struct MovieDecoder;
struct Object_19;
struct FontRegistry;
struct FingerprintPayload;
struct GuiManager;
struct CharacterString;
struct Logic_error_std;
struct Object_25;
struct HardwareInfo;
struct Object_26;
struct Localization;
struct MissionLuaHost;
struct Narrative;

struct NarrativeList {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(NarrativeList) == 0xC);
struct NarrativeEntry {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(NarrativeEntry) == 0x18);
struct Object_4 {
    Ref<Object_14> field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_5>> field_4;
    u8 unknown_8[0x4];
    String field_C;
    String field_14;
    s32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct CountdownCallbackHolder {
    s32 field_0;
};
static_assert(sizeof(CountdownCallbackHolder) == 0x4);
struct NarrativeCallbackHolder {
    s32 field_0;
};
static_assert(sizeof(NarrativeCallbackHolder) == 0x4);
struct MissionNarrative {
    s32 field_0;
    NarrativeList field_4;
    CountdownCallbackHolder field_10;
    u8 field_14;
    u8 unknown_15[0x3];
    s32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    String field_2C;
    s32 field_34;
    NarrativeCallbackHolder field_38;
    u8 field_3C;
    u8 unknown_3D[0x7];
    float field_44;
    float field_48;
    String field_4C;
    s32 field_54;
};
static_assert(sizeof(MissionNarrative) == 0x58);
struct LuaArgsHolder {
    float field_0;
};
static_assert(sizeof(LuaArgsHolder) == 0x4);
struct Object_10 {
    u8 unknown_0[0x1A08];
    Ref<MissionLuaHost> missionLuaHost_1A08;
    u8 unknown_1A0C[0x7E4];
    float field_21F0;
};
static_assert(sizeof(Object_10) == 0x21F4);
struct Object_11 {
    u8 unknown_0[0x58];
    Ref<HudPanel> hudPanel_58;
    u8 unknown_5C[0x48];
    Ref<Narrative> narrative_A4;
};
static_assert(sizeof(Object_11) == 0xA8);
struct HudPanel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudPanel) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_14 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_16> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_16 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct MovieDecoder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieDecoder) == 0x4);
struct Object_19 {
    u8 items_0[1];
};
static_assert(sizeof(Object_19) == 0x1);
struct FontRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FontRegistry) == 0x4);
struct FingerprintPayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FingerprintPayload) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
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
struct Object_25 {
    Ref<HardwareInfo> hardwareInfo_0;
    Ref<String> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct HardwareInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HardwareInfo) == 0x4);
struct Object_26 {
    s32 field_0;
    String field_4;
    u8 field_C;
    u32 field_D;
    u8 unknown_11[0x3FB];
    u16 field_40C;
    u32 field_40E;
    u8 unknown_412[0x1FFA];
    u16 field_240C;
    u32 field_240E;
    u8 unknown_2412[0x1FFA];
    u16 field_440C;
    u32 field_440E;
    u8 unknown_4412[0x1FFA];
    u16 field_640C;
    u32 field_640E;
    u8 unknown_6412[0x1FFA];
    u16 field_840C;
    u32 field_840E;
    u8 unknown_8412[0x1FFA];
    u16 field_A40C;
    u32 field_A40E;
    u8 unknown_A412[0x1FFA];
    HardwareInfo field_C40C;
    s32 field_C410;
    u8 unknown_C414[0xC];
    s32 field_C420;
    s32 field_C424;
    s32 field_C428;
};
static_assert(sizeof(Object_26) == 0xC42C);
struct Localization {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Localization) == 0x4);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
struct Narrative {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Narrative) == 0x4);
#pragma pack(pop)
}
