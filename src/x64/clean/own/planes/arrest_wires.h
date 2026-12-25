// arrest_wires.h - the picture of the arresting wires ([carrier] wires_visual). Included by arrest.h only.
// 24.12: until now they were lines given to the renderer's debug line queue (virtual 45 = B290D0). Nothing in the game draws that queue (B2B270,
// virtual 46) or empties it (B29230, virtual 47): no wire was ever seen, and the queue grew by every line of every frame until the game ended.
// Now a wire is a row of 2 m strips, the effect a fire hose is made of (Effects[1170] FireHoseSegment, fire_team.h kHoseRow, made and stopped as
// own/ships/deck_crew.cpp startOnShip / stopOnShip do), hung on the ship's model node: they move with her and cost nothing per frame here.
// Heights: the drawn deck of the class (arrest_core.h deckAt). Only the kShips nearest carriers within kFarM. A wire with a plane in it is taken
// away until its pendant is back at rest (a strip cannot be stretched into the V).
#pragma once
#include "own/shared/mission_end.h"
#include <cstring>
#include "../auto/auto_support.h"
#include "../shared/memory.h"
#include "../shared/owners.h"
#pragma push_macro("far")   // windows.h (plane_steps.cpp) makes far an empty word; fire_team.h has a field of that name
#undef far
#include "../ships/fire_team.h"
#pragma pop_macro("far")

namespace game::planes::arrest_wires {
constexpr int kShips = 2;
constexpr float kFarM = 500.0f, kLookS = 0.25f;
constexpr u32 kEffectOver = 9;                                              // an effect (+9 isOver)
static_assert(::arrest::kStripM == fire_team::kSegmentM, "a wire is laid with strips of the hose's length");

struct Wanted { u32 ship = 0, node = 0; float d2 = 0.0f; Vec3 offset{}; ::arrest::Layout layout; const ::arrest::DeckRow* deck = nullptr; u32 free = 0; };   // free: bit i = wire i shows
struct Shown { u32 ship = 0, node = 0; int count[::arrest::kMostWires + 1] = {}; u32 effects[::arrest::kMostWires + 1][::arrest::kMostStrips] = {}; };
struct State { std::mutex lock; Shown ships[kShips]; float at = -1.0f; bool rowMissing = false, said = false; };
inline State& state() { static State s; return s; }

inline bool plausible(u32 a) { return a >= exe_fields::kNoObjectBelow && a < exe_fields::kNoObjectFrom && (a & 3u) == 0; }
template <class T> inline T& mem(u32 a) { return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(a)); }
inline Lock* effectsLock() {
    const u32 owner = call<u32>(::game::exe::fn::effects::effectLock, 0), lock = owner ? mem<u32>(owner + 4) : 0u;
    return plausible(lock) ? reinterpret_cast<Lock*>(static_cast<std::uintptr_t>(lock)) : nullptr;
}
inline void letGoOf(u32 object) {
    if (plausible(object) && _InterlockedDecrement(&mem<volatile WinLong>(object + 4)) == 0) callVirtual(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(object)), 0);
}
inline u32 start(u32 node, const float* frame) {                           // 0 = the row is not loaded
    OnGameStack<u32, 4> kind;
    call(::game::exe::fn::effects::effectById, call(::game::exe::fn::effects::effectKinds, 0), {addressOf(kind.get()), fire_team::kHoseRow, 0u});
    const u32 description = *kind.get();
    if (!plausible(description)) return 0;
    OnGameStack<float, 64> place;
    std::memcpy(place.get(), frame, 64);
    OnGameStack<u32, 4> made;
    _InterlockedIncrement(&mem<volatile WinLong>(description + 4));         // the starter takes one user over
    { const Guard guard(effectsLock()); callRegisters(::game::exe::fn::effect::startOnNode, addressOf(made.get()), node, {description, addressOf(place.get()), 1u, 0u, 0u}); }
    letGoOf(description);
    return *made.get();                                                     // one user: ours
}
inline void end(Shown& s, int wire) {
    if (s.count[wire] == 0) return;
    const Guard guard(effectsLock());
    for (int k = 0; k < s.count[wire]; ++k) {
        const u32 e = s.effects[wire][k];
        if (!plausible(e)) continue;
        call(::game::exe::fn::pointEffect::stopAllParts, e); mem<u8>(e + kEffectOver) = 1;
        letGoOf(e);
    }
    s.count[wire] = 0;
}
inline void endAll(Shown& s) { for (int i = 0; i <= ::arrest::kMostWires; ++i) end(s, i); s = Shown{}; }
inline const ::game::mission_end::Registered kMissionEnd("arresting wires", +[] {
    auto& s = state();
    std::lock_guard guard(s.lock);
    for (Shown& ship : s.ships) endAll(ship);
    s.at = -1.0f;
    s.rowMissing = s.said = false;
});
inline void lay(Shown& s, const Wanted& w, int wire) {
    ::arrest::Strip strips[::arrest::kMostStrips];
    const int n = ::arrest::stripsOf(w.layout, w.deck, wire, strips);
    for (int k = 0; k < n; ++k) {
        float m[16];
        const ::arrest::Strip& a = strips[k];                               // the landing frame is the model's, moved to the runwaycenter point
        fire_team::effectFrame({{a.x + w.offset.x, a.y + w.offset.y, a.z + w.offset.z}, {a.along, 0.0f, 0.0f}}, fire_team::kConeAxis, m);
        const u32 e = start(w.node, m);
        if (!e) { state().rowMissing = true; return; }
        s.effects[wire][s.count[wire]++] = e;
    }
}
// `find(Wanted*, most)` gives the carriers whose wires are to be seen, the nearest first; it runs only when something is due
template <class FIND> inline void tick(float now, FIND find) {
    State& s = state();
    const std::unique_lock<std::mutex> hold(s.lock, std::try_to_lock);
    if (!hold.owns_lock()) return;
    if (now < s.at) { for (Shown& x : s.ships) endAll(x); s.rowMissing = false; s.at = -1.0f; }   // a new mission
    if (s.rowMissing || (s.at >= 0.0f && now - s.at < kLookS)) return;
    s.at = now;
    Wanted wanted[kShips];
    const int n = find(wanted, kShips);
    for (Shown& x : s.ships) {
        bool stays = false;
        for (int k = 0; k < n; ++k) stays |= x.ship == wanted[k].ship && x.node == wanted[k].node;
        if (x.ship && !stays) endAll(x);
    }
    for (int k = 0; k < n; ++k) {
        Shown* mine = nullptr;
        for (Shown& x : s.ships) if (x.ship == wanted[k].ship) mine = &x;
        if (!mine) for (Shown& x : s.ships) if (!x.ship) { mine = &x; break; }
        if (!mine) continue;
        mine->ship = wanted[k].ship; mine->node = wanted[k].node;
        int strips = 0;
        for (int i = 0; i <= wanted[k].layout.n && !s.rowMissing; ++i) {
            const bool show = (wanted[k].free >> i & 1u) != 0;
            if (!show) end(*mine, i);
            else if (mine->count[i] == 0) lay(*mine, wanted[k], i);
            strips += mine->count[i];
        }
        if (!s.said) {
            s.said = true;
            if (s.rowMissing) ultra::Log("arrest: wires are not drawn: Effects[%d] is not loaded in this mission (tools/fx/fireteam/fireteam_layer.py)", fire_team::kHoseRow);
            else ultra::Log("arrest: wires drawn on ship %08X: %d strips, deck %s", wanted[k].ship, strips, wanted[k].deck ? "from the class table" : "not in the table: the runwaycenter height");
        }
    }
}
}  // namespace game::planes::arrest_wires
