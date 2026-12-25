// late_parts_test.cpp - a rack hangs a new bomb under its plane after the plane was marked as removed: the release of the plane (gw_world.h 903610) must take it out of the lists of the world (25.12)
#include "guest_env.h"
#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <vector>
#include "../../../../game/world/game_world/src/gw_world_fast.h"
namespace fast_lists { volatile long world_on, bad; Trail worldTrail; }
namespace fn = ::game::exe::fn;
using Env = GuestEnv<gw::CallRet>;
static std::vector<u32> freed, told, left;                                // whose memory is gone, whose watchers were told, who left the lists
static char said[400]; static void note(const char* f, ...) { va_list a; va_start(a, f); vsnprintf(said, sizeof said, f, a); va_end(a); }
static u32 table, world; static bool deaf;                                // deaf: vt[80h] does nothing
static bool isListed(u32 n) { for (u32 l = word(world + 0x28); l; l = word(l + 4)) if (word(l + 8) == n) return true; return false; }
static void enter(u32 n) { const u32 l = block(0xC); word(l + 4) = word(world + 0x28); word(l + 8) = n; word(world + 0x28) = l; }
static void leave(u32 n) { left.push_back(n); if (deaf) return; u32* at = &word(world + 0x28); while (*at && word(*at + 8) != n) at = &word(*at + 4); if (*at) *at = word(*at + 4); }
static u32 node(u32 parent, u32 timer, bool stands) {                     // timer: steps since the kill
    const u32 n = block(0x120); word(n) = table; word(n + 0x3C) = parent; word(n + 0x6C) = timer;
    if (parent) { word(n + 0x44) = word(parent + 0x48); word(parent + 0x48) = n; ++word(parent + 0x50); } else word(word(world + 4)) = n;
    if (stands) enter(n);
    return n;
}
static void release(u32 n) {
    while (word(n + 0x50)) release(word(n + 0x48));
    if (const u32 p = word(n + 0x3C)) { word(p + 0x48) = word(n + 0x44); --word(p + 0x50); } else word(word(world + 4)) = word(n + 0x38);
    freed.push_back(n);
}
static void begin() {
    guest_test::lenient = true; freed.clear(); told.clear(); left.clear(); said[0] = 0; deaf = false; gw::grid_log = note;
    world = block(0x2C); word(world + 4) = block(0xC); table = block(0x100); word(table) = 0x00F10000; word(table + 0x80) = 0x00F10010;
    stub(0x00F10000, [](Cpu& c) { release(c.ecx); }); stub(0x00F10010, [](Cpu& c) { leave(c.ecx); });
    stub(fn::other::BSP_SceneNode_DestroySubtree, [](Cpu& c) { release(c.ecx); }); stub(fn::other::BSP_ObserverEndpoint_NotifySlot04IfAny, [](Cpu& c) { told.push_back(c.ecx); });
}
static void step(bool fast) { Env e; if (fast) gw::fast_world_release(e, world); else gw::world_release_expired_903610(e, world); }
TEST("a bomb hung up under a plane whose removal had begun leaves the lists before its memory goes") {
    for (bool fast : {false, true}) {
        begin(); const u32 plane = node(0, 2, false), rack = node(plane, 2, false), bomb = node(rack, 2, true), other = block(0x120); enter(other); step(fast);
        CHECK(freed.size() == 3); CHECK(!isListed(bomb)); CHECK(isListed(other)); CHECK(left.size() == 1 && left[0] == bomb); CHECK(told == left); CHECK(!strstr(said, "FREED"));
    }
}
TEST("two late parts of one plane both leave") { begin(); const u32 plane = node(0, 2, false), a = node(plane, 2, true), b = node(node(plane, 2, false), 0, true); step(true); CHECK(freed.size() == 4); CHECK(!isListed(a)); CHECK(!isListed(b)); }
TEST("parts that left the lists in time are told nothing") { begin(); node(node(0, 2, false), 2, false); step(true); CHECK(freed.size() == 2); CHECK(left.empty()); CHECK(told.empty()); CHECK(!said[0]); }
TEST("a plane removed only now keeps its parts") { begin(); const u32 plane = node(0, 1, false); node(plane, 1, true); step(true); CHECK(freed.empty()); CHECK(left.empty()); CHECK(word(plane + 0x6C) == 2); }
TEST("a part whose memory went while it stood in the list of everything is named") { begin(); deaf = true; node(node(0, 2, false), 2, true); step(true); CHECK(strstr(said, "FREED IN LIST")); }
