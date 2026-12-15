// xsound872670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound872670e {
#pragma pack(push, 1)
struct EffectSoundInstance;
struct SoundInstance;
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct Object_7;
struct ObjectHandle;

struct EffectSoundInstance {
    u8 unknown_0[0x1C];
    Ref<SoundInstance> soundInstance_1C;
};
static_assert(sizeof(EffectSoundInstance) == 0x20);
struct SoundInstance {
    u8 unknown_0[0x14];
    u8 changed;
    u8 unknown_15[0xB];
    float pitch;
};
static_assert(sizeof(SoundInstance) == 0x24);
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
struct Object_7 {
    u8 unknown_0[0x9C4];
    u8 field_9C4;
    u8 unknown_9C5[0x3];
};
static_assert(sizeof(Object_7) == 0x9C8);
struct ObjectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObjectHandle) == 0x4);
#pragma pack(pop)
}
