// xshared4bfa40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4bfa40e {
#pragma pack(push, 1)
struct FrameJobPool;
struct FrameJobOwner;
struct ObserverSlot;
struct CriticalSection;
struct MissionEntityLock;
struct ProfilerScope;
struct Profiler;
struct SessionMessageRoot;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Record14;
struct Object_14;

struct FrameJobPool {
    s32 field_0;
};
static_assert(sizeof(FrameJobPool) == 0x4);
struct FrameJobOwner {
    s32 field_0;
    FrameJobPool field_4;
    u8 unknown_8[0x10];
    s32 field_18;
};
static_assert(sizeof(FrameJobOwner) == 0x1C);
struct ObserverSlot {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(ObserverSlot) == 0x18);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct MissionEntityLock {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(MissionEntityLock) == 0x8);
struct ProfilerScope {
    s32 field_0;
};
static_assert(sizeof(ProfilerScope) == 0x4);
struct Profiler {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Profiler) == 0x4);
struct SessionMessageRoot {
    s32 slots;
    u8 unknown_4[0x14];
    u8 release;
    u8 unknown_19[0x3];
    u32 field_1C;
};
static_assert(sizeof(SessionMessageRoot) == 0x20);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Record14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Record14) == 0x14);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
#pragma pack(pop)
}
