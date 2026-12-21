#include "ship_parts.h"
// 21/12: the script functions of damage act only on an object that can take damage (slot +5C answers yes); the exe does not ask (src/x64/clean/own/script/units.cpp, on purpose). With an object that says no,
// everything behind the question would stay unjudged, so here it says yes. What happens on a no is the work of tools/checks/script_damage.py.
namespace ori {
namespace scriptDamage {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
static void damageable(x32::Cpu&, u32) { answer(slot(0x5C), 1); }
static Many d1({0x0088E000, 0x0088EB50, 0x0088EFF0, 0x0088F3C0, 0x0088F710}, damageable);
}
}
