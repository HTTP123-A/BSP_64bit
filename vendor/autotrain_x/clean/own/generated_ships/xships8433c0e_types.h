// xships8433c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships8433c0e {
#pragma pack(push, 1)
struct Shipyard;
struct Object_2;
struct ScenePropertyBag;
struct MParatrooper;
struct CString;
struct SceneEntity;

struct Shipyard {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Shipyard) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct MParatrooper {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MParatrooper) == 0x4);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SceneEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEntity) == 0x4);
#pragma pack(pop)
}
