// xsound5b81b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b81b0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct CallbackOwner;
struct VoiceSlot;
struct Object_6;
struct Object_7;
struct Object_8;
struct OwnedObjectList;
struct Object_11;
struct VoiceOwner;
struct Object_12;
struct Object_13;
struct Object_14;
struct Observer;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct CallbackOwner {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> observer_14;
};
static_assert(sizeof(CallbackOwner) == 0x18);
struct VoiceSlot {
    s32 words;
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
    String field_C;
    float field_14;
    CallbackOwner field_18;
};
static_assert(sizeof(VoiceSlot) == 0x30);
struct Object_6 {
    s32 field_0;
    Ref<Object_7> field_4;
    Ref<Object_8> field_8;
    String field_C;
    float field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct OwnedObjectList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OwnedObjectList) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct VoiceOwner {
    u8 unknown_0[0x8];
    u8 items_8[72];
    u8 unknown_50[0x4];
    OwnedObjectList field_54;
    Ref<Object_12> field_58;
    u8 unknown_5C[0x8];
    Object_11 field_64;
};
static_assert(sizeof(VoiceOwner) == 0x70);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_14 {
    Ref<Object_14> field_0;
    Ref<Object_14> field_4;
    Ref<VoiceSlot> voiceSlot_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
