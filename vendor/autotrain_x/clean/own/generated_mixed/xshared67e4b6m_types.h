// xshared67e4b6m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared67e4b6m {
#pragma pack(push, 1)
struct CallbackOwner;
struct ObserverEdgeArray;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct CallbackOwner {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(CallbackOwner) == 0x8);
struct ObserverEdgeArray {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ObserverEdgeArray) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    Ref<Object_7> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<CallbackOwner> callbackOwner_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
#pragma pack(pop)
}
