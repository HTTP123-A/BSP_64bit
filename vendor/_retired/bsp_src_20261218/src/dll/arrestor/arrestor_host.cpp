// arrestor_host.cpp - see arrestor_host.h. arrestor_hybrid_p1 10/12/2026, CHUA THU in game.
#include "arrestor_host.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>

namespace arrestor {
namespace host {

// Built-in tables = MOD\agents\claude3\arrestor_wire_design\proto\arrestor.ini (comments shortened, ASCII).
// The game32 layer reads <exe dir>\arrestor.ini instead when it exists ([arrestor] config=).
const char* Host::DefaultIni() {
    return
        "[arrestor.ww2]\n"
        "deck.angle=0\n" "deck.half_width=12\n" "deck.length=250\n" "deck.wires=6\n" "deck.first_wire=25\n"
        "deck.spacing=9\n" "deck.wire_half_span=11\n" "deck.wire_height=0.12\n" "deck.ramp_zone=4\n"
        "hook.x=0\n" "hook.y=-0.3\n" "hook.z=-5.6\n" "hook.length=1.2\n" "hook.rest_deg=45\n" "hook.min_deg=5\n"
        "hook.max_deg=75\n" "hook.hold_down=60\n" "hook.damping=9\n" "hook.restitution=0.35\n" "hook.jitter=0.25\n"
        "hook.gear_height=1.9\n"
        "arrest.target_g=2.0\n" "arrest.runout_min=20\n" "arrest.runout_max=45\n" "arrest.max_g=4.5\n" "arrest.break_g=6\n"
        "arrest.ramp_in=3\n" "arrest.recoil=1.5\n" "arrest.recoil_omega=3\n" "arrest.stop_speed=0.4\n" "arrest.hold_time=1.5\n"
        "arrest.retract_time=2\n"
        "lim.gate_dist=450\n" "lim.window_dist=1500\n" "lim.window_height=200\n" "lim.waveoff_delay=0.5\n" "lim.glide_deg=3.5\n"
        "lim.glide_tol_deg=1.5\n" "lim.target_wire=2\n" "lim.lineup_max=7\n" "lim.heading_max_deg=8\n" "lim.bank_max_deg=12\n"
        "lim.speed_min_stall=1.0\n" "lim.speed_max_stall=2.4\n" "lim.closure_max=45\n" "lim.sink_max=6\n"
        "lim.ship_roll_max_deg=6\n" "lim.ship_pitch_max_deg=2.5\n" "lim.ship_turn_max_degs=1.5\n" "lim.wod_min=-100\n"
        "lim.cross_max=12\n" "lim.hard_sink=5.5\n" "lim.crash_sink=8.5\n" "lim.bolter_past=6\n"
        "[arrestor.jet]\n"
        "deck.wires=4\n" "deck.first_wire=40\n" "deck.spacing=12\n" "deck.wire_half_span=13\n"
        "hook.y=-0.8\n" "hook.z=-6.0\n" "hook.length=2.2\n" "hook.rest_deg=55\n" "hook.gear_height=2.2\n"
        "arrest.target_g=2.8\n" "arrest.runout_min=90\n" "arrest.runout_max=100\n"
        "lim.speed_min_stall=1.05\n" "lim.speed_max_stall=4.2\n" "lim.closure_max=85\n";
}

Host::~Host() {
    for (Slot& s : slots_)
        if (s.used && s.recLive) { s.rec()->~Recovery(); s.recLive = false; }
}

void Host::Logf(const char* fmt, ...) const {
    if (!log_) return;
    char b[384];
    va_list a;
    va_start(a, fmt);
    std::vsnprintf(b, sizeof b, fmt, a);
    va_end(a);
    log_(b);
}

void Host::Init(const Settings& s, const char* iniText, LogFn log) {
    for (Slot& x : slots_) if (x.used) Free(x, nullptr);
    set_ = s;
    log_ = log;
    if (set_.maxPasses < 0) set_.maxPasses = 0;
    const char* t = iniText ? iniText : DefaultIni();
    ww2_ = Config{};
    int bad1 = 0, bad2 = 0;
    const int n1 = ApplyIni(ww2_, t, &bad1, "arrestor.ww2");
    jet_ = ww2_;
    const int n2 = ApplyIni(jet_, t, &bad2, "arrestor.jet");
    st_ = Stats{};
    Logf("arrestor: tables %s: ww2 %d keys (%d unknown), jet %d keys (%d unknown); max_passes %d, ai_tol_scale %.2f, "
         "hook %s, abort_on_fail %d, sync_speed %d, auto_deck_y %d, ai_glide_gate %d, ai_sink_max %.1f",
         iniText ? "arrestor.ini" : "built-in", n1, bad1, n2, bad2, set_.maxPasses, double(set_.aiTolScale),
         set_.hookFromGear ? "gear" : "task", int(set_.abortOnFail), int(set_.syncSpeed), int(set_.autoDeckY), int(set_.aiGlideGate),
         double(set_.aiSinkMax));
}

Host::Slot* Host::Find(const void* plane) {
    if (!plane) return nullptr;
    for (Slot& s : slots_) if (s.used && s.plane == plane) return &s;
    return nullptr;
}
const Host::Slot* Host::Find(const void* plane) const {
    if (!plane) return nullptr;
    for (const Slot& s : slots_) if (s.used && s.plane == plane) return &s;
    return nullptr;
}

void Host::Free(Slot& s, const char* why) {
    if (!s.used) return;
    if (s.recLive && s.passLive && !s.reported && s.rec()->phase() == Phase::Stopped) PumpHeld(nullptr, 0.f, true, &s);   // held: finish, counted held_forced
    if (s.watchAfter && set_.logLevel >= 1)
        Logf("arrestor: plane %p after held TRAP +%.1f s: slot freed (%s), last exe land state %d", s.plane, hostT_ - s.heldTrapT, why ? why : "re-init", s.state);
    if (why && set_.logLevel >= 1) Logf("arrestor: plane %p slot freed (%s), passes %d, fails %d", s.plane, why, s.passNo, s.fails);
    if (s.passLive && !s.trapped && !s.reported) {   // L 10/12: a pass that never printed its result is counted, not lost
        ++st_.unfinished;
        Logf("arrestor: plane %p pass %d UNFINISHED in phase %s (%s)", s.plane, s.passNo, s.recLive ? PhaseName(s.rec()->phase()) : "-", why ? why : "re-init");
    }
    if (s.recLive) { s.rec()->~Recovery(); s.recLive = false; }   // Release(): frees the deck if it was the occupant
    s = Slot{};
    ++st_.freed;
}

Host::ShipRec* Host::Ship(const void* key, bool create) {
    if (!key) return nullptr;
    for (ShipRec& r : ships_) if (r.key == key) return &r;
    if (!create) return nullptr;
    for (ShipRec& r : ships_) {
        if (r.key) continue;
        // a ship record is only reused when no live slot points at it
        r = ShipRec{};
        r.key = key;
        return &r;
    }
    // full: recycle a record no slot uses
    for (ShipRec& r : ships_) {
        bool inUse = false;
        for (const Slot& s : slots_) if (s.used && s.ship == r.key) inUse = true;
        if (!inUse) { r = ShipRec{}; r.key = key; return &r; }
    }
    return nullptr;
}
const Host::ShipRec* Host::Ship(const void* key) const {
    for (const ShipRec& r : ships_) if (key && r.key == key) return &r;
    return nullptr;
}

void Host::BuildCfg(Slot& s, const ShipRec& r, bool jet, float wheelHeight) {
    Config c = jet ? jet_ : ww2_;
    // deck: ramp = runway centre - half the runway length along the ship axis, on the deck (measured y when known)
    c.deck.origin = {r.rc.x, r.usedY + set_.deckDy, r.rc.z - 0.5f * r.len + set_.deckDz};
    if (r.width > 1.f) c.deck.landHalfWidth = 0.5f * r.width;
    if (r.len > 10.f) c.deck.deckLength = r.len;
    if (wheelHeight > 0.2f && wheelHeight < 10.f) c.hook.gearHeight = wheelHeight;
    // AI tolerances (the AI flies the exe's own pattern, not a 3.5 deg glide)
    const float k = set_.aiTolScale > 0.f ? set_.aiTolScale : 1.f;
    c.lim.glideTolDeg *= k; c.lim.lineupMax *= k; c.lim.headingMaxDeg *= k; c.lim.bankMaxDeg *= k;
    c.lim.shipRollMaxDeg *= k; c.lim.shipPitchMaxDeg *= k; c.lim.shipTurnMaxDegS *= k;
    if (set_.aiWireHeight > 0.f) for (int i = 0; i < c.deck.nWires; ++i) c.deck.wire[i].height = set_.aiWireHeight;
    if (!set_.aiGlideGate) c.lim.glideTolDeg = 80.f;              // HIGH/LOW never trip (glide 3.5 +- 80 deg)
    c.lim.sinkMax = set_.aiSinkMax > 0.f ? set_.aiSinkMax : 100.f;   // SINK only when asked
    c.Prepare();
    // virtual tail hook: at level attitude the tip at rest must reach below the wheels, else it never touches the deck
    const float reach = c.hook.length * c.restS - c.hook.pivot.y;   // metres below the origin
    const float need = c.hook.gearHeight + set_.hookMargin;
    if (reach < need) c.hook.pivot.y -= need - reach;
    c.Prepare();
    s.cfg = c;
    s.jet = jet;
    s.cfgVersion = r.version;
}

Action Host::OnRule(const void* task, const void* plane, const void* ship, int state) {
    ++st_.ruleCalls;
    ++ruleSeq_;
    // stale slots: the task of a plane stopped ticking (landed and removed, retasked, plane deleted)
    for (Slot& s : slots_)
        if (s.used && ruleSeq_ - s.lastRule > set_.staleRules) Free(s, "no land task tick");
    if (!plane || !ship) return A_NONE;
    const bool landingState = state == S_BEGIN || state == S_FINAL || state == S_PARK;
    Slot* s = Find(plane);
    if (s && (s->task != task || s->ship != ship)) { Free(*s, "new land task"); s = nullptr; }
    if (!s) {
        if (!landingState) return A_NONE;
        for (Slot& x : slots_) if (!x.used) { s = &x; break; }
        if (!s) return A_NONE;   // full: this plane keeps the stock wire
        *s = Slot{};
        s->used = true;
        s->plane = plane; s->task = task; s->ship = ship;
        s->lastRule = ruleSeq_;
    }
    if (s->watchAfter && state != s->lastWatchedState) {   // DX11 10/12: what the exe does with the plane after our held TRAP
        s->lastWatchedState = state;
        if (set_.logLevel >= 1) Logf("arrestor: plane %p after held TRAP +%.1f s: exe land state %d", plane, hostT_ - s->heldTrapT, state);
    }
    s->state = state;
    s->lastRule = ruleSeq_;
    s->stepsSince = 0;
    s->landing = landingState;
    // back in the pattern (standby / line / follow / moveto) after a failed pass: the core starts the next pass clean.
    // (GoAround alone re-arms only past the bow, above 200 m or 1650 m out; the exe's circuit may stay closer.)
    if (!landingState && state != S_ABORT && s->recLive && !s->trapped) {
        const Phase ph = s->rec()->phase();
        if (ph == Phase::GoAround || ph == Phase::Done) { s->rec()->Reset(); s->passLive = false; s->resetWhenOff = false; s->hookLatched = false; }
    }
    if (s->abortReq) {
        if (state == S_ABORT) { s->abortReq = false; ++st_.aborts; return A_NONE; }
        if (landingState) return A_ABORT;
        s->abortReq = false;   // already back in the pattern
    }
    return A_NONE;
}

const void* Host::ShipFor(const void* plane) const {
    const Slot* s = Find(plane);
    return s ? s->ship : nullptr;
}

int Host::ActiveSlots() const {
    int n = 0;
    for (const Slot& s : slots_) n += s.used ? 1 : 0;
    return n;
}

bool Host::Managed(const Slot& s) const {
    if (!s.used || s.fallback || s.trapped || !s.recLive) return false;
    // the core must have seen this pass from its start, else (DLL loaded mid-landing ...) the stock wire stays
    return s.passLive;
}

float Host::WireValue(const Slot& s) const {
    const Phase ph = s.rec()->phase();
    if (ph == Phase::Arrested) return s.last.decelG * kG * set_.accelScale;
    if (ph == Phase::Stopped) return set_.holdAcc * set_.accelScale;
    return 0.f;   // before a catch, bolter, wave-off, ramp strike: the hook did not hold a pendant
}

bool Host::OnSeed(const void* plane, float stockSeed, float* seed) {
    Slot* s = Find(plane);
    if (!s || !Managed(*s)) return false;
    ++st_.seeds;
    *seed = WireValue(*s);
    if (!s->touched) { s->touched = true; ++st_.touchdowns; s->touchZ = s->rec()->PlanePos().z; }
    if (set_.logLevel >= 1) {
        const auto& d = s->cfg.deck;
        Logf("arrestor: plane %p touchdown (pass %d, phase %s) at z %.1f (wires %d at z %.1f..%.1f, hook tip y %.2f, land state %d, landing %d, hook latched %d): wire seed %.2f instead of %.2f",
             plane, s->passNo, PhaseName(s->rec()->phase()), double(s->touchZ), d.nWires, double(d.nWires ? d.wire[0].z : 0.f),
             double(d.nWires ? d.wire[d.nWires - 1].z : 0.f), double(s->rec()->HookTip().y), s->state, int(s->landing), int(s->hookLatched),
             double(*seed), double(stockSeed));
    }
    return true;
}

bool Host::OnDeckWire(const void* plane, float* wire) {
    Slot* s = Find(plane);
    if (!s || !Managed(*s)) return false;
    ++st_.wires;
    *wire = WireValue(*s);
    return true;
}

void Host::Forget(const void* plane) {
    if (Slot* s = Find(plane)) Free(*s, "plane removed");
}

void Host::Outcome(Slot& s, const TickOut& o, const PlaneIn& p, V3 posL) {
    ++st_.landings;
    ++st_.outcome[int(o.outcome)];
    s.reported = true;
    if (o.outcome == arrestor::Outcome::WaveOff && (o.reasons & arrestor::R_FOUL_DECK) && hostT_ - lastHeldTrapT_ <= 60.0) ++st_.foulAfterHeld;
    char rs[160];
    ReasonText(o.reasons, rs, sizeof rs);
    const bool fail = o.outcome != arrestor::Outcome::Trap;
    if (fail) ++s.fails;
    const bool willFallback = fail && set_.maxPasses > 0 && s.fails >= set_.maxPasses;
    const char* act = !fail ? "released to the exe" : (willFallback ? "abort + STOCK WIRE next pass" : (set_.abortOnFail ? "abort" : "log only"));
    if (o.outcome == arrestor::Outcome::Trap) {
        Logf("arrestor: LAND #%lld plane %p ship %p %s pass %d TRAP wire %d grade %s reasons %s | g %.2f runout %.1f m "
             "(game %.1f m) v0 %.1f m/s sink %.1f m/s | %s",
             st_.landings, s.plane, s.ship, s.jet ? "jet" : "ww2", s.passNo, o.wire + 1, o.grade, rs[0] ? rs : "-",
             double(s.peakG), double(o.runout), double(posL.z - s.catchZ), double(s.v0), double(s.sinkTd), act);
    } else {
        // arrestor_waveoff_1012: the speed gate's own inputs on this tick (airspeed = |planeVel - wind|, wind 0 = ground
        // speed incl. the ship's), so FAST/SLOW can be compared with the exe's approach speed instead of tuned by eye
        const TickIn& li = s.lastIn;
        const float air = Len(Sub(li.planeVel, li.wind)), closure = Len(Sub(li.planeVel, li.shipVel));
        Logf("arrestor: LAND #%lld plane %p ship %p %s pass %d %s wire %d grade %s reasons %s | g %.2f runout 0.0 m "
             "at z %.1f y %.1f x %.1f | %s | air %.1f m/s (gate %.1f..%.1f) closure %.1f ship %.1f",
             st_.landings, s.plane, s.ship, s.jet ? "jet" : "ww2", s.passNo, o.outcome == arrestor::Outcome::Crash ? "DECK_IMPACT" : OutcomeName(o.outcome), o.wire >= 0 ? o.wire + 1 : 0,
             o.grade[0] ? o.grade : "-", rs[0] ? rs : "-", double(s.peakG), double(posL.z), double(posL.y), double(posL.x), act,
             double(air), double(li.stallSpd * s.cfg.lim.speedMinStall), double(li.stallSpd * s.cfg.lim.speedMaxStall), double(closure),
             double(Len(li.shipVel)));
    }
    (void)p;
    if (!fail) { s.trapped = true; s.passLive = false; return; }
    if (set_.abortOnFail) s.abortReq = true;
    if (o.outcome == arrestor::Outcome::RampStrike || o.outcome == arrestor::Outcome::Crash) s.resetWhenOff = true;
    if (willFallback) {
        s.fallback = true;
        ++st_.fallbacks;
        if (set_.logLevel >= 1) Logf("arrestor: plane %p failed %d passes: stock wire from now on (max_passes %d)", s.plane, s.fails, set_.maxPasses);
    }
}

void Host::PumpHeld(const Slot* stepping, float dt, bool force, Slot* only) {
    const int n = ActiveSlots();
    for (Slot& h : slots_) {
        if (only && &h != only) continue;
        if (!h.used || &h == stepping || !h.recLive || !h.haveIn || h.reported || h.fallback) continue;
        Recovery& rec = *h.rec();
        if (rec.phase() != Phase::Stopped) continue;
        if (!force) {
            if (st_.steps - h.lastOwnStep <= 2LL * n) continue;   // still stepped by the exe: its own ticks run the hold
            h.heldDt += dt / float(n > 0 ? n : 1);
            if (h.heldDt < 0.25f) continue;
        }
        TickIn in = h.lastIn;
        in.dt = force ? h.cfg.arrest.holdTime + 0.1f : h.heldDt;
        h.heldDt = 0.f;
        const TickOut o = rec.Tick(in);
        ++st_.coreTicks; ++st_.heldTicks;
        h.last = o;
        if (!h.heldLogged && set_.logLevel >= 1) {
            h.heldLogged = true;
            Logf("arrestor: plane %p held in the wires, no longer stepped by the exe: hold timed on the host (%s)", h.plane, force ? "slot freed" : "other planes' steps");
        }
        if (o.outcome != arrestor::Outcome::None) {
            if (force) ++st_.heldForced; else ++st_.heldDone;
            if (!force && o.outcome == arrestor::Outcome::Trap) {
                h.watchAfter = true; h.heldTrapT = hostT_; h.lastWatchedState = -999; lastHeldTrapT_ = hostT_;
                if (set_.logLevel >= 1) Logf("arrestor: plane %p held TRAP finished on the host clock; watching the exe land state for 10 s", h.plane);
            }
            Outcome(h, o, h.lastP, rec.PlanePos());
        }
    }
}

void Host::OnStep(const PlaneIn& p, const ShipIn& sh) {
    Slot* sp = Find(p.key);
    if (!sp) return;
    Slot& s = *sp;
    ++st_.steps;
    { const int n = ActiveSlots(); hostT_ += double(p.dt) / double(n > 0 ? n : 1); }
    for (Slot& w : slots_) if (w.used && w.watchAfter && hostT_ - w.heldTrapT > 10.0) {   // DX11 10/12: end of the 10 s watch
        w.watchAfter = false;
        if (set_.logLevel >= 1) Logf("arrestor: plane %p after held TRAP +10 s: exe land state %d (rule ticks seen: %s)", w.plane, w.state, w.lastWatchedState == -999 ? "none" : "yes");
    }
    PumpHeld(&s, p.dt);
    if (++s.stepsSince > set_.staleSteps) { Free(s, "land task stopped ticking"); return; }
    if (s.cls && s.cls != p.cls) { Free(s, "class changed (new plane)"); return; }
    s.cls = p.cls;
    if (sh.key != s.ship) return;
    ShipRec* r = Ship(sh.key, true);
    if (!r) return;
    // runway geometry (class fields); deck y = runwaycenter y until measured
    if (r->len != sh.runwayLength || r->width != sh.runwayWidth || r->rc.x != sh.runwayCenter.x || r->rc.z != sh.runwayCenter.z) {
        r->rc = sh.runwayCenter; r->len = sh.runwayLength; r->width = sh.runwayWidth;
        if (r->calN == 0) r->usedY = sh.runwayCenter.y;
        ++r->version;
    }
    if (r->calN == 0 && r->usedY != sh.runwayCenter.y) { r->usedY = sh.runwayCenter.y; ++r->version; }
    // deck height from the exe's probe: origin - height over deck, while over this ship's runway rectangle
    if (set_.autoDeckY && p.overThisDeck && p.heightOverDeck > 0.f && p.heightOverDeck < 40.f) {
        const V3 w{p.pose.t.x, p.pose.t.y - p.heightOverDeck, p.pose.t.z};
        const V3 l = sh.pose.InvApply(w);
        const bool inside = std::fabs(l.x - r->rc.x) < 0.5f * r->width && std::fabs(l.z - r->rc.z) < 0.5f * r->len;
        if (inside && (r->calN < 5 || std::fabs(l.y - r->calMean) < 1.5f)) {
            r->calSum += l.y; ++r->calN;
            r->calMean = float(r->calSum / r->calN);
            if (r->calN >= 5 && std::fabs(r->calMean - r->usedY) > 0.05f) { r->usedY = r->calMean; ++r->version; }
            if (r->calN == 20 && !r->calLogged && set_.logLevel >= 1) {
                r->calLogged = true;
                Logf("arrestor: ship %p deck y: runwaycenter %.2f, measured %.2f (n %d), runway %.0f x %.0f m, ramp z %.1f",
                     sh.key, double(sh.runwayCenter.y), double(r->calMean), r->calN, double(r->len), double(r->width),
                     double(r->rc.z - 0.5f * r->len));
            }
        }
    }
    if (s.fallback || s.trapped) { s.havePrev = false; return; }
    const bool idle = !s.recLive || s.rec()->phase() == Phase::Off;
    if (!s.recLive || (idle && (s.cfgVersion != r->version || s.jet != p.jet))) {
        BuildCfg(s, *r, p.jet, p.wheelHeight);
        r->visCfg = s.cfg; r->visHave = true;   // arrestor_p2_visual
        if (!s.recLive) {
            seed_ = seed_ * 1664525u + 1013904223u;
            new (s.recMem) Recovery(&s.cfg, &r->ds, nextId_++, seed_ | 1u);
            s.recLive = true;
        }
    }
    // velocities by difference (no exe call): plane every step; ship only when its position changed
    const float dt = p.dt;
    if (!s.havePrev || !(dt > 0.f)) {
        s.havePrev = true; s.prevP = p.pose.t; s.prevS = sh.pose.t; s.shipAcc = 0.f; s.shipVel = {0.f, 0.f, 0.f};
        return;
    }
    const V3 planeVel = Mul(Sub(p.pose.t, s.prevP), 1.f / dt);
    s.shipAcc += dt;
    if (sh.pose.t.x != s.prevS.x || sh.pose.t.y != s.prevS.y || sh.pose.t.z != s.prevS.z) {
        s.shipVel = Mul(Sub(sh.pose.t, s.prevS), 1.f / s.shipAcc);
        s.shipAcc = 0.f;
        s.prevS = sh.pose.t;
    } else if (s.shipAcc > 1.f) {
        s.shipVel = {0.f, 0.f, 0.f};   // ship stopped (or its pose is not refreshed)
    }
    s.prevP = p.pose.t;

    Recovery& rec = *s.rec();
    const Phase before = rec.phase();
    TickIn in{};
    in.dt = dt;
    in.ship = sh.pose;
    in.shipVel = s.shipVel;
    in.wind = set_.wind;
    in.plane = p.pose;
    in.planeVel = planeVel;
    in.stallSpd = p.stallSpd;
    in.thrustAcc = p.throttle > 0.f ? p.throttle * set_.thrustAcc : 0.f;
    if (s.landing && before != Phase::Off) s.hookLatched = true;
    in.hookDown = set_.hookFromGear ? p.gearDown : (s.landing || s.hookLatched);
    in.landing = s.landing;
    const V3 axisW = sh.pose.Rot(s.cfg.deck.LandToShipDir({0.f, 0.f, 1.f}));
    const float deckV = Dot(Sub(planeVel, s.shipVel), axisW);
    // not in shadow (L 10/12, arrestor v3 main): there the stock wire, not ours, moves the plane; following its speed
    // (28 -> 23 -> 1.8 -> 3.4 m/s, taxiing) kept the core in Arrested with no result. In shadow the core runs its own wire.
    // Enable mode had the same taxi (MERGE3 23:13:50-23:14:45, 54 s fouled deck): the core now takes deckSpeed only when it is
    // below its own speed (arrestor_core.cpp, Phase::Arrested), so the arrest ends on the core's run-out.
    if (set_.syncSpeed && !set_.shadow && before == Phase::Arrested && p.onDeckMode) in.deckSpeed = deckV > 0.f ? deckV : 0.f;
    const TickOut o = rec.Tick(in);
    ++st_.coreTicks;
    s.last = o;
    s.lastIn = in; s.lastP = p; s.haveIn = true; s.lastOwnStep = st_.steps; s.heldDt = 0.f;
    const Phase now = rec.phase();
    const V3 posL = rec.PlanePos();
    if (before == Phase::Off && now != Phase::Off) {   // a new pass
        s.passLive = true;
        s.hookLatched = s.landing;
        s.reported = false;
        ++s.passNo;
        s.peakG = 0.f; s.v0 = 0.f; s.catchZ = 0.f; s.sinkTd = 0.f; s.ticksPass = 0; s.touchZ = 0.f; s.stopT = 0.f; s.touched = false;
        if (set_.logLevel >= 1)
            Logf("arrestor: plane %p pass %d on ship %p (%s, deck y %.2f, ramp z %.1f, hook pivot y %.2f, gear %.2f) at z %.0f y %.0f",
                 s.plane, s.passNo, s.ship, s.jet ? "jet" : "ww2", double(s.cfg.deck.origin.y), double(s.cfg.deck.origin.z),
                 double(s.cfg.hook.pivot.y), double(s.cfg.hook.gearHeight), double(posL.z), double(posL.y));
    }
    ++s.ticksPass;
    if (before != Phase::OnDeck && now == Phase::OnDeck) {
        const V3 vL = s.cfg.deck.ShipToLandDir(sh.pose.InvRot(Sub(planeVel, s.shipVel)));
        s.sinkTd = -vL.y;
    }
    if (before != Phase::Arrested && now == Phase::Arrested) { s.v0 = deckV; s.catchZ = posL.z; r->visCfg = s.cfg; r->visHave = true; }
    if (o.decelG > s.peakG) s.peakG = o.decelG;
    if (set_.logLevel >= 2 && (s.ticksPass % 15) == 0)
        Logf("arrestor: trace %p %s z %.1f y %.2f x %.2f tip z %.1f y %.2f v %.1f deckV %.1f g %.2f deckmode %d landed %d state %d hook %d",
             s.plane, PhaseName(now), double(posL.z), double(posL.y), double(posL.x), double(rec.HookTip().z), double(rec.HookTip().y),
             double(Len(Sub(planeVel, s.shipVel))), double(deckV), double(o.decelG), int(p.onDeckMode), int(p.landed), s.state, int(in.hookDown));
    if (o.outcome != arrestor::Outcome::None) Outcome(s, o, p, posL);
    else if (s.passLive && now == Phase::OnDeck) {   // L 10/12: rolled to a stop with no pendant held -> STOPPED, one result line
        if (std::fabs(deckV) < set_.stopSpeed) s.stopT += dt; else s.stopT = 0.f;
        if (s.stopT >= set_.stopTime) {
            ++st_.landings; ++st_.stopped; s.reported = true;
            const auto& d = s.cfg.deck;
            Logf("arrestor: LAND #%lld plane %p ship %p %s pass %d STOPPED no pendant held | touchdown z %.1f stop z %.1f y %.2f x %.2f, wires z %.1f..%.1f, hook tip y %.2f | %s",
                 st_.landings, s.plane, s.ship, s.jet ? "jet" : "ww2", s.passNo, double(s.touchZ), double(posL.z), double(posL.y), double(posL.x),
                 double(d.nWires ? d.wire[0].z : 0.f), double(d.nWires ? d.wire[d.nWires - 1].z : 0.f), double(rec.HookTip().y),
                 set_.shadow ? "shadow: the stock wire stopped it" : "stopped by the exe without a pendant");
            s.trapped = true; s.passLive = false;   // done with this plane (stock handling from here)
        }
    }
    if (now == Phase::Off && before != Phase::Off) s.passLive = false;   // GoAround re-armed after leaving the area
}

int Host::WireVisuals(const void* ship, float dt, WireVisual* out, int cap) {
    ShipRec* r = nullptr;
    for (ShipRec& q : ships_) if (ship && q.key == ship) r = &q;
    if (!r || !r->visHave) return 0;
    if (dt > 0.f && dt < 1.f) r->ds.Tick(dt, r->visCfg);
    const int n = r->visCfg.deck.nWires < cap ? r->visCfg.deck.nWires : cap;
    for (int i = 0; i < n; ++i) WireVisualOf(r->visCfg, r->ds, i, out[i]);
    return n;
}

bool Host::HookAngle(const void* plane, float* c, float* s) const {
    const Slot* sl = Find(plane);
    if (!sl || !Managed(*sl)) return false;   // shadow: the game glue decides ([arrestor] visual_shadow)
    sl->rec()->HookArm(*c, *s);
    return true;
}

Phase Host::PhaseOf(const void* plane) const {
    const Slot* s = Find(plane);
    return s && s->recLive ? s->rec()->phase() : Phase::Off;
}
int Host::FailsOf(const void* plane) const { const Slot* s = Find(plane); return s ? s->fails : -1; }
bool Host::FallbackOf(const void* plane) const { const Slot* s = Find(plane); return s && s->fallback; }
float Host::DeckYOf(const void* ship) const {
    const ShipRec* r = Ship(ship);
    return r ? r->usedY : std::nanf("");
}

}  // namespace host
}  // namespace arrestor
