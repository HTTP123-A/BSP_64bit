// xshared657465m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared657465m {
#pragma pack(push, 1)
struct Object_2;
struct HudSupportManagerScreen;
struct Object_3;
struct Observer;

struct Object_2 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct HudSupportManagerScreen {
    u8 unknown_0[0x208];
    Object_2 field_208;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x220);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
