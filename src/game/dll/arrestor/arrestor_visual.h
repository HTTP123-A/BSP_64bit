// arrestor_visual.h - pictures of the arresting wires and tail hooks (arrestor_p2_visual, claude3 10/12/2026, CHUA THU in game).
//
// Pure C++ (no Windows, no game memory), tested offline by tests\visual of the job. The game side
// (arrestor_game32.cpp, section VISUAL) reads model items and writes their local matrices; this file only does the math.
//
// Model side (tools\make_wires.ps1, tools\make_hooks.ps1 of the job; renders in shots\):
//   carrier: per wire two items with Note "arrestor_w<N>a" / "arrestor_w<N>b", parent = the runwaycenter owner (identity),
//            local translation = the sheave point (port a / starboard b) on the deck + 0.12 m, no rotation. Mesh of a spans
//            local x 0..La (a box 5 cm thick), of b -Lb..0, so at rest (identity rotation) both end on the runway centre line.
//   plane:   item with Note "arrestor_hook" (the hook geometry, child of the stock hook item, identity at rest) and the
//            stock hook item carries Note "arrestor_hb<+-deg>" = angle of the hook tip below that item's aft axis.
// Matrices: 16 floats, rows, DirectX row-vector convention (p_parent = p_local * M), translation in m[12..14] - the
// layout of the exe's item local matrix (item+B0h, written through vtbl[0x38] = 0xB6DB10).
#pragma once
#include "arrestor_core.h"

namespace arrestor {
namespace vis {

void Identity(float m[16]);
void Translation(float m[16], V3 t);

// One half of a pendant, posed so that its centre-line end goes to `m` (ship-local) while the sheave end stays at `pivot`.
//   sideB = false (item a): rest mesh spans local x 0..L with L = centreX - pivot.x  (> 0)
//   sideB = true  (item b): rest mesh spans local x -L..0 with L = pivot.x - centreX (> 0)
// X row = (m - pivot) / L (scaled: the cable stretches), Y row = unit "up" orthogonal to it, Z row = X x Y (unit),
// translation = pivot. m == rest centre gives the identity rotation. false (out = rest) when L < 0.5 m or m is on the pivot.
bool WireHalf(V3 pivot, float centreX, V3 m, bool sideB, float out[16]);

// Parted pendant: each half a 1.5 m stub at its sheave, drooping 0.1 m (the core keeps a broken pendant broken).
void BrokenHalf(V3 pivot, float centreX, bool sideB, float out[16]);

// Model wire nearest to the core wire along z, -1 when none within tol metres (model and core layouts can differ:
// [arrestor.jet] has 4 wires from 40 m, the models carry the [arrestor.ww2] 6 from 25 m; a wire left out of a model
// because there is no deck under it has no picture).
int MatchWire(const float* modelZ, int n, float coreZ, float tol);

// Middle point of the model wire: its rest centre plus the core's displacement of the pendant middle (ship-local,
// core m - the middle of the core's own a..b). The core deck height (runwaycenter / measured) and the model deck can
// differ by up to a metre, so only the displacement is carried over.
V3 VisualMid(const WireVisual& w, V3 modelRestCentre);
bool Displaced(const WireVisual& w, V3 modelRestCentre, float eps);

// Hook arm: core angle (hc, hs) = (cos, sin) of the arm below the plane's aft axis; the stock picture shows the tip
// sigma below it (sigma = base item pitch + its Note angle). Arm local = R_x(theta - sigma) (+ = tip down).
void HookArm(float hc, float hs, float cSig, float sSig, float out[16]);
// sigma from the stock hook item's local matrix (pitch = atan2(m[9], m[10])) and the Note angle (degrees). Once per plane.
void Sigma(const float baseLocal[16], float betaDeg, float* c, float* s);
// Note text "arrestor_hb<+-deg>" for deg (the game side finds the base item by trying -45..60)
void HookBaseNote(int deg, char* out, int cap);

// sound / spark events for Lua (Ultra.ArrestorEvents): kind + world point, small ring (oldest dropped when full)
enum EventKind : int { kEvCatch = 1, kEvBreak = 2, kEvRelease = 3 };   // (EV_BREAK is a windows.h macro)
struct Event { int kind; float x, y, z; unsigned t; };   // t: caller's clock (ms) at Push
class EventQueue {
public:
    void Push(int kind, V3 p, unsigned t);
    // oldest first; events older than maxAge ms (now - t) are dropped (counted in stale()); returns how many
    int Pop(Event* out, int cap, unsigned now, unsigned maxAge);
    long long pushed() const { return pushed_; }
    long long dropped() const { return dropped_; }
    long long stale() const { return stale_; }
private:
    static constexpr int kCap = 32;
    Event q_[kCap]{};
    int head_ = 0, n_ = 0;
    long long pushed_ = 0, dropped_ = 0, stale_ = 0;
};

// per carrier: rising edges of engaged / broken per core wire -> events
struct EdgeState {
    bool engaged[kMaxWires]{}, broken[kMaxWires]{};
    // returns the event kind for wire i this frame (0 = none) and remembers the state
    int Step(int i, bool engaged, bool broken);
};

// One carrier's pictures: model wires (rest matrices read once from the items) and what was drawn last frame.
struct ShipPics {
    int n = 0;                          // model wires found (pairs a/b)
    float rest[kMaxWires][2][16]{};     // item local matrices at load (translation = sheave point)
    float z[kMaxWires]{};               // ship-local z of each model wire
    bool posed[kMaxWires]{};            // drawn away from rest now
    EdgeState edge;
};
struct PicWrite { int j, side; float m[16]; };   // item (model wire j, side 0 = a / 1 = b) <- local matrix m
struct PicEvent { int kind; V3 local; };         // ship-local point
struct PlanStats { int poses = 0, rests = 0, faults = 0; };
// Per frame: the core's wires (WireVisualOf, ship-local) -> the item matrices to write (only changes: a wire at rest is
// written once, when it comes back) and the catch / break / release events. Returns the number of writes.
int PlanShip(ShipPics& s, const WireVisual* wv, int n, float tol, PicWrite* w, int wcap, PicEvent* ev, int evcap, int* nev, PlanStats* st);

}  // namespace vis
}  // namespace arrestor
