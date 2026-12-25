// mission_rules_test.cpp - a message table with an entry that has no name (mr_rules5_msgrecon.h 706160), a listener for an event that does not exist
// (mr_rules5_warn_load.h 97E360, xmission97efa0e 97EFA0), a timed power-up used again while it still works (mr_rules3.h 8EADA0, mr_rules.h 8E8C30).
#include "guest_env.h"
#include "../../../../game/mission/mission_rules/src/mr_rules.h"
#include "../../own/generated_mission/xmission97efa0e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using Env = GuestEnv<mr::CallRet>;
static std::vector<std::pair<u32, u32>> keys; static std::vector<std::string> asked;
TEST("messages without a name") {
    guest_test::lenient = true; stub(mr::MRC_RD_ENUM, [](Cpu& c) { const u32 l = arg(c, 0); word(l + 2000) = u32(keys.size()); for (u32 i = 0; i < keys.size(); ++i) word(l + 8 * i) = keys[i].first, word(l + 8 * i + 4) = keys[i].second; });
    stub(mr::MRC_LSO_GLOBALS, [](Cpu& c) { answer(c, arg(c, 0)); }); stub(mr::MRC_RD_CTOR, [](Cpu& c) { answer(c, c.ecx); }); stub(mr::G_STR_RESIZE, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = block(arg(c, 0) + 1); });
    stub(mr::G_MEMCPY, [](Cpu& c) { std::memcpy(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); }); stub(mr::MRC_MAP_INS, [](Cpu& c) { asked.push_back(chars(word(arg(c, 0) + 4))); answer(c, block(0x100)); });
    keys = {{0, text("a")}, {1, 1}, {2, 0x40000000}, {0, text("b")}}; Env e; mr::msg_load_actors_706160_t<double>(e, block(16), 1, text("x.lua"), block(4), 0xFFFFFFFFu); CHECK((asked == std::vector<std::string>{"a", "b"})); CHECK(guest_test::logged == 1);
}
static int entries; static u32 slot;
TEST("a listener for an event that does not exist") {
    guest_test::lenient = true; for (const auto& k : mr::WL_EVENTS) setText(k.name, "?"); setText(v::text::recon, "recon"); setText(mr::WL_EVENTS[1].name, "hit"); const u32 table = block(16), made = block(0x100); word(made) = table; word(table + 4) = 0x100; stub(0x100, [](Cpu&) {});
    stub(mr::MSG_STRICMP, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); }); stub(mr::WL_STREQ_I, [](Cpu& c) { answer(c, !strcasecmp(chars(word(c.ecx + 4)), chars(arg(c, 0)))); }); stub(mr::G_NEW, [=](Cpu& c) { answer(c, made); }); stub(mr::WL_EVENTS[1].ctor, [](Cpu& c) { answer(c, c.ecx); });
    stub(fn::other::BSP_WarningManager_ParseEventBlock, [](Cpu& c) { Env e; answer(c, mr::wl_parse_event_97e360(e, c.ecx, c.edx)); }); slot = block(4); stub(0x978D60, [](Cpu& c) { ++entries; answer(c, slot); });
    for (const auto [name, wanted] : {std::pair{"hit", made}, {"hti", 0u}, {"", 0u}}) { const u32 s = block(8); word(s) = u32(strlen(name)); word(s + 4) = text(name); word(slot) = 0; entries = 0; guest_test::logged = 0;
        game::call(0x980C10, block(0x400), {s, 0, 0, 0, 0, 0, 0}); CHECK(word(slot) == wanted); CHECK(entries == (wanted ? 1 : 0)); CHECK(guest_test::logged == (wanted ? 0 : 1)); }
}
static std::vector<u32> modifiers; static int removed;
TEST("a timed power-up is used again while it works") {
    guest_test::lenient = true; const u32 game = block(0x3000), manager = block(0x400), klass = block(0x100), item = block(0x1C), unit = block(0x100); word(mr::G_GAME) = game; chars(v::modifiersOn)[0] = 1; *x32::gp<float>(mr::G_TIME) = 100;
    word(klass + 8) = 2; for (u32 k = 0; k < 16; ++k) *x32::gp<float>(klass + 0x8C + 4 * k) = k < 3 ? 1.5f : 1.0f; word(item) = 0xCDCDCDCD; word(item + 4) = klass; word(item + 0xC) = 2; stub(fn::mission::slotOfClass, [](Cpu& c) { answer(c, block(0x20)); }); stub(fn::powerupClass::scopeAcceptsUnit, [](Cpu& c) { answer(c, 1); });
    for (u32 k = 0; k < 16; ++k) { const u32 head = block(16); word(head) = word(head + 4) = head; word(manager + 12 * k + 0x84) = head; }
    stub(fn::other::BSP_PowerUpManager_InsertModifier, [](Cpu& c) { const u32 m = block(0x28); word(m) = arg(c, 3); word(m + 4) = arg(c, 0); ++word(arg(c, 3)); modifiers.push_back(m); }); stub(fn::other::BSP_PowerUpManager_RemoveItem, [](Cpu& c) { ++removed; ASAN_POISON_MEMORY_REGION(chars(arg(c, 0)), 0x1C); });
    const auto use = [&] { Env e; mr::powerup_use_item_8eada0_t<double>(e, manager, item, 0, unit); }; use(); CHECK(modifiers.size() == 3); CHECK(word(item) == 3); use(); CHECK(modifiers.size() == 6); word(item + 0xC) = 0;
    for (size_t i = 0; i < modifiers.size(); ++i) { CHECK(removed == 0); Env e; mr::powerup_expire_8e8c30(e, manager, modifiers[i]); } CHECK(removed == 1);
}
