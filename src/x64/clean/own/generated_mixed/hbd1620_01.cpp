// by hand: fix_network, 15.12.2026; the judge: weak
#include "hbd1620_calls.h"

namespace game::hbd1620 {
namespace {
// BD1620
void GameAllocator_ReturnBlock(GameAllocator* self, s32 arg1, s32 arg2) {
    Object_3& local = argumentObject<Object_3>(1);
    const s32 value_4 = local.field_4;
    if (value_4 != 0) {
        release(pointer<void>(local.field_0));
        return;
    }
    if (g_1090AA4 != 0) return;
    auto* object = &self->field_B89A98;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    exe::GameAllocator_PushFreeBlock(advance(self, 4), &local, value_4);
    --object->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object});
}

x32::Rep rows[] = {
    {0xBD1620, "auto_mixed", "GameAllocator_ReturnBlock", GAME_MEMBER(GameAllocator_ReturnBlock)},
};
const bool installed = install(rows);
}  // namespace
}
