// xshared4b4eb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4b4eb0e {
#pragma pack(push, 1)
struct Singleton00E19A64;
struct Singleton00F8998C;
struct BSP;
struct FrameJobOwner;
struct ParentList;
struct ObserverLink;
struct Observer;
struct ControlledListener;
struct RenderWorldViewJob;
struct Object_10;
struct RenderCameraUpdateJob;
struct Object_12;
struct GameSingleton;
struct RenderResources;

struct Singleton00E19A64 {
    s32 field_0;
};
static_assert(sizeof(Singleton00E19A64) == 0x4);
struct Singleton00F8998C {
    s32 field_0;
};
static_assert(sizeof(Singleton00F8998C) == 0x4);
struct BSP {
    u8 unknown_0[0x4];
    s32 order;
};
static_assert(sizeof(BSP) == 0x8);
struct FrameJobOwner {
    s32 field_0;
};
static_assert(sizeof(FrameJobOwner) == 0x4);
struct ParentList {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ParentList) == 0xC);
struct ObserverLink {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Observer> object;
};
static_assert(sizeof(ObserverLink) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct ControlledListener {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlledListener) == 0x4);
struct RenderWorldViewJob {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderWorldViewJob) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct RenderCameraUpdateJob {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderCameraUpdateJob) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GameSingleton {
    s32 field_0;
    u8 unknown_4[0x40];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(GameSingleton) == 0x48);
struct RenderResources {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderResources) == 0x4);
#pragma pack(pop)
}
