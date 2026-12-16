// xsharedbd5da0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbd5da0_calls.h"

namespace game::xsharedbd5da0 {
namespace {
// BD5DA0
StdioFileStream* function_BD5DA0(StdioFileStream* self, u32 arg1) {
    self->vtable = kTable_StdioFileStream;
    exe::function_BF8081(self->field_C);
    self->vtable = kTable_PlayerProfile;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD7A30
s32 function_BD7A30(LuaObjectHolder* self) {
    return exe::LuaObjectVector_PopBack(&self->field_4);
}

// BD9040
bool VfsOpenVisitor_HasStream(VFS* self) {
    return self->field_4 != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_BD5DA0), "lanec_shared", "function_BD5DA0", GAME_MEMBER(function_BD5DA0)},
    {EXE_ROW(fn::shared::function_BD7A30), "lanec_shared", "function_BD7A30", GAME_MEMBER(function_BD7A30)},
    {EXE_ROW(fn::shared::VfsOpenVisitor_HasStream), "lanec_shared", "VfsOpenVisitor_HasStream", GAME_MEMBER(VfsOpenVisitor_HasStream)},
};
const bool installed = install(rows);
}  // namespace
}
