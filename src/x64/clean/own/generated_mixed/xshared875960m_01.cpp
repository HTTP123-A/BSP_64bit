// xshared875960m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared875960m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared875960m {
namespace {
// 875960
void TickSubList_UnlinkFromReceiver(TickSubList* self, Object_2* object) {
    auto* get = exe::PendingRegistry_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    exe::TickSubList_UnlinkNode(advance(self, 28), object);
    object->field_4 = 0;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 876B78
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_876B78(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TickSubList_UnlinkFromReceiver), "auto_mixed", "TickSubList_UnlinkFromReceiver", GAME_MEMBER(TickSubList_UnlinkFromReceiver)},
    {s32(game::exe::fn::shared::fn_876B78), "auto_mixed", "sub_876B78", enter_876B78},
};
const bool installed = install(rows);
}  // namespace
}
