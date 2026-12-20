// by hand: fix_menu, 15.12.2026; the judge: weak
#include "ha82c00_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha82c00 {
namespace {
// A82C00
void SoundSampleCache_ClearAndResetWord(SoundSampleCache* self) {
    auto* object = &self->field_4;
    Object_3 local{};
    for (;;) {
        auto* child_0 = object->field_4->field_0.get();
        auto* child_4 = object->field_4.get();
        local.field_0.address = addressOf(object);
        local.field_4.address = addressOf(child_0);
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (local.field_4.get() == child_4) {
            g_F8BBE4 = 0;
            return;
        }
        callVirtual(self, 2, {&local});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSampleCache_ClearAndResetWord), "auto_sound", "SoundSampleCache_ClearAndResetWord", GAME_MEMBER(SoundSampleCache_ClearAndResetWord)},
};
extern "C" const x32::Fn k3a_00A82C00 = GAME_MEMBER(SoundSampleCache_ClearAndResetWord); extern "C" void k3_00A82C00(x32::Cpu& c) { k3a_00A82C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
