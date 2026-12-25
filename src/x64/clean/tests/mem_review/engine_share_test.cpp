// flags: -fno-sanitize=address -D_GLIBCXX_ASSERTIONS
// engine_share_test.cpp - a script stops (or asks for) an engine that the plane has not: SetPlaneParts "power" of engine -2, 4, 1000. planes/plane_control.cpp.
// Without AddressSanitizer: the owner records of native64 lie where its shadow is; the array has a fixed length, so the other sanitizer sees it.
#include "guest_test.h"
#include "../../own/native64/twin.cpp"
#include "../../own/shared/memory.h"
#include "../../own/shared/strings.cpp"
#include "../../own/planes/plane_control.cpp"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn;
static u32 table(std::initializer_list<std::pair<u32, u32>> places) { const u32 t = block(0x400); for (const auto [offset, function] : places) word(t + offset) = function; return t; }
TEST("a script stops an engine") {
    using namespace ::game::planes; guest_test::lenient = true;
    auto* p = x32::gp<Plane>(block(0xF00)); word(u32(uintptr_t(p))) = table({}); auto* cls = x32::gp<PlaneClass>(block(0x700)); p->cls.address = u32(uintptr_t(cls)); cls->engineCount = 2;
    std::vector<s32> stopped; stub(fn::planes::stopEngine, [&](Cpu& c) { stopped.push_back(s32(arg(c, 0))); });
    stub(fn::planes::addShare, [](Cpu& c) { float share; std::memcpy(&share, chars(c.esp + 12), 4); setEngineShare(x32::gp<ControlShares>(c.ecx), s32(arg(c, 0)), s32(arg(c, 1)), share); });
    game::String power{}; power.construct("power"); for (float& e : p->shares.engine) e = 1.0f; p->shares.power = 1.0f; float share = -1.0f;
    for (const s32 engine : {-1000, -2, 2, 3, 4, 100000}) { CHECK(setShare(p, &power, engine, 0.0f)); CHECK(getShare(p, &power, engine, &share)); CHECK(share == 0.0f); }
    CHECK(stopped.empty()); CHECK(p->shares.power == 1.0f); CHECK(getShare(p, &power, -1, &share)); CHECK(share == 1.0f);
    CHECK(setShare(p, &power, 1, 0.0f)); CHECK(stopped.size() == 1); CHECK(p->shares.power == 0.5f); cls->engineCount = 9; CHECK(getShare(p, &power, 6, &share)); CHECK(share == 0.0f);
}
