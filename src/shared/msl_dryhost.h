// MSL2 shadow dry-run: a Host for msl_step.h / msl_sam.h that answers the queries through an inner host (the real Lua state)
// but records the engine commands and keeps the field writes in an overlay instead of running / writing them. The Lua step
// then runs for real with recording wrappers (smartweapons.lua luaMslRecord) and the two command lists + final fields are
// compared (CompareStep).
#pragma once
#include <cmath>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
#include "msl_step.h"
#include "msl_torp.h"

namespace msl {

enum CmdKind : int {
    kCmdTurn = 1, kCmdKill, kCmdPilot, kCmdTravelAlt, kCmdAttackAlt, kCmdTravelSpeed, kCmdSpeed, kCmdEffect, kCmdDamage, kCmdLog,
    kCmdImpact,      // luaStandardImpact(unit, hit, targetPlane) as one opaque call (2c): id = target plane, n = hit point
    kCmdDestroyFx,   // DestroyEffect(unit.SmExhaust)
    kCmdMoveTo,      // PilotMoveTo(unit, pos)
    kCmdNarr,        // 2d: MissionNarrative(text)
    kCmdAamTrace,    // 2d: SmartAamTraceFlight(unit, shot, now, phase, aim, armed), opaque: s = phase .. "+"/"-", n = aim
    kCmdAamTw,       // 2d: SmartAamTraceWrite(now, text), opaque
    kCmdAamLog,      // 2d: SmartAamFlightLog(unit, spec, text), opaque
    kCmdTorpDepth,   // 2e: TorpedoSetSwimDepth(torp, depth): id = torpedo, n[0] = depth
    kCmdLast = kCmdTorpDepth
};
inline const char* CmdName(int k) {
    static const char* n[] = {"?", "turn", "kill", "pilot", "talt", "aalt", "tspeed", "speed", "effect", "damage", "log", "impact", "destroyfx", "moveto", "narr", "aamtrace", "aamtw", "aamlog", "tdepth"};
    return (k >= 1 && k <= kCmdLast) ? n[k] : n[0];
}
inline int CmdKindOf(const char* s) {
    for (int k = 1; k <= kCmdLast; ++k) if (s && std::strcmp(s, CmdName(k)) == 0) return k;
    return 0;
}
struct Cmd {
    int kind = 0;
    double id = std::numeric_limits<double>::quiet_NaN();   // entity argument (target / unit) as its ID, NaN = nil
    double n[3] = {0, 0, 0};
    std::string s;                                          // log text, effect name
};

// ---- fields compared after a tick
enum FieldTag : int { kFNil = 0, kFNum, kFTrue, kFEnt, kFTab, kFOther };
enum FieldKind : int { kKNum = 0, kKEnt, kKTab };
struct FieldSpec { const char* name; int kind; const char* const* comps; int n; const char* parent = nullptr; };   // parent: a table field of unit (2d shot)
struct FieldVal { int tag = kFNil; double v[4] = {0, 0, 0, 0}; };
constexpr int kMaxFields = 32;
inline const char* const kXYZ[] = {"x", "y", "z"};
inline const char* const kXZ[] = {"x", "z"};
inline const char* const kXYZT[] = {"x", "y", "z", "t"};
// 2b: luaMissileStep / luaMissileBoost
inline const FieldSpec kStepSpec[] = {
    {"MslTarget", kKEnt, nullptr, 0}, {"MslRejectedTarget", kKEnt, nullptr, 0}, {"MslOrder", kKNum, nullptr, 0}, {"MslLast", kKNum, nullptr, 0},
    {"MslPos", kKTab, kXYZ, 3}, {"MslAlt", kKNum, nullptr, 0}, {"MslSpeed", kKNum, nullptr, 0}, {"MslSprint", kKNum, nullptr, 0},
    {"MslReport", kKNum, nullptr, 0}, {"MslFuzed", kKNum, nullptr, 0}, {"MslDropHeading", kKNum, nullptr, 0}, {"MgAlign", kKNum, nullptr, 0}};
constexpr int kStepSpecCount = sizeof(kStepSpec) / sizeof(kStepSpec[0]);
// 2c: luaStandardStep after the launch tick
inline const FieldSpec kSamSpec[] = {
    {"SmPrev", kKTab, kXYZ, 3}, {"SmPrevTime", kKNum, nullptr, 0}, {"SmDistance", kKNum, nullptr, 0}, {"SmMisses", kKNum, nullptr, 0},
    {"SmRearmAt", kKNum, nullptr, 0}, {"SmTargetPrev", kKTab, kXYZ, 3}, {"SmAim", kKTab, kXYZ, 3}, {"SmSpeed", kKNum, nullptr, 0},
    {"SmNextReport", kKNum, nullptr, 0}, {"SmSpentSince", kKNum, nullptr, 0}, {"SmCoastCourse", kKTab, kXZ, 2},
    {"SmLastTP", kKTab, kXYZT, 4}, {"SmTVel", kKTab, kXYZ, 3}};
constexpr int kSamSpecCount = sizeof(kSamSpec) / sizeof(kSamSpec[0]);
// 2d: luaAamStep after release (the shot table unit.SmartAamShot; its trace fields are kept by the opaque trace call)
inline const FieldSpec kAamSpec[] = {
    {"departed", kKNum, nullptr, 0, "SmartAamShot"}, {"pilotTargetSet", kKNum, nullptr, 0, "SmartAamShot"},
    {"previous", kKTab, kXYZ, 3, "SmartAamShot"}, {"previousTarget", kKTab, kXYZ, 3, "SmartAamShot"},
    {"plane", kKEnt, nullptr, 0, "SmartAamShot"}, {"group", kKEnt, nullptr, 0, "SmartAamShot"}, {"id", kKNum, nullptr, 0, "SmartAamShot"}};
constexpr int kAamSpecCount = sizeof(kAamSpec) / sizeof(kAamSpec[0]);
// 2e: luaTorpStep with state (fields of the state table SmartTorp[torp.ID or torp]; st.tried is the decoy roll's own)
inline const FieldSpec kTorpSpec[] = {
    {"seen", kKNum, nullptr, 0}, {"last", kKNum, nullptr, 0}, {"x", kKNum, nullptr, 0}, {"z", kKNum, nullptr, 0},
    {"dtAvg", kKNum, nullptr, 0}, {"v", kKNum, nullptr, 0}, {"hx", kKNum, nullptr, 0}, {"hz", kKNum, nullptr, 0},
    {"next", kKNum, nullptr, 0}, {"target", kKEnt, nullptr, 0}, {"sub", kKNum, nullptr, 0}, {"ie", kKNum, nullptr, 0},
    {"derr", kKNum, nullptr, 0}, {"err", kKNum, nullptr, 0}, {"decoy", kKEnt, nullptr, 0}, {"lost", kKNum, nullptr, 0},
    {"asw", kKNum, nullptr, 0}, {"clear", kKNum, nullptr, 0}, {"steer", kKNum, nullptr, 0}, {"w", kKNum, nullptr, 0},
    {"slope", kKNum, nullptr, 0}, {"depth", kKNum, nullptr, 0}, {"turnSide", kKNum, nullptr, 0}, {"avoidLog", kKNum, nullptr, 0},
    {"report", kKNum, nullptr, 0}, {"autoDecoy", kKNum, nullptr, 0}};
constexpr int kTorpSpecCount = sizeof(kTorpSpec) / sizeof(kTorpSpec[0]);
static_assert(kStepSpecCount <= kMaxFields && kSamSpecCount <= kMaxFields && kAamSpecCount <= kMaxFields && kTorpSpecCount <= kMaxFields);

// entity identity for the command lists: lua_tonumber(e.ID) (numeric strings convert), NaN for nil / no ID
template <class H> MSL_INLINE double IdOf(H& h, Ent e) {
    return (e && h.Truthy(e, "ID")) ? h.KeyNum(e, "ID") : std::numeric_limits<double>::quiet_NaN();
}

// read the compared fields of unit through any host (DryHost: with its overlay)
template <class H> void SnapshotFields(H& h, Ent unit, const FieldSpec* spec, int count, FieldVal* out) {
    for (int i = 0; i < count; ++i) {
        FieldVal f;
        const FieldSpec& s = spec[i];
        double v;
        const Ent base = s.parent ? h.Get(unit, s.parent) : unit;
        if (!base) { out[i] = f; continue; }
        if (s.kind == kKEnt) {
            const Ent e = h.Get(base, s.name);
            if (e) { f.tag = kFEnt; f.v[0] = IdOf(h, e); }
        } else if (s.kind == kKTab) {
            if (h.Tab(base, s.name, s.comps, s.n, f.v)) f.tag = kFTab;
            else if (h.Truthy(base, s.name)) f.tag = kFOther;
        } else if (h.Num(base, s.name, v)) {
            f.tag = kFNum; f.v[0] = v;
        } else if (h.Truthy(base, s.name)) {
            f.tag = kFTrue;
        }
        out[i] = f;
    }
}

template <class Inner> struct DryHost {
    Inner& in;
    Ent unit;
    const GuideState* (*peek)(double key);   // the DLL's state for this key, or nullptr (a new missile)
    std::vector<Cmd> cmds;
    GuideState scratch{};
    struct Over { const char* k; int who; int tag; double v[4]; int n; const char* const* names; Ent e; };   // who: 0 unit, 1 extra (2d shot table)
    Ent extra = 0;   // a second table whose writes stay in the overlay (2d: unit.SmartAamShot), compared by identity
    static constexpr int kMaxOver = 48;   // 2e: a torpedo tick writes up to 26 fields of its state table
    Over over[kMaxOver];
    int nOver = 0;
    bool randSet = false;   // luaSmartRand: the seed the Lua run will write (read again within this dry-run)
    double randSeed = 0;

    DryHost(Inner& i, Ent u, const GuideState* (*pk)(double)) : in(i), unit(u), peek(pk) {}
    int Who(Ent e) { if (e && e == unit) return 0; if (extra && e && (e == extra || in.Same(e, extra))) return 1; return -1; }
    bool Owned(Ent e) { return Who(e) >= 0; }
    Over* Find(Ent e, const char* k) {
        const int w = Who(e);
        if (w < 0) return nullptr;
        for (int i = nOver - 1; i >= 0; --i) if (over[i].who == w && std::strcmp(over[i].k, k) == 0) return &over[i];
        return nullptr;
    }
    Over& Put(Ent e, const char* k) {
        if (Over* o = Find(e, k)) return *o;
        if (nOver < kMaxOver) { over[nOver] = Over{k, Who(e), kFNil, {0, 0, 0, 0}, 0, nullptr, 0}; return over[nOver++]; }
        return over[kMaxOver - 1];
    }
    void Record(int kind, Ent e, double a = 0, double b = 0, double c = 0, const std::string& s = std::string()) {
        Cmd m;
        m.kind = kind; m.id = IdOf(in, e); m.n[0] = a; m.n[1] = b; m.n[2] = c; m.s = s;
        cmds.push_back(m);
    }

    // queries: the overlay first (unit fields), else the inner host
    MSL_INLINE double Now() { return in.Now(); }
    bool Pos(Ent e, Vec3& v) { return in.Pos(e, v); }
    bool RotY(Ent e, double& d) { return in.RotY(e, d); }
    Ent Selected() { return in.Selected(); }
    bool Same(Ent a, Ent b) { return in.Same(a, b); }
    bool Truthy(Ent e, const char* k) { if (Over* o = Find(e, k)) return o->tag != kFNil; return in.Truthy(e, k); }
    bool Num(Ent e, const char* k, double& v) {
        if (Over* o = Find(e, k)) { if (o->tag != kFNum) return false; v = o->v[0]; return true; }
        return in.Num(e, k, v);
    }
    Ent Get(Ent e, const char* k) {
        if (Over* o = Find(e, k)) return o->tag == kFEnt ? o->e : 0;
        return in.Get(e, k);
    }
    MSL_INLINE double KeyNum(Ent e, const char* k) { return in.KeyNum(e, k); }   // only "ID" (never written by the steps)
    bool Tab(Ent e, const char* k, const char* const* names, int n, double* out) {
        if (Over* o = Find(e, k)) {
            if (o->tag != kFTab) return false;
            for (int i = 0; i < n; ++i) {   // by name: the overlay may have been written with another component list
                int j = 0;
                while (j < o->n && std::strcmp(o->names[j], names[i]) != 0) ++j;
                if (j == o->n) return false;
                out[i] = o->v[j];
            }
            return true;
        }
        return in.Tab(e, k, names, n, out);
    }
    bool Vec(Ent e, const char* k, Vec3& v) { double t[3]; if (!Tab(e, k, kXYZ, 3, t)) return false; v = Vec3{t[0], t[1], t[2]}; return true; }
    MSL_INLINE double ClassNum(Ent e, const char* k, double def) { return in.ClassNum(e, k, def); }
    bool PartyDiffers(Ent a, Ent b) { return in.PartyDiffers(a, b); }
    std::string Str(Ent e, const char* k) {
        if (Over* o = Find(e, k)) { if (o->tag == kFNum) return LuaNum(o->v[0]); if (o->tag == kFNil) return "nil"; }
        return in.Str(e, k);
    }
    bool CanAsk(Ent u) { return in.CanAsk(u); }
    bool AttackTarget(Ent u, Ent& cur) { return in.AttackTarget(u, cur); }
    bool Retarget(Ent u, Ent spec, Ent& out) { return in.Retarget(u, spec, out); }
    bool TomahawkAllowed(Ent t) { return in.TomahawkAllowed(t); }
    MSL_INLINE double Lerp(const char* t, double x) { return in.Lerp(t, x); }
    bool GN(const char* t, const char* k, double& v) { return in.GN(t, k, v); }
    bool GB(const char* t, const char* k) { return in.GB(t, k); }
    bool GNI(const char* t, double idx, const char* k, double& v) { return in.GNI(t, idx, k, v); }
    std::string GSI(const char* t, double idx, const char* k) { return in.GSI(t, idx, k); }
    MSL_INLINE double FuzeDamage(double cid, double def) { return in.FuzeDamage(cid, def); }
    Ent PlaneById(Ent e, const char* k) { return in.PlaneById(e, k); }
    GuideState& GuideFor(double key, double) {   // a copy: the Lua run of this tick advances the real one
        const GuideState* s = peek ? peek(key) : nullptr;
        scratch = s ? *s : GuideState{};
        return scratch;
    }
    // luaSmartRand() without moving the game's sequence: the Lua function itself runs (in game its LCG is computed by the
    // exe's Lua VM on x87 at 24-bit precision - a C++ copy in double would draw other numbers), then SmartRandSeed is put back
    MSL_INLINE double Rand() {
        const double orig = in.RandSeed();
        if (randSet) in.SetRandSeed(randSeed);   // a second draw in the same dry-run continues from the first
        const double r = in.Rand();
        randSeed = in.RandSeed();
        randSet = true;
        in.SetRandSeed(orig);
        return r;
    }

    // writes -> overlay
    void SetNum(Ent e, const char* k, double v) { if (!Owned(e)) return; Over& o = Put(e, k); o.tag = kFNum; o.v[0] = v; }
    void SetNil(Ent e, const char* k) { if (!Owned(e)) return; Over& o = Put(e, k); o.tag = kFNil; }
    void SetTrue(Ent e, const char* k) { if (!Owned(e)) return; Over& o = Put(e, k); o.tag = kFTrue; }
    void SetEnt(Ent e, const char* k, Ent v) { if (!Owned(e)) return; Over& o = Put(e, k); o.tag = v ? kFEnt : kFNil; o.e = v; }
    void SetTab(Ent e, const char* k, const char* const* names, const double* vals, int n) {
        if (!Owned(e)) return;
        Over& o = Put(e, k);
        o.tag = kFTab; o.n = n; o.names = names;
        for (int i = 0; i < n && i < 4; ++i) o.v[i] = vals[i];
    }
    void SetVec(Ent e, const char* k, const Vec3& v) { const double t[3] = {v.x, v.y, v.z}; SetTab(e, k, kXYZ, t, 3); }

    // commands -> list
    bool Turn(Ent u, const Vec3& v) { Record(kCmdTurn, u, v.x, v.y, v.z); return true; }
    void Kill(Ent u) { Record(kCmdKill, u); }
    void DownPlane(Ent u) { Record(kCmdKill, u); }   // the Lua records luaMslDownPlane as "kill" too (luaMslRecord, SAMFX 23.12)
    void PilotSetTarget(Ent, Ent t) { Record(kCmdPilot, t); }
    void TravelAlt(Ent, double v) { Record(kCmdTravelAlt, 0, v); }
    void AttackAlt(Ent, double v) { Record(kCmdAttackAlt, 0, v); }
    void TravelSpeed(Ent, double v) { Record(kCmdTravelSpeed, 0, v); }
    void Speed(Ent, double v) { Record(kCmdSpeed, 0, v); }
    void Effect(const char* name, const Vec3& v) { Record(kCmdEffect, 0, v.x, v.y, v.z, name); }
    void Burst(Ent, const Vec3& v) { Effect("Impact5InchFlak", v); }   // as msl_luahost.h
    void Blast(Ent, const Vec3& v) { Effect("ExplosionKamikazeArmour", v); }
    void AddDamage(Ent t, double v) { Record(kCmdDamage, t, v); }
    void Log(const std::string& text) { Record(kCmdLog, 0, 0, 0, 0, text); }
    void Impact(Ent, const Vec3& hit, Ent plane) { Record(kCmdImpact, plane, hit.x, hit.y, hit.z); }
    void DestroyEffect(Ent, const char*) { Record(kCmdDestroyFx, 0); }
    void MoveTo(Ent, const Vec3& v) { Record(kCmdMoveTo, 0, v.x, v.y, v.z); }
    void SetRandSeed(double v) { randSet = true; randSeed = v; }
    // 2d
    bool Narrative(const std::string& text) { Record(kCmdNarr, 0, 0, 0, 0, text); return true; }
    void AamTraceFlight(Ent, Ent, double, const char* phase, const Vec3* aim, bool armed) {
        Record(kCmdAamTrace, 0, aim ? aim->x : 0, aim ? aim->y : 0, aim ? aim->z : 0, std::string(phase) + (armed ? "+" : "-"));
    }
    void AamTraceWrite(double, const std::string& text) { Record(kCmdAamTw, 0, 0, 0, 0, text); }
    bool AamFlightLog(Ent, Ent, const std::string& text) { Record(kCmdAamLog, 0, 0, 0, 0, text); return true; }
    std::string TracePoint(const Vec3* p) { return in.TracePoint(p); }

    // 2e (torpedo): unit = the state table SmartTorp[key]. The Lua helpers that read it (luaTorpPick, luaTorpAvoid, the decoy
    // check) see the overlay written into the real table for the call and taken out again (Flush / Unflush). A tick where a
    // decoy acts (release, or the random follow roll) is not compared (skip): those run only in the Lua tick.
    bool skip = false;
    const char* skipWhy = "";
    struct Saved { const char* k; Ent v; };
    Saved saved[kMaxOver];
    int nSaved = 0;
    void Uncomparable(const char* why) { if (!skip) { skip = true; skipWhy = why; } }
    void Flush() {
        nSaved = 0;
        for (int i = 0; i < nOver; ++i) {
            const Over& o = over[i];
            if (o.who != 0) continue;
            saved[nSaved++] = Saved{o.k, in.Raw(unit, o.k)};
            if (o.tag == kFNum) in.SetNum(unit, o.k, o.v[0]);
            else if (o.tag == kFTrue) in.SetTrue(unit, o.k);
            else if (o.tag == kFEnt) in.SetEnt(unit, o.k, o.e);
            else if (o.tag == kFTab) in.SetTab(unit, o.k, o.names, o.v, o.n);
            else in.SetNil(unit, o.k);
        }
    }
    void Unflush() {
        for (int i = nSaved - 1; i >= 0; --i) in.SetRaw(unit, saved[i].k, saved[i].v);
        nSaved = 0;
    }
    std::string StrAt(Ent e) { return in.StrAt(e); }
    Ent TorpState(Ent) { return unit; }
    bool TorpKindCfg(const char* kind, TorpKind& c) { return in.TorpKindCfg(kind, c); }
    bool SubSpec(double cls) { return in.SubSpec(cls); }
    void SetFalse(Ent e, const char* k) { SetNil(e, k); }   // false and nil read the same in the tick and in the compare
    bool TorpPick(Ent ship, Ent st, const Vec3& p, Ent& target, bool& sub) {
        Flush();
        const bool ok = in.TorpPick(ship, st, p, target, sub);
        Unflush();
        return ok;
    }
    bool TorpTrack(Ent t, const Vec3& tp, double now, double* out) { return in.TorpTrackPeek(t, tp, now, out); }
    bool TorpAvoid(Ent ship, Ent st, const Vec3& p, double now, double d, double& turn, bool& has, bool& close, double& weight) {
        Flush();
        const bool ok = in.TorpAvoid(ship, st, p, now, d, turn, has, close, weight);
        Unflush();
        return ok;
    }
    bool TorpOwnNear(const Vec3& p, double now, double r, bool& ownNear) { return in.TorpOwnNear(p, now, r, ownNear); }
    bool DecoyPending(Ent st, const Vec3& p, double now) {
        Flush();
        const bool b = in.DecoyPendingLua(st, p, now);
        Unflush();
        if (b) Uncomparable("decoy roll");
        return false;   // the roll itself is not run here
    }
    bool TorpDecoy(Ent, Ent, const Vec3&, double) { return true; }
    void SubDecoy(Ent) { Uncomparable("decoy release"); }
    void TorpDepth(Ent t, double d) { Record(kCmdTorpDepth, t, d); }
};

// ---- comparison (shadow and offline test)
struct StepDiff {
    int cmdCount = 0;       // 1 = the lists have different lengths
    int cmdKind = 0;        // commands of different kind / entity at the same position
    int cmdNum = 0;         // numbers beyond the tolerance
    int logText = 0;        // log lines with different text (rounding at a floor() boundary shows here)
    int field = 0;          // final unit fields
    double maxNum = 0;      // largest number difference (absolute)
    std::string first;      // the first difference, readable
};
inline bool NumClose(double a, double b, double tol, double& d) {
    if (std::isnan(a) && std::isnan(b)) { d = 0; return true; }
    d = std::fabs(a - b);
    const double aa = std::fabs(a), ab = std::fabs(b);
    const double m0 = aa > ab ? aa : ab, m = m0 > 1.0 ? m0 : 1.0;   // no CRT fmax: it returns in st(0) on MSVC x86
    return d <= tol * m;
}
inline bool SameId(double a, double b) { return (std::isnan(a) && std::isnan(b)) || a == b; }
inline std::string CmdText(const Cmd& c) {
    char b[256];
    std::snprintf(b, sizeof b, "%s id=%.14g %.9g %.9g %.9g", CmdName(c.kind), c.id, c.n[0], c.n[1], c.n[2]);
    return std::string(b) + (c.s.empty() ? "" : " \"" + c.s + "\"");
}
// one scale for a whole vector: a point near the sea (y ~ 1.6 m) next to x, z ~ 1e4 m carries the rounding of the big
// coordinates (game Lua in x87 PC24; laptop shadow 08/12 00:43: y 1.5727 vs 1.5726 at x 1205, z -12431)
inline bool VecClose(const double* a, const double* b, int n, double tol, double& maxNum) {
    double scale = 0;
    for (int j = 0; j < n; ++j) { const double aa = std::fabs(a[j]), ab = std::fabs(b[j]); const double m = aa > ab ? aa : ab; if (m > scale) scale = m; }
    bool ok = true;
    for (int j = 0; j < n; ++j) {
        double d;
        if (!NumClose(a[j], b[j], tol, d) && d > tol * (scale > 1.0 ? scale : 1.0)) ok = false;
        if (d > maxNum) maxNum = d;
    }
    return ok;
}
// tol: relative; the game's Lua runs x87 at 24-bit precision, the C++ in double -> 1e-5 in game, 1e-12 offline
inline StepDiff CompareStep(const std::vector<Cmd>& c, const std::vector<Cmd>& l, const FieldVal* fc, const FieldVal* fl,
                            const FieldSpec* spec, int count, double tol) {
    StepDiff r;
    auto note = [&](const std::string& s) { if (r.first.empty()) r.first = s; };
    if (c.size() != l.size()) { r.cmdCount = 1; note("command count c++ " + std::to_string(c.size()) + " lua " + std::to_string(l.size())); }
    const size_t n = c.size() < l.size() ? c.size() : l.size();
    for (size_t i = 0; i < n; ++i) {
        const Cmd &a = c[i], &b = l[i];
        if (a.kind != b.kind || !SameId(a.id, b.id)) { ++r.cmdKind; note("cmd " + std::to_string(i) + " c++ " + CmdText(a) + " lua " + CmdText(b)); continue; }
        if (a.kind == kCmdLog || a.kind == kCmdEffect || a.kind >= kCmdNarr) {
            if (a.s != b.s) { ++r.logText; note("cmd " + std::to_string(i) + " text c++ \"" + a.s + "\" lua \"" + b.s + "\""); }
        }
        if (!VecClose(a.n, b.n, 3, tol, r.maxNum)) { ++r.cmdNum; note("cmd " + std::to_string(i) + " c++ " + CmdText(a) + " lua " + CmdText(b)); }
    }
    for (int i = 0; i < count; ++i) {
        const FieldVal &a = fc[i], &b = fl[i];
        bool same = a.tag == b.tag;
        if (same && a.tag == kFEnt) same = SameId(a.v[0], b.v[0]);
        if (same && a.tag == kFNum) same = VecClose(a.v, b.v, 1, tol, r.maxNum);
        if (same && a.tag == kFTab) same = VecClose(a.v, b.v, spec[i].n, tol, r.maxNum);
        if (!same) {
            ++r.field;
            char buf[220];
            std::snprintf(buf, sizeof buf, "field %s c++ tag %d %.9g %.9g lua tag %d %.9g %.9g", spec[i].name, a.tag, a.v[0], a.v[1], b.tag, b.v[0], b.v[1]);
            note(buf);
        }
    }
    return r;
}
inline bool StepDiffAny(const StepDiff& d) { return d.cmdCount || d.cmdKind || d.cmdNum || d.logText || d.field; }   // used by MOD native/test/msl/step/step_diff.cpp (outside the tree; the Linux lane host builds it)

}  // namespace msl
