// xscenebd9f50_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebd9f50_calls.h"

namespace game::xscenebd9f50 {
namespace {
// BD9F50
VFS* VfsExistsVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD9F70
VFS* VfsFlaggedExistsVisitor_ScalarDelete(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BE2740
bool AllocationStats_ReturnFalse() {
    return false;
}

// BE3150
void FrameJobPool_Dispatch(FrameJobOwner* self, s32 arg1) {
    exe::FrameJobScope_Enter();
    self->field_18 = 1;
    if (u8(arg1) == 0) {
        for (s32 i = 0; i < self->field_14; ++i) callVirtual(self->field_10.get()[i].get(), 1);
    }
    else {
        exe::FrameJobPool_WakeWorkers(self);
        if (self->field_14 > 0) {
            const s32 global_CE22CC = g_CE22CC;
            s32 value = 0;
            do {
                call(u32(global_CE22CC), 0, {self->field_4.get()[value]});
                ++value;
            } while (value < self->field_14);
        }
    }
    exe::FrameJobPool_DrainAndWait(self);
    self->field_18 = 0;
    exe::FrameJobScope_Leave();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VfsExistsVisitor_ScalarDelete), "lanec_scene", "VfsExistsVisitor_ScalarDelete", GAME_MEMBER(VfsExistsVisitor_ScalarDelete)},
    {EXE_ROW(fn::scene::VfsFlaggedExistsVisitor_ScalarDelete), "lanec_scene", "VfsFlaggedExistsVisitor_ScalarDelete", GAME_MEMBER(VfsFlaggedExistsVisitor_ScalarDelete)},
    {EXE_ROW(fn::scene::AllocationStats_ReturnFalse), "lanec_scene", "AllocationStats_ReturnFalse", GAME_STDCALL(AllocationStats_ReturnFalse)},
    {EXE_ROW(fn::scene::FrameJobPool_Dispatch), "lanec_scene", "FrameJobPool_Dispatch", GAME_MEMBER(FrameJobPool_Dispatch)},
};
const bool installed = install(rows);
}  // namespace
}
