// by hand: fix_network, 15.12.2026; the judge: weak
#include "h78c400_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h78c400 {
namespace {
// 78C400
NetworkPacketStatistics* NetworkPacketStatistics_Construct(NetworkPacketStatistics* self) {
    exe::NetworkPacketStatistics_ConstructSingletonBase(self);
    self->vtable = kTable_NetworkPacketStatistics;
    for (Tick& tick : self->ticks) {
        exe::vector_constructor_iterator(tick.records, sizeof(Record), 239, kFunction_PacketStatRecord_Reset);
        tick.field_EF0 = 20000;
        tick.field_EF2 = 0;
    }
    for (Record& record : self->totals) record = {{}, 9999, 0};
    GroupMap* const groups = &self->groups;
    GroupNode* const head = exe::GroupMap_BuyHead();
    groups->head.address = addressOf(head);
    head->isHead = 1;
    head->parent.address = addressOf(head);
    head->left.address = addressOf(head);
    head->right.address = addressOf(head);
    groups->count = 0;
    self->field_762910 = {self->field_762910.allocator, 0, 0, 0};
    self->field_762920 = {self->field_762920.allocator, 0, 0, 0};
    self->logName.construct();
    self->logging = 0;
    self->lock = exe::CriticalSection_Create();
    // which kinds of messages belong together
    static constexpr struct { s32 group, message; } members[] = {{1, 193}, {1, 194}, {2, 174}, {2, 21}, {3, 85}, {3, 140}};
    for (const auto& member : members) {
        const s32 group = member.group, message = member.message;
        exe::MessageList_PushBack(exe::GroupMap_FindOrAdd(groups, &group), &message);
    }
    for (s32 i = 0; i < 10; ++i) {
        self->colors[i].alpha = 255;
        self->sizes[i] = 0.02f;
        self->sizes[2 * i] = 0.02f;
    }
    self->colors[0] = {255, 0, 0, 255};
    self->colors[1] = {255, 0, 255, 255};
    self->colors[2] = {0, 255, 0, 255};
    self->colors[3] = {0, 0, 255, 255};
    self->field_762964 = 0.1f;
    self->field_764990 = 0;
    self->field_764934 = 1;
    self->field_76499C = 250;
    self->field_76296C = 10;
    self->field_762970 = 8192.0f;
    self->field_7649A8 = 0;
    std::memset(self->totals, 0, sizeof(self->totals));
    self->field_764938 = 0.7f;
    self->logName.assign("");
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_Construct), "auto_network", "NetworkPacketStatistics_Construct", GAME_MEMBER(NetworkPacketStatistics_Construct)},
};
extern "C" const x32::Fn k3a_0078C400 = GAME_MEMBER(NetworkPacketStatistics_Construct); extern "C" void k3_0078C400(x32::Cpu& c) { k3a_0078C400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
