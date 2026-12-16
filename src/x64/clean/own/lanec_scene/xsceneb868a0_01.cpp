// xsceneb868a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb868a0_calls.h"

namespace game::xsceneb868a0 {
namespace {
// B868A0
void ResourceItem_NoOp_PopFour(u32) {

}

// B86900
ResourceItem* function_B86900(ResourceItem* self, u32 arg1) {
    self->table = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B86990
UnknownResourceItem* UnknownResourceItem_ScalarDeletingDestructor(UnknownResourceItem* self, u32 arg1) {
    self->field_0 = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ResourceItem_NoOp_PopFour), "lanec_scene", "ResourceItem_NoOp_PopFour", GAME_STDCALL(ResourceItem_NoOp_PopFour)},
    {EXE_ROW(fn::scene::function_B86900), "lanec_scene", "function_B86900", GAME_MEMBER(function_B86900)},
    {EXE_ROW(fn::scene::UnknownResourceItem_ScalarDeletingDestructor), "lanec_scene", "UnknownResourceItem_ScalarDeletingDestructor", GAME_MEMBER(UnknownResourceItem_ScalarDeletingDestructor)},
};
const bool installed = install(rows);
}  // namespace
}
