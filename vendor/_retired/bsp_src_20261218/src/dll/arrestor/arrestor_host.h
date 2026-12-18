// arrestor_host.h - host side of the arresting wires for MOD\hybrid (arrestor_hybrid_p1, 10/12/2026, CHUA THU in game).
//
// Pure C++ (no Windows, no game memory): the game32 hook layer (arrestor_game32.cpp) reads the exe and calls this;
// the offline tests (tests\host) call it with a simulated game. One object, NOT thread-safe: the caller holds a lock.
//
// What it decides, per plane that has an AI `land` task on a carrier:
//   - feeds arrestor::Recovery (arrestor_core) every plane step with poses read from the game;
//   - deck wire value: the exe's always-catching wire (ctl+ACh, decel in m/s^2 along the body axis) is replaced by
//     0 before a catch / after a bolter, by the core's valve decel while Arrested, by hold_acc while Stopped;
//   - wave-off / bolter / ramp strike / wire break: asks the land task to abort (done byte of begin/final/park), the
//     exe's own land/abort state then climbs out and queues the plane again ("AI cu");
//   - after max_passes failed passes of one plane: hands the plane back to the stock wire (always catches);
//   - one log line per landing outcome.
#pragma once
#include "arrestor_core.h"

namespace arrestor {
namespace host {

constexpr int kMaxSlots = 48, kMaxShips = 8;

// land task states as ultra::ailand numbers them (task+4C4h .. +64Ch)
enum State : int { S_MOVETO = 0, S_FOLLOW, S_LINE, S_STANDBY, S_BEGIN, S_FINAL, S_PARK, S_ABORT, S_UNKNOWN = 0xFF };

struct Settings {             // [arrestor] in bsp_ultra.ini (host side; the core tables come from arrestor.ini text)
    int maxPasses = 2;        // failed passes (wave-off/bolter/...) of one plane, then the stock wire catches ("arcade")
    float thrustAcc = 5.f;    // m/s^2 at throttle 1.0 (core: wire break + valve)
    float holdAcc = 3.f;      // m/s^2 written to the wire while the core holds a stopped plane
    float accelScale = 1.f;   // core decel (m/s^2) -> ctl+ACh (exe: dyn+0Ch -= ctl+ACh, body-z decel in m/s^2)
    float aiTolScale = 1.5f;  // AI: glide / lineup / heading / bank / ship tolerances x this (1 = ini values)
    float aiWireHeight = 0.f; // > 0: pendant height used by the hook test (AI does not flare like a pilot)
    // The AI flies the exe's own final, not a carrier glide: 15 real AI finals (automation runs 08-09/12, jets) came down
    // at 7.7-10.5 deg with ~6 m/s sink, so the LSO glide/sink gate waved off every one of them (tests\replay). Default:
    // no glide (HIGH/LOW) and no sink gate for AI; trap or bolter then comes from the hook on the deck. 1 = full LSO gate.
    bool aiGlideGate = false;
    float aiSinkMax = 0.f;    // > 0: sink gate for AI in close (m/s); 0 = off (the exe ignores touchdowns above 6 m/s anyway)
    bool hookFromGear = false;// false: hook down whenever the land task is in begin/final/park; true: gear channel
    bool abortOnFail = true;  // wave-off / bolter / ramp strike / wire break -> land/abort (else: log only)
    bool syncSpeed = true;    // TickIn::deckSpeed = game speed over the deck while Arrested
    bool autoDeckY = true;    // deck height measured from the exe's height over deck (+BFCh) while over this ship
    float deckDy = 0.f, deckDz = 0.f;   // manual ramp offset, ship-local metres (added after the measurement)
    float hookMargin = 0.25f; // level attitude: hook tip at rest at least this far below the wheel contact
    int staleSteps = 150;     // plane steps without one tick of its land task -> slot freed
    int staleRules = 600;     // land task ticks (any plane) without one of this plane -> slot freed
    V3 wind{0.f, 0.f, 0.f};   // world m/s (the game has no wind model known here; 0 = ship's own wind only)
    int logLevel = 1;         // 0: outcomes; 1: + pass start, fallback, calibration; 2: + core trace every 15th tick
    bool shadow = false;      // [arrestor] shadow=1 (L 10/12): the stock wire stops the plane, the core only watches
    float stopSpeed = 1.0f, stopTime = 1.0f;   // m/s over the deck for s: a pass ends as STOPPED (no pendant held)
};

struct ShipIn {
    const void* key;
    Pose pose;                // model -> world, orthonormal rows
    V3 runwayCenter;          // ship-local (class +814h..+81Ch, Aux "runwaycenter")
    float runwayLength;       // class +824h (holder +B4h)
    float runwayWidth;        // class +820h
};

struct PlaneIn {
    const void* key;
    const void* cls;          // class pointer: a different class at the same address = a new plane
    float dt;
    Pose pose;
    float stallSpd;           // cls+184h
    bool jet;                 // JetEngines or MaxSpd >= jet_min_maxspd -> [arrestor.jet] table
    float wheelHeight;        // cls+1FCh: origin height over the wheel contact
    float throttle;           // +9F0h
    bool gearDown;            // gear channel down (or no gear channel)
    bool onDeckMode;          // ctl+FCh == 1 (exe runway mode: the wire code runs)
    bool landed;              // +904h
    bool overThisDeck;        // +BF8h and the holder +BF4h belongs to the slot's ship
    float heightOverDeck;     // +BFCh (origin over the deck, exe probe)
};

enum Action : int { A_NONE = 0, A_ABORT = 1 };

struct Stats {
    long long ruleCalls = 0, steps = 0, coreTicks = 0, seeds = 0, wires = 0, aborts = 0, fallbacks = 0, freed = 0;
    long long outcome[7] = {};   // by arrestor::Outcome
    long long landings = 0;      // outcome lines written
    long long touchdowns = 0, stopped = 0;   // L 10/12: touchdown seeds of managed passes; passes ended STOPPED
    long long unfinished = 0;                // L 10/12: passes dropped (slot freed) with no result line
    long long heldTicks = 0, heldDone = 0;   // L 10/12: core ticks of held planes the exe no longer steps / holds finished so
    long long heldForced = 0;                // DX11 10/12: holds finished only because the slot was freed (PumpHeld too late): must be 0
    long long foulAfterHeld = 0;             // DX11 10/12: FOUL_DECK wave-offs within 60 s (host time) after a held plane's TRAP
};

class Host {
public:
    using LogFn = void (*)(const char* line);
    Host() = default;
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;
    ~Host();

