// decoy_class_test.cpp - Bullets of Type DummySubmarine whose SubmarineClass is no class: phy_port5.h 700050 (the gun's list then leaves the shot out: gun_orders_test.cpp).
#include "guest_env.h"
#include "../../../../game/physics/physics_port/src/phy_port5.h"
#include "../../own/shared/strings.cpp"
namespace fn = ::game::exe::fn; using Env = GuestEnv<phy::CallRet>;
TEST("a decoy whose vehicle is no class") {
    guest_test::lenient = true; static u32 vehicle; stub(fn::lua::byName, [](Cpu& c) { answer(c, arg(c, 0)); }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, 77); }); stub(fn::unitClass::byNumber, [](Cpu& c) { CHECK(c.ecx == 77); answer(c, vehicle); });
    stub(fn::other::BSP_NativeString_Resize, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = block(arg(c, 0) + 1); }); stub(fn::other::memcpy, [](Cpu& c) { std::memcpy(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); });
    const u32 submarine = block(0x100); word(submarine + 0x38) = 4; word(submarine + 0x3C) = text("Gato"); for (const u32 found : {submarine, 0u}) { vehicle = found; guest_test::logged = 0; const u32 shot = block(0xE0); Env e; phy::dummy_sub_class_read_lua(e, shot, block(0x14)); CHECK(word(shot + 0xDC) == found); CHECK(guest_test::logged == (found ? 0 : 1)); CHECK(!found || !strcmp(chars(word(shot + 0xA4)), "Gato")); }
}
