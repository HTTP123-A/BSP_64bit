// xrenderb1c8c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb1c8c0e {
#pragma pack(push, 1)
struct RenderEntries;
struct CriticalSection;
struct RenderBatchLock;
struct RenderLabelLock;
struct RenderCommandContext;
struct Object_6;
struct Object_7;
struct Object_8;
struct RenderBatchPool;
struct Object_10;
struct Object_11;
struct RenderBatch;
struct Object_13;

struct RenderEntries {
    Ref<RenderEntries> renderEntries_0[2];
};
static_assert(sizeof(RenderEntries) == 0x8);
struct CriticalSection {
    s32 field_0;
};
static_assert(sizeof(CriticalSection) == 0x4);
struct RenderBatchLock {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(RenderBatchLock) == 0x8);
struct RenderLabelLock {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RenderLabelLock) == 0x8);
struct RenderCommandContext {
    s32 storage;
    u8 unknown_4[0x4];
    Ref<Object_6> field_8;
    Ref<Object_7> scene;
    u8 unknown_10[0x4];
    Ref<Object_8> target;
};
static_assert(sizeof(RenderCommandContext) == 0x18);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct RenderBatchPool {
    Ref<Object_13> field_0;
    s32 field_4;
};
static_assert(sizeof(RenderBatchPool) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct RenderBatch {
    s32 begin;
};
static_assert(sizeof(RenderBatch) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
