// open_screens_test.cpp - units that are lost while a screen that shows them is open: the support manager's lists of bases (own/menu/lost_bases.h, support_manager.h 65A2B0), its waiting orders
// from a script (support_rings/contents.h), the order wheel's "move" (5FB080), the target list (526720), an engine movie's camera beside a unit (movie_tracks.h 459020).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../own/gui_call.cpp"
#include "../../own/menu/lost_bases.h"
#include "../../own/generated_menu/xmenu5fb080f_01.cpp"
#include "../../own/generated_menu/xmenu523130y_01.cpp"
#include "../../../../game/ui/gui/markers_support/support_manager.h"
#include "../../../../game/ui/gui/support_rings/contents.h"
#include "../../../../game/ui/gui/movie_tracks.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 screen, head; static std::vector<u32> world; static int rebuilt; static u32 lit;   // the bases of the player, as rebuildUnitMarkers finds them
static u32 base() { const u32 u = block(0x700); world.push_back(u); return u; }
static u32 markers(u32 nil, size_t from, size_t to) { if (from >= to) return nil; const size_t m = (from + to) / 2; const u32 n = take(0x18); word(n) = markers(nil, from, m); word(n + 8) = markers(nil, m + 1, to); word(n + 0xC) = world[m]; return n; }
static void drop(u32 nil, u32 n) { if (n == nil) return; drop(nil, word(n)); drop(nil, word(n + 8)); give(n); }
static u32 listOf(const std::vector<u32>& units, u32 h) { u32 last = h; for (u32 u : units) { const u32 n = take(12); word(last) = n; word(n + 4) = last; word(n + 8) = u; last = n; } word(last) = h; word(h + 4) = last; return u32(units.size()); }
static void rebuild(bool first = false) {
    const u32 nil = word(screen + 0x400); if (!first) { drop(nil, word(nil + 4)); for (u32 n = word(head); n != head;) { const u32 next = word(n); give(n); n = next; } }
    std::erase_if(world, [](u32 u) { return chars(u)[0x5D] != 0; }); word(nil + 4) = markers(nil, 0, world.size()); word(screen + 0x1F4) = listOf(world, head);
    gui::markers_support::syncCursorIterators(x32::gp<gui::markers_support::HudSupportManagerScreen>(screen));
}
static u32 chosenBase() { return word(word(screen + 0x304) + 8); }
static void open(int bases, u32 chosen) {
    world.clear(); rebuilt = 0; screen = block(0x500); head = block(12); const u32 nil = block(0x18), sites = block(0x20); word(head) = word(head + 4) = head; word(nil) = word(nil + 8) = word(nil + 4) = nil; chars(nil)[0x15] = 1; word(sites) = sites; word(screen + 0x348) = sites;
    word(screen + 0x1F0) = head; word(screen + 0x400) = nil; for (int i = 0; i < bases; ++i) base(); word(screen + 0x308) = chosen; rebuild(true);
    stub(fn::hud::BSP_HudSupportManagerScreen_RebuildUnitMarkers, [](Cpu&) { ++rebuilt; rebuild(); lit = chosenBase(); }); stub(fn::hud::BSP_HudSupportManager_SyncCursorIterators, [](Cpu&) { gui::markers_support::syncCursorIterators(x32::gp<gui::markers_support::HudSupportManagerScreen>(screen)); });
}
TEST("a base beside the chosen one goes down") {
    for (const u32 lost : {0u, 1u, 3u}) { open(4, 2); const u32 chosen = chosenBase(), gone = world[lost]; CHECK(chosen == world[2]); CHECK(!menu::dropLostBases(screen)); CHECK(rebuilt == 0); chars(gone)[0x5D] = 1; CHECK(menu::dropLostBases(screen)); CHECK(rebuilt == 1);
        CHECK(lit == chosen); CHECK(chosenBase() == chosen); CHECK(word(screen + 0x1F4) == 3); CHECK(word(screen + 0x308) == (lost < 2 ? 1u : 2u)); CHECK(!menu::dropLostBases(screen)); }
}
TEST("a base goes down while another one comes") {
    open(3, 1); const u32 chosen = chosenBase(); chars(world[2])[0x5D] = 1; world.insert(world.begin(), block(0x700)); CHECK(menu::dropLostBases(screen)); CHECK(chosenBase() == chosen); CHECK(word(screen + 0x308) == 2);
}
TEST("the last base goes down") { open(1, 0); chars(world[0])[0x5D] = 1; rebuild(); CHECK(word(screen + 0x1F4) == 0); CHECK(word(screen + 0x304) == head); CHECK(word(screen + 0x354) == word(screen + 0x348)); }
TEST("five slots, four lights") { CHECK(menu::slotsShown(5) == 4); CHECK(menu::slotsShown(4) == 4); CHECK(menu::slotsShown(3) == 3); CHECK(menu::slotsShown(1) == 1); }

