// xmission6de4c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission6de4c0e {
#pragma pack(push, 1)
struct MarkerManager;
struct Object_2;
struct Object_3;
struct ObserverMember9348;
struct Observer;
struct AttackerHandle;
struct CommandClass;
struct Object_8;
struct Object_9;

struct MarkerManager {
    u8 unknown_0[0x20];
    u32 positionMarkerGroups;
};
static_assert(sizeof(MarkerManager) == 0x24);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct ObserverMember9348 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(ObserverMember9348) == 0x18);
struct Observer {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Observer) == 0x178);
struct AttackerHandle {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
    u16 field_18;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(AttackerHandle) == 0x1C);
struct CommandClass {
    u32 table;
};
static_assert(sizeof(CommandClass) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<CommandClass> commandClass_8;
};
static_assert(sizeof(Object_9) == 0xC);
#pragma pack(pop)
}
