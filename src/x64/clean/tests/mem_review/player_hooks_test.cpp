// player_hooks_test.cpp - the hooks round the player's HUD and maps, which have no row of their own (the exe judge has nothing to compare them with):
// weapons/missiles/missile_map.cpp, weapons/missiles/aam_lock.cpp, weapons/torpedo_sight.cpp with every fixed list full and more than full.
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/shared/strings.cpp"
#include "../../own/weapons/missiles/missile_map.cpp"
#include "../../own/weapons/missiles/aam_lock.cpp"
#include "../../own/weapons/torpedo_sight.cpp"
namespace wm = weapons::missile;
static int g_missiles = 0; static game::planes::OrdnanceBay g_bay{}; static int g_spoken = 0;
int weapons::missile::missilesInFlight(ShotView* out, int max) { int n = 0; for (; n < g_missiles && n < max; ++n) out[n] = ShotView{double(n + 1), 0, 0, n & 1, float(n), 5.0f, float(2 * n), 1.0f, 0.0f, 1010, 0, 35}; return n; }
game::planes::OrdnanceBay& game::planes::bayOf(const void*) { return g_bay; }
bool weapon_groups::planeMissileKeys(uint32_t) { return false; }
bool effects::loadedEffect(void*, int) { ++g_spoken; return false; }
int ultra::IniInt(const char*, const char* key, int other) { return !std::strcmp(key, "torpedo_detect") ? 1 : other; }
bool day_clock::now(realism::DayClock&) { return false; }
static u32 g_clones = 0, g_moved = 0;
// a widget: its table of 64 functions, all of them the same stub; reading one byte of it finds a widget that is gone
static u32 widget() { static const u32 table = [] { const u32 t = block(64 * 4); for (int i = 0; i < 64; ++i) word(t + 4 * i) = 0x00401000; return t; }(); const u32 w = take(0x200); word(w) = table; return w; }
static void ground() {
    guest_test::lenient = true; stub(0x00401000, [](Cpu& c) { ++g_moved; reads(c.ecx); c.eax = 1; });
    stub(::game::exe::fn::widget::clone, [](Cpu& c) { reads(c.ecx); ++g_clones; c.eax = widget(); });
    stub(::game::exe::fn::hud::BSP_HudMap_IsPointInsideMapArea, [](Cpu& c) { c.eax = 1; });
    static const u32 config = block(0x140); word(config + 0x6C) = word(config + 0x70) = 0x461C4000; stub(::game::exe::fn::score::settings, [](Cpu& c) { c.eax = config; });
}
static void torpedoes(int n, float now) { static char key[1000]; for (int i = 0; i < n; ++i) torpedo_sight::report(key + i, 0, float(i), 0, 0, 1, 0, torpedo_sight::Drive::kSteam, now); }
static u32 unit(s32 side) { const u32 u = block(0x400); auto* e = reinterpret_cast<game::ai::Unit*>(uintptr_t(u)); e->side = side; e->poseIsFresh = 1; return u; }
TEST("the maps with more missiles and torpedoes than they have symbols for") {
    ground(); static const u32 mine = unit(0); stub(::game::exe::fn::hud::playerUnit, [](Cpu& c) { c.eax = mine; });
    const u32 map = block(0x600), mini = block(0x200), all = block(0x2200), camera = block(0x200); auto* m = reinterpret_cast<wm::MapScreenView*>(uintptr_t(map)); auto* n = reinterpret_cast<wm::MinimapScreenView*>(uintptr_t(mini));
    m->worldPerScreenX = m->worldPerScreenY = 100; m->classIconsPage = widget(); m->classIconTemplate = widget(); n->templatePlane = widget(); n->iconLayer = widget();
    owners::game<u32>() = all; auto* g = reinterpret_cast<wm::GameCameraView*>(uintptr_t(all)); g->camera.address = camera; reinterpret_cast<wm::CameraTransformView*>(uintptr_t(camera))->flags = 2;
    torpedoes(300, 1.0f);
    for (int count : {0, 1, 100, 128, 500, 3, 0}) { g_missiles = count; wm::drawTacticalMap(map); wm::drawMinimap(mini); CHECK(wm::g_tacticalPool.allocated <= 128 && wm::g_minimapPool.allocated <= 128); }
    CHECK(wm::g_tacticalPool.allocated == 128); CHECK(wm::g_minimapPool.allocated == 128); CHECK(g_clones == 256); CHECK(g_moved > 1000);
    g->localPlayer = 9; wm::drawMinimap(mini); g->localPlayer = 0; g->camera.address = 0; wm::drawMinimap(mini);     // no player in the seat, no camera
    for (int i = 0; i < 128; ++i) { give(wm::g_tacticalPool.widgets[i]); give(wm::g_minimapPool.widgets[i]); }         // the mission ends: its widgets are gone
    wm::forgetWidgets(); g->camera.address = camera; g_missiles = 2; wm::drawTacticalMap(map); wm::drawMinimap(mini);  // the next one stands at the same addresses
}
TEST("the torpedo watch with more ships than it takes, wrecks and ships without a body") {
    ground(); const u32 all = block(0x2200), world = block(0x18 + 0x61 * 12); owners::game<u32>() = all; reinterpret_cast<game::ai::Game*>(uintptr_t(all))->world.address = world;
    torpedo_sight::look(); auto& ships = reinterpret_cast<game::ai::World*>(uintptr_t(world))->chains[game::ai::kShips]; u32 before = 0;
    for (int i = 0; i < 2100; ++i) {
        const u32 ship = block(0x1100), hull = block(0x400), body = block(0x88), node = block(sizeof(game::ai::UnitNode)); auto* s = reinterpret_cast<game::ai::Ship*>(uintptr_t(ship)); auto* h = reinterpret_cast<ships::HullBody*>(uintptr_t(hull));
        s->side = i % 5 - 1; s->classId = 5 + i % 12; s->controller.address = i % 7 == 1 ? 0 : hull; h->ship.address = i % 7 == 2 ? hull : ship; h->physics.address = i % 7 == 3 ? 0 : body; s->dead = i % 7 == 4;
        reinterpret_cast<game::physics::Body*>(uintptr_t(body))->pose.place = {float(i), i % 3 ? 0.0f : -9.0f, i % 7 == 5 ? __builtin_nanf("") : 1.0f}; auto* q = reinterpret_cast<game::ai::UnitNode*>(uintptr_t(node)); q->unit.address = ship; q->previous.address = before; before = node;
    }
    ships.last.address = before; word(::game::exe::var::gameTime) = 0x40000000; torpedoes(400, 2.0f); torpedo_sight::look(); torpedo_sight::Shown seen[128]; CHECK(torpedo_sight::shownTo(1, seen, 128) == 128); CHECK(torpedo_sight::g_logged == 60);
    word(::game::exe::var::gameTime) = 0x41200000; torpedo_sight::look(); CHECK(torpedo_sight::store().tracks.empty());
}
TEST("the air lock with more contacts than it takes, a target that dies and a HUD that is built again") {
    ground(); namespace a = wm::aam; using a::PlaneHudView; const u32 plane = block(0x1100), page = widget(), knows = block(0xE00), hud = block(sizeof(PlaneHudView)); static u32 known; known = knows;
    stub(::game::exe::fn::entity::knowledgeOf, [](Cpu& c) { c.eax = known; }); stub(::game::exe::fn::entity::areHostile, [](Cpu& c) { c.eax = 1; }); stub(::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, [](Cpu& c) { c.eax = 7; });
    auto* h = reinterpret_cast<PlaneHudView*>(uintptr_t(hud)); h->crossPage = page; h->plane = plane; h->shown = 1; for (auto& group : h->crosses) for (u32& cross : group) cross = widget();
    auto* p = reinterpret_cast<a::Entity*>(uintptr_t(plane)); p->worldIsFresh = 1; p->world.forward = {0, 0, 1}; word(plane + 0x900) = 4;
    const u32 rack = block(0x600), ammunition = block(0x48), shot = block(0x400), vehicle = block(0x400); auto* gun = reinterpret_cast<a::Gun*>(uintptr_t(rack)); gun->ammunition.address = ammunition; reinterpret_cast<a::Ammunition*>(uintptr_t(ammunition))->shot.address = shot;
    reinterpret_cast<a::ShotClass*>(uintptr_t(shot))->kind = wm::kMissileShot; word(shot + wm::kVehicleAt) = vehicle; word(vehicle + wm::kVehicleIdAt) = 1010; g_bay.count = 9; for (void*& r : g_bay.devices.items) r = gun;   // a count past the eight racks
    static u32 contact[300]; const u32 table = block(64 * 4); for (int i = 0; i < 64; ++i) word(table + 4 * i) = 0x00401000; u32 before = 0;
    for (u32& c : contact) { c = take(0x1000); word(c) = table; auto* e = reinterpret_cast<a::Entity*>(uintptr_t(c)); e->isActive = 1; e->worldIsFresh = 1; e->world.place = {0, 0, 900}; const u32 seen = block(8), node = block(12); word(seen + 4) = c; word(node + 4) = before; word(node + 8) = seen; before = node; }
    reinterpret_cast<a::SideKnowledgeView*>(uintptr_t(knows))->flying = before; float now = 1; const auto frame = [&] { now += 0.1f; std::memcpy(&word(::game::exe::var::gameTime), &now, 4); a::updateHud(hud); };
    for (int i = 0; i < 40; ++i) frame(); CHECK(a::g_lock.status == a::Status::Locked); CHECK(g_spoken > 0); CHECK(a::g_box.widget != 0);
    reinterpret_cast<a::SideKnowledgeView*>(uintptr_t(knows))->flying = 0; for (u32 c : contact) give(c); for (int i = 0; i < 5; ++i) frame(); CHECK(a::g_lock.status == a::Status::Search); CHECK(a::g_lock.key == 0);
    give(a::g_box.widget); a::forgetBox(); frame(); h->plane = 0; frame(); h->crossPage = 0; frame(); a::updateHud(0);
}
