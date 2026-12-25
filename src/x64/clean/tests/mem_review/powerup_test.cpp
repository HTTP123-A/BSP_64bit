// powerup_test.cpp - AddPowerup with a class nobody knows, while this PC is the host (8E87C0): the item is taken away again without a word to the other players.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/mission/powerups.cpp"
namespace fn = ::game::exe::fn;
static u32 emptyList(u32 list) { const u32 head = take(0x40); word(head) = word(head + 4) = head; word(list + 4) = head; return head; }
TEST("the host takes an item of no class away without a message") {
    guest_test::lenient = true; static int told; const u32 all = block(sizeof(mission::Powerups)), game = block(0x3000), klass = block(0x200); u32 head = 0; for (u32 p = 0; p < 8; ++p) { const u32 h = emptyList(all + 0x20 + 12 * p); if (p == 2) head = h; }
    word(owners::gamePlace()) = game; word(game + 0x1FE4) = 1; stub(fn::mission::sendToAll, [](Cpu&) { ++told; });
    for (const u32 kind : {0u, klass}) { const u32 node = take(8 + sizeof(mission::PowerupItem)); word(node) = word(node + 4) = head; word(head) = word(head + 4) = node; word(all + 0x20 + 12 * 2 + 8) = 1; word(node + 8 + 4) = kind; emptyList(node + 8 + 0x10);
        told = 0; x32::gp<mission::Powerups>(all)->removeItem(x32::gp<mission::PowerupItem>(node + 8)); CHECK(told == (kind ? 1 : 0)); CHECK(word(head) == head); CHECK(word(all + 0x20 + 12 * 2 + 8) == 0); }
}
TEST("a unit's number that nobody has") {                                  // a checkpoint names units by number: "_p_9"
    using Numbers = mission::UnitNumbers; const u32 unit = block(16), list = block(3 * 16), others = block(2 * 16); for (const auto [at, first, end, entries] : {std::tuple{u32(::game::exe::var::mission::entityIds), 5, 8, list}, {u32(::game::exe::var::mission::otherEntityIds), 100, 102, others}}) { auto* n = x32::gp<Numbers>(at); n->first = first; n->end = end; n->entries.address = entries; }
    word(list + 2 * 16 + 12) = unit; word(others + 16 + 12) = unit; for (const int number : {7, 101}) CHECK(::game::addressOf(mission::unitOf(x32::u16(number))) == unit); for (const int number : {0, 4, 6, 8, 99, 102, 65535}) CHECK(mission::unitOf(x32::u16(number)) == nullptr);
}
