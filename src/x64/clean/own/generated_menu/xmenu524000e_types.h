// xmenu524000e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu524000e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Observer;
struct Object_4;
struct HudUnitPickScreen;
struct SessionMessage;
struct Entity;
struct Object_8;
struct Session;
struct Plane;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct ObserverHandleDerived;
struct ObserverHandle;
struct ObserverEndpoint;
struct CallbackOwner;
struct Object_23;
struct Unknown;
struct Object_24;
struct Object_25;

struct Object_1 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_1) == 0x18);
struct Object_2 {
    u8 items_0[24];
    u32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct HudUnitPickScreen {
    u8 unknown_0[0xB0];
    s32 field_B0;
};
static_assert(sizeof(HudUnitPickScreen) == 0xB4);
struct SessionMessage {
    u16 vtable;
    u16 shipyardLaunch7a;
    s32 field_4;
    float mode;
    float source;
    float kind;
    float sender;
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SessionMessage) == 0x20);
struct Entity {
    u8 unknown_0[0xC8];
    u8 worldIsFresh;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(Entity) == 0x104);
struct Object_8 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x3];
};
static_assert(sizeof(Object_8) == 0x19C8);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Plane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Plane) == 0x4);
struct Object_11 {
    u8 unknown_0[0xF0];
    float field_F0;
    u8 unknown_F4[0x4];
    float field_F8;
    u8 field_FC;
    u8 unknown_FD[0x3];
};
static_assert(sizeof(Object_11) == 0x100);
struct Object_12 {
    u8 unknown_0[0x210];
    float field_210;
};
static_assert(sizeof(Object_12) == 0x214);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct ObserverHandleDerived {
    s32 field_0;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(ObserverHandleDerived) == 0x1C);
struct ObserverHandle {
    s32 vtable;
    u8 unknown_4[0x14];
    u32 field_18;
};
static_assert(sizeof(ObserverHandle) == 0x1C);
struct ObserverEndpoint {
    s32 field_0;
};
static_assert(sizeof(ObserverEndpoint) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_23 {
    Ref<Object_25> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x4];
    ObserverEndpoint field_8;
    u8 unknown_C[0xC];
    CallbackOwner field_18;
    u8 unknown_1C[0x20];
    u32 field_3C;
    u8 unknown_40[0x8];
    s32 field_48;
    u8 unknown_4C[0x70];
    s32 cursor;
    u8 unknown_C0[0x8];
    Ref<Object_24> field_C8;
    Ref<Object_24> field_CC;
    Ref<Object_24> field_D0;
    u8 unknown_D4[0x8];
    Object_23 sounds;
};
static_assert(sizeof(Unknown) == 0xE4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
#pragma pack(pop)
}
