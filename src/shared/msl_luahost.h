// MSL2 2b: the Host of msl_step.h on a real Lua state. A = Lua API adapter (static functions):
//   using S = lua_State;  gettop settop type tonumber toboolean tostr(L, i) pushnil pushnumber pushboolean pushstring pushvalue
//   getfield setfield getglobal(L, name) pcall(L, nargs, nres) -> 0 ok rawgeti rawequal createtable insert checkstack
// bsp_ultra.dll: the exe's Lua 5.1 (features\msl_step.cpp); Linux test: Lua 5.2 (test\msl\step_diff.cpp). Same host code in both.
// Ent = absolute stack index (values the step keeps are left on the stack; the caller resets the top afterwards).
// Engine calls go through the game's own Lua globals (GetPosition, EntityTurnToPosition, ...) with pcall: nothing here can
// raise a Lua error except a metamethod on an entity table (the Lua code would raise there too).
#pragma once
#include <string>
#include "msl_step.h"
#include "msl_torp.h"

namespace msl {

template <class A> struct LuaHost {
    using S = typename A::S;
    S* L;
    GuideState& (*guide)(double key, double now);
    std::string lastError;

    static constexpr int kNil = 0, kBool = 1, kNumber = 3, kString = 4, kTable = 5, kFunction = 6;
    bool IsTable(Ent e) { return e > 0 && A::type(L, e) == kTable; }
    void Pop(int n) { A::settop(L, -n - 1); }
    void PushEnt(Ent e) { if (e) A::pushvalue(L, e); else A::pushnil(L); }
    void PushField(Ent e, const char* k) { if (IsTable(e)) A::getfield(L, e, k); else A::pushnil(L); }
    void PushVec(const Vec3& v) {
        A::createtable(L, 0, 3);
        A::pushnumber(L, v.x); A::setfield(L, -2, "x");
        A::pushnumber(L, v.y); A::setfield(L, -2, "y");
        A::pushnumber(L, v.z); A::setfield(L, -2, "z");
    }
    bool ReadVecTop(Vec3& v) {   // table at -1 -> x, y, z numbers (stack unchanged)
        if (A::type(L, -1) != kTable) return false;
        double* f[3] = {&v.x, &v.y, &v.z};
        const char* k[3] = {"x", "y", "z"};
        for (int i = 0; i < 3; ++i) {
            A::getfield(L, -1, k[i]);
            const bool num = A::type(L, -1) == kNumber;
            *f[i] = num ? A::tonumber(L, -1) : 0.0;
            Pop(1);
            if (!num) return false;
        }
        return true;
    }
    // call global fn with the nargs values on top: true + nres results, or false + nothing (args removed)
    bool Call(const char* fn, int nargs, int nres) {
        A::getglobal(L, fn);
        A::insert(L, -nargs - 1);
        if (A::pcall(L, nargs, nres) != 0) {
            const char* m = A::tostr(L, -1);
            lastError = std::string(fn) + ": " + (m ? m : "?");
            Pop(1);
            return false;
        }
        return true;
    }
    Ent KeepTop() {   // truthy value at -1 stays as an Ent, else popped -> 0
        if (!A::toboolean(L, -1)) { Pop(1); return 0; }
        return A::gettop(L);
    }

    // ---- queries
    MSL_INLINE double Now() {
        if (!Call("GameTime", 0, 1)) return 0;
        const double v = A::tonumber(L, -1);
        Pop(1);
        return v;
    }
    bool Pos(Ent e, Vec3& v) {
        PushEnt(e);
        if (!Call("GetPosition", 1, 1)) return false;
        const bool ok = ReadVecTop(v);
        Pop(1);
        if (!ok) lastError = "GetPosition: not a vector";
        return ok;
    }
    bool RotY(Ent e, double& deg) {
        PushEnt(e);
        if (!Call("GetRotation", 1, 1)) return false;
        bool ok = false;
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, "y");
            ok = A::type(L, -1) == kNumber;
            deg = ok ? A::tonumber(L, -1) : 0;
            Pop(1);
        }
        Pop(1);
        if (!ok) lastError = "GetRotation: no y";
        return ok;
    }
    bool RotXY(Ent e, double& rx, double& ry) {   // GetRotation(e).x, .y (degrees); flight trace
        PushEnt(e);
        if (!Call("GetRotation", 1, 1)) return false;
        bool ok = false;
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, "x");
            A::getfield(L, -2, "y");
            ok = A::type(L, -1) == kNumber;
            rx = A::type(L, -2) == kNumber ? A::tonumber(L, -2) : 0.0;
            ry = ok ? A::tonumber(L, -1) : 0.0;
            Pop(2);
        }
        Pop(1);
        return ok;
    }
    // 08/12 MSL_NOPILOT: the selected unit as the Lua steering steps see it. luaMslPilotSelected (stage 4f) returns nil for a
    // missile the player only watches; stages without it keep luaSmartSelected.
    Ent Selected() {
        A::getglobal(L, "luaMslPilotSelected");
        const bool pilot = A::type(L, -1) == kFunction;
        Pop(1);
        return Call(pilot ? "luaMslPilotSelected" : "luaSmartSelected", 0, 1) ? KeepTop() : 0;
    }
    bool Same(Ent a, Ent b) { return a && b && A::rawequal(L, a, b) != 0; }
    bool Truthy(Ent e, const char* k) { PushField(e, k); const bool b = A::toboolean(L, -1) != 0; Pop(1); return b; }
    bool Num(Ent e, const char* k, double& v) {
        PushField(e, k);
        const bool ok = A::type(L, -1) == kNumber;
        if (ok) v = A::tonumber(L, -1);
        Pop(1);
        return ok;
    }
    Ent Get(Ent e, const char* k) { PushField(e, k); return KeepTop(); }
    // e.k converted like lua_tonumber (numeric strings -> number, anything else / nil -> 0): the key Ultra.MslGuide receives
    // from "unit.ID or 0" (in game unit.ID is not a Lua number: laptop shadow 08/12 00:18)
    MSL_INLINE double KeyNum(Ent e, const char* k) { PushField(e, k); const double v = A::tonumber(L, -1); Pop(1); return v; }
    bool Vec(Ent e, const char* k, Vec3& v) { PushField(e, k); const bool ok = ReadVecTop(v); Pop(1); return ok; }
    // e.k = { names[i] = number ... }: false if not a table or a component is not a number
    bool Tab(Ent e, const char* k, const char* const* names, int n, double* out) {
        PushField(e, k);
        bool ok = A::type(L, -1) == kTable;
        for (int i = 0; ok && i < n; ++i) {
            A::getfield(L, -1, names[i]);
            ok = A::type(L, -1) == kNumber;
            out[i] = ok ? A::tonumber(L, -1) : 0.0;
            Pop(1);
        }
        Pop(1);
        return ok;
    }
    // Table[idx][k] of a global table (SamProfiles[class].speed ...)
    bool GNI(const char* table, double idx, const char* k, double& v) {
        A::getglobal(L, table);
        bool ok = false;
        if (A::type(L, -1) == kTable) {
            A::rawgeti(L, -1, static_cast<int>(idx));
            if (A::type(L, -1) == kTable) {
                A::getfield(L, -1, k);
                ok = A::type(L, -1) == kNumber;
                if (ok) v = A::tonumber(L, -1);
                Pop(1);
            }
            Pop(1);
        }
        Pop(1);
        return ok;
    }
    std::string GSI(const char* table, double idx, const char* k) {   // tostring(Table[idx][k])
        A::getglobal(L, table);
        if (A::type(L, -1) == kTable) A::rawgeti(L, -1, static_cast<int>(idx)); else A::pushnil(L);
        if (A::type(L, -1) == kTable) A::getfield(L, -1, k); else A::pushnil(L);
        A::insert(L, -3);
        Pop(2);
        if (!Call("tostring", 1, 1)) return "?";
        const char* s = A::tostr(L, -1);
        std::string r = s ? s : "?";
        Pop(1);
        return r;
    }
    Ent PlaneById(Ent e, const char* k) {   // luaStandardPlaneByID(e.k)
        PushField(e, k);
        if (!Call("luaStandardPlaneByID", 1, 1)) return 0;
        return KeepTop();
    }
    MSL_INLINE double RandSeed() { double v = 0; A::getglobal(L, "SmartRandSeed"); if (A::type(L, -1) == kNumber) v = A::tonumber(L, -1); Pop(1); return v; }
    void SetRandSeed(double v) { A::pushnumber(L, v); A::setglobal(L, "SmartRandSeed"); }
    MSL_INLINE double Rand() {   // luaSmartRand(): the Lua function itself (it keeps the seed)
        if (!Call("luaSmartRand", 0, 1)) return 0;
        const double v = A::tonumber(L, -1);
        Pop(1);
        return v;
    }
    MSL_INLINE double ClassNum(Ent e, const char* k, double def) {
        PushField(e, "Class");
        double v = def;
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, k);
            if (A::type(L, -1) == kNumber) v = A::tonumber(L, -1);
            Pop(1);
        }
        Pop(1);
        return v;
    }
    bool PartyDiffers(Ent a, Ent b) {
        PushField(a, "Party");
        PushField(b, "Party");
        const bool d = A::rawequal(L, -1, -2) == 0;
        Pop(2);
        return d;
    }
    std::string Str(Ent e, const char* k) {   // tostring(e.k)
        PushField(e, k);
        if (!Call("tostring", 1, 1)) return "?";
        const char* s = A::tostr(L, -1);
        std::string r = s ? s : "?";
        Pop(1);
        return r;
    }
    bool CanAsk(Ent u) {
        PushEnt(u);
        if (!Call("luaSmartCanAskTarget", 1, 1)) return false;
        const bool b = A::toboolean(L, -1) != 0;
        Pop(1);
        return b;
    }
    bool AttackTarget(Ent u, Ent& cur) {   // pcall(UnitGetAttackTarget, u)
        cur = 0;
        PushEnt(u);
        if (!Call("UnitGetAttackTarget", 1, 1)) return false;
        cur = KeepTop();
        return true;
    }
    bool Retarget(Ent u, Ent /*spec*/, Ent& out) {   // msl_policy.h: luaMissileRetarget reads the class's SmartMissile row itself
        out = 0;
        PushEnt(u);
        if (!Call("luaMissileRetarget", 1, 1)) return false;
        out = KeepTop();
        return true;
    }
    bool TomahawkAllowed(Ent t) {
        PushEnt(t);
        if (!Call("luaTomahawkTargetAllowed", 1, 1)) return false;
        const bool b = A::toboolean(L, -1) != 0;
        Pop(1);
        return b;
    }
    MSL_INLINE double Lerp(const char* table, double x) {   // luaSmartLerp(table, x), up to 32 pairs
        double xs[32], ys[32];
        int n = 0;
        A::getglobal(L, table);
        if (A::type(L, -1) == kTable) {
            for (int i = 1; i <= 32; ++i) {
                A::rawgeti(L, -1, i);
                if (A::type(L, -1) != kTable) { Pop(1); break; }
                A::rawgeti(L, -1, 1);
                A::rawgeti(L, -2, 2);
                xs[n] = A::tonumber(L, -2);
                ys[n] = A::tonumber(L, -1);
                ++n;
                Pop(3);
            }
        }
        Pop(1);
        return LerpPairs(xs, ys, n, x);
    }
    bool GN(const char* table, const char* k, double& v) {
        A::getglobal(L, table);
        bool ok = false;
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, k);
            ok = A::type(L, -1) == kNumber;
            if (ok) v = A::tonumber(L, -1);
            Pop(1);
        }
        Pop(1);
        return ok;
    }
    bool GB(const char* table, const char* k) {
        A::getglobal(L, table);
        bool b = false;
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, k);
            b = A::toboolean(L, -1) != 0;
            Pop(1);
        }
        Pop(1);
        return b;
    }
    MSL_INLINE double FuzeDamage(double cid, double def) {   // SmartFuze.damage[cid] or def
        double v = def;
        A::getglobal(L, "SmartFuze");
        if (A::type(L, -1) == kTable) {
            A::getfield(L, -1, "damage");
            if (A::type(L, -1) == kTable) {
                A::rawgeti(L, -1, static_cast<int>(cid));
                if (A::type(L, -1) == kNumber) v = A::tonumber(L, -1);
                Pop(1);
            }
            Pop(1);
        }
        Pop(1);
        return v;
    }
    GuideState& GuideFor(double key, double now) { return guide(key, now); }

    // ---- field writes
    void SetNum(Ent e, const char* k, double v) { if (IsTable(e)) { A::pushnumber(L, v); A::setfield(L, e, k); } }
    void SetNil(Ent e, const char* k) { if (IsTable(e)) { A::pushnil(L); A::setfield(L, e, k); } }
    void SetTrue(Ent e, const char* k) { if (IsTable(e)) { A::pushboolean(L, 1); A::setfield(L, e, k); } }
    void SetEnt(Ent e, const char* k, Ent v) { if (IsTable(e)) { PushEnt(v); A::setfield(L, e, k); } }
    void SetVec(Ent e, const char* k, const Vec3& v) { if (IsTable(e)) { PushVec(v); A::setfield(L, e, k); } }
    void SetTab(Ent e, const char* k, const char* const* names, const double* vals, int n) {
        if (!IsTable(e)) return;
        A::createtable(L, 0, n);
        for (int i = 0; i < n; ++i) { A::pushnumber(L, vals[i]); A::setfield(L, -2, names[i]); }
        A::setfield(L, e, k);
    }

    // ---- engine commands (Lua: pcall(Fn, ...) except Turn and Log, called directly)
    bool Turn(Ent u, const Vec3& v) { PushEnt(u); PushVec(v); A::pushboolean(L, 1); return Call("EntityTurnToPosition", 3, 0); }
    int kills = 0;   // 08/12: Kill calls of this step (the flight trace must not read a unit the step just killed)
    void Kill(Ent u) { ++kills; PushEnt(u); Call("Kill", 1, 0); }
    // SAMFX 23.12: an aircraft a missile hits gets the game's own death of a plane (smartweapons.lua luaMslDownPlane: SetFailure "explosion" ->
    // the class's explosion, the airframe breaks into burning debris that falls). Kill alone took it out of the world at once (no debris, no
    // wreck: only the missile's fireball was seen, owner 23.12). A stage without luaMslDownPlane: Kill as before.
    void DownPlane(Ent u) {
        ++kills;
        A::getglobal(L, "luaMslDownPlane");
        const bool own = A::type(L, -1) == kFunction;
        Pop(1);
        PushEnt(u);
        Call(own ? "luaMslDownPlane" : "Kill", 1, 0);
    }
    void PilotSetTarget(Ent u, Ent t) { PushEnt(u); PushEnt(t); Call("PilotSetTarget", 2, 0); }
    void TravelAlt(Ent u, double v) { PushEnt(u); A::pushnumber(L, v); A::pushboolean(L, 1); Call("SquadronSetTravelAlt", 3, 0); }
    void AttackAlt(Ent u, double v) { PushEnt(u); A::pushnumber(L, v); A::pushboolean(L, 1); Call("SquadronSetAttackAlt", 3, 0); }
    void TravelSpeed(Ent u, double v) { PushEnt(u); A::pushnumber(L, v); Call("SquadronSetTravelSpeed", 2, 0); }
    void Speed(Ent u, double v) { PushEnt(u); A::pushnumber(L, v); Call("SquadronSetSpeed", 2, 0); }
    void Effect(const char* name, const Vec3& v) { A::pushstring(L, name); PushVec(v); Call("Effect", 2, 0); }
    // a missile's own air burst (msl_step.h LostClimb): for a unit missile the stock flak burst that the SAMs always showed (loaded in every
    // mission with ships); a Missile shot shows its class's ExplAirEfx instead (own/weapons/missiles/missile_host.h ShotHost)
    void Burst(Ent, const Vec3& v) { Effect("Impact5InchFlak", v); }
    // the fuze's blast on a ship (msl_step.h MissileFuze): a unit missile the stock kamikaze blast of before; a Missile shot its class's ExplArmorEfx
    void Blast(Ent, const Vec3& v) { Effect("ExplosionKamikazeArmour", v); }
    void AddDamage(Ent t, double v) { PushEnt(t); A::pushnumber(L, v); Call("AddDamage", 2, 0); }
    void Log(const std::string& text) { A::pushstring(L, text.c_str()); Call("luaSmartLog", 1, 0); }
    // 2c (SAM)
    void Impact(Ent u, const Vec3& hit, Ent plane) { PushEnt(u); PushVec(hit); PushEnt(plane); Call("luaStandardImpact", 3, 0); }
    void DestroyEffect(Ent u, const char* k) { PushField(u, k); Call("DestroyEffect", 1, 0); }
    void MoveTo(Ent u, const Vec3& v) { PushEnt(u); PushVec(v); Call("PilotMoveTo", 2, 0); }
    // 2d (AAM): HUD text and the stage's trace / flight-log globals (locals of smartweapons.lua exposed by make_lua_stage.ps1)
    bool Narrative(const std::string& text) { A::pushstring(L, text.c_str()); return Call("MissionNarrative", 1, 0); }
    void AamTraceFlight(Ent u, Ent shot, double now, const char* phase, const Vec3* aim, bool armed) {
        PushEnt(u); PushEnt(shot); A::pushnumber(L, now); A::pushstring(L, phase);
        if (aim) PushVec(*aim); else A::pushnil(L);
        A::pushboolean(L, armed ? 1 : 0);
        Call("SmartAamTraceFlight", 6, 0);
    }
    void AamTraceWrite(double now, const std::string& text) { A::pushnumber(L, now); A::pushstring(L, text.c_str()); Call("SmartAamTraceWrite", 2, 0); }
    bool AamFlightLog(Ent u, Ent spec, const std::string& text) { PushEnt(u); PushEnt(spec); A::pushstring(L, text.c_str()); return Call("SmartAamFlightLog", 3, 0); }
    std::string TracePoint(const Vec3* p) {   // SmartAamTracePoint(p): "%.1f,%.1f,%.1f" or "-"
        if (p) PushVec(*p); else A::pushnil(L);
        if (!Call("SmartAamTracePoint", 1, 1)) return "?";
        const char* s = A::tostr(L, -1);
        std::string r = s ? s : "?";
        Pop(1);
        return r;
    }

    // ---- 2e (torpedo, msl_torp.h): the state table, SmartTorpKind, and the helpers that stay in Lua
    std::string StrAt(Ent e) {   // tostring(value at e)
        PushEnt(e);
        if (!Call("tostring", 1, 1)) return "?";
        const char* s = A::tostr(L, -1);
        std::string r = s ? s : "?";
        Pop(1);
        return r;
    }
    void SetFalse(Ent e, const char* k) { if (IsTable(e)) { A::pushboolean(L, 0); A::setfield(L, e, k); } }
    Ent Raw(Ent e, const char* k) { PushField(e, k); return A::gettop(L); }   // the value stays on the stack, nil included
    void SetRaw(Ent e, const char* k, Ent v) { if (IsTable(e)) { A::pushvalue(L, v); A::setfield(L, e, k); } }
    void PushTorpKey(Ent torp) { PushField(torp, "ID"); if (!A::toboolean(L, -1)) { Pop(1); PushEnt(torp); } }   // torp.ID or torp
    Ent TorpState(Ent torp) { PushEnt(torp); return Call("SmartTorpState", 1, 1) ? KeepTop() : 0; }   // SmartTorp[torp.ID or torp]
    bool TorpKindCfg(const char* kind, TorpKind& c) {   // SmartTorpKind[kind] or SmartTorpKind.stock
        A::getglobal(L, "SmartTorpKind");
        if (A::type(L, -1) != kTable) { Pop(1); lastError = "SmartTorpKind missing"; return false; }
        A::getfield(L, -1, kind);
        if (!A::toboolean(L, -1)) { Pop(1); A::getfield(L, -1, "stock"); }
        bool ok = A::type(L, -1) == kTable;
        for (int i = 0; ok && i < 9; ++i) {
            A::getfield(L, -1, TorpKind::kNames[i]);
            ok = A::type(L, -1) == kNumber;
            if (ok) *c.At(i) = A::tonumber(L, -1);
            Pop(1);
        }
        Pop(2);
        if (!ok) lastError = std::string("SmartTorpKind.") + kind + ": a field is not a number";
        return ok;
    }
    bool SubSpec(double cls) {   // SmartSub[cls] is set
        A::getglobal(L, "SmartSub");
        bool b = false;
        if (A::type(L, -1) == kTable) { A::rawgeti(L, -1, static_cast<int>(cls)); b = A::toboolean(L, -1) != 0; Pop(1); }
        Pop(1);
        return b;
    }
    bool TorpPick(Ent ship, Ent st, const Vec3& p, Ent& target, bool& sub) {   // st.target, st.sub = luaTorpPick(ship, st, p)
        target = 0; sub = false;
        PushEnt(ship); PushEnt(st); PushVec(p);
        if (!Call("luaTorpPick", 3, 2)) return false;
        sub = A::toboolean(L, -1) != 0;
        Pop(1);
        target = KeepTop();
        return true;
    }
    bool ReadTrack(double* out) {   // table at -1 {x y z vx vz} -> out, popped
        static const char* const k[5] = {"x", "y", "z", "vx", "vz"};
        bool ok = A::type(L, -1) == kTable;
        for (int i = 0; ok && i < 5; ++i) {
            A::getfield(L, -1, k[i]);
            ok = A::type(L, -1) == kNumber;
            out[i] = ok ? A::tonumber(L, -1) : 0.0;
            Pop(1);
        }
        Pop(1);
        if (!ok) lastError = "torpedo track: not a track table";
        return ok;
    }
    bool TorpTrack(Ent t, const Vec3& tp, double now, double* out) {   // luaTorpTrack(t, tp, now) (writes SmartVel)
        PushEnt(t); PushVec(tp); A::pushnumber(L, now);
        return Call("luaTorpTrack", 3, 1) && ReadTrack(out);
    }
    bool TorpTrackPeek(Ent t, const Vec3& tp, double now, double* out) {   // the same, SmartVel left as it was (dry-run)
        PushEnt(t); PushVec(tp); A::pushnumber(L, now);
        return Call("SmartTorpTrackPeek", 3, 1) && ReadTrack(out);
    }
    // turn, near, weight = luaTorpAvoid(ship, st, p, now, d)
    bool TorpAvoid(Ent ship, Ent st, const Vec3& p, double now, double d, double& turn, bool& has, bool& close, double& weight) {
        PushEnt(ship); PushEnt(st); PushVec(p); A::pushnumber(L, now); A::pushnumber(L, d);
        if (!Call("luaTorpAvoid", 5, 3)) return false;
        has = A::toboolean(L, -3) != 0;
        turn = A::type(L, -3) == kNumber ? A::tonumber(L, -3) : 0.0;
        close = A::toboolean(L, -2) != 0;
        weight = A::type(L, -1) == kNumber ? A::tonumber(L, -1) : 0.0;
        Pop(3);
        return true;
    }
    bool TorpOwnNear(const Vec3& p, double now, double r, bool& ownNear) {   // luaTorpOwnNear(p, now, r)
        PushVec(p); A::pushnumber(L, now); A::pushnumber(L, r);
        if (!Call("luaTorpOwnNear", 3, 1)) return false;
        ownNear = A::toboolean(L, -1) != 0;
        Pop(1);
        return true;
    }
    bool DecoyPending(Ent, const Vec3&, double) { return true; }   // the Lua calls luaTorpDecoy on every such tick
    bool DecoyPendingLua(Ent st, const Vec3& p, double now) {      // would luaTorpDecoy roll? (stage SmartTorpDecoyPending)
        PushEnt(st); PushVec(p); A::pushnumber(L, now);
        if (!Call("SmartTorpDecoyPending", 3, 1)) return true;
        const bool b = A::toboolean(L, -1) != 0;
        Pop(1);
        return b;
    }
    bool TorpDecoy(Ent st, Ent torp, const Vec3& p, double now) {   // luaTorpDecoy(st, key, p, now)
        PushEnt(st); PushTorpKey(torp); PushVec(p); A::pushnumber(L, now);
        return Call("luaTorpDecoy", 4, 0);
    }
    void SubDecoy(Ent sub) { PushEnt(sub); A::pushboolean(L, 0); Call("luaSubDecoy", 2, 0); }   // pcall(luaSubDecoy, sub, false)
    void TorpDepth(Ent torp, double d) { PushEnt(torp); A::pushnumber(L, d); Call("TorpedoSetSwimDepth", 2, 0); }   // pcall

    // ---- VLS start (msl_sam.h SamVlsStart): SmartVls[class] = { up = s, cells = { { x =, y =, z = }, ... } }
    bool PushVlsCells(double cls) {   // SmartVls[cls].cells on top (true), or nothing pushed (false); up read on the way
        A::getglobal(L, "SmartVls");
        if (A::type(L, -1) == kTable) {
            A::rawgeti(L, -1, static_cast<int>(cls));
            if (A::type(L, -1) == kTable) {
                A::getfield(L, -1, "up");
                if (A::type(L, -1) == kNumber) vlsUp = A::tonumber(L, -1);
                Pop(1);
                A::getfield(L, -1, "ghost");
                vlsGhost = A::toboolean(L, -1) != 0;
                Pop(1);
                A::getfield(L, -1, "lift");
                vlsLift = A::type(L, -1) == kNumber ? A::tonumber(L, -1) : 0.0;
                Pop(1);
                A::getfield(L, -1, "cells");
                if (A::type(L, -1) == kTable) { A::insert(L, -3); Pop(2); return true; }
                Pop(1);
            }
            Pop(1);
        }
        Pop(1);
        return false;
    }
    double vlsUp = 1.2, vlsLift = 0;   // lift: m above the hatch top where the missile starts
    bool vlsGhost = false;
    bool VlsCount(double cls, int& count, double& up, bool& ghost) {
        count = 0;
        vlsUp = up;
        vlsGhost = false;
        const bool has = PushVlsCells(cls);
        ghost = vlsGhost;
        up = vlsUp;
        if (!has) return ghost;   // a ghost device needs no cell list
        for (int i = 1; i <= 256; ++i) {
            A::rawgeti(L, -1, i);
            const bool t = A::type(L, -1) == kTable;
            Pop(1);
            if (!t) break;
            count = i;
        }
        Pop(1);
        up = vlsUp;
        return true;
    }
    bool VlsCell(double cls, int i, Vec3& v) {
        if (!PushVlsCells(cls)) return false;
        A::rawgeti(L, -1, i);
        const bool ok = ReadVecTop(v);
        Pop(2);
        v.y = v.y + vlsLift;
        return ok;
    }
    void PutTo(Ent u, const Vec3& v, double headingDeg) { PushEnt(u); PushVec(v); A::pushnumber(L, headingDeg); Call("PutTo", 3, 0); }   // pcall
};

}  // namespace msl
