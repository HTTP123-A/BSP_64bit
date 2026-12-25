// flag_tracks_test.cpp - the speed of a flag's ship (own/fx/flags.cpp velocityOf): the table is emptied when it holds too many flags, and the answer must not lie in it.
// flags: -DBSP_ASAN
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/fx/flags.cpp"
int ultra::IniInt(const char*, const char*, int other) { return other; }
TEST("more flags than the table keeps") {
    using namespace fx::flags;
    for (u32 round = 0; round < 3; ++round) for (u32 id = 1; id <= 4 * flagpk::kMaxInst + 8; ++id) {
        const flagw::V3 v = velocityOf(id, {float(round), 0, 0}, 1.0f + 0.5f * float(round)); CHECK(std::isfinite(v.x) && v.x >= 0.0f && v.x <= 2.0f);
    }
}
