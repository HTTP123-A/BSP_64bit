// MSL2 2b: the Lua-facing functions of the C++ missile tick, templated on the Lua API adapter A (see msl_luahost.h) so the
// same code runs in bsp_ultra.dll (exe Lua 5.1, features\msl_step.cpp wraps them as __fastcall lua_CFunctions) and in the
// Linux test (Lua 5.2, test\msl\step\step_diff.cpp --control runs the staged luaMissileControl through them).
//   Ultra.MslStep(unit, spec, full) -> ok          C++ runs the tick (SmartStep.native = true)
//   Ultra.MslStepDry(unit, spec, full)              C++ computes the tick's commands, runs nothing (shadow)
//   Ultra.MslRec(kind, entity|nil, a, b, c, text)   the Lua tick's commands (luaMslRecord wrappers)
//   Ultra.MslStepCheck(unit, ok) -> differences     compares dry-run and Lua (MSLSTEP log lines)
//   Ultra.MslGuide(key, now, px..tz, cruise, born, boostT [, SmartGuide]) -> ax, ay, az, dot   (step 1, guidance only)
#pragma once
#include <cstdint>
#include <cstdio>
#include <vector>
#include "msl_dryhost.h"
#include "msl_luahost.h"
#include "msl_sam.h"
#include "msl_aam.h"
#include "msl_torp.h"
#include "msl_fc.h"
#include "msl_trace.h"

