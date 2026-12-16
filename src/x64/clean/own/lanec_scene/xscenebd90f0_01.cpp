// xscenebd90f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd90f0_calls.h"

namespace game::xscenebd90f0 {
namespace {
// BD90F0
u8 VfsExistsVisitor_ReadResultByte(VFS* self) {
    return self->field_4;
}

// BD9160
u8 VfsFlaggedExistsVisitor_ReadResultByte(VFS* self) {
    return self->field_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsExistsVisitor_ReadResultByte), "lanec_scene", "VfsExistsVisitor_ReadResultByte", GAME_MEMBER(VfsExistsVisitor_ReadResultByte)},
    {EXE_ROW(fn::scene::VfsFlaggedExistsVisitor_ReadResultByte), "lanec_scene", "VfsFlaggedExistsVisitor_ReadResultByte", GAME_MEMBER(VfsFlaggedExistsVisitor_ReadResultByte)},
};
const bool installed = install(rows);
}  // namespace
}
