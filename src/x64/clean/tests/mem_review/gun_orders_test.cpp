// gun_orders_test.cpp - guns a script or a class table asks for more than they have: a flak gun that fires before anybody has aimed it (GunForceFire), the
// second kind of shell of a gun with one Bullet row. weapons/gun_fire.h, weapons/racks/launch.cpp (gen_src), weapons/guns/gun_setup.cpp.
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/weapons/guns/gun_setup.cpp"
#define rows rows2
#define installed installed2
#include "../../own/weapons/racks/launch.cpp"
#undef rows
#undef installed
#define rows rows3
#define installed installed3
#include "../../own/shared/strings.cpp"
#undef rows
#undef installed
#include "../../own/weapons/gun_fire.h"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn;
static float bits(u32 w) { float f; std::memcpy(&f, &w, 4); return f; }
TEST("a flak gun without an order fires") {
    guest_test::lenient = true; static float late; stub(fn::message::shotMessage, [](Cpu& c) { late = bits(arg(c, 6)); });
    const u32 gun = block(0x600), cls = block(0x200); auto* g = x32::gp<weapon_cpp::Gun>(gun); word(u32(uintptr_t(&g->cls))) = cls; g->cls->kind = weapon_cpp::kFlak;
    late = -1.0f; weapon_cpp::gun_fire::sendShot(g); CHECK(late == 0.0f);
    const u32 order = block(8); const float seconds = 0.25f; std::memcpy(&word(order + 4), &seconds, 4); word(gun + 0x41C) = order; weapon_cpp::gun_fire::sendShot(g); CHECK(late == 0.25f);
}
TEST("a flak shell without an order") {
    guest_test::lenient = true; word(::game::exe::var::theGame) = block(0x3000); const u32 shot = block(0x100), at = block(12), to = block(12); word(to + 8) = 0x3F800000; word(shot + 0x70) = 0x42C80000;
    static u32 made; const u32 table = block(0x200); for (u32 i = 0; i < 0x80; ++i) word(table + 4 * i) = 0x100 + i; stub(fn::launch::makeFlak, [table](Cpu& c) { made = c.ecx; word(made) = word(made + 0x170) = table; answer(c, made); });
    using namespace weapons::racks; const auto fire = [&](const float* fuse) { return makeFlakShell(x32::gp<ShotClass>(shot), 0, 1, x32::gp<game::Vec3>(at), x32::gp<game::Vec3>(to), false, 0, fuse); };
    CHECK(fire(nullptr) != nullptr); CHECK(bits(word(made + 0x290)) == 0.0f); const u32 order = block(8); word(order + 4) = 0x3F000000; CHECK(fire(x32::gp<float>(order)) != nullptr); CHECK(bits(word(made + 0x290)) == 50.0f);
}
TEST("the second shell of a gun that has one") {
    guest_test::lenient = true; const u32 gun = block(0x600), cls = block(0x200); auto* g = x32::gp<weapons::guns::Gun>(gun); word(u32(uintptr_t(&g->cls))) = cls; const u32 modes = block(2 * 0x14), shells = block(2 * 0x40);
    word(gun + 0x3A8) = modes; word(gun + 0x3AC) = 1; word(gun + 0x3B4) = modes; g->cls->ammunition.address = shells;
    weapons::guns::selectMode(g, 1, true); CHECK(word(gun + 0x3FC) == 0); CHECK(word(gun + 0x3B4) == modes); weapons::guns::selectMode(g, -2, true); CHECK(word(gun + 0x3FC) == 0);
    word(gun + 0x3AC) = 2; weapons::guns::selectMode(g, 1, true); CHECK(word(gun + 0x3FC) == 1); CHECK(word(gun + 0x3B4) == modes + 0x14); weapons::guns::selectMode(g, 0, true); CHECK(word(gun + 0x3FC) == 0); CHECK(word(gun + 0x3B4) == modes);
}
TEST("a decoy whose vehicle is no class") {
    guest_test::lenient = true; static u32 vehicle, ended; static u32 typeText; word(::game::exe::var::theGame) = block(0x3000); const u32 table = block(0x80); for (u32 i = 0; i < 0x20; ++i) word(table + 4 * i) = 0x100 + i;
    stub(fn::lua::text, [](Cpu& c) { answer(c, typeText); }); const auto make = [table](Cpu& c) { word(c.ecx) = table; answer(c, c.ecx); }; stub(fn::shotClass::makeDummySubmarine, make); stub(fn::shotClass::makeDummyKamikazePlane, make); stub(fn::shotClass::makeDummyTarget, make);
    stub(0x106, [](Cpu& c) { word(c.ecx + 0xDC) = vehicle; }); stub(0x100, [](Cpu&) { ++ended; }); const u32 found = block(0x200);
    for (const char* t : {"DummySubmarine", "DummyKamikazePlane", "DummyTarget"}) for (const u32 k : {found, 0u}) { typeText = guest_test::text(t); vehicle = k; ended = 0; const bool wanted = k || !strcmp(t, "DummyTarget"); CHECK((weapons::racks::loadClass(5) != nullptr) == wanted); CHECK(ended == (wanted ? 0u : 1u)); }
}
