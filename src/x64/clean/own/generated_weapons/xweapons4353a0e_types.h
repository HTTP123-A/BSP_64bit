// xweapons4353a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4353a0e {
#pragma pack(push, 1)
struct TargetObserver;
struct BombViewCamera;

struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct BombViewCamera {
    u8 unknown_0[0x384];
    TargetObserver field_384;
};
static_assert(sizeof(BombViewCamera) == 0x388);
#pragma pack(pop)
}
