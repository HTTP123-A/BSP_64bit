// xmenu4fa150_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4fa150 {
#pragma pack(push, 1)
struct Vector3f;
struct Session;
struct Object_3;
struct AirfieldCamera;
struct HudBomberScreen;
struct BomberViewCamera;
struct Object_7;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Session {
    s32 mode;
};
static_assert(sizeof(Session) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct AirfieldCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirfieldCamera) == 0x4);
struct HudBomberScreen {
    u8 unknown_0[0x14];
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(HudBomberScreen) == 0x24);
struct BomberViewCamera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BomberViewCamera) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
#pragma pack(pop)
}
