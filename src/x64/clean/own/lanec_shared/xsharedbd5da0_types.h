// xsharedbd5da0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedbd5da0 {
#pragma pack(push, 1)
struct StdioFileStream;
struct LuaObjectVector;
struct LuaObjectHolder;
struct VFS;

struct StdioFileStream {
    s32 vtable;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(StdioFileStream) == 0x10);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaObjectHolder {
    u8 unknown_0[0x4];
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaObjectHolder) == 0x8);
struct VFS {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(VFS) == 0x8);
#pragma pack(pop)
}