static u32 klass; static int isPlaneKind = 1;
static u32 order(u32 classes, u32 bytes) { const u32 o = block(0x88); word(o + 4) = classes; word(o + 8) = classes + bytes; return o; }
TEST("a script's order without Equipment or classes") {
    guest_test::lenient = true; using namespace gui::support_rings; const u32 game = block(0x3000), list = block(12), h = block(12), manager = block(0x500), slots = block(0x40), table = block(0x40); word(u32(::gui::game::kGame)) = game; word(u32(::gui::game::kOrderList)) = list; word(list + 4) = h;
    klass = block(0x200); word(klass) = table; word(table + 0x18) = 0x100; stub(0x100, [](Cpu& c) { answer(c, arg(c, 0) == 0xF); }); const u32 one = block(0x10); word(one) = klass; word(list + 8) = listOf({order(0, 0), order(one, 0), order(one, 0x10)}, h);
    auto* self = x32::gp<HudSupportManagerScreen>(manager); self->slots.head = x32::gp<std::remove_reference_t<decltype(*self->slots.head)>>(slots); word(slots) = word(slots + 4) = slots; stub(fn::scenePropertyBag::find, [](Cpu& c) { answer(c, 0); }); stub(u32(::gui::game::kMakeSlotNode), [](Cpu& c) { const u32 n = block(0x40); word(n) = arg(c, 0); word(n + 4) = arg(c, 1); answer(c, n); }); CHECK(listOrders(self) == 1);
}
static int moved; static u32 target;
TEST("the target is lost while the order wheel is open") {
    guest_test::lenient = true; const u32 wheel = block(0x100), hud = block(0x200), on = block(0x40), off = block(0x40), theGame = block(0x3000), unit = block(0x800); word(v::theGame) = theGame; word(on) = block(0x100); word(off) = block(0x100); word(word(on) + 56) = 0x100; word(word(off) + 56) = 0x104; stub(0x100, [](Cpu& c) { answer(c, 1); }); stub(0x104, [](Cpu& c) { answer(c, 0); });
    word(u32(::game::addressOf(&game::xmenu5fb080f::g_E198C4))) = hud; for (u32 k = 0; k < 0x100; k += 4) word(hud + k) = k == 0x20 ? 0 : block(0x600); word(unit) = block(0x100); word(u32(::game::addressOf(&game::xmenu5fb080f::g_E188D8))) = unit; for (u32 k = 0xC; k <= 0x58; k += 4) word(wheel + k) = off; word(wheel + 0x1C) = on; word(wheel + 0x84) = 236; chars(wheel)[4] = 1;
    stub(fn::ai::BSP_ControlledTarget, [](Cpu& c) { answer(c, target); }); stub(fn::camera::BSP_InputAction_WasReleasedThisFrame, [](Cpu& c) { answer(c, 1); }); stub(fn::hud::BSP_HudOrder_IssueMoveToEntity, [](Cpu& c) { ++moved; reads(arg(c, 0) + 0xC8); });
    for (const u32 t : {block(0x200), 0u}) { target = t; moved = 0; word(wheel + 0x88) = 1; chars(wheel)[0x82] = 1; game::call(fn::hud::BSP_HudOrderScreen_Idle, wheel); CHECK(moved == (t ? 1 : 0)); }
}
TEST("the target list with a dead entry") {
    guest_test::lenient = true; const u32 pick = block(0x200), list = block(24); word(pick + 0xC8) = list; word(pick + 0xCC) = list + 24; word(pick + 0xD4) = 0; game::call(fn::unitPick::cycleTarget, pick); word(pick + 0xD4) = 0xFFFFFFFFu; game::call(fn::unitPick::cycleTarget, pick);
}
TEST("a movie's camera beside a lost unit") {
    guest_test::lenient = true; using namespace gui::movie_tracks; stub(fn::other::BSP_EntityTrack_EvalPosition, [](Cpu& c) { answer(c, arg(c, 0)); }); stub(fn::other::BSP_Vector3f_Normalize, [](Cpu& c) { std::memset(chars(c.ecx), 0, 12); answer(c, c.ecx); });
    for (const auto& [mode, kind] : {std::pair{2u, 0}, {2u, 1}, {2u, 2}, {1u, 1}, {2u, 3}}) {
        const u32 track = block(sizeof(MovieTrack)), other = block(sizeof(MovieTrack)), camera = block(0x800), unit = block(0x800), h = block(0x48); for (const u32 e : {camera, unit}) { word(e) = block(0x100); chars(e)[0xC8] = 1; } auto* t = x32::gp<MovieTrack>(track); auto* o = x32::gp<MovieTrack>(other); word(h) = word(h + 4) = h; *x32::gp<float>(h + 8) = 100;
        t->entity = x32::gp<gui::Entity>(camera); t->samples.head = x32::gp<std::remove_reference_t<decltype(*t->samples.head)>>(h); t->samples.size = 1; stub(fn::menu::function_454310, [=](Cpu& c) { answer(c, h + 8); }); t->mode = mode; if (kind != 2) t->parent = o; if (kind == 1 || kind == 3) o->entity = x32::gp<gui::Entity>(unit); if (kind == 1) o->entity->isRemoved = 1;
        updateTrack(t, 0, 1.0f); CHECK(t->mode == (kind == 3 ? 2u : 0u)); CHECK((t->parent != nullptr) == (kind == 3)); }
}
