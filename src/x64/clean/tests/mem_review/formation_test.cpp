// formation_test.cpp - more ships in a formation than there are places: FormationMaxCount of shipglobals.lua above 24 (xai77ca60e 77F940), and a formation
// message that was written before one more ship joined (h77fe80 77FE80, kind 120).
#include "guest_test.h"
#include "../../own/generated_ai/xai77ca60e_01.cpp"
#include "../../own/generated_network/h77fe80_01.cpp"
namespace units { RoleState& roleOf(u32 object) { static std::map<u32, RoleState> all; return all[object]; } RoleState& roleOf(const void* object) { return roleOf(::game::addressOf(object)); } }
namespace fn = ::game::exe::fn;
static u32 group(s32 members, u32 leader) { const u32 g = block(sizeof(game::xai77ca60e::UnitGroup)); auto* u = ::game::pointer<game::xai77ca60e::UnitGroup>(g); u->memberCount = members; u->session_14.address = leader; return g; }
static u32 settings; static int joined;
TEST("a formation takes 24 ships, whatever the settings say") {
    using game::xai77ca60e::UnitGroup; settings = block(0x500); stub(fn::settings::get, [](Cpu& c) { answer(c, settings); }); stub(fn::other::BSP_UnitGroup_AddMember, [](Cpu&) { ++joined; });
    const u32 table = block(0x200); word(table + 69 * 4) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 0); }); guest_test::lenient = true;
    for (const auto [most, there, joins] : {std::array{40, 23, 1}, {40, 24, 0}, {40, 30, 0}, {10, 9, 1}, {10, 10, 0}}) {
        const u32 ship = block(sizeof(UnitGroup)), leader = block(sizeof(UnitGroup)); word(ship) = word(leader) = table; const float f = float(most); std::memcpy(chars(settings + 0x420), &f, 4);
        ::units::roleOf(leader).group = group(there, leader); joined = 0; game::xai77ca60e::UnitGroup_JoinOrMerge(::game::pointer<UnitGroup>(ship), ::game::pointer<UnitGroup>(leader)); CHECK(joined == joins);
    }
}
static u32 record;
TEST("a formation message with fewer places than ships") {
    const u32 ship = block(0x500), message = block(0x30), table = block(0x20); word(ship) = block(0x400); word(message) = table; word(table + 16) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 1); }); guest_test::lenient = true;
    static int places; stub(fn::unitGroup::memberRecordAt, [](Cpu& c) { ++places; answer(c, record); }); record = block(0x30); chars(message)[0x10] = 120;
    ::units::roleOf(ship).group = group(5, ship);
    for (const s32 written : {4, 5, 6, 0}) { word(message + 0x24) = u32(written); word(message + 0x28) = block(u32(written) * 16); word(message + 0x2C) = block(u32(written) * 16); places = 0;
        game::h77fe80::Session_DispatchEntityKindMessage(::game::pointer<game::h77fe80::Session>(ship), ::game::pointer<game::h77fe80::Object_2>(message), nullptr); CHECK(places == std::min(written, 5)); }
}
