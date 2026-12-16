// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h846d90_calls.h"

namespace game::h846d90 {
namespace {
// 846D90
void Shipyard_LaunchSlot(Shipyard* self, s32 peer, s32 number, bool withTarget) {
    LaunchSlot& slot = self->slots[number];
    Stock* stock = nullptr;                                               // the game has one for every class it builds
    for (Stock& s : self->stocks) {
        if (s.unitClass.get() != slot.unitClass.get()) continue;
        stock = &s;
        break;
    }
    slot.state = 2;
    exe::LegacySboString_AssignSubstring(&slot.name, &stock->names[stock->nextName], 0, -1);
    auto* target = withTarget ? callVirtual<Observer*>(self->field_7A0.get(), 11) : nullptr;
    if (auto* before = slot.target.observer.get(); before != target) {
        if (before) exe::Observer_UnregisterPair(before, &slot.target);
        setRef(slot.target.observer, target);
        if (target) exe::Observer_RegisterPair(target, &slot.target);
    }
    const s32 names = stock->names.first ? s32(stock->names.last.address - stock->names.first.address) / s32(sizeof(LegacyString)) : 0;
    stock->nextName = (stock->nextName + 1) % static_cast<u32>(names);

    SessionMessage message{};
    exe::SessionMessage_ConstructBase(&message, 169);
    message.name = 0;
    message.field_1A = 0;
    message.field_4 = 1;
    message.direction = 0;
    message.vtable = kTable_SessionMessageA9;
    message.entries = number;
    message.field_24 = withTarget;
    exe::SessionOwner_BroadcastMessage(self, &message, peer);
    message.vtable = kTable_SessionMessageRoot;
    if (exe::Shipyard_FindFreeLiveHangar(self) == 0) return;
    exe::Shipyard_CreateLaunchedUnit(self, &slot);
    const s32 available = exe::Shipyard_CountAvailableOfClass(self, slot.unitClass->number);
    exe::WarningManager_DispatchStockChannel(g_F8A0C4, self, slot.unitClass->number, available);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipyard::launchSlot), "auto_ships", "Shipyard_LaunchSlot", GAME_MEMBER(Shipyard_LaunchSlot)},
};
const bool installed = install(rows);
}  // namespace
}