namespace msl {

template <class A> struct StepGlue {
    using S = typename A::S;
    using H = LuaHost<A>;
    // set by the owner
    static inline void (*log)(const char* fmt, ...) = nullptr;
    static inline GuideState& (*guide)(double key, double now) = nullptr;
    static inline const GuideState* (*peek)(double key) = nullptr;
    static inline double tol = 1e-5;   // relative; game: Lua in x87 24-bit precision vs C++ double
    static inline uint32_t detailMax = 30, summaryEvery = 500;
    static inline int aamLaw = kAamPursuit;   // [msl] aam_law: the plug point of msl_aam.h (pursuit = the Lua)
    static inline double vlsClimbSpeed = 0, vlsClimbTime = 0;   // [msl] vls_climb_speed / vls_climb_time (08/12, 0 = off)
    static inline bool vls = false;           // [msl] vls_launch: SAM out of the VLS cell + vertical phase (native SamStep only)
    static inline FcManager fcm;              // fire-control channels (msl_fc.h; table SmartFc of the stage)
    static inline FlightTrace trace;          // [msl] flight_trace: one CSV row per tick per missile (msl_trace.h)
    // state
    static inline std::vector<Cmd> dry, rec;
    static inline FieldVal dryFields[kMaxFields];
    static inline const FieldSpec* drySpec = kStepSpec;   // fields of the kind of the last dry-run (2b missile / 2c SAM)
    static inline int drySpecCount = kStepSpecCount;
    static inline double dryId = -1, maxNum = 0;
    static inline bool dryOk = false, dryValid = false, drySkip = false;
    static inline uint32_t skipped = 0;
    static inline uint32_t native = 0, nativeFail = 0, checks = 0, diffTicks = 0, diffCount = 0, diffKind = 0, diffNum = 0, diffLog = 0,
                           diffField = 0, diffOk = 0, noDry = 0, shown = 0;
    // checks / differing ticks per missile class (unit.Class.ID), for the "every missile type" coverage of the shadow
    struct PerClass { int32_t cls; uint32_t checks, diff; };
    static inline PerClass perClass[32] = {};
    static void CountClass(int32_t cls, bool diff) {
        for (auto& p : perClass) {
            if (p.checks && p.cls != cls) continue;
            p.cls = cls; ++p.checks; if (diff) ++p.diff;
            return;
        }
    }

    static bool IsTable(S* L, int i) { return A::type(L, i) == H::kTable; }
    static MSL_INLINE double UnitId(H& h, int u) { return h.Truthy(u, "ID") ? h.KeyNum(u, "ID") : -1; }   // unit.ID is not a Lua number in game

    // flight trace row for the unit of this call (kind 0 missile, 1 SAM, 2 AAM, 3 torpedo with its state table st)
    static void TraceTick(H& h, int kind, Ent unit, Ent st) {
        // 08/12: not after a Kill in this step (native SAM + trace crashed in GetPosition 0x8A7C24 at mission exit, laptop 07:24 / 07:53)
        if (!trace.on || h.kills) return;
        const double now = h.Now();
        Vec3 p, tq{};
        if (!h.Pos(unit, p)) return;
        double rx = 0, ry = 0, born = 0, t = 0;
        h.RotXY(unit, rx, ry);
        const Vec3 fwd = FlightTrace::Facing(rx, ry);
        Ent target = 0;
        const char* phase = "fly";
        if (kind == 0) {
            target = h.Get(unit, "MslTarget");
            h.Num(unit, "MslBorn", born);
            h.Num(unit, "MslBoostT", t);
            phase = now - born < t ? "boost" : "cruise";
        } else if (kind == 1) {
            target = h.Get(unit, "SmTargetPlane");
            double boost = 0.6;
            h.GN("SmartStandard", "boost", boost);
            h.Num(unit, "SmBorn", born);
            phase = h.Truthy(unit, "SmSpentSince") ? "spent" : (h.Num(unit, "SmVlsUntil", t) && now < t) ? "vls" :
                    h.Truthy(unit, "SmFcCoast") ? "fccoast" : (now - born < boost) ? "boost" : "track";
        } else if (kind == 2) {
            const Ent shot = h.Get(unit, "SmartAamShot");
            if (shot) { target = h.Get(shot, "plane"); phase = !h.Truthy(shot, "departed") ? "exit" : target ? "track" : "straight"; }
        } else if (st) {
            target = h.Get(st, "target");
            phase = h.Truthy(st, "steer") ? "steer" : h.Truthy(st, "clear") ? "straight" : "safe";
        }
        const bool hasT = target && h.Pos(target, tq);
        trace.Row(h.KeyNum(unit, "ID"), static_cast<int>(h.ClassNum(unit, "ID", 0)), now, phase, p, fwd, hasT, tq);
    }

    static int Step(S* L) {
        if (!IsTable(L, 1) || !IsTable(L, 2)) { A::pushboolean(L, 0); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        const bool ok = MissileTick(h, 1, 2, A::toboolean(L, 3) != 0);
        TraceTick(h, 0, 1, 0);
        A::settop(L, base);
        ++native;
        if (!ok && ++nativeFail <= detailMax && log) log("MSLSTEP c++ tick of missile %.0f stopped: %s", UnitId(h, 1), h.lastError.c_str());
        A::pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    static int Dry(S* L) {
        rec.clear();
        dryValid = false;
        if (!IsTable(L, 1) || !IsTable(L, 2)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        DryHost<H> d(h, 1, peek);
        dryOk = MissileTick(d, 1, 2, A::toboolean(L, 3) != 0);
        TraceTick(h, 0, 1, 0);
        drySpec = kStepSpec; drySpecCount = kStepSpecCount;
        SnapshotFields(d, 1, drySpec, drySpecCount, dryFields);
        dry.swap(d.cmds);
        dryId = UnitId(h, 1);
        dryValid = true;
        A::settop(L, base);
        return 0;
    }
    // 2c: Ultra.SamStep(unit) -> ok (C++ runs the SAM tick), Ultra.SamStepDry(unit) (shadow); same MslRec / MslStepCheck
    static int SamStep(S* L) {
        if (!IsTable(L, 1)) { A::pushboolean(L, 0); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        SamFc fc;
        FcTop top;
        if (FcReadTop(L, top)) { fc.on = true; fc.range = top.range; fc.coastHit = top.coastHit; fc.terminal = &FcTerminal; }
        const bool ok = SamStepBody(h, 1, vls, &fc, vlsClimbSpeed);
        TraceTick(h, 1, 1, 0);
        A::settop(L, base);
        ++native;
        if (!ok && ++nativeFail <= detailMax && log) log("MSLSTEP c++ SAM tick of %.0f stopped: %s", UnitId(h, 1), h.lastError.c_str());
        A::pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    static int SamDry(S* L) {
        rec.clear();
        dryValid = false;
        if (!IsTable(L, 1)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        DryHost<H> d(h, 1, peek);
        dryOk = SamStepBody(d, 1);
        TraceTick(h, 1, 1, 0);
        drySpec = kSamSpec; drySpecCount = kSamSpecCount;
        SnapshotFields(d, 1, drySpec, drySpecCount, dryFields);
        dry.swap(d.cmds);
        dryId = UnitId(h, 1);
        dryValid = true;
        A::settop(L, base);
        return 0;
    }
    // ---- FC (msl_fc.h): SmartFc = { enabled, mode = "realistic" | "budget", terminalRange, coastHit, guided = { [cls] = true },
    //      weight = { [cls] = n }, ships = { [shipClass] = { terminal, midcourse, budget } } }
    //   Ultra.FcCan(ship, missileClass) -> ok, used, limit    Ultra.FcLaunch(ship, unit)    Ultra.FcSeen(unit)
    struct FcTop { int mode = kFcRealistic; double range = 2500, coastHit = 0.5; };
    static double FieldNum(S* L, int t, const char* k, double def) {
        A::getfield(L, t, k);
        const double v = A::type(L, -1) == H::kNumber ? A::tonumber(L, -1) : def;
        A::settop(L, -2);
        return v;
    }
    static bool FcReadTop(S* L, FcTop& t) {   // SmartFc.enabled (false / missing = FC off)
        A::getglobal(L, "SmartFc");
        const int g = A::gettop(L);
        bool on = false;
        if (A::type(L, g) == H::kTable) {
            A::getfield(L, g, "enabled");
            on = A::toboolean(L, -1) != 0;
            A::settop(L, g);
            if (on) {
                t.range = FieldNum(L, g, "terminalRange", 2500);
                t.coastHit = FieldNum(L, g, "coastHit", 0.5);
                A::getfield(L, g, "mode");
                const char* m = A::type(L, -1) == H::kString ? A::tostr(L, -1) : nullptr;
                t.mode = (m && m[0] == 'b') ? kFcBudget : kFcRealistic;
                A::settop(L, g);
            }
        }
        A::settop(L, g - 1);
        return on;
    }
    // SmartFc[sub][idx] (table) -> its field k, or a number SmartFc[sub][idx] itself when k == nullptr
    static double FcSub(S* L, const char* sub, double idx, const char* k, double def) {
        A::getglobal(L, "SmartFc");
        const int g = A::gettop(L);
        double v = def;
        if (A::type(L, g) == H::kTable) {
            A::getfield(L, g, sub);
            if (A::type(L, -1) == H::kTable) {
                A::rawgeti(L, -1, static_cast<int>(idx));
                if (!k) {
                    if (A::type(L, -1) == H::kNumber) v = A::tonumber(L, -1);
                    else if (A::type(L, -1) == H::kBool) v = A::toboolean(L, -1) ? 1 : 0;
                } else if (A::type(L, -1) == H::kTable) {
                    v = FieldNum(L, A::gettop(L), k, def);
                }
            }
        }
        A::settop(L, g - 1);
        return v;
    }
    static FcShipCfg FcShip(S* L, double shipCls) {
        FcShipCfg c;
        c.terminal = FcSub(L, "ships", shipCls, "terminal", 0);
        c.midcourse = FcSub(L, "ships", shipCls, "midcourse", 0);
        c.budget = FcSub(L, "ships", shipCls, "budget", 0);
        return c;
    }
    static bool FcTerminal(double key, double now) { return fcm.Terminal(key, now); }
    static int FcCan(S* L) {
        FcTop top;
        if (!IsTable(L, 1) || !FcReadTop(L, top)) { A::pushboolean(L, 1); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, 20);
        H h{L, guide, {}};
        const double cls = A::tonumber(L, 2);
        const FcShipCfg c = FcShip(L, h.ClassNum(1, "ID", -1));
        const bool guided = FcSub(L, "guided", cls, nullptr, 0) != 0;
        const double weight = FcSub(L, "weight", cls, nullptr, 1);
        FcUse u;
        double limit = 0;
        const bool ok = fcm.CanLaunch(h.KeyNum(1, "ID"), c, top.mode, guided, weight, h.Now(), u, limit);
        A::settop(L, base);
        A::pushboolean(L, ok ? 1 : 0);
        A::pushnumber(L, top.mode == kFcBudget ? u.weight : u.guided);
        A::pushnumber(L, limit);
        return 3;
    }
    static int FcLaunch(S* L) {
        FcTop top;
        if (!IsTable(L, 1) || !IsTable(L, 2) || !FcReadTop(L, top)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, 20);
        H h{L, guide, {}};
        const double cls = h.ClassNum(2, "ID", -1);
        const bool guided = FcSub(L, "guided", cls, nullptr, 0) != 0;
        if (guided || top.mode == kFcBudget) {
            const FcShipCfg c = FcShip(L, h.ClassNum(1, "ID", -1));
            fcm.Launched(h.KeyNum(1, "ID"), h.KeyNum(2, "ID"), guided, FcSub(L, "weight", cls, nullptr, 1), c.terminal, h.Now());
        }
        A::settop(L, base);
        return 0;
    }
    static int FcSeen(S* L) {
        if (!IsTable(L, 1)) return 0;
        const int base = A::gettop(L);
        H h{L, guide, {}};
        fcm.Seen(h.KeyNum(1, "ID"), h.Now());
        A::settop(L, base);
        return 0;
    }
    // VLS: Ultra.VlsStart(unit, ship) -> true when the SAM was put on a cell (launch tick, only with [msl] vls_launch=1)
    static int VlsStart(S* L) {
        if (!vls || !IsTable(L, 1) || !IsTable(L, 2)) { A::pushboolean(L, 0); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        const bool ok = SamVlsStart(h, 1, 2, h.Now(), vlsClimbSpeed, vlsClimbTime);
        A::settop(L, base);
        A::pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    // 2d: Ultra.AamStep(unit, spec, now) -> ok, Ultra.AamStepDry(unit, spec, now) (shadow); same MslRec / MslStepCheck
    static int AamStep(S* L) {
        if (!IsTable(L, 1) || !IsTable(L, 2)) { A::pushboolean(L, 0); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        const bool ok = AamStepBody(h, 1, 2, A::tonumber(L, 3), aamLaw);
        TraceTick(h, 2, 1, 0);
        A::settop(L, base);
        ++native;
        if (!ok && ++nativeFail <= detailMax && log) log("MSLSTEP c++ AAM tick of %.0f stopped: %s", UnitId(h, 1), h.lastError.c_str());
        A::pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    static int AamDry(S* L) {
        rec.clear();
        dryValid = false;
        if (!IsTable(L, 1) || !IsTable(L, 2)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        DryHost<H> d(h, 1, peek);
        d.extra = h.Get(1, "SmartAamShot");
        dryOk = AamStepBody(d, 1, 2, A::tonumber(L, 3), aamLaw);
        TraceTick(h, 2, 1, 0);
        drySpec = kAamSpec; drySpecCount = kAamSpecCount;
        SnapshotFields(d, 1, drySpec, drySpecCount, dryFields);
        dry.swap(d.cmds);
        dryId = UnitId(h, 1);
        dryValid = true;
        A::settop(L, base);
        return 0;
    }
    // 2e: Ultra.TorpStep(ship, torp, kind) -> ok (C++ runs a torpedo tick that has state), Ultra.TorpStepDry(ship, torp, kind)
    // (shadow); Ultra.MslStepCheck(torp, ok) compares the state table SmartTorp[torp.ID or torp]
    static constexpr int kTorpStack = 240;   // Ents stay on the stack for the tick; a dry-run's Flush keeps the saved values too
    static int TorpStep(S* L) {
        if (!IsTable(L, 1) || !IsTable(L, 2)) { A::pushboolean(L, 0); return 1; }
        const int base = A::gettop(L);
        A::checkstack(L, kTorpStack);
        H h{L, guide, {}};
        const bool ok = TorpStepBody(h, 1, 2, 3, h.Now());
        if (trace.on) TraceTick(h, 3, 2, h.TorpState(2));
        A::settop(L, base);
        ++native;
        if (!ok && ++nativeFail <= detailMax && log) log("MSLSTEP c++ torpedo tick of %.0f stopped: %s", UnitId(h, 2), h.lastError.c_str());
        A::pushboolean(L, ok ? 1 : 0);
        return 1;
    }
    static int TorpDry(S* L) {
        rec.clear();
        dryValid = false;
        drySkip = false;
        if (!IsTable(L, 1) || !IsTable(L, 2)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, kTorpStack);
        H h{L, guide, {}};
        const Ent st = h.TorpState(2);
        if (st) {
            DryHost<H> d(h, st, peek);
            dryOk = TorpStepBody(d, 1, 2, 3, h.Now());
            TraceTick(h, 3, 2, st);
            drySpec = kTorpSpec; drySpecCount = kTorpSpecCount;
            SnapshotFields(d, st, drySpec, drySpecCount, dryFields);
            dry.swap(d.cmds);
            dryId = UnitId(h, 2);
            drySkip = d.skip;
            dryValid = true;
        }
        A::settop(L, base);
        return 0;
    }
    static int Rec(S* L) {
        H h{L, guide, {}};
        Cmd c;
        c.kind = CmdKindOf(A::tostr(L, 1));
        if (IsTable(L, 2)) c.id = IdOf(h, 2);
        for (int j = 0; j < 3; ++j) c.n[j] = A::type(L, 3 + j) == H::kNumber ? A::tonumber(L, 3 + j) : 0.0;
        if (A::type(L, 6) == H::kString) c.s = A::tostr(L, 6);
        if (rec.size() < 256) rec.push_back(c);
        return 0;
    }
    static int Check(S* L) {
        if (!IsTable(L, 1)) return 0;
        const int base = A::gettop(L);
        A::checkstack(L, 40);
        H h{L, guide, {}};
        const double id = UnitId(h, 1);
        int n = 0;
        const Ent fieldBase = (dryValid && drySpec == kTorpSpec) ? h.TorpState(1) : 1;   // 2e: the torpedo's state table
        if (!dryValid || id != dryId || !fieldBase) {
            ++noDry;
        } else if (drySkip) {
            ++skipped;   // a decoy acted in this torpedo tick: run by the Lua only
        } else {
            FieldVal fl[kMaxFields];
            SnapshotFields(h, fieldBase, drySpec, drySpecCount, fl);
            const StepDiff d = CompareStep(dry, rec, dryFields, fl, drySpec, drySpecCount, tol);
            const bool okL = A::toboolean(L, 2) != 0;
            ++checks;
            diffCount += d.cmdCount; diffKind += d.cmdKind; diffNum += d.cmdNum; diffLog += d.logText; diffField += d.field;
            if (okL != dryOk) ++diffOk;
            if (d.maxNum > maxNum) maxNum = d.maxNum;
            n = d.cmdCount + d.cmdKind + d.cmdNum + d.logText + d.field + (okL != dryOk);
            CountClass(static_cast<int32_t>(h.ClassNum(1, "ID", -1)), n != 0);
            if (n) {
                ++diffTicks;
                if (++shown <= detailMax && log) {
                    log("MSLSTEP diff missile %.0f: %s (ok c++ %d lua %d; %u c++ / %u lua commands)", id, d.first.empty() ? "ok flag" : d.first.c_str(),
                        dryOk, okL, static_cast<unsigned>(dry.size()), static_cast<unsigned>(rec.size()));
                    if (shown <= 5) {
                        for (auto& c : dry) log("  c++ %s", CmdText(c).c_str());
                        for (auto& c : rec) log("  lua %s", CmdText(c).c_str());
                    }
                }
            }
            if (log && (checks == 1 || checks % summaryEvery == 0)) Summary();
        }
        dryValid = false;
        drySkip = false;
        rec.clear();
        A::settop(L, base);
        A::pushnumber(L, n);
        return 1;
    }
    static void Summary() {
        if (!log) return;
        log("MSLSTEP %u checks: %u ticks differ (count %u, kind %u, number %u, log text %u, field %u, ok %u), max number diff %.3g, no dry-run %u; native %u (%u stopped)",
            checks, diffTicks, diffCount, diffKind, diffNum, diffLog, diffField, diffOk, maxNum, noDry, native, nativeFail);
        char b[600];
        int k = 0;
        for (auto& p : perClass)
            if (p.checks && k < 560) k += std::snprintf(b + k, sizeof b - k, " %d:%u/%u", p.cls, p.checks, p.diff);
        if (k) log("MSLSTEP per class (class:checks/differ):%s", b);
        if (skipped) log("MSLSTEP %u torpedo ticks not compared (a decoy acted: Lua only)", skipped);
    }
    static void Reset() {   // new Lua state (mission)
        if ((checks || native) && log) Summary();
        dry.clear(); rec.clear(); dryValid = false;
        if ((fcm.refused || fcm.granted || fcm.coasting) && log)
            log("FC: %u launches refused, %u illuminator channels given, %u coasting ticks", fcm.refused, fcm.granted, fcm.coasting);
        fcm.Reset();
        if (trace.rowsTotal && log) log("flight trace: %u rows in %u files (%s)", trace.rowsTotal, trace.files, trace.dir.c_str());
        trace.Reset();
    }
    // step 1: Ultra.MslGuide (guidance math only, state in the DLL)
    static void CfgField(S* L, int t, const char* k, double& v) {
        A::getfield(L, t, k);
        if (A::type(L, -1) == H::kNumber) v = A::tonumber(L, -1);
        A::settop(L, -2);
    }
    static int Guide(S* L) {
        GuideCfg cfg;
        if (IsTable(L, 12)) {
            CfgField(L, 12, "turn", cfg.turn);
            CfgField(L, 12, "pitchOver", cfg.pitchOver);
            CfgField(L, 12, "dive", cfg.dive);
            CfgField(L, 12, "climb", cfg.climb);
            CfgField(L, 12, "glide", cfg.glide);
            CfgField(L, 12, "lead", cfg.lead);
        }
        double a[11];
        for (int i = 0; i < 11; ++i) a[i] = A::tonumber(L, i + 1);   // lua_tonumber like msl.cpp MslGuide (unit.ID can be a numeric string)
        const GuideIn in{a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]};
        GuideOut out;
        GuideStep(guide(a[0], in.now), in, cfg, out);
        if (!out.steer) return 0;
        A::pushnumber(L, out.ax);
        A::pushnumber(L, out.ay);
        A::pushnumber(L, out.az);
        A::pushnumber(L, out.dot);
        return 4;
    }
};

}  // namespace msl