    // iniText: arrestor.ini text with [arrestor.ww2] and [arrestor.jet] (nullptr = built-in DefaultIni()).
    void Init(const Settings& s, const char* iniText, LogFn log);
    static const char* DefaultIni();

    // land task tick (call before the exe's rule). Returns A_ABORT when the caller must set the done byte of the
    // current state (begin/final/park only; the exe rule then switches to land/abort).
    Action OnRule(const void* task, const void* plane, const void* ship, int state);
    // cheap test for the per-step hook: the ship the plane is landing on, nullptr = not ours
    const void* ShipFor(const void* plane) const;
    void OnStep(const PlaneIn& p, const ShipIn& s);
    // touchdown (exe 0x7C7417 seeds the wire): true = use *seed instead of stockSeed
    bool OnSeed(const void* plane, float stockSeed, float* seed);
    // each deck step (exe 0x7DC1A7, before dyn+0Ch -= wire): true = write *wire
    bool OnDeckWire(const void* plane, float* wire);
    void Forget(const void* plane);   // plane removed (frees the deck)

    const Stats& stats() const { return st_; }
    // passes still open now (no result line yet): BSPCHECK arrestor_open, INFO only (a pass in progress is not lost). Counters only, no lock
    long long LiveUnfinished() const { long long n = 0; for (const Slot& s : slots_) if (s.used && s.passLive && !s.trapped && !s.reported) ++n; return n; }
    int ActiveSlots() const;
    const Config& BaseConfig(bool jet) const { return jet ? jet_ : ww2_; }
    // test access
    Phase PhaseOf(const void* plane) const;
    int FailsOf(const void* plane) const;
    bool FallbackOf(const void* plane) const;
    float DeckYOf(const void* ship) const;   // ship-local deck height in use (nan when unknown)
    // arrestor_p2_visual (claude3 10/12, CHUA THU): pictures. WireVisuals ticks the pendant spring-back of this ship
    // (DeckState::Tick, which nothing else calls) by dt and fills out[0..n) (ship-local a-m-b of every core wire, the
    // deck of the last slot that built a config or caught a wire on it); 0 = ship not known / no config yet.
    int WireVisuals(const void* ship, float dt, WireVisual* out, int cap);
    // managed plane with a live core (shadow too): the hook arm (cos, sin) below the plane's aft axis; false = stock picture
    bool HookAngle(const void* plane, float* c, float* s) const;

private:
    struct ShipRec {
        const void* key = nullptr;
        DeckState ds;
        V3 rc{};
        float len = 0.f, width = 0.f;
        double calSum = 0.0; int calN = 0; float calMean = 0.f; bool calLogged = false;
        int version = 0;
        float usedY = 0.f;
        Config visCfg; bool visHave = false;   // arrestor_p2_visual: wire layout for the pictures
    };
    struct Slot {
        bool used = false;
        const void* plane = nullptr; const void* task = nullptr; const void* ship = nullptr; const void* cls = nullptr;
        int state = S_UNKNOWN;
        long long lastRule = 0;
        int stepsSince = 0;
        bool landing = false, abortReq = false, fallback = false, trapped = false, passLive = false, resetWhenOff = false;
        bool reported = false;   // L 10/12: this pass printed its LAND result (a WAVEOFF pass stays live until it leaves the area)
        bool hookLatched = false;   // L 10/12: hook lowered in this pass stays down until the pass ends (the land task
                                    // leaves begin/final/park at touchdown: run 19:58, plane rolled over wires 2-6 "hook up")
        int fails = 0, passNo = 0, cfgVersion = -1;
        bool jet = false;
        Config cfg;
        alignas(Recovery) unsigned char recMem[sizeof(Recovery)];
        bool recLive = false;
        Recovery* rec() { return reinterpret_cast<Recovery*>(recMem); }
        const Recovery* rec() const { return reinterpret_cast<const Recovery*>(recMem); }
        bool havePrev = false;
        V3 prevP{}, prevS{}, shipVel{};
        float shipAcc = 0.f;
        TickOut last{};
        TickIn lastIn{}; PlaneIn lastP{}; bool haveIn = false;   // L 10/12: last core input (held-plane ticks)
        long long lastOwnStep = 0; float heldDt = 0.f; bool heldLogged = false;
        bool watchAfter = false; double heldTrapT = 0.0; int lastWatchedState = -999;   // DX11 10/12: exe state after a held TRAP
        // per pass
        float peakG = 0.f, v0 = 0.f, catchZ = 0.f, sinkTd = 0.f;
        float touchZ = 0.f, stopT = 0.f; bool touched = false;   // L 10/12: touchdown z (landing frame), time slow on deck
        int ticksPass = 0;
    };

