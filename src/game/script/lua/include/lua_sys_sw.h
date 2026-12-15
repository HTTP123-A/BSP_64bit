// B4 lua-cpp S1 (08/12): per-tick systems of scripts\global\smartweapons.lua in C++, 1:1 (same Lua tables, same engine
// calls in the same order, A::Arith rounding). First: luaCIWSControl(now) (~line 1663, called by luaSmartTick every
// 0.25 s under pcall). luaSmartRand stays Lua (shared with code that stays Lua) and is called through its global.
// math.exp: the exe's CRT exp is NOT checked yet (SSE2 path = plain double, x87 path = PC24); std::exp is used, the
// in-game shadow decides. Lua shim:
//   luaCIWSControl = function(now) local e = Ultra.CIWSControl(now) if e then error(e, 0) end end
#pragma once
#include <cmath>
#include "lua_sys_ctx.h"

namespace luasys {

template <class A> void CIWSControlBody(Ctx<A>& c, int nowIdx) {
    using M = typename A::Arith;
    const int cfg = c.Global("SmartCIWS");
    if (!c.Truthy(c.Field(cfg, "enabled"))) return;
    const double now = c.Num(nowIdx);
    double dt = 0.25;
    {
        const int last = c.Global("SmartCIWSLast");
        if (c.Truthy(last) && now > c.Num(last)) {
            const double v = M::Sub(now, c.Num(last));
            dt = (1 < v) ? 1 : v;   // math.min(v, 1): dmin = v; if (1 < dmin) dmin = 1
        }
    }
    c.SetGlobal("SmartCIWSLast", c.Push(nowIdx));
    const int sides = c.NewTable(2, 0);
    c.Push(c.Global("PARTY_ALLIED")); A::rawseti(c.L, sides, 1);
    c.Push(c.Global("PARTY_JAPANESE")); A::rawseti(c.L, sides, 2);
    c.IPairs(sides, [&](int, int sd) {
        const int side = c.Index(c.Global("recon"), sd);
        int missiles = side;   // side and side.enemy and side.enemy.kamikaze
        if (c.Truthy(side)) {
            missiles = c.Field(side, "enemy");
            if (c.Truthy(missiles)) missiles = c.Field(c.Field(side, "enemy"), "kamikaze");
        }
        if (!c.Truthy(missiles) || !c.Truthy(c.Field(side, "own"))) return true;
        c.Pairs(c.Field(side, "own"), [&](int cat, int list) {
            bool isKam = false;
            if (c.Type(cat) == Ctx<A>::kString) { size_t n = 0; const char* s = A::tolstring(c.L, cat, &n); isKam = std::string(s, n) == "kamikaze"; }
            if (isKam || c.Type(list) != Ctx<A>::kTable) return true;
            c.Pairs(list, [&](int, int ship) {
                // mounts = (not ship.Dead) and ship.Class and SmartCIWS.ships[ship.Class.ID]
                if (c.Truthy(c.Field(ship, "Dead"))) return true;
                const int cls = c.Field(ship, "Class");
                if (!c.Truthy(cls)) return true;
                const int mounts = c.Index(c.Field(cfg, "ships"), c.Field(cls, "ID"));
                if (!c.Truthy(mounts)) return true;
                const int sp = c.Call("GetPosition", {ship}, 1);
                const int busy = c.NewTable();
                c.IPairs(mounts, [&](int, int mt) {
                    const int gcfg = c.Index(c.Field(cfg, "guns"), c.IndexNum(mt, 2));
                    const int gun = c.Call("GetGun", {ship, c.IndexNum(mt, 1)}, 1);
                    if (!c.Truthy(gcfg) || !c.Truthy(gun) || c.Truthy(c.Field(gun, "Dead"))) return true;
                    const double range = c.Num(c.Field(gcfg, "range"));
                    int best = c.PushNil();
                    double bestD = range;
                    const int smartMissile = c.Global("SmartMissile");
                    c.Pairs(missiles, [&](int, int msl) {
                        if (c.Truthy(c.Field(msl, "Dead"))) return true;
                        const int mc = c.Field(msl, "Class");
                        if (!c.Truthy(mc)) return true;
                        if (!c.Truthy(c.Index(smartMissile, c.Field(mc, "ID")))) return true;
                        const int mp = c.Call("GetPosition", {msl}, 1);
                        const double dx = M::Sub(c.Num(c.Field(mp, "x")), c.Num(c.Field(sp, "x")));
                        const double dy = M::Sub(c.Num(c.Field(mp, "y")), c.Num(c.Field(sp, "y")));
                        const double dz = M::Sub(c.Num(c.Field(mp, "z")), c.Num(c.Field(sp, "z")));
                        const double d = M::Sqrt(M::Add(M::Add(M::Mul(dx, dx), M::Mul(dy, dy)), M::Mul(dz, dz)));
                        double seen = c.Num(c.Field(gcfg, "range"));
                        if (c.Num(c.Field(mp, "y")) < c.Num(c.Field(cfg, "skimHeight")))
                            seen = M::Mul(c.Num(c.Field(gcfg, "range")), c.Num(c.Field(cfg, "skimRange")));
                        if (d < bestD && d < seen) {
                            const int b = c.Index(busy, msl);
                            const double used = c.Truthy(b) ? c.Num(b) : 0;
                            if (used < c.Num(c.Field(cfg, "perMissile"))) {
                                c.Push(msl); A::replace(c.L, best);
                                bestD = d;
                            }
                        }
                        return true;
                    });
                    if (!c.Truthy(best)) return true;
                    {
                        const int b = c.Index(busy, best);
                        c.SetIndex(busy, best, c.PushNum(M::Add(c.Truthy(b) ? c.Num(b) : 0, 1)));
                    }
                    const int spec = c.Index(c.Global("SmartMissile"), c.Field(c.Field(best, "Class"), "ID"));
                    double f = M::Sub(1, M::Div(M::Mul(0.6, bestD), c.Num(c.Field(gcfg, "range"))));
                    int spd = c.Field(best, "MslSpeed");
                    if (!c.Truthy(spd)) spd = c.Field(spec, "cruise");
                    if (!c.Truthy(spd)) spd = c.Field(cfg, "refSpeed");
                    const double sv = c.Num(spd);
                    const double mx = (sv > 1) ? sv : 1;                                         // math.max(1, sv)
                    const double q = M::Div(c.Num(c.Field(cfg, "refSpeed")), mx);
                    f = M::Mul(f, (q < 1) ? q : 1);                                              // math.min(1, q)
                    {
                        const int p = c.Call("GetPosition", {best}, 1);
                        if (c.Num(c.Field(p, "y")) < c.Num(c.Field(cfg, "skimHeight"))) f = M::Mul(f, c.Num(c.Field(cfg, "skimRate")));
                    }
                    const double r = c.Num(c.Call("luaSmartRand", {}, 1));
                    const double e = M::Mul(M::Mul(-c.Num(c.Field(gcfg, "rate")), dt), f);
                    if (r < M::Sub(1, std::exp(e))) {
                        const int mp = c.Call("GetPosition", {best}, 1);
                        int res = 0;
                        c.PCall("Effect", {c.PushStr("ExplosionSmallPlane"), mp}, 0, res);
                        c.Call("Kill", {best}, 0);
                        const std::string gui = c.ToString(c.Call("GetGuiName", {ship}, 1));
                        char db[64];
                        std::snprintf(db, sizeof db, "%.0f m", bestD);
                        const std::string msg = "CIWS kill " + gui + " slot " + c.ConcatPiece(c.IndexNum(mt, 1)) + " " +
                                                c.ToString(c.Field(spec, "name")) + " at " + db;
                        c.Call("luaSmartLog", {c.PushStr(msg)}, 0);
                    }
                    return true;
                });
                return true;
            });
            return true;
        });
        return true;
    });
}

template <class A> int CIWSControl(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { CIWSControlBody(c, 1); });
}
}  // namespace luasys
