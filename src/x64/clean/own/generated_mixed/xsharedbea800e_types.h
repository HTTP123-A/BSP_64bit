// xsharedbea800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbea800e {
#pragma pack(push, 1)
struct ApplicationLoop;
struct Win32Platform;
struct TextQueue;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct GuiManager;
struct PhysicalDirectoryFactory;
struct FrameClock;
struct Object_12;
struct Renderer;
struct Object_14;

struct ApplicationLoop {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(ApplicationLoop) == 0x8);
struct Win32Platform {
    u8 unknown_0[0xC];
    u8 loopFinished;
    u8 field_D;
    u8 unknown_E[0x2];
    float vtable;
    u8 field_14;
    u8 unknown_15[0xF];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u8 unknown_34[0x8];
    float field_3C;
    u8 unknown_40[0x2];
    u8 field_42;
    u8 unknown_43[0x9];
    s32 field_4C;
    u32 field_50;
};
static_assert(sizeof(Win32Platform) == 0x54);
struct TextQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextQueue) == 0x4);
struct Object_3 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x1F];
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    u8 unknown_34[0x10];
    u8 field_44;
    u8 unknown_45[0x12B];
    u8 field_170;
    u8 unknown_171[0x3];
    TextQueue field_174;
    u8 unknown_178[0x8];
    u8 field_180;
    u8 unknown_181[0x3];
};
static_assert(sizeof(Object_3) == 0x184);
struct Object_5 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x14];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    Ref<Object_3> field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
    Ref<Object_5> field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x17];
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u8 unknown_34[0xC];
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 unknown_43[0x1];
};
static_assert(sizeof(Object_7) == 0x44);
struct Object_8 {
    u8 unknown_0[0x40];
    u8 field_40;
    u8 unknown_41[0x3];
};
static_assert(sizeof(Object_8) == 0x44);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct PhysicalDirectoryFactory {
    s32 actualManagerPublication01090aa0;
    s32 actualFactoryPublication0109dbe8;
};
static_assert(sizeof(PhysicalDirectoryFactory) == 0x8);
struct FrameClock {
    u8 unknown_0[0x50];
    s32 pauseSnapshot;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    u64 frequency;
    u8 paused;
    u8 fixedCounter;
    u8 unknown_6A[0x6];
    u64 increment;
    u32 syntheticCounter;
};
static_assert(sizeof(FrameClock) == 0x7C);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Renderer) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
