// xweapons8562a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons8562a0e {
#pragma pack(push, 1)
struct ObserverLink;
struct TargetObserver;
struct TorpedoProjectile;
struct SessionMessage;
struct Object_6;
struct Object_5;
struct Observer;
struct Object_8;

struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct TorpedoProjectile {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0xD0];
    s32 field_3E4;
    u8 unknown_3E8[0xFC];
    ObserverLink field_4E4;
    u8 unknown_4E8[0x14];
    TargetObserver field_4FC;
};
static_assert(sizeof(TorpedoProjectile) == 0x500);
struct SessionMessage {
    u8 unknown_0[0x120];
    float field_120;
    u8 unknown_124[0x4];
    u16 field_128;
    u8 unknown_12A[0x2];
};
static_assert(sizeof(SessionMessage) == 0x12C);
struct Object_6 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_5 {
    u8 unknown_0[0x46C];
    float field_46C;
    u8 unknown_470[0x74];
    Object_6 field_4E4;
};
static_assert(sizeof(Object_5) == 0x4FC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
