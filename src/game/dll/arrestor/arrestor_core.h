// arrestor_core.h - carrier arresting wires + tailhook (prototype, 10/12/2026, CHUA THU in game).
//
// Pure C++17, no Windows, no game memory. One DeckState per carrier, one Recovery per plane that is landing on it.
// The host (hybrid DLL hook or native64 module) feeds poses/velocities once per tick and applies the command it gets back.
//
// Determinism (hybrid x86 DLL and native x64 must give the same answers):
//  - only + - * / and sqrtf in float on the per-tick path; no sin/cos/atan/exp (angles from the ini are converted once by
//    DegSin/DegTan below: plain polynomials, same result on every IEEE-754 machine);
//  - compile with SSE2 (x86: /arch:SSE2, the VS 2022 x86 default) and /fp:precise, no FMA contraction
//    (gcc/clang: -ffp-contract=off). The x87 control word (PC24/PC53 on game threads) then does not touch this code.
//
// Frames: "landing frame" L = origin at the ramp (stern end of the landing area) on the deck surface, +z along the landing
// axis toward the bow, +y up (deck normal), +x starboard. Ship model frame = the game's model frame (+z bow, +y up).
// DeckDef holds the ship-local -> L mapping (offset + optional angled-deck rotation about y).
#pragma once
#include <cstdint>

