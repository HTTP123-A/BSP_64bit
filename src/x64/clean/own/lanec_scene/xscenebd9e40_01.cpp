// xscenebd9e40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd9e40_calls.h"

namespace game::xscenebd9e40 {
namespace {
// BD9E40
VFS* VfsOpenVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD9F30
VFS* VfsFileDateVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsOpenVisitor_ScalarDelete), "lanec_scene", "VfsOpenVisitor_ScalarDelete", GAME_MEMBER(VfsOpenVisitor_ScalarDelete)},
    {EXE_ROW(fn::scene::VfsFileDateVisitor_ScalarDelete), "lanec_scene", "VfsFileDateVisitor_ScalarDelete", GAME_MEMBER(VfsFileDateVisitor_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
