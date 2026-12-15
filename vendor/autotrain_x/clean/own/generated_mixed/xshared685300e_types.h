// xshared685300e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared685300e {
#pragma pack(push, 1)
struct Object_2;
struct LogoSequence;
struct LuaStateOwner;
struct SizedStoragePool;
struct ObserverEndpoint;
struct Object_7;
struct Object_8;
struct CriticalSection;
struct ObserverLockOwner;
struct ObserverDispatchOwner;
struct Observer;
struct GuiElement;
struct SingletonBase;
struct Object_15;
struct ObjectHandle;
struct Object_17;
struct Object_18;
struct Game;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<char> luaObject_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct LogoSequence {
    u8 unknown_0[0x40];
    u32 field_40;
    u8 unknown_44[0xC];
    Object_2 field_50;
    s32 field_60;
};
static_assert(sizeof(LogoSequence) == 0x64);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ObserverEndpoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverEndpoint) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct ObserverLockOwner {
    s32 field_0;
    CriticalSection field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(ObserverLockOwner) == 0x14);
struct ObserverDispatchOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(ObserverDispatchOwner) == 0x14);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct GuiElement {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiElement) == 0x4);
struct SingletonBase {
    s32 vtable;
};
static_assert(sizeof(SingletonBase) == 0x4);
struct Object_15 {
    u8 unknown_0[0x1F8];
    s32 field_1F8;
};
static_assert(sizeof(Object_15) == 0x1FC);
struct ObjectHandle {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(ObjectHandle) == 0x178);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
