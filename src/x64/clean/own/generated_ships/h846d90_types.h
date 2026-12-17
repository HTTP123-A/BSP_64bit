#pragma once
#include "../auto/auto_containers.h"

namespace game::h846d90 {
#pragma pack(push, 1)
struct Observer;
struct WarningManager;
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x3];
    s32 entries;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(SessionMessage) == 0x28);
struct UnitClass {
    u8 unknown_0[0x70];
    s32 number;
};
struct LegacyString { u32 words[7]; };                                    // std::string of the library
struct Stock {                                                            // the units of one class, and the names they get in turn
    u8 unknown_0[0x4];
    Ref<UnitClass> unitClass;
    u8 unknown_8[0x4];
    Vector<LegacyString> names;
    u32 nextName;
};
static_assert(sizeof(Stock) == 0x20);
struct ObserverLink {
    u8 unknown_0[0x14];
    Ref<Observer> observer;
};
struct LaunchSlot {
    u8 unknown_0[0x4];
    s32 state;
    Ref<UnitClass> unitClass;
    u8 unknown_C[0x4];
    LegacyString name;
    u8 unknown_2C[0x8];
    ObserverLink target;
};
static_assert(sizeof(LaunchSlot) == 0x4C);
struct Shipyard {
    u8 unknown_0[0x770];
    Vector<Stock> stocks;
    u8 unknown_780[0x10];
    Vector<LaunchSlot> slots;
    Ref<void> field_7A0;
};
static_assert(sizeof(Shipyard) == 0x7A4);
#pragma pack(pop)
}
