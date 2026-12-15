// xnetwork688c70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork688c70e {
#pragma pack(push, 1)
struct MultiMenu;
struct Session;
struct Object_4;
struct Game;
struct GuiManager;
struct Object_6;
struct Object_7;
struct MultiErrorScreen;
struct XenonSystemManager;
struct Object_10;
struct FileBlock;
struct MultiGlobals;
struct MultiMainMenuScreen;
struct SizedStoragePool;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Bad_alloc_std;
struct Observer;
struct Object_23;
struct Object_24;
struct SessionMessage;
struct Object_26;
struct Object_27;
struct BitCursor;
struct VehicleClass;
struct InGameInterface;
struct Object_31;

struct MultiMenu {
    u8 unknown_0[0x20];
    s32 board;
    u8 unknown_24[0x18];
    u8 field_3C;
    u8 unknown_3D[0x3];
    Ref<Object_16> field_40;
    Ref<Object_17> field_44;
    Ref<Object_18> field_48;
    Ref<Object_19> field_4C;
    Ref<MultiErrorScreen> multiErrorScreen_50;
    Ref<Object_10> field_54;
    u32 field_58;
    Ref<s32> field_5C;
    s32 field_60;
};
static_assert(sizeof(MultiMenu) == 0x64);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_4 {
    u8 field_0;
};
static_assert(sizeof(Object_4) == 0x1);
struct Game {
    u8 unknown_0[0x1EF0];
    Session session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x8];
    Object_4 onlineName;
    u8 unknown_1FF1[0x19B];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct MultiErrorScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiErrorScreen) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x128];
    u8 field_128;
    u8 unknown_129[0x3];
};
static_assert(sizeof(XenonSystemManager) == 0x12C);
struct Object_10 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct FileBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FileBlock) == 0x4);
struct MultiGlobals {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiGlobals) == 0x4);
struct MultiMainMenuScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMainMenuScreen) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_24) == 0x1C);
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
    s32 field_28;
    s32 position;
};
static_assert(sizeof(SessionMessage) == 0x30);
struct Object_26 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_26) == 0x50);
struct Object_27 {
    u8 unknown_0[0x4];
    Ref<VehicleClass> vehicleClass_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(Object_27) == 0x14);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct InGameInterface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameInterface) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
#pragma pack(pop)
}
