// arrestor_core.cpp - see arrestor_core.h. Prototype 10/12/2026, CHUA THU in game.
// Copy for MOD\hybrid src\arrestor (arrestor_hybrid_p1): review patch applied (Recovery::Release, ApplyIni section) +
// TickIn::deckSpeed (default -1 = unchanged behaviour, replay hash 83d5aa9c31791271 kept).
#include "arrestor_core.h"
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace arrestor {

float Len(V3 a) { return std::sqrt(Dot(a, a)); }   // sqrtf is correctly rounded (IEEE) on SSE2 and x64

V3 Pose::Rot(V3 l) const {
    return {r[0][0] * l.x + r[0][1] * l.y + r[0][2] * l.z,
            r[1][0] * l.x + r[1][1] * l.y + r[1][2] * l.z,
            r[2][0] * l.x + r[2][1] * l.y + r[2][2] * l.z};
}
V3 Pose::Apply(V3 l) const { return Add(Rot(l), t); }
V3 Pose::InvRot(V3 w) const {
    return {r[0][0] * w.x + r[1][0] * w.y + r[2][0] * w.z,
            r[0][1] * w.x + r[1][1] * w.y + r[2][1] * w.z,
            r[0][2] * w.x + r[1][2] * w.y + r[2][2] * w.z};
}
V3 Pose::InvApply(V3 w) const { return InvRot(Sub(w, t)); }

// ---- deterministic trig for config (Taylor, |x| <= pi/2; fixed evaluation order)
static float PolySin(float x) {
    const float x2 = x * x;
    return x * (1.f - x2 / 6.f * (1.f - x2 / 20.f * (1.f - x2 / 42.f * (1.f - x2 / 72.f * (1.f - x2 / 110.f * (1.f - x2 / 156.f))))));
}
static float PolyCos(float x) {
    const float x2 = x * x;
    return 1.f - x2 / 2.f * (1.f - x2 / 12.f * (1.f - x2 / 30.f * (1.f - x2 / 56.f * (1.f - x2 / 90.f * (1.f - x2 / 132.f)))));
}
static float Rad(float deg) { return deg * 0.017453292519943295f; }
static float ClampDeg(float d) { return d > 90.f ? 90.f : (d < -90.f ? -90.f : d); }
float DegSin(float deg) { return PolySin(Rad(ClampDeg(deg))); }
float DegCos(float deg) { return PolyCos(Rad(ClampDeg(deg))); }
float DegTan(float deg) { const float c = DegCos(deg); return c > 1e-6f ? DegSin(deg) / c : 1e6f; }

// ---- deck
V3 DeckDef::ShipToLand(V3 p) const { return ShipToLandDir(Sub(p, origin)); }
V3 DeckDef::ShipToLandDir(V3 d) const {
    // landing axis in ship frame = (-sin a, 0, cos a) (turned to port), right = (cos a, 0, sin a)
    return {angledCos * d.x + angledSin * d.z, d.y, -angledSin * d.x + angledCos * d.z};
}
V3 DeckDef::LandToShipDir(V3 l) const {
    return {angledCos * l.x - angledSin * l.z, l.y, angledSin * l.x + angledCos * l.z};
}
V3 DeckDef::LandToShip(V3 l) const { return Add(LandToShipDir(l), origin); }

DeckDef MakeDeck(V3 ramp, float angleDeg, float halfW, float len, int n, float first, float spacing, float halfSpan, float h) {
    DeckDef d;
    d.origin = ramp;
    d.angledCos = DegCos(angleDeg);
    d.angledSin = DegSin(angleDeg);
    d.landHalfWidth = halfW;
    d.deckLength = len;
    d.nWires = n < 1 ? 1 : (n > kMaxWires ? kMaxWires : n);
    for (int i = 0; i < d.nWires; ++i) d.wire[i] = {first + spacing * float(i), halfSpan, h};
    return d;
}

void Config::Prepare() {
    pre.tanGlideLo = DegTan(lim.glideDeg - lim.glideTolDeg);
    pre.tanGlideHi = DegTan(lim.glideDeg + lim.glideTolDeg);
    pre.tanHeading = DegTan(lim.headingMaxDeg);
    pre.sinBank = DegSin(lim.bankMaxDeg);
    pre.sinRoll = DegSin(lim.shipRollMaxDeg);
    pre.sinPitch = DegSin(lim.shipPitchMaxDeg);
    pre.turnRadS = Rad(lim.shipTurnMaxDegS);
    restC = DegCos(hook.restDeg);
    restS = DegSin(hook.restDeg);
    minS = DegSin(hook.minDeg);
    maxS = DegSin(hook.maxDeg);
    if (lim.targetWire < 0) lim.targetWire = 0;
    if (lim.targetWire >= deck.nWires) lim.targetWire = deck.nWires - 1;
}

// ---- ini
namespace {
struct Key { const char* name; float* f; int* i; };
int FillKeys(Config& c, float* deckF, int* deckN, Key* k) {
    int n = 0;
    auto F = [&](const char* s, float* p) { k[n++] = {s, p, nullptr}; };
    auto I = [&](const char* s, int* p) { k[n++] = {s, nullptr, p}; };
    // deck layout (rebuilt with MakeDeck after parsing; origin stays = model ramp)
    F("deck.angle", &deckF[0]); F("deck.half_width", &deckF[1]); F("deck.length", &deckF[2]);
    F("deck.first_wire", &deckF[3]); F("deck.spacing", &deckF[4]); F("deck.wire_half_span", &deckF[5]);
    F("deck.wire_height", &deckF[6]); F("deck.ramp_zone", &c.deck.rampZone); I("deck.wires", deckN);
    HookDef& h = c.hook;
    F("hook.x", &h.pivot.x); F("hook.y", &h.pivot.y); F("hook.z", &h.pivot.z); F("hook.length", &h.length);
    F("hook.rest_deg", &h.restDeg); F("hook.min_deg", &h.minDeg); F("hook.max_deg", &h.maxDeg);
    F("hook.hold_down", &h.holdDown); F("hook.damping", &h.damping); F("hook.restitution", &h.restitution);
    F("hook.jitter", &h.jitter); F("hook.gear_height", &h.gearHeight);
    ArrestDef& a = c.arrest;
    F("arrest.target_g", &a.targetDecelG); F("arrest.runout_min", &a.runoutMin); F("arrest.runout_max", &a.runoutMax);
    F("arrest.max_g", &a.maxDecelG); F("arrest.break_g", &a.breakDecelG); F("arrest.ramp_in", &a.rampIn);
    F("arrest.recoil", &a.recoil); F("arrest.recoil_omega", &a.recoilOmega); F("arrest.stop_speed", &a.stopSpeed);
    F("arrest.hold_time", &a.holdTime); F("arrest.retract_time", &a.retractTime);
    Limits& l = c.lim;
    F("lim.gate_dist", &l.gateDist); F("lim.window_dist", &l.windowDist); F("lim.window_height", &l.windowHeight);
    F("lim.waveoff_delay", &l.waveoffDelay); F("lim.glide_deg", &l.glideDeg); F("lim.glide_tol_deg", &l.glideTolDeg);
    I("lim.target_wire", &l.targetWire); F("lim.lineup_max", &l.lineupMax); F("lim.heading_max_deg", &l.headingMaxDeg);
    F("lim.bank_max_deg", &l.bankMaxDeg); F("lim.speed_min_stall", &l.speedMinStall); F("lim.speed_max_stall", &l.speedMaxStall);
    F("lim.closure_max", &l.closureMax); F("lim.sink_max", &l.sinkMax); F("lim.ship_roll_max_deg", &l.shipRollMaxDeg);
    F("lim.ship_pitch_max_deg", &l.shipPitchMaxDeg); F("lim.ship_turn_max_degs", &l.shipTurnMaxDegS);
    F("lim.wod_min", &l.wodMin); F("lim.cross_max", &l.crossMax); F("lim.hard_sink", &l.hardSink);
    F("lim.crash_sink", &l.crashSink); F("lim.bolter_past", &l.bolterPast);
    return n;
}
}  // namespace

int ApplyIni(Config& c, const char* text, int* bad, const char* section) {
    // current deck layout as the defaults of the deck.* keys
    const DeckDef& d0 = c.deck;
    float deckF[7] = {0.f, d0.landHalfWidth, d0.deckLength, d0.nWires ? d0.wire[0].z : 30.f,
                      d0.nWires > 1 ? d0.wire[1].z - d0.wire[0].z : 12.f, d0.wire[0].halfSpan, d0.wire[0].height};
    // angle back from cos/sin: only 0 or the value given in the ini is used, so keep a marker
    bool angleSet = false;
    int deckN = d0.nWires;
    Key keys[96];
    const int nk = FillKeys(c, deckF, &deckN, keys);
    int applied = 0, unknown = 0;
    const char* p = text;
    bool inSec = section == nullptr;
    char line[256];
    while (*p) {
        int n = 0;
        while (*p && *p != '\n' && n < 255) line[n++] = *p++;
        while (*p && *p != '\n') ++p;
        if (*p == '\n') ++p;
        line[n] = 0;
        char* s = line;
        if (char* cm = std::strpbrk(s, ";#")) *cm = 0;
        while (*s == ' ' || *s == '\t') ++s;
        if (*s == '[') {   // section header
            char* e = std::strchr(s, ']');
            if (section && e) { *e = 0; inSec = std::strcmp(s + 1, section) == 0; }
            continue;
        }
        if (!inSec) continue;
        char* eq = std::strchr(s, '=');
        if (!eq) continue;
        *eq = 0;
        char* k = s; char* v = eq + 1;
        while (*k == ' ' || *k == '\t') ++k;
        for (char* e = k + std::strlen(k); e > k && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r'); --e) e[-1] = 0;
        if (!*k) continue;
        int i = 0;
        for (; i < nk; ++i) if (!std::strcmp(keys[i].name, k)) break;
        if (i == nk) { ++unknown; continue; }
        const float val = std::strtof(v, nullptr);
        if (keys[i].f) *keys[i].f = val; else *keys[i].i = int(val);
        if (keys[i].f == &deckF[0]) angleSet = true;
        ++applied;
    }
    const float angle = angleSet ? deckF[0] : 0.f;
    const float keepC = c.deck.angledCos, keepS = c.deck.angledSin, rz = c.deck.rampZone;
    c.deck = MakeDeck(c.deck.origin, angle, deckF[1], deckF[2], deckN, deckF[3], deckF[4], deckF[5], deckF[6]);
    c.deck.rampZone = rz;
    if (!angleSet) { c.deck.angledCos = keepC; c.deck.angledSin = keepS; }
    c.Prepare();
    if (bad) *bad = unknown;
    return applied;
}

// ---- names
const char* ReasonName(uint32_t b) {
    switch (b) {
    case R_SPEED_LOW: return "SLOW"; case R_SPEED_HIGH: return "FAST"; case R_HIGH: return "HIGH"; case R_LOW: return "LOW";
    case R_LINEUP: return "LINEUP"; case R_HEADING: return "HEADING"; case R_BANK: return "BANK"; case R_SINK: return "SINK";
    case R_SHIP_ROLL: return "SHIP_ROLL"; case R_SHIP_PITCH: return "SHIP_PITCH"; case R_SHIP_TURN: return "SHIP_TURN";
    case R_WOD: return "WOD"; case R_CROSSWIND: return "CROSSWIND"; case R_HOOK_UP: return "HOOK_UP";
    case R_CLOSURE: return "CLOSURE"; case R_HOOK_SKIP: return "HOOK_SKIP"; case R_LONG: return "LONG";
    case R_HARD: return "HARD"; case R_FOUL_DECK: return "FOUL_DECK";
    }
    return "?";
}
void ReasonText(uint32_t bits, char* out, int cap) {
    int n = 0;
    out[0] = 0;
    for (int i = 0; i < 32; ++i) {
        if (!(bits & (1u << i))) continue;
        const char* s = ReasonName(1u << i);
        if (n && n < cap - 1) out[n++] = '|';
        while (*s && n < cap - 1) out[n++] = *s++;
        out[n] = 0;
    }
}
const char* OutcomeName(Outcome o) {
    static const char* const k[] = {"NONE", "TRAP", "BOLTER", "WAVEOFF", "RAMP_STRIKE", "WIRE_BREAK", "CRASH"};
    return k[int(o)];
}
const char* PhaseName(Phase p) {
    static const char* const k[] = {"off", "approach", "inclose", "ondeck", "arrested", "stopped", "done", "goaround"};
    return k[int(p)];
}

// ---- deck state / visuals
void DeckState::Tick(float dt, const Config& cfg) {
    const float rt = cfg.arrest.retractTime > 0.01f ? cfg.arrest.retractTime : 0.01f;
    for (int i = 0; i < cfg.deck.nWires; ++i)
        if (!engaged[i] && retract[i] > 0.f) { retract[i] -= dt / rt; if (retract[i] < 0.f) retract[i] = 0.f; }
}

void WireVisualOf(const Config& cfg, const DeckState& ds, int i, WireVisual& o) {
    const WireDef& w = cfg.deck.wire[i];
    const V3 a{-w.halfSpan, w.height, w.z}, b{w.halfSpan, w.height, w.z}, rest{0.f, w.height, w.z};
    V3 m = rest;
    float tension = 0.f;
    if (ds.engaged[i]) {
        m = ds.hook[i];
        const float pull = m.z - w.z;
        tension = pull > 0.f ? (pull < 100.f ? pull / 100.f : 1.f) : 0.f;
    } else if (ds.retract[i] > 0.f) {
        const float r = ds.retract[i], e = r * r * (3.f - 2.f * r);   // smoothstep: fast start, soft landing at rest
        m = Lerp(rest, ds.relM[i], e);
        tension = e * 0.3f;
    }
    if (m.y < 0.f) m.y = 0.f;
    o.a = cfg.deck.LandToShip(a);
    o.b = cfg.deck.LandToShip(b);
    o.m = cfg.deck.LandToShip(m);
    o.tension = tension;
    o.engaged = ds.engaged[i];
    o.broken = ds.broken[i];
}

// ---- recovery
Recovery::Recovery(const Config* cfg, DeckState* ds, int id, uint32_t seed)
    : cfg_(cfg), ds_(ds), id_(id), rng_(seed ? seed : 1u) { Reset(); }

void Recovery::Release() {
    if (!ds_) return;
    if (ds_->occupant == id_) {
        ds_->occupant = -1;
        if (wire_ >= 0 && wire_ < kMaxWires && ds_->engaged[wire_]) {   // pendant springs back from where the hook was
            ds_->engaged[wire_] = false; ds_->retract[wire_] = 1.f; ds_->relM[wire_] = ds_->hook[wire_];
        }
    }
}

void Recovery::Reset() {
    Release();
    phase_ = Phase::Off;
    passes_ = 0;
    evals_ = 0;
    hc_ = cfg_->restC; hs_ = cfg_->restS; hw_ = 0.f;
    havePrev_ = false;
    StartPass();
}

void Recovery::StartPass() {
    // xorshift32 -> restitution jitter for this pass (hook bounce varies a little from pass to pass)
    rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5;
    const float u = float(rng_ >> 8) * (1.f / 16777216.f);   // [0,1)
    rest_ = cfg_->hook.restitution * (1.f + cfg_->hook.jitter * (2.f * u - 1.f));
    touched_ = skipped_ = false;
    touchZ_ = 1e9f;
    faults_ = history_ = flags_ = 0;
    faultT_ = 0.f;
    wire_ = -1;
    s_ = v_ = runout_ = t_ = sStop_ = vr_ = decel_ = x_ = 0.f;
}

TickOut Recovery::Out(Cmd c, Outcome o) const {
    TickOut r{};
    r.phase = phase_;
    r.cmd = c;
    r.outcome = o;
    r.reasons = faults_ | flags_;
    r.wire = wire_;
    r.decelG = decel_;
    r.runout = s_ + x_;
    return r;
}

void Recovery::StepHook(float dt, bool down, V3 aft, V3 dn, V3 pivotL) {
    const Config& c = *cfg_;
    const float tC = down ? c.restC : std::sqrt(1.f - c.minS * c.minS), tS = down ? c.restS : c.minS;
    int n = int(dt * 240.f) + 1;
    if (n > 32) n = 32;
    const float h = dt / float(n);
    for (int k = 0; k < n; ++k) {
        const float sinErr = tS * hc_ - tC * hs_;               // sin(target - angle)
        hw_ += (c.hook.holdDown * sinErr - c.hook.damping * hw_) * h;
        const float d = hw_ * h;
        float nc = hc_ - hs_ * d, ns = hs_ + hc_ * d;
        const float inv = 1.f / std::sqrt(nc * nc + ns * ns);
        hc_ = nc * inv; hs_ = ns * inv;
        if (hs_ < c.minS) { hs_ = c.minS; hc_ = std::sqrt(1.f - hs_ * hs_); if (hw_ < 0.f) hw_ = 0.f; }
        if (hs_ > c.maxS) { hs_ = c.maxS; hc_ = std::sqrt(1.f - hs_ * hs_); if (hw_ > 0.f) hw_ = 0.f; }
    }
    const float L = c.hook.length;
    auto TipAt = [&](float cc, float ss) { return Add(pivotL, Add(Mul(aft, L * cc), Mul(dn, L * ss))); };
    V3 tip = TipAt(hc_, hs_);
    const DeckDef& d = c.deck;
    if (tip.y < 0.f && tip.z >= 0.f && tip.z <= d.deckLength && std::fabs(tip.x) <= d.landHalfWidth + 2.f) {
        const float vy = havePrev_ && dt > 0.f ? (tip.y - tipPrev_.y) / dt : 0.f;   // tip vertical speed vs the deck
        float dyd = L * (-hs_ * aft.y + hc_ * dn.y);                                // d(tip.y)/d(angle) (< 0: lower)
        for (int it = 0; it < 3 && tip.y < 0.f && dyd < -1e-3f; ++it) {             // put the tip on the deck
            const float da = -tip.y / dyd;
            float nc = hc_ - hs_ * da, ns = hs_ + hc_ * da;
            const float inv = 1.f / std::sqrt(nc * nc + ns * ns);
            hc_ = nc * inv; hs_ = ns * inv;
            if (hs_ < c.minS) { hs_ = c.minS; hc_ = std::sqrt(1.f - hs_ * hs_); }
            tip = TipAt(hc_, hs_);
            dyd = L * (-hs_ * aft.y + hc_ * dn.y);
        }
        if (tip.y < 0.f) tip.y = 0.f;                                               // arm on its stop: fuselage on deck
        if (vy < 0.f && dyd < -1e-3f) {
            const float dw = -(1.f + rest_) * vy / dyd;                              // bounce: tip leaves at -e*vy
            hw_ += dw;
            if (hw_ > 0.f) hw_ = 0.f;                                                // never pushed further down
        }
        if (!touched_) touchZ_ = tip.z;
        touched_ = true;
    }
    tip_ = tip;
}

uint32_t Recovery::Gate(const TickIn& in, V3 velL, V3 rightL, float airspeed, float dt) {
    const Config& c = *cfg_;
    const Limits& l = c.lim;
    uint32_t f = 0;
    if (!in.hookDown) f |= R_HOOK_UP;
    if (in.stallSpd > 0.f) {
        if (airspeed < in.stallSpd * l.speedMinStall) f |= R_SPEED_LOW;
        if (airspeed > in.stallSpd * l.speedMaxStall) f |= R_SPEED_HIGH;
    }
    if (velL.z > l.closureMax) f |= R_CLOSURE;
    const WireDef& tw = c.deck.wire[l.targetWire];
    const float dT = tw.z - tip_.z;                       // > 0: still before the target wire
    if (dT > 1.f) {
        const float h = tip_.y - tw.height;
        if (h > c.pre.tanGlideHi * dT) f |= R_HIGH;
        if (h < c.pre.tanGlideLo * dT) f |= R_LOW;
    }
    if (std::fabs(pos_.x) > l.lineupMax + 0.03f * -pos_.z) f |= R_LINEUP;   // ~1.7 deg cone + fixed box
    if (velL.z > 1.f && std::fabs(velL.x) > c.pre.tanHeading * velL.z) f |= R_HEADING;
    if (std::fabs(rightL.y) > c.pre.sinBank) f |= R_BANK;
    if (-velL.y > l.sinkMax && pos_.z > -0.4f * l.gateDist) f |= R_SINK;
    if (std::fabs(in.ship.Axis(0).y) > c.pre.sinRoll) f |= R_SHIP_ROLL;
    if (std::fabs(in.ship.Axis(2).y) > c.pre.sinPitch) f |= R_SHIP_PITCH;
    const V3 fwd = in.ship.Axis(2);
    if (havePrev_ && dt > 0.f) {
        const float cr = shipFwdPrev_.z * fwd.x - shipFwdPrev_.x * fwd.z;   // sin of the yaw change (y of prev x cur)
        if (std::fabs(cr) > c.pre.turnRadS * dt) f |= R_SHIP_TURN;
    }
    const V3 airL = c.deck.ShipToLandDir(in.ship.InvRot(Sub(in.wind, in.shipVel)));   // air moving over the deck
    if (-airL.z < l.wodMin) f |= R_WOD;
    if (std::fabs(airL.x) > l.crossMax) f |= R_CROSSWIND;
    if (ds_ && ds_->occupant >= 0 && ds_->occupant != id_) f |= R_FOUL_DECK;
    return f;
}

TickOut Recovery::Tick(const TickIn& in) {
    const Config& c = *cfg_;
    const DeckDef& d = c.deck;
    const Limits& l = c.lim;
    const float dt = in.dt > 1e-4f ? in.dt : 1e-4f;
    const V3 pos = d.ShipToLand(in.ship.InvApply(in.plane.t));   // ~20 flops: the window test below needs only this

    if (phase_ == Phase::Off) {
        if (!in.landing || pos.z > d.wire[0].z - 5.f || pos.z < -l.windowDist || pos.y > l.windowHeight ||
            std::fabs(pos.x) > l.windowDist) { havePrev_ = false; return Out(Cmd::None, Outcome::None); }
        StartPass();
        phase_ = Phase::Approach;
    }
    if (phase_ == Phase::Done) return Out(Cmd::None, Outcome::None);
    ++evals_;

    auto L = [&](V3 w) { return d.ShipToLandDir(in.ship.InvRot(w)); };
    const V3 rightL = L(in.plane.Axis(0)), upL = L(in.plane.Axis(1)), fwdL = L(in.plane.Axis(2));
    const V3 aft = Mul(fwdL, -1.f), dn = Mul(upL, -1.f);
    const V3 pivotL = Add(pos, Add(Mul(rightL, c.hook.pivot.x), Add(Mul(upL, c.hook.pivot.y), Mul(fwdL, c.hook.pivot.z))));
    V3 velL = havePrev_ ? Mul(Sub(pos, posPrev_), 1.f / dt) : L(Sub(in.planeVel, in.shipVel));
    const float airspeed = Len(Sub(in.planeVel, in.wind));
    pos_ = pos;
    if (!havePrev_) tipPrev_ = tip_;
    StepHook(dt, in.hookDown, aft, dn, pivotL);
    if (!havePrev_) tipPrev_ = tip_;

    TickOut out = Out(Cmd::None, Outcome::None);
    const float wheelY = pos.y - c.hook.gearHeight * upL.y;
    const bool overDeck = pos.z >= 0.f && pos.z <= d.deckLength && std::fabs(pos.x) <= d.landHalfWidth;
    auto Finish = [&](Phase p, Cmd cmd, Outcome o, const char* grade) {
        phase_ = p;
        out = Out(cmd, o);
        std::strncpy(out.grade, grade, sizeof(out.grade) - 1);
    };
    auto Deck = [&]() {   // arrest/hold outputs: velocity along the axis only, wheels on the deck
        const V3 axisW = in.ship.Rot(d.LandToShipDir({0.f, 0.f, 1.f}));
        out.setVel = Add(in.shipVel, Mul(axisW, v_ > 0.f ? v_ : vr_));
        out.setY = in.ship.Apply(d.LandToShip({pos.x, 0.f, pos.z})).y + c.hook.gearHeight;
        if (ds_ && wire_ >= 0) ds_->hook[wire_] = tip_;
    };

    switch (phase_) {
    case Phase::Approach:
    case Phase::InClose:
    case Phase::OnDeck: {
        if (phase_ == Phase::Approach) {
            if (pos.z < -l.windowDist * 1.1f || pos.y > l.windowHeight * 1.2f || !in.landing) { phase_ = Phase::Off; break; }
            if (pos.z >= -l.gateDist) phase_ = Phase::InClose;
        }
        if (phase_ == Phase::Approach) break;
        // ramp strike: hook or wheels below deck level just behind the ramp
        if ((tip_.z < 0.f && tip_.z > -d.rampZone && tip_.y < 0.f && std::fabs(tip_.x) <= d.landHalfWidth) ||
            (pos.z < 0.f && pos.z > -d.rampZone && wheelY < 0.f && std::fabs(pos.x) <= d.landHalfWidth)) {
            Finish(Phase::Done, Cmd::Crash, Outcome::RampStrike, "C");
            break;
        }
        if (pos.z < 0.f) {   // before the ramp: the LSO can still wave off
            faults_ = Gate(in, velL, rightL, airspeed, dt);
            history_ |= faults_;
            faultT_ = faults_ ? faultT_ + dt : 0.f;
            if (faultT_ >= l.waveoffDelay || (faults_ & R_FOUL_DECK)) {
                Finish(Phase::GoAround, Cmd::GoAround, Outcome::WaveOff, "WO");
                passes_++;
                break;
            }
        } else faults_ = 0;
        // touchdown
        if (phase_ == Phase::InClose && overDeck && wheelY <= 0.05f) {
            const float sinkIn = -L(Sub(in.planeVel, in.shipVel)).y;   // host velocity (game: vtable[34h])
            const float sink = -velL.y > sinkIn ? -velL.y : sinkIn;
            if (sink > l.crashSink) { Finish(Phase::Done, Cmd::Crash, Outcome::Crash, "C"); break; }
            if (sink > l.hardSink) flags_ |= R_HARD;
            phase_ = Phase::OnDeck;
        }
        // catch: the hook tip path of this tick crosses a pendant line at or below the pendant
        if (in.hookDown && tipPrev_.z < tip_.z) {
            for (int i = 0; i < d.nWires; ++i) {
                const WireDef& w = d.wire[i];
                if (!(tipPrev_.z < w.z && tip_.z >= w.z)) continue;
                const float t = (w.z - tipPrev_.z) / (tip_.z - tipPrev_.z);
                const V3 p = Lerp(tipPrev_, tip_, t);
                if (ds_ && ds_->broken[i]) continue;
                if (std::fabs(p.x) > w.halfSpan) continue;
                if (p.y > w.height) { if (touched_) { skipped_ = true; flags_ |= R_HOOK_SKIP; } continue; }
                // engaged
                wire_ = i;
                const float v0 = velL.z;
                const ArrestDef& a = c.arrest;
                float R = v0 * v0 / (2.f * a.targetDecelG * kG);
                R = R < a.runoutMin ? a.runoutMin : (R > a.runoutMax ? a.runoutMax : R);
                const float need = v0 * v0 / (2.f * R) + in.thrustAcc;
                if (need > a.breakDecelG * kG) {
                    if (ds_) ds_->broken[i] = true;
                    flags_ |= R_CLOSURE;
                    Finish(Phase::GoAround, Cmd::GoAround, Outcome::WireBreak, "B");
                    passes_++;
                    break;
                }
                runout_ = R; v_ = v0; s_ = 0.f;
                phase_ = Phase::Arrested;
                if (ds_) { ds_->engaged[i] = true; ds_->hook[i] = tip_; ds_->occupant = id_; ds_->retract[i] = 0.f; }
                break;
            }
            if (phase_ != Phase::InClose && phase_ != Phase::OnDeck) {
                if (phase_ == Phase::Arrested) { out = Out(Cmd::Arrest, Outcome::None); Deck(); }
                break;
            }
        }
        // bolter: hook past the last pendant with no catch
        const float lastZ = d.wire[d.nWires - 1].z;
        if (tip_.z > lastZ + l.bolterPast) {
            if (!in.hookDown) flags_ |= R_HOOK_UP;
            else if (skipped_) flags_ |= R_HOOK_SKIP;
            else if (!touched_ || touchZ_ > lastZ) flags_ |= R_LONG;   // hook first hit the deck past the wires
            Finish(Phase::GoAround, Cmd::GoAround, Outcome::Bolter, "B");
            passes_++;
        }
        break;
    }
    case Phase::Arrested: {
        const ArrestDef& a = c.arrest;
        int n = int(dt * 240.f) + 1; if (n > 64) n = 64;
        const float h = dt / float(n), maxA = a.maxDecelG * kG;
        float aw = 0.f;
        // host sync (hybrid P1): the game's own speed over the deck, only DOWNWARD (arrestor_waveoff_1012): the game may be
        // slower than the valve (its own brakes / drag), but once the plane is held the exe's runway code rolls it up the
        // deck at taxi speed whatever the wire says (MERGE3 23:13:50: 138 m in 52 s at 4.45 g). Following that speed kept
        // the core Arrested (deck occupant -> FOUL_DECK for every approach) until the exe parked the plane.
        if (in.deckSpeed >= 0.f && in.deckSpeed < v_) v_ = in.deckSpeed;
        for (int k = 0; k < n && v_ > a.stopSpeed; ++k) {
            float rem = runout_ - s_;
            if (rem < 0.25f) rem = 0.25f;
            const float valve = v_ * v_ / (2.f * rem);
            const float f = s_ < a.rampIn ? 0.15f + 0.85f * s_ / a.rampIn : 1.f;   // cable stretch: soft start
            aw = f * (valve + in.thrustAcc);
            if (aw > maxA) aw = maxA;
            v_ += (in.thrustAcc - aw) * h;
            if (v_ < 0.f) v_ = 0.f;
            s_ += v_ * h;
        }
        decel_ = aw / kG;
        if (v_ <= a.stopSpeed) { v_ = 0.f; sStop_ = s_; t_ = 0.f; vr_ = 0.f; x_ = 0.f; decel_ = 0.f; phase_ = Phase::Stopped; }
        out = Out(phase_ == Phase::Stopped ? Cmd::Hold : Cmd::Arrest, Outcome::None);
        Deck();
        break;
    }
    case Phase::Stopped: {
        const ArrestDef& a = c.arrest;
        int n = int(dt * 240.f) + 1; if (n > 64) n = 64;
        const float h = dt / float(n), w = a.recoilOmega;
        for (int k = 0; k < n; ++k) {   // critically damped pull-back to -recoil
            const float acc = -w * w * (x_ + a.recoil) - 2.f * w * vr_;
            vr_ += acc * h;
            x_ += vr_ * h;
        }
        t_ += dt;
        out = Out(Cmd::Hold, Outcome::None);
        Deck();
        if (t_ >= a.holdTime) {
            char g[8] = "(OK)";
            const int tw = l.targetWire;
            int faults = 0;
            for (uint32_t b = history_; b; b &= b - 1) ++faults;
            if (flags_ & R_HARD) std::strcpy(g, "--");
            else if (wire_ == tw && faults == 0) std::strcpy(g, "_OK_");
            else if (std::abs(wire_ - tw) <= 1 && faults <= 1) std::strcpy(g, "OK");
            if (ds_) {
                ds_->engaged[wire_] = false; ds_->retract[wire_] = 1.f; ds_->relM[wire_] = tip_;
                if (ds_->occupant == id_) ds_->occupant = -1;
            }
            Finish(Phase::Done, Cmd::Release, Outcome::Trap, g);
            out.reasons = history_ | flags_;
        }
        break;
    }
    case Phase::GoAround:
        out = Out(Cmd::GoAround, Outcome::None);
        // re-arm once the plane has left the recovery area (past the bow, climbed out, or far away)
        if (pos.z > d.deckLength + 150.f || pos.y > l.windowHeight || pos.z < -l.windowDist * 1.1f ||
            std::fabs(pos.x) > l.windowDist) {
            phase_ = Phase::Off;
            out = Out(Cmd::None, Outcome::None);
        }
        break;
    default: break;
    }
    tipPrev_ = tip_;
    posPrev_ = pos;
    shipFwdPrev_ = in.ship.Axis(2);
    havePrev_ = true;
    return out;
}

}  // namespace arrestor
