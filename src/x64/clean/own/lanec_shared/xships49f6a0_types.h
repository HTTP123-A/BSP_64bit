// xships49f6a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships49f6a0 {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct ShipPart;
struct PointEffect;
struct Soldier;
struct ClassEntity37;
struct SessionMessage83;
struct BitCursor;
struct SessionMessage19;
struct PointerSlot;
struct Object_14;
struct ParentList;
struct ObserverHandleDerived;
struct Object_17;
struct Observer;
struct GameList;
struct Object_20;
struct Object_21;
struct GameParticipantPairs;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_4> field_10;
    u32 field_14;
};
static_assert(sizeof(Length_error_std) == 0x18);
struct Object_2 {
    u32 field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0xC];
    u32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct ShipPart {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x160];
    Ref<PointEffect> pointEffect_188;
};
static_assert(sizeof(ShipPart) == 0x18C);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Soldier {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Soldier) == 0x4);
struct ClassEntity37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ClassEntity37) == 0x4);
struct SessionMessage83 {
    s32 field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(SessionMessage83) == 0x14);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage19 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage19) == 0x4);
struct PointerSlot {
    s32 field_0;
};
static_assert(sizeof(PointerSlot) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct ParentList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParentList) == 0x4);
struct ObserverHandleDerived {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverHandleDerived) == 0x18);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct GameList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameList) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_20) == 0x1C);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct GameParticipantPairs {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameParticipantPairs) == 0x4);
#pragma pack(pop)
}
