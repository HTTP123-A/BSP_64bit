// xweapons429b00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons429b00e {
#pragma pack(push, 1)
struct VoiceDataPayload;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct ObserverRef;
struct Observer;

struct VoiceDataPayload {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VoiceDataPayload) == 0x4);
struct Object_2 {
    Ref<Object_2> field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_4> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    Ref<Object_6> field_0;
    s32 field_4;
    Object_4 field_8;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    Ref<Object_6> field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_6> field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_8) == 0xC);
struct ObserverRef {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverRef) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