    Settings set_;
    Config ww2_, jet_;
    LogFn log_ = nullptr;
    Slot slots_[kMaxSlots];
    ShipRec ships_[kMaxShips];
    Stats st_;
    long long ruleSeq_ = 0;
    int nextId_ = 1;
    uint32_t seed_ = 0x2545F491u;

    Slot* Find(const void* plane);
    const Slot* Find(const void* plane) const;
    void Free(Slot& s, const char* why);
    ShipRec* Ship(const void* key, bool create);
    const ShipRec* Ship(const void* key) const;
    void BuildCfg(Slot& s, const ShipRec& r, bool jet, float wheelHeight);
    bool Managed(const Slot& s) const;
    float WireValue(const Slot& s) const;
    void Logf(const char* fmt, ...) const;
    void Outcome(Slot& s, const TickOut& o, const PlaneIn& p, V3 posL);
    // L 10/12 (enable run main 22:52: a plane held in Stopped was never stepped again -> the hold never ended, the deck stayed
    // fouled 65 s, every approach waved off): a held plane the exe stopped stepping is ticked with its last input, its time
    // taken from the other planes' steps (dt / active slots); force = finish now (slot being freed). Reuses Tick + Outcome.
    void PumpHeld(const Slot* stepping, float dt, bool force = false, Slot* only = nullptr);
    double hostT_ = 0.0;              // host time: every plane step adds dt / active slots (deterministic, ~ game time)
    double lastHeldTrapT_ = -1e9;     // host time of the last held plane's TRAP
};

}  // namespace host
}  // namespace arrestor