namespace arrestor {

struct V3 { float x, y, z; };
inline V3 Add(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 Sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 Mul(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float Dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 Lerp(V3 a, V3 b, float t) { return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t}; }
float Len(V3 a);

// world = R * local + t ; r[i][j] row i, column j. Columns = local axes expressed in world.
struct Pose {
    float r[3][3];
    V3 t;
    V3 Apply(V3 l) const;        // local -> world (point)
    V3 Rot(V3 l) const;          // local -> world (direction)
    V3 InvApply(V3 w) const;     // world -> local (point), r orthonormal
    V3 InvRot(V3 w) const;       // world -> local (direction)
    V3 Axis(int c) const { return {r[0][c], r[1][c], r[2][c]}; }
};

// deterministic helpers for config conversion (|deg| <= 60 is plenty for every threshold here)
float DegSin(float deg);
float DegCos(float deg);
float DegTan(float deg);

constexpr int kMaxWires = 6;
constexpr float kG = 9.81f;

struct WireDef {
    float z;           // along the landing axis, metres from the ramp
    float halfSpan;    // half of the pendant length across the deck (sheave to sheave)
    float height;      // pendant height above the deck (bow-spring supports), metres
};

struct DeckDef {
    // ship-local -> landing frame: L = Rot_y(angle) * (p - origin). angledCos/Sin = cos/sin of the angled-deck angle
    // (0 deg for every WW2 carrier in the game; ~9 deg for a modern angled deck, positive = axis turned to port).
    V3 origin{0.f, 0.f, 0.f};  // ramp centre on the deck surface, ship-local (model Aux "deckline": min-z point)
    float angledCos = 1.f, angledSin = 0.f;
    float landHalfWidth = 12.f;// landing area half width (ramp strike / deck contact test)
    float deckLength = 250.f;  // landing area length from the ramp
    float rampZone = 4.f;      // hook/wheels below deck level within this distance behind the ramp = ramp strike
    int nWires = 4;
    WireDef wire[kMaxWires]{};
    V3 ShipToLand(V3 pShip) const;
    V3 ShipToLandDir(V3 dShip) const;
    V3 LandToShip(V3 pLand) const;
    V3 LandToShipDir(V3 dLand) const;
};

// Build a deck from the model's Aux "deckline" (min-z point = ramp) and the wire layout from the ini.
DeckDef MakeDeck(V3 rampShipLocal, float angleDeg, float landHalfWidth, float deckLength,
                 int nWires, float firstWireFromRamp, float wireSpacing, float wireHalfSpan, float wireHeight);

// Tailhook: a 1-DOF arm hinged at `pivot` (plane-local, game model frame +z nose, +y up).
// The arm direction is a unit 2-vector (c, s) in the plane's (aft, down) plane: tip = pivot + L*(c*aft + s*down).
struct HookDef {
    V3 pivot{0.f, -0.4f, -4.5f};
    float length = 1.2f;
    float restDeg = 30.f;       // lowered angle below the aft axis
    float minDeg = 5.f;         // arm stop toward the fuselage
    float maxDeg = 75.f;        // arm stop downward
    float holdDown = 60.f;      // spring (1/s^2) toward restDeg (hook hold-down spring + dashpot)
    float damping = 9.f;        // 1/s
    float restitution = 0.35f;  // bounce of the tip on the deck (0 = dead, 1 = elastic)
    float jitter = 0.25f;       // +- relative spread of restitution per pass (deterministic, seeded)
    float gearHeight = 1.6f;    // plane origin height above the wheel contact, metres
};

// Arresting engine: "constant run-out valve" (Mk 7 style: the valve opens so the plane stops at the run-out whatever its
// speed) + spring recoil after the stop. Only + - * / per step.
struct ArrestDef {
    float targetDecelG = 2.8f;  // the valve aims at this decel ...
    float runoutMin = 25.f;     // ... with the run-out kept in [min, max] metres
    float runoutMax = 100.f;
    float maxDecelG = 4.5f;     // valve saturates here (overspeed -> longer run-out)
    float breakDecelG = 6.0f;   // required decel above this at engagement -> the pendant parts
    float rampIn = 3.0f;        // metres of cable stretch: force ramps 0 -> full
    float recoil = 1.5f;        // metres the wire pulls the plane back after the stop
    float recoilOmega = 3.0f;   // rad/s of the recoil spring (critically damped)
    float stopSpeed = 0.4f;     // m/s: below this the plane counts as stopped
    float holdTime = 1.5f;      // s after the stop before the trap is final (plane released to the game)
    float retractTime = 2.0f;   // s for the pendant to go back to its rest line (visual)
};

// Threshold table (bang nguong). Angles in degrees, speeds m/s, distances m.
struct Limits {
    float gateDist = 450.f;        // wave-off decisions from this distance behind the ramp to the ramp
    float windowDist = 1500.f;     // the module does nothing outside this distance from the ramp (cheap sphere test)
    float windowHeight = 200.f;    // ... or above this height over the deck
    float waveoffDelay = 0.5f;     // a fault must last this long (s) before the wave-off (no twitch on one bad tick)
    float glideDeg = 3.5f;         // nominal glide slope (hook tip to the target wire)
    float glideTolDeg = 1.5f;      // +- allowed
    int targetWire = 2;            // 0-based: the 3rd wire of 4 ("3-wire")
    float lineupMax = 7.f;         // |x| from the gate to the ramp
    float headingMaxDeg = 8.f;     // track vs landing axis
    float bankMaxDeg = 12.f;
    float speedMinStall = 1.05f;   // airspeed >= StallSpd * this
    float speedMaxStall = 1.80f;   // airspeed <= StallSpd * this
    float closureMax = 85.f;       // speed over the deck, m/s
    float sinkMax = 6.0f;          // sink rate in close, m/s
    float shipRollMaxDeg = 6.f;
    float shipPitchMaxDeg = 2.5f;
    float shipTurnMaxDegS = 1.5f;  // yaw rate
    float wodMin = -100.f;         // wind over deck (headwind along the axis) minimum, m/s (-100 = off)
    float crossMax = 12.f;         // crosswind over the deck, m/s
    float hardSink = 5.5f;         // touchdown sink above this -> R_HARD (host: damage)
    float crashSink = 8.5f;        // ... above this -> crash
    float bolterPast = 6.f;        // hook tip this far past the last wire without a catch -> bolter
};

struct LimitsPre { float tanGlideLo, tanGlideHi, tanHeading, sinBank, sinRoll, sinPitch, turnRadS; };

struct Config {
    DeckDef deck;
    HookDef hook;
    ArrestDef arrest;
    Limits lim;
    LimitsPre pre{};
    // hook arm, precomputed by Prepare
    float restC = 1.f, restS = 0.f, minS = 0.f, maxS = 1.f;
    void Prepare();   // call after any change (ini load)
};

// key=value lines ("deck.first_wire=30", "lim.glide_deg=3.5", ';' comments). Returns keys applied, *bad = unknown keys.
// section != nullptr: only the lines under "[section]" are read (the shipped arrestor.ini has [arrestor.ww2] and [arrestor.jet];
// apply ww2 first, then jet on top). section == nullptr: whole text, every "[...]" header ignored (old behaviour).
int ApplyIni(Config& cfg, const char* text, int* bad = nullptr, const char* section = nullptr);

enum class Phase : uint8_t { Off, Approach, InClose, OnDeck, Arrested, Stopped, Done, GoAround };
enum class Outcome : uint8_t { None, Trap, Bolter, WaveOff, RampStrike, WireBreak, Crash };
enum class Cmd : uint8_t { None, GoAround, Arrest, Hold, Release, Crash };

enum : uint32_t {
    R_SPEED_LOW = 1u << 0, R_SPEED_HIGH = 1u << 1, R_HIGH = 1u << 2, R_LOW = 1u << 3, R_LINEUP = 1u << 4,
    R_HEADING = 1u << 5, R_BANK = 1u << 6, R_SINK = 1u << 7, R_SHIP_ROLL = 1u << 8, R_SHIP_PITCH = 1u << 9,
    R_SHIP_TURN = 1u << 10, R_WOD = 1u << 11, R_CROSSWIND = 1u << 12, R_HOOK_UP = 1u << 13, R_CLOSURE = 1u << 14,
    R_HOOK_SKIP = 1u << 15, R_LONG = 1u << 16, R_HARD = 1u << 17, R_FOUL_DECK = 1u << 18,
};
const char* ReasonName(uint32_t bit);
const char* OutcomeName(Outcome o);
const char* PhaseName(Phase p);
void ReasonText(uint32_t bits, char* out, int cap);   // "HIGH|LINEUP"

// Per carrier: pendant animation + "fouled deck" (a plane still in the wires -> the next one is waved off).
struct DeckState {
    float retract[kMaxWires] = {};   // 1 = just released .. 0 = back at rest
    V3 relM[kMaxWires] = {};         // landing-frame middle point at release
    V3 hook[kMaxWires] = {};         // landing-frame hook point while engaged
    bool engaged[kMaxWires] = {};
    bool broken[kMaxWires] = {};     // parted pendant (stays broken in the prototype)
    int occupant = -1;               // id of the plane in the wires / stopped in the landing area, -1 = clear
    void Tick(float dt, const Config& cfg);
};

// visual state of one pendant, ship-local points; the host poses a 3-point polyline a - m - b
struct WireVisual { V3 a, m, b; float tension; bool engaged, broken; };
void WireVisualOf(const Config& cfg, const DeckState& ds, int wire, WireVisual& out);

struct TickIn {
    float dt;
    Pose ship;          // ship model -> world
    V3 shipVel;         // world m/s
    V3 wind;            // world m/s (air mass velocity)
    Pose plane;         // plane model -> world
    V3 planeVel;        // world m/s
    float stallSpd;     // class StallSpd (m/s)
    float thrustAcc;    // forward acceleration from the engines now, m/s^2 (>= 0)
    bool hookDown;      // hook lowered (game: gear down / landing task active)
    bool landing;       // plane is landing on THIS ship (AI land task or player land order)
    // hybrid P1 (10/12): measured speed along the landing axis relative to the deck (m/s). >= 0: while Arrested the
    // valve runs from this speed instead of its own integrated one (the game applies the decel and adds its own
    // brakes/drag, so the two would drift apart). -1 (default) = old behaviour; the replays/tests never set it.
    // arrestor_waveoff_1012: used only when LOWER than the core's speed (the exe taxis a held plane up the deck at a few
    // m/s; following that upward kept the plane Arrested, the deck fouled, until the exe parked it).
    float deckSpeed = -1.f;
};

struct TickOut {
    Phase phase;
    Cmd cmd;
    Outcome outcome;     // != None only on the tick it happens
    uint32_t reasons;    // why (wave-off / bolter) + flags (R_HARD)
    int wire;            // wire caught (0-based) or -1
    V3 setVel;           // Arrest / Hold: velocity the host writes to the plane (world)
    float setY;          // Arrest / Hold: plane origin world y that keeps the wheels on the deck
    float decelG;        // current wire decel (g)
    float runout;        // metres pulled out
    char grade[8];       // on Trap: "_OK_", "OK", "(OK)", "--"; "B" bolter, "WO" wave-off
};

class Recovery {
public:
    Recovery(const Config* cfg, DeckState* ds, int id, uint32_t seed = 1);
    ~Recovery() { Release(); }
    // Plane removed / killed / teleported while in the wires: free the deck (occupant, engaged wire). Reset() and the
    // destructor call it. Safe to call any time; does nothing if this plane is not the occupant.
    void Release();
    void Reset();
    TickOut Tick(const TickIn& in);
    V3 HookTip() const { return tip_; }           // landing frame
    V3 PlanePos() const { return pos_; }          // landing frame
    Phase phase() const { return phase_; }
    int passes() const { return passes_; }
    int evals() const { return evals_; }          // ticks that ran past the window test (perf)
    void HookArm(float& c, float& s) const { c = hc_; s = hs_; }   // arrestor_p2_visual: arm (cos, sin) below the plane's aft axis

private:
    const Config* cfg_;
    DeckState* ds_;
    int id_;
    uint32_t rng_;
    Phase phase_ = Phase::Off;
    int passes_ = 0, evals_ = 0;
    float hc_ = 1.f, hs_ = 0.f, hw_ = 0.f, rest_ = 0.35f;   // hook arm dir, angular speed, restitution this pass
    bool havePrev_ = false;
    V3 tip_{}, tipPrev_{}, pos_{}, posPrev_{}, shipFwdPrev_{};
    bool touched_ = false, skipped_ = false;
    float touchZ_ = 1e9f;                                    // where the hook first hit the deck (landing z)
    uint32_t faults_ = 0, history_ = 0, flags_ = 0;
    float faultT_ = 0.f;
    int wire_ = -1;
    float s_ = 0.f, v_ = 0.f, runout_ = 0.f, t_ = 0.f, sStop_ = 0.f, vr_ = 0.f, decel_ = 0.f, x_ = 0.f;

    void StartPass();
    void StepHook(float dt, bool down, V3 aft, V3 dn, V3 pivotL);
    uint32_t Gate(const TickIn& in, V3 velL, V3 rightL, float airspeed, float dt);
    TickOut Out(Cmd c, Outcome o) const;
};

}  // namespace arrestor
