// mr_spawn_ending.h - ours: a SpawnNew that finds no place does not wait for ever. The game (94C490) puts such a request back into the queue each time,
// without a word, and the script waits for a callback that never comes: IJN28, IJN14 and IJN36 lost their air strikes that way.
// After kPatience seconds of game time without a place the search goes on by the game's own rule (94A140 -> 941D30: on the map, no land for ships, the
// distances to the others that the script asked for), but all around the wanted place and ring by ring outwards from it, so the first free place is the
// nearest. When the whole map has none, the distances to the others are cut to a quarter and the search begins again. Every step is in the log.
// Requests of a player (callback "supportmanager") wait as before: there the player sees that the place is taken.
#pragma once
#include <cmath>
#include <vector>
#include "own/scene/map_edge.h"
#include "mr_rules.h"

namespace mr {
namespace spawn_ending {
constexpr float kPatience = 60.0f;                                            // seconds of game time
constexpr float kRing = 250.0f;                                               // metres from one ring of 94A140 to the next, and between two places on it
constexpr float kPlacesAtOnce = 1500.0f;                                      // about so many places in one step of the queue: the search never costs a frame
constexpr float kForgotten = 600.0f;                                          // seconds without a step: the script has taken the request back

struct Waiting {
    u32 request, number;                                                      // [7C]: the numbers of the requests, so a new one at the same address is another one
    float since, seen;
    float ring;                                                               // where the next step begins, metres from the wanted place
    i32 passes;                                                               // -1: still the game's own search
};
inline std::vector<Waiting>& waiting() { static std::vector<Waiting> all; return all; }

inline Waiting& entryOf(u32 request, u32 number, float now) {
    std::vector<Waiting>& all = waiting();
    std::erase_if(all, [&](const Waiting& w) { return now < w.seen || now - w.seen > kForgotten || (w.request == request && w.number != number); });   // now < seen: another mission
    for (Waiting& w : all)
        if (w.request == request) return w;
    all.push_back({request, number, now, now, 0.0f, -1});
    return all.back();
}
// how far the wanted place lies outside the map (0 = on it), and how far the furthest corner is
struct Reach { float outside, furthest; };
inline Reach reachOf(float x, float z, const ::map::Edge& map) {
    const float ox = std::fmax(std::fmax(map.west - x, x - map.east), 0.0f), oz = std::fmax(std::fmax(map.south - z, z - map.north), 0.0f);
    return {std::hypot(ox, oz), std::hypot(std::fmax(x - map.west, map.east - x), std::fmax(z - map.south, map.north - z))};
}

// called when the game's own search has found nothing. true: the units are made now ([C0] is set)
template <class E>
bool lookFurther(E& e, u32 r) {
    if (call_i(e, ::game::exe::fn::nativeString::equalsCStringInsensitive, r + 0x84, {::game::exe::var::text::supportmanager}) & 0xFF) return false;
    const float now = e.rf(G_TIME);
    Waiting& w = entryOf(r, e.r32(r + 0x7C), now);
    w.seen = now;
    if (!(now - w.since >= kPatience)) return false;

    constexpr u32 kAngles = 0x68, kDistances = 0x70, kSpacing = 0x9C, kKept = 11;   // [68] angle, angle, distance, distance ... [9C] the 7 numbers of Spacing
    const u32 frame = call_i(e, ::game::exe::fn::spawnRefFrame::getMatrix, r + 0x10, {});
    const float x = e.rf(frame + 0x30), z = e.rf(frame + 0x38);
    const Reach reach = reachOf(x, z, ::map::edgeOf(e.r32(G_GAME)));
    const char* const callback = e.r32(r + 0x88) ? reinterpret_cast<const char*>(static_cast<uintptr_t>(e.r32(r + 0x88))) : "";
    const u32 members = call_i(e, ::game::exe::fn::other::fn_941350, r, {});
    const float first = std::max(std::floor(reach.outside / kRing) * kRing, kRing);
    if (w.passes < 0) {
        x32::glog("script: SpawnNew: NO PLACE for %d units (callback '%s') near x %.0f z %.0f (%.0f m outside the map) in %.0f s: looking all around it", (i32)members, callback, x, z, reach.outside, now - w.since);
        w.passes = 0;
        w.ring = first;
    }

    u32 kept[kKept];
    for (u32 i = 0; i < 4; ++i) kept[i] = e.r32(r + kAngles + 4 * i);
    for (u32 i = 0; i < 7; ++i) kept[4 + i] = e.r32(r + kSpacing + 4 * i);
    constexpr float kPi = 3.14159274f;
    const float middle = (fbits(kept[0]) + fbits(kept[1])) * 0.5f;
    const float rings = std::floor(std::fmax(kPlacesAtOnce * kRing / (2.0f * kPi * w.ring), 1.0f)), last = w.ring + (std::fmin(rings, 20.0f) - 1.0f) * kRing;
    e.wf(r + kAngles, middle - kPi);
    e.wf(r + kAngles + 4, middle + kPi);
    e.wf(r + kDistances, w.ring);
    e.wf(r + kDistances + 4, last);
    const float share = std::ldexp(1.0f, -2 * std::min(w.passes, 12));
    for (u32 i = 0; i < 4; ++i) e.wf(r + kSpacing + 4 * i, fbits(kept[4 + i]) * share);                          // own, enemy, their heights; [4] = the formation stays
    for (u32 i = 5; i < 7; ++i) e.wf(r + kSpacing + 4 * i, fbits(kept[4 + i]) * share * share);                  // the squares
    call_v(e, ::game::exe::fn::other::BSP_SpawnRequest_SolvePlacement, r, {});
    const bool isDone = e.r8(r + 0xC0) != 0;
    for (u32 i = 0; i < 4; ++i) e.w32(r + kAngles + 4 * i, kept[i]);
    for (u32 i = 0; i < 7; ++i) e.w32(r + kSpacing + 4 * i, kept[4 + i]);
    if (isDone) {
        x32::glog("script: SpawnNew: the %d units (callback '%s') came after %.0f s, %.0f to %.0f m from x %.0f z %.0f%s", (i32)members, callback, now - w.since, w.ring, last, x, z, w.passes ? ", nearer to other units than the script wanted" : "");
        std::erase_if(waiting(), [r](const Waiting& one) { return one.request == r; });
        return true;
    }
    w.ring = last + kRing;
    if (w.ring > reach.furthest + kRing) {
        ++w.passes;
        w.ring = first;
        x32::glog("script: SpawnNew: no place on the whole map for %d units (callback '%s'): again, %d", (i32)members, callback, w.passes);
    }
    return false;
}
}  // namespace spawn_ending
}  // namespace mr
