// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h94db80_calls.h"

namespace game::h94db80 {
namespace {
// 94DB80
bool NameMap_Contains(NameMap* self, u32 key) {
    MapIterator place{};
    auto* found = callVirtual<MapIterator*>(self, 3 /* Find */, {&place, key});
    const bool isEnd = callVirtual<bool>(found, 1 /* IsEnd */);
    exe::Walker_Destroy(&place.walker);
    return !isEnd;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::NameMap_Contains), "auto_mixed", "NameMap_Contains", GAME_MEMBER(NameMap_Contains)},
};
const bool installed = install(rows);
}  // namespace
}
