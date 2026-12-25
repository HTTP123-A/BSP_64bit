// bomb_drop.cpp - the moment a rack lets a bomb go, for the spread by height and the ships below (altitude2; rules: bomb_spread.h, who uses it:
// ai/bomb_dodge.cpp). Goes ROUND 6E47E0 SessionMessage_BOMBPLATFORM_FIRE_Construct: racks.cpp fireIfReady makes this message for the other
// machines when a round has just left, only on the machine that decides (alone or host). A changed push goes into the bomb and into the rack's
// fields, which the message copies after us: every machine and every saved game has the same bomb.
#include "racks/racks_types.h"
#include "bomb_drop.h"

namespace x32 { Fn wrap_fn(u32 va, Fn f); }

namespace weapons::racks {
namespace {
struct FallingBomb : Entity { u8 unknown150[0x310 - 0x150]; Flight flight; };
static_assert(offsetof(FallingBomb, flight) == 0x310);
constexpr s32 kNuclearBomb = 119;                                           // Bullets id: one bomb whose mission counts on it (us_osumi)

bool isPlainBomb(const FallingBomb* bomb) {                                 // not what else falls from racks (plane_weapons.cpp carriesBombs)
    if (!bomb || !bomb->isKindOf(kinds::kBomb) || !bomb->flight.cls || bomb->flight.cls->fliesStraight) return false;
    for (const s32 other : {kinds::kTorpedo, kinds::kDepthCharge, kinds::kDummy, kinds::kParatrooper, kinds::kRocket}) if (bomb->isKindOf(other)) return false;
    s32 id;
    std::memcpy(&id, bomb->flight.cls->unknown0C, sizeof id);
    return id != kNuclearBomb;
}
void left(Gun* rack, game::u16 handle) {
    auto* const bomb = callRegisters<FallingBomb*>(exe::fn::entity::ofHandle, handle, 0);
    if (!rack->unit || !isPlainBomb(bomb)) return;
    RackState& state = stateOf(rack);
    const Vec3 from = state.start.place, speed = state.velocity;
    Vec3& push = bomb->flight.push;
    bomb_drop::Drop drop{rack->unit.get(), from.x, from.y, from.z, speed.x, speed.y, speed.z, push.x, push.z};
    if (!bomb_drop::released(&drop)) return;
    push = Vec3{drop.driftX, push.y, drop.driftZ};
    state.push = push;
}
x32::Fn g_next = nullptr;
void aroundMessage(x32::Cpu& c) {                                            // (message; rack, handle of the bomb, start, velocity, push)
    const u32 rack = x32::m32(c.esp + 4), handle = x32::m32(c.esp + 8), push = x32::m32(c.esp + 20);
    auto* const gun = x32::gp<Gun>(rack);
    if (rack && static_cast<u32>(reinterpret_cast<uintptr_t>(&stateOf(gun).push)) == push) {
        const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
        left(gun, static_cast<game::u16>(handle));
        c.eax = eax;
        c.ecx = ecx;
        c.edx = edx;
    }
    g_next(c);
}
}  // namespace
}  // namespace weapons::racks

bool bomb_drop::install() {
    using namespace weapons::racks;
    const x32::Fn before = x32::wrap_fn(::game::exe::fn::rack::fireMessage, &aroundMessage);
    if (before == &aroundMessage) return true;                               // already ours (a second install)
    g_next = before;
    return before != nullptr;
}
extern "C" int x64_keep_bomb_drop() { return 1; }
