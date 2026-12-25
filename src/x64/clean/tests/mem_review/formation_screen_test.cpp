// formation_screen_test.cpp - the formation screen while its formation changes: a ship joins, leaves, changes place with another, the formation ends (menu/formation_members.h, 53A8E0).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_ai/h53a8e0_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
struct Reached {};
static units::RoleState role; namespace units { RoleState& roleOf(std::uint32_t) { return role; } RoleState& roleOf(const void*) { return role; } }
namespace formation_view { void frame(void*, float) { throw Reached{}; } void toScreen(void*, float, float, float&, float&) {} void toFormation(void*, float, float, float&, float&) {} void centreWorld(void*, const float*, float*) {} float markerScale(void*) { return 1; } bool pickNearest(void*) { return false; } }
static u32 screen, head; static int left, entered, closed; static std::vector<u32> ships;
static void open(std::vector<u32> withMarker, u32 lines, u32 group) {                                             // the screen as 53A4D0 leaves it
    guest_test::lenient = true; left = entered = closed = 0; screen = block(0x194); head = block(0x18); chars(head)[0x15] = 1; word(head + 4) = head; word(screen + 0x114) = head; word(screen + 0x138) = group; chars(screen)[4] = 1;
    std::sort(withMarker.begin(), withMarker.end()); u32 above = head; for (const u32 s : withMarker) { const u32 n = block(0x18); word(n) = word(n + 8) = head; word(n + 0xC) = s; word(n + 0x10) = 1; word(above + (above == head ? 4 : 8)) = n; above = n; }
    word(screen + 0x12C) = lines ? block(4 * lines) : 0; word(screen + 0x130) = word(screen + 0x12C) + 4 * lines; const u32 t = block(0x20); word(screen) = t; word(t + 28) = 0x00F10000; word(t + 24) = 0x00F10004; stub(0x00F10000, [](Cpu&) { CHECK(entered == 0); ++left; }); stub(0x00F10004, [](Cpu&) { ++entered; });
    stub(fn::unitGroup::memberAt, [](Cpu& c) { answer(c, ships.at(arg(c, 0))); }); stub(fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts, [](Cpu&) { ++closed; });
}
static bool goesOn(u32 group) {                                              // one frame: true when it draws the formation
    word(v::playerObject) = block(0x100); word(v::theGame) = block(0x2300); role.group = decltype(role.group)(group); static u32 shown; shown = block(4); word(shown) = 1; stub(fn::awardTracker::copyActiveHintName, [](Cpu& c) { answer(c, shown); });
    try { Cpu& c = *x32::cur(); c.esp -= 8; word(c.esp + 4) = 0; c.ecx = screen; x32::call(c, 0x53A8E0); return false; } catch (Reached) { return true; }
}
TEST("a formation as it was when the screen opened") { const u32 g = block(0x4FC); ships = {0x500, 0, 0x300, 0x400}; word(g + 0x4F8) = 4; open({0x300, 0x400, 0x500}, 3, g); CHECK(goesOn(g)); CHECK(left + entered + closed == 0); }
TEST("a ship joins, leaves or takes the place of another") {
    const u32 g = block(0x4FC); word(g + 0x4F8) = 3; ships = {0x300, 0x400, 0x500};
    open({0x300, 0x400}, 2, g); CHECK(!goesOn(g)); CHECK(left == 1 && entered == 1); open({0x300, 0x400, 0x500, 0x600}, 4, g); CHECK(!goesOn(g)); CHECK(left == 1 && entered == 1); open({0x300, 0x400, 0x600}, 3, g); CHECK(!goesOn(g)); CHECK(left == 1 && entered == 1);
}
TEST("another formation, or none") { const u32 g = block(0x4FC), h = block(0x4FC); ships = {0x300}; word(g + 0x4F8) = word(h + 0x4F8) = 1; open({0x300}, 1, g); CHECK(!goesOn(h)); CHECK(entered == 1 && closed == 0); open({0x300}, 1, g); CHECK(!goesOn(0)); CHECK(entered == 0 && closed == 1 && word(screen + 0x138) == 0); }
