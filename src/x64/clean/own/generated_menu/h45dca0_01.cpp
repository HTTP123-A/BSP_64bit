// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h45dca0_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h45dca0 {
namespace {
// 45DCA0
MovieTrack* EngineMovie_FindCameraTrack(EngineMovie* self) {
    u32 value = 0u;
    String string{};
    for (;;) {
        auto* child_68 = self->field_68.get();
        if (!child_68 || value >= u32(self->field_6C - s32(addressOf(child_68)) >> 2)) return nullptr;
        checked::checkIndex<4>(advance(self, 100), value);
        auto* copyName = exe::MovieTrack_CopyName(self->field_68.get()[s32(value)], &string);
        const s32 value_4 = copyName->field_4;
        bool yes{};
        if (value_4 == 0) {
            yes = false;
        }
        else {
            yes = exe::stricmp(value_4, kText_CameraPosition_01) == 0;
        }
        string.destroy();
        if (yes) {
            checked::checkIndex<4>(advance(self, 100), value);
            return self->field_68.get()[s32(value)].get();
        }
        ++value;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_EngineMovie_FindCameraTrack), "auto_menu", "EngineMovie_FindCameraTrack", GAME_MEMBER(EngineMovie_FindCameraTrack)},
};
extern "C" const x32::Fn k3a_0045DCA0 = GAME_MEMBER(EngineMovie_FindCameraTrack); extern "C" void k3_0045DCA0(x32::Cpu& c) { k3a_0045DCA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
