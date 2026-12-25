// wander_test.cpp - CockpitGunfireEffectTime of planeglobals.lua at 0 or below (42F760): the shake of the cockpit (42DAF0) must come to an end.
// the 64-bit part of the camera lies at 4 GB, where AddressSanitizer has its own memory
// flags: -fno-sanitize=address -I../game/camera/camera_input/include -Iclean/tests/mem_review/port_paths/tree/camera/here
#include "guest_test.h"
#include "../../own/native64/twin.cpp"
#include "../../own/generated_planes/xplanes42cc30e_01.cpp"
namespace fn = ::game::exe::fn; static float number(u32 at) { return *x32::gp<float>(at); }
namespace camera_input { MoverPose& mode(void*) { static MoverPose p{}; return p; } void publish(void*) {} }
TEST("a shake that takes no time") {
    guest_test::lenient = true; static u32 tuning; tuning = block(0x200); stub(fn::settings::tuning, [](Cpu& c) { answer(c, tuning); }); static int turns;
    stub(fn::randomWander::retarget, [](Cpu& c) { ++turns; CHECK(turns < 5000); if (turns >= 5000) std::exit(1); *x32::gp<float>(c.ecx + 0x28) = number(c.ecx + 0x40); });
    for (const auto [time, wanted] : {std::pair{0.02f, 0.02f}, {0.0f, 0.001f}, {-1.0f, 0.001f}, {std::nanf(""), 0.001f}}) {
        const u32 camera = block(0x800), wander = camera + 0x428; *x32::gp<float>(tuning + 132 + 0x30) = time; *x32::gp<float>(tuning + 132 + 4) = 1; game::call(fn::planes::PlaneCockpitCamera_Reset, camera); CHECK(number(wander + 0x40) == wanted); CHECK(number(wander + 0x44) == wanted);
        turns = 0; *x32::gp<float>(wander + 0x28) = number(wander + 0x40); *x32::gp<float>(wander + 0x24) = 0; *x32::gp<float>(wander + 0x2C) = 1; *x32::gp<float>(wander + 0x30) = 10; for (int i = 0; i < 100; ++i) game::call(fn::planes::RandomWander_Advance, wander, {::std::bit_cast<u32>(0.016f)});
        CHECK(turns >= 40);
    }
}
