// xscenebb71f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb71f0_calls.h"

namespace game::xscenebb71f0 {
namespace {
// BB71F0
void STL_MpakDirectoryVector_Destroy(Object_1* self) {
    auto* mpakDirectoryRecord_4 = self->mpakDirectoryRecord_4.get();
    if (mpakDirectoryRecord_4) {
        auto* mpakDirectoryRecord_8 = self->mpakDirectoryRecord_8.get();
        for (; mpakDirectoryRecord_4 != mpakDirectoryRecord_8; mpakDirectoryRecord_4 += 5) {
            exe::MpakDirectoryRecord_Destroy(mpakDirectoryRecord_4, self);
        }
        exe::free(self->mpakDirectoryRecord_4);
    }
    self->mpakDirectoryRecord_4.address = 0;
    self->mpakDirectoryRecord_8.address = 0;
    self->field_C = 0;
}

// BB79E0
bool MpakProvider_RejectOperationDefault(u32, u32, u32, u32) {
    return false;
}

x32::Rep rows[] = {
    {0xBB71F0, "lanec_scene", "STL_MpakDirectoryVector_Destroy", GAME_MEMBER(STL_MpakDirectoryVector_Destroy)},
    {0xBB79E0, "lanec_scene", "MpakProvider_RejectOperationDefault", GAME_STDCALL(MpakProvider_RejectOperationDefault)},
};
const bool installed = install(rows);
}  // namespace
}
