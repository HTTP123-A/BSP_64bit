// xshared6bb4f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6bb4f0e {
#pragma pack(push, 1)
struct ObjectArray58;
struct Object_2;
struct SessionMessage;
struct BitCursor;
struct AirOpsBlock;
struct FollowObserverMember;
struct Observer;
struct Object_8;
struct SaveWriter;
struct AirField;

struct ObjectArray58 {
    Ref<Object_2> field_0;
    u32 field_4;
};
static_assert(sizeof(ObjectArray58) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
};
static_assert(sizeof(SessionMessage) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct AirOpsBlock {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x2];
    s32 field_24;
};
static_assert(sizeof(AirOpsBlock) == 0x28);
struct FollowObserverMember {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(FollowObserverMember) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_8 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct SaveWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveWriter) == 0x4);
struct AirField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirField) == 0x4);
#pragma pack(pop)
}
