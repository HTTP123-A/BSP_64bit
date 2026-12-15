// xsound4ed690e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound4ed690e {
#pragma pack(push, 1)
struct SceneRecord;
struct SceneEnvironmentSound;
struct ScenePropertyBag;
struct Object_5;
struct SoundStream;

struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct SceneEnvironmentSound {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(SceneEnvironmentSound) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_5 {
    u8 unknown_0[0x40];
    u32 field_40;
    u8 unknown_44[0xC];
    Ref<SoundStream> soundStream_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
#pragma pack(pop)
}
