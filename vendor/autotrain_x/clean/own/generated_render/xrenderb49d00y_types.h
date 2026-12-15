// xrenderb49d00y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb49d00y {
#pragma pack(push, 1)
struct LogicalVertexBuffer;
struct PhysicalVertexBuffer;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct D3D9Renderer;

struct LogicalVertexBuffer {
    u8 unknown_0[0x58];
    Ref<PhysicalVertexBuffer> physicalVertexBuffer_58;
    u8 unknown_5C[0x4];
    u32 field_60;
    s32 field_64;
    Ref<Object_7> field_68;
    s32 field_6C;
};
static_assert(sizeof(LogicalVertexBuffer) == 0x70);
struct PhysicalVertexBuffer {
    u32 table;
};
static_assert(sizeof(PhysicalVertexBuffer) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_8> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_7) == 0xD0);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct D3D9Renderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9Renderer) == 0x4);
#pragma pack(pop)
}
