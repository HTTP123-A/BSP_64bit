// xshared67e4b6m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared67e4b6m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared67e4b6m {
namespace {
// 67E4B6
// to be polished: plain form, because: leaves another value in esi
void enter_67E4B6(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = edi;
    memory<u8>(ebx - 0x3974EF3C) = u8(memory<u8>(ebx - 0x3974EF3C) + u8(eax));
    esi = word4;
    c.esp = entry + 4; return;
}

// 695530
void CallbackOwner_DetachAll(CallbackOwner* self) {
    auto* get = exe::ObserverLockOwner_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* object_5 = g_E198E4.get();
    auto* child_42 = object_5->field_4.get();
    for (;;) {
        auto* object_52 = g_E198E4.get();
        auto* child_8 = object_52->field_8.get();
        if (child_42 == child_8) break;
        auto* child_0 = child_42->field_0.get();
        if (child_0 && child_0->callbackOwner_8.get() == self) child_42->field_0.address = 0;
        child_42 = advance(child_42, 4);
    }
    ObserverEdgeArray observerEdgeArray{};
    observerEdgeArray.field_0.address = 0;
    observerEdgeArray.field_4 = 0;
    observerEdgeArray.field_8 = 0;
    exe::ObserverEdgeArray_ExchangeContents(&observerEdgeArray, &self->field_4);
    auto* child_02 = observerEdgeArray.field_0.get();
    auto* object = advance(child_02, observerEdgeArray.field_4 * 4);
    if (child_02 != object) {
        do {
            auto* child_03 = child_02->field_0.get();
            const s32 value_8 = child_03->field_8;
            exe::ObserverEdgeArray_Erase(child_03->field_4 + 4, child_03);
            exe::ObserverEdgeArray_Erase(value_8 + 4, child_03);
            callVirtual(child_03, 0, {1});
            child_02 = advance(child_02, 4);
        } while (child_02 != object);
        child_02 = observerEdgeArray.field_0.get();
    }
    if (child_02) exe::free(child_02);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_67E4B6), "auto_mixed", "sub_67E4B6", enter_67E4B6},
    {EXE_ROW(fn::other::BSP_CallbackOwner_DetachAll), "auto_mixed", "CallbackOwner_DetachAll", GAME_MEMBER(CallbackOwner_DetachAll)},
};
const bool installed = install(rows);
}  // namespace
}
