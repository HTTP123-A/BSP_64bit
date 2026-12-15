// by hand: fix_network, 15.12.2026; the judge: proven
#include "hbd1570_calls.h"

namespace game::hbd1570 {
namespace {
// BD1570
GameAllocator* GameAllocator_Construct(GameAllocator* self) {
    self->field_0 = kTable_GameAllocator;
    exe::GameAllocator_InitBins(advance(self, 4));
    auto* object = &self->field_B89A98;
    call(imported(kImport_InitializeCriticalSection), 0, {object});
    object->field_18 = 0;
    self->field_B89A94 = 0;
    return self;
}

x32::Rep rows[] = {
    {0xBD1570, "auto_mixed", "GameAllocator_Construct", GAME_MEMBER(GameAllocator_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
