// by hand: fix_network, 15.12.2026; the judge: weak
#include "hbd1620_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_GameAllocator_ReturnBlock), "auto_mixed", "GameAllocator_ReturnBlock", GAME_MEMBER(GameAllocator_ReturnBlock)},
};
extern "C" const x32::Fn k3a_00BD1620 = GAME_MEMBER(GameAllocator_ReturnBlock); extern "C" void k3_00BD1620(x32::Cpu& c) { k3a_00BD1620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
