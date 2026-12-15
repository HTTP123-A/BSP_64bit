// xmenu55c5a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu55c5a0e {
#pragma pack(push, 1)
struct GuiScroller;
struct ControlBindingScreen;
struct Object_4;
struct LuaStateOwner;
struct InputSettings;
struct GuiWidget;
struct Object_8;
struct Object_9;
struct Object_10;
struct SizedStoragePool;
struct WeatherFloatMap;
struct Object_13;
struct LuaReader;
struct LuaObject;
struct InputConfiguration;
struct Object_16;
struct MenuPromptScreen;
struct Object_19;
struct Object_20;
struct GuiManager;
struct Object_22;
struct HudLimboScreen;
struct Object_24;
struct Object_25;
struct InGameHudRoot;
struct FrontEndManager;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct ControlBindingScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    float field_10;
    Ref<GuiWidget> guiWidget_14;
    u8 unknown_18[0x4];
    Ref<GuiWidget> guiWidget_1C;
    Ref<Object_9> field_20;
    Ref<GuiWidget> guiWidget_24;
    u8 unknown_28[0x10];
    u8 field_38;
    u8 unknown_39[0x3];
    String field_3C;
    u8 unknown_44[0xA0];
    u8 field_E4;
    u8 unknown_E5[0x77];
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    s32 field_168;
    s32 field_16C;
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x8];
    u8 field_180;
    u8 unknown_181[0x3];
    s32 field_184;
    u8 unknown_188[0x8];
    Ref<Object_13> field_190;
    GuiScroller field_194;
    u8 unknown_198[0x4];
    u8 field_19C;
    u8 unknown_19D[0x53];
    Ref<Object_20> field_1F0;
    Ref<Object_19> field_1F4;
    Ref<Object_19> field_1F8;
    u8 unknown_1FC[0x4];
    Ref<Object_19> field_200;
    Ref<Object_25> field_204;
};
static_assert(sizeof(ControlBindingScreen) == 0x208);
struct Object_4 {
    Ref<Object_8> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct InputSettings {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u8 unknown_1C[0x5C];
    LuaStateOwner field_78;
};
static_assert(sizeof(InputSettings) == 0x7C);
struct GuiWidget {
    u32 table;
    Ref<Ref<GuiWidget>> head;
    Ref<GuiWidget> size;
    u8 unknown_C[0x108];
    float field_114;
};
static_assert(sizeof(GuiWidget) == 0x118);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x150];
    Ref<GuiWidget> guiWidget_150;
};
static_assert(sizeof(Object_9) == 0x154);
struct Object_10 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct WeatherFloatMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeatherFloatMap) == 0x4);
struct Object_13 {
    u8 unknown_0[0x70];
    Ref<GuiWidget> guiWidget_70;
};
static_assert(sizeof(Object_13) == 0x74);
struct LuaReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReader) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    LuaReader owned;
    u8 unknown_18[0x24];
    LuaStateOwner accuracy40percentRange;
};
static_assert(sizeof(LuaObject) == 0x40);
struct InputConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputConfiguration) == 0x4);
struct Object_16 {
    u8 unknown_0[0x3C];
    InputConfiguration field_3C;
    u8 unknown_40[0x594];
    s32 field_5D4;
    u8 unknown_5D8[0x47];
    u8 field_61F;
};
static_assert(sizeof(Object_16) == 0x620);
struct MenuPromptScreen {
    u8 unknown_0[0x284];
    s32 field_284;
};
static_assert(sizeof(MenuPromptScreen) == 0x288);
struct Object_19 {
    u8 unknown_0[0x70];
    Ref<Object_20> field_70;
    u8 unknown_74[0x64];
    u32 field_D8;
    u8 unknown_DC[0x14];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_19) == 0xF4);
struct Object_20 {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(Object_20) == 0xDC);
struct GuiManager {
    u8 unknown_0[0x5C];
    float pointer;
};
static_assert(sizeof(GuiManager) == 0x60);
struct Object_22 {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> inGameHudRoot_40;
};
static_assert(sizeof(Object_22) == 0x44);
struct HudLimboScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> page;
    Ref<GuiWidget> stateText;
    Ref<GuiWidget> samples;
    s32 state;
    float swap;
};
static_assert(sizeof(HudLimboScreen) == 0x1C);
struct Object_24 {
    u8 unknown_0[0x2C];
    s32 field_2C;
    float field_30;
};
static_assert(sizeof(Object_24) == 0x34);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
#pragma pack(pop)
}
