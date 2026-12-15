// xrenderb1d0b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb1d0b0 {
#pragma pack(push, 1)
struct CriticalSection;
struct RenderBatchSingleton;
struct RenderLabelLock;
struct D3D9Renderer;
struct Object_5;
struct Object_6;

struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct RenderBatchSingleton {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(RenderBatchSingleton) == 0x8);
struct RenderLabelLock {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(RenderLabelLock) == 0x8);
struct D3D9Renderer {
    u8 unknown_0[0x1990];
    Ref<Object_6> field_1990;
    u8 unknown_1994[0x18];
    u8 field_19AC;
    u8 unknown_19AD[0x3];
};
static_assert(sizeof(D3D9Renderer) == 0x19B0);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
