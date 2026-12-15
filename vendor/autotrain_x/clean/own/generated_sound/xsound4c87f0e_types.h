// xsound4c87f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound4c87f0e {
#pragma pack(push, 1)
struct StreamedDialogRecord;
struct Object_3;
struct Game;
struct Object_5;
struct FrontEndScreen;
struct InputManager;
struct SceneMusicTrack;
struct RefCountedPointerSlot;
struct SceneProperty;
struct Object_11;
struct ScenePropertyBag;
struct Interface;
struct StreamedDialogManager;
struct Object_15;
struct SoundSampleCache;

struct StreamedDialogRecord {
    u8 unknown_0[0x8];
    String field_8;
    Ref<Object_3> field_10;
};
static_assert(sizeof(StreamedDialogRecord) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Game {
    u8 unknown_0[0x7184];
    u8 field_7184;
    u8 unknown_7185[0x3];
};
static_assert(sizeof(Game) == 0x7188);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct SceneMusicTrack {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneMusicTrack) == 0x10);
struct RefCountedPointerSlot {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerSlot) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
};
static_assert(sizeof(SceneProperty) == 0x8);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Interface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Interface) == 0x4);
struct StreamedDialogManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamedDialogManager) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
