// B4 lua-cpp (08/12): the mod's per-tick systems of scripts\global\commandhelpers.lua in C++, 1:1.
// Source of truth (game file, code page 28591): SMOKE_V2 (luaSmokeV2Think and helpers, ~line 19150), RELOAD_CUE
// (luaReloadCueThink, ~19390), LIBERTY_BREAK (luaLibertyBreakThink, ~19520). Called each tick from luaNewSystemsThink
// under pcall. Event functions stay in Lua (luaSmokeV2Drop, luaLibertyBreakHit, luaSmokeScreenButtonPressed).
// State stays in the same Lua tables/globals; engine calls go through the same Lua globals in the same order.
// Arithmetic: A::Arith (ArithPC24 = the exe's x87 Lua VM bit for bit). Lua C functions return 0 results, or 1 error
// string that the Lua shim re-raises (see lua_sys_ctx.h).
// Lua shims (stage / harness):
//   luaSmokeV2Think = function() local e = Ultra.SmokeV2Think() if e then error(e, 0) end end   (same for the others)
#pragma once
#include <algorithm>
#include "lua_sys_ctx.h"

namespace luasys {

// ---------------------------------------------------------------- SMOKE_V2
template <class A> void SmokeV2Log(Ctx<A>& c, const std::string& s) {
    Keep<A> k(c);
    if (!c.Truthy(c.Field(c.Global("SmokeV2"), "Log"))) return;
    if (!c.Truthy(c.Global("luaSmartLog"))) return;
    c.Call("luaSmartLog", {c.PushStr("SMOKE " + s)}, 0);
}

template <class A> void SmokeV2Init(Ctx<A>& c) {
    Keep<A> k(c);
    const int m = c.Global("Mission");
    if (!c.Truthy(c.Field(m, "SmokeLayers"))) c.SetField(m, "SmokeLayers", c.NewTable());
    if (!c.Truthy(c.Field(m, "SmokeClouds"))) c.SetField(m, "SmokeClouds", c.NewTable());
    if (!c.Truthy(c.Field(m, "SmokedShips"))) c.SetField(m, "SmokedShips", c.NewTable());
    if (!c.Truthy(c.Field(m, "SmokeNextTick"))) c.SetFieldNum(m, "SmokeNextTick", 0);
}

// luaSmokeV2RadarQ(u) -> pushes the result (number)
template <class A> int SmokeV2RadarQ(Ctx<A>& c, int u) {
    using M = typename A::Arith;
    const int base = c.Top();
    {
        const int cached = c.Field(u, "SmokeRadarQ");   // = base + 1
        if (c.Truthy(cached)) { c.SetTop(cached); return cached; }
    }
    double q = 0;
    int rc = c.PushNil();
    {
        const int rcT = c.Global("ReconClass");
        if (c.Truthy(rcT)) {
            const int cls = c.Field(u, "Class");
            if (c.Truthy(cls)) {
                const int rk = c.Field(cls, "ReconClass");
                if (c.Truthy(rk)) { const int v = c.Index(rcT, rk); A::replace(c.L, rc); (void)v; }
            }
        }
        c.SetTop(rc);
    }
    if (c.Truthy(rc)) {
        const int det = c.Field(rc, "Details");
        if (c.Truthy(det)) {
            const int os = c.Field(det, "ObserverSurface");
            if (c.Truthy(os)) {
                const int ss = c.Field(os, "SubjectSurface");
                if (c.Truthy(ss)) {
                    const int radar = c.Global("RRT_RADAR");
                    c.Pairs(ss, [&](int, int e) {
                        const int rt = c.Field(e, "RawType");
                        if (c.Eq(rt, radar)) {
                            const int dist = c.Field(e, "Dist");
                            if (c.Truthy(dist)) {
                                const double r = M::Div(c.Num(dist), 8000);
                                if (r > q) q = M::Div(c.Num(dist), 8000);
                            }
                        }
                        return true;
                    });
                }
            }
        }
    }
    if (q > 1) q = 1;
    c.SetTop(base);
    c.SetFieldNum(u, "SmokeRadarQ", q);
    return c.PushNum(q);
}

// luaSmokeV2Ships(party) -> pushes a new table {{u=, x=, z=}, ...}
template <class A> int SmokeV2Ships(Ctx<A>& c, int party) {
    const int out = c.NewTable();
    const int base = c.Top();
    static const char* const kCats[] = {"destroyer", "submarine", "mothership", "cargo", "cruiser", "torpedoboat",
                                        "battleship", "landingship"};
    const int recon = c.Global("recon");
    if (!c.Truthy(recon)) { c.SetTop(base); return out; }
    const int rp = c.Index(recon, party);
    if (!c.Truthy(rp)) { c.SetTop(base); return out; }
    const int own = c.Field(rp, "own");
    if (!c.Truthy(own)) { c.SetTop(base); return out; }
    c.Pairs(own, [&](int key, int list) {
        bool match = false;
        if (c.Type(key) == Ctx<A>::kString) {
            size_t n = 0;
            const char* ks = A::tolstring(c.L, key, &n);
            for (const char* cat : kCats) match = match || std::string(ks, n) == cat;
        }
        if (match) {
            c.Pairs(list, [&](int, int u) {
                if (c.Truthy(u) && !c.Truthy(c.Field(u, "Dead"))) {
                    const int p = c.Call("GetPosition", {u}, 1);
                    if (c.Truthy(p)) {
                        const int e = c.NewTable(0, 3);
                        c.SetField(e, "u", u);
                        c.SetField(e, "x", c.Field(p, "x"));
                        c.SetField(e, "z", c.Field(p, "z"));
                        c.Insert(out, e);
                    }
                }
                return true;
            });
        }
        return true;
    });
    c.SetTop(base);
    return out;
}

// luaSmokeV2Blocked(o, t)
template <class A> bool SmokeV2Blocked(Ctx<A>& c, int o, int t) {
    using M = typename A::Arith;
    Keep<A> k(c);
    const double ox = c.Num(c.Field(o, "x")), oz = c.Num(c.Field(o, "z"));
    const double sx = M::Sub(c.Num(c.Field(t, "x")), ox), sz = M::Sub(c.Num(c.Field(t, "z")), oz);
    const double l2 = M::Add(M::Mul(sx, sx), M::Mul(sz, sz));
    bool hit = false;
    const int clouds = c.Field(c.Global("Mission"), "SmokeClouds");
    c.Pairs(clouds, [&](int, int cl) {
        const double cx = M::Sub(c.Num(c.Field(cl, "x")), ox), cz = M::Sub(c.Num(c.Field(cl, "z")), oz);
        double kk = 0;
        if (l2 > 0) kk = M::Div(M::Add(M::Mul(cx, sx), M::Mul(cz, sz)), l2);
        if (kk < 0) kk = 0;
        else if (kk > 1) kk = 1;
        const double ex = M::Sub(cx, M::Mul(kk, sx)), ez = M::Sub(cz, M::Mul(kk, sz));
        const double r = c.Num(c.Field(cl, "r"));
        if (M::Add(M::Mul(ex, ex), M::Mul(ez, ez)) < M::Mul(r, r)) { hit = true; return false; }
        return true;
    });
    return hit;
}

// luaSmokeV2Hidden(t, observers, now)
template <class A> bool SmokeV2Hidden(Ctx<A>& c, int t, int observers, double now) {
    using M = typename A::Arith;
    Keep<A> k(c);
    const int cfg = c.Global("SmokeV2");
    bool any = false, result = false, decided = false;
    c.Pairs(observers, [&](int, int o) {
        const double dx = M::Sub(c.Num(c.Field(o, "x")), c.Num(c.Field(t, "x")));
        const double dz = M::Sub(c.Num(c.Field(o, "z")), c.Num(c.Field(t, "z")));
        const double d = M::Sqrt(M::Add(M::Mul(dx, dx), M::Mul(dz, dz)));
        if (d < c.Num(c.Field(cfg, "ObsRange"))) {
            if (d <= c.Num(c.Field(cfg, "NearSee"))) { decided = true; result = false; return false; }
            if (!SmokeV2Blocked(c, o, t)) { decided = true; result = false; return false; }
            if (d < c.Num(c.Field(cfg, "FarHide"))) {
                const int tu = c.Field(t, "u");
                if (!c.Truthy(c.Field(tu, "SmokeRolls"))) c.SetField(tu, "SmokeRolls", c.NewTable());
                const int ou = c.Field(o, "u");
                int key = c.Field(ou, "ID");
                if (!c.Truthy(key)) key = ou;
                const int rolls = c.Field(tu, "SmokeRolls");
                int r = c.Index(rolls, key);
                bool fresh = !c.Truthy(r);
                if (!fresh) fresh = now >= c.Num(c.Field(r, "untilT"));
                if (fresh) {
                    const double farH = c.Num(c.Field(cfg, "FarHide")), nearS = c.Num(c.Field(cfg, "NearSee"));
                    const double f = M::Div(M::Sub(farH, d), M::Sub(farH, nearS));
                    const int qv = SmokeV2RadarQ(c, ou);
                    const double p = M::Mul(f, M::Add(0.15, M::Mul(0.75, c.Num(qv))));
                    const double untilT = M::Add(now, c.Num(c.Field(cfg, "Roll")));
                    const int rnd = c.Call("random", {}, 1);
                    const bool see = c.Num(rnd) < p;
                    r = c.NewTable(0, 2);
                    c.SetFieldNum(r, "untilT", untilT);
                    c.SetFieldBool(r, "see", see);
                    c.SetIndex(c.Field(tu, "SmokeRolls"), key, r);
                }
                if (c.Truthy(c.Field(r, "see"))) { decided = true; result = false; return false; }
            }
            any = true;
        }
        return true;
    });
    return decided ? result : any;
}

// luaSmokeV2Inv(party) -> pushes
template <class A> int SmokeV2Inv(Ctx<A>& c, int party) {
    const int base = c.Top();
    const int al = c.Global("PARTY_ALLIED");
    const bool isAl = c.Eq(party, al);
    c.SetTop(base);
    return c.Global(isAl ? "PARTY_JAPANESE" : "PARTY_ALLIED");
}

template <class A> void SmokeV2ClearAll(Ctx<A>& c) {
    Keep<A> k(c);
    const int m = c.Global("Mission");
    c.Pairs(c.Field(m, "SmokedShips"), [&](int, int u) {
        if (c.Truthy(u) && !c.Truthy(c.Field(u, "Dead")) && c.Truthy(c.Field(u, "smoked")))
            c.Call("ClearForcedReconLevel", {u, SmokeV2Inv(c, c.Field(u, "Party"))}, 0);
        if (c.Truthy(u)) c.SetFieldBool(u, "smoked", false);
        return true;
    });
    c.SetField(m, "SmokedShips", c.NewTable());
}

template <class A> void SmokeV2ThinkBody(Ctx<A>& c) {
    using M = typename A::Arith;
    SmokeV2Init(c);
    const int m = c.Global("Mission");
    const int cfg = c.Global("SmokeV2");
    const double now = c.Num(c.Call("GameTime", {}, 1));
    if (now < c.Num(c.Field(m, "SmokeNextTick"))) return;
    c.SetFieldNum(m, "SmokeNextTick", M::Add(now, c.Num(c.Field(cfg, "Tick"))));
    // ships laying smoke
    {
        const int base = c.Top();
        const int layers = c.Field(m, "SmokeLayers");
        for (int i = c.Getn(layers); i >= 1; --i) {
            const int Lt = c.IndexNum(c.Field(m, "SmokeLayers"), i);
            const int u = c.Field(Lt, "unit");
            const bool alive = c.Truthy(u) && !c.Truthy(c.Field(u, "Dead"));
            if (alive && now < c.Num(c.Field(Lt, "stop"))) {
                if (now >= c.Num(c.Field(Lt, "nextCloud"))) {
                    const int p = c.Call("GetPosition", {u}, 1);
                    const int pos = c.NewTable(0, 3);
                    c.SetField(pos, "x", c.Field(p, "x"));
                    c.SetFieldNum(pos, "y", M::Add(c.Num(c.Field(p, "y")), c.Num(c.Field(cfg, "CloudLift"))));
                    c.SetField(pos, "z", c.Field(p, "z"));
                    int fx = 0;
                    const bool okE = c.PCall("Effect", {c.PushStr("Smokescreen_300m"), pos}, 1, fx);
                    if (okE && c.Truthy(fx)) {
                        const int cl = c.NewTable(0, 5);
                        c.SetField(cl, "fx", fx);
                        c.SetField(cl, "x", c.Field(p, "x"));
                        c.SetField(cl, "z", c.Field(p, "z"));
                        c.SetField(cl, "r", c.Field(cfg, "CloudRadius"));
                        c.SetFieldNum(cl, "die", M::Add(now, c.Num(c.Field(Lt, "life"))));
                        c.Insert(c.Field(m, "SmokeClouds"), cl);
                    } else {
                        SmokeV2Log(c, "cloud effect failed " + c.ToString(fx));
                    }
                    c.SetFieldNum(Lt, "nextCloud", M::Add(c.Num(c.Field(Lt, "nextCloud")), c.Num(c.Field(cfg, "CloudEvery"))));
                }
            } else if (!c.Truthy(c.Field(Lt, "done"))) {
                c.SetFieldBool(Lt, "done", true);
                const int lfx = c.Field(Lt, "fx");
                if (c.Truthy(lfx) && c.Truthy(c.Field(lfx, "Pointer"))) { int r; c.PCall("StopEffect", {c.Field(lfx, "Pointer")}, 0, r); }
                if (alive) {
                    const double ms = c.Num(c.Call("GetShipMaxSpeed", {u}, 1));
                    if (std::fabs(M::Sub(ms, c.Num(c.Field(Lt, "slow")))) < 0.01) c.Call("SetShipMaxSpeed", {u, c.Field(Lt, "orig")}, 0);
                }
            }
            if (c.Truthy(c.Field(Lt, "done")) && now >= c.Num(c.Field(Lt, "ready"))) {
                if (alive) c.SetFieldBool(u, "SmokeCooldown", false);
                c.Remove(c.Field(m, "SmokeLayers"), i);
            }
            c.SetTop(base + 1);   // keep 'layers'
        }
        c.SetTop(base);
    }
    // clouds that expired
    {
        const int base = c.Top();
        const int clouds = c.Field(m, "SmokeClouds");
        for (int i = c.Getn(clouds); i >= 1; --i) {
            const int cl = c.IndexNum(c.Field(m, "SmokeClouds"), i);
            if (now >= c.Num(c.Field(cl, "die"))) {
                const int cfx = c.Field(cl, "fx");
                if (c.Truthy(cfx) && c.Truthy(c.Field(cfx, "Pointer"))) { int r; c.PCall("StopEffect", {c.Field(cfx, "Pointer")}, 0, r); }
                c.Remove(c.Field(m, "SmokeClouds"), i);
            }
            c.SetTop(base + 1);
        }
        c.SetTop(base);
    }
    if (c.Getn(c.Field(m, "SmokeClouds")) == 0) {
        if (c.Getn(c.Field(m, "SmokedShips")) > 0) SmokeV2ClearAll(c);
        return;
    }
    // who is hidden
    const int ships = c.NewTable();
    const int pAl = c.Global("PARTY_ALLIED"), pJp = c.Global("PARTY_JAPANESE");
    c.SetIndex(ships, pAl, SmokeV2Ships(c, pAl));
    c.SetIndex(ships, pJp, SmokeV2Ships(c, pJp));
    const double nearR = M::Add(c.Num(c.Field(cfg, "ObsRange")), c.Num(c.Field(cfg, "CloudRadius")));
    const int list = c.NewTable();
    const int parties = c.NewTable(2, 0);
    c.Push(pAl); A::rawseti(c.L, parties, 1);
    c.Push(pJp); A::rawseti(c.L, parties, 2);
    c.Pairs(parties, [&](int, int party) {
        const int inv = SmokeV2Inv(c, party);
        c.Pairs(c.Index(ships, party), [&](int, int t) {
            const int u = c.Field(t, "u");
            bool check = c.Truthy(c.Field(u, "smoked"));
            if (!check) {
                const double tx = c.Num(c.Field(t, "x")), tz = c.Num(c.Field(t, "z"));
                c.Pairs(c.Field(m, "SmokeClouds"), [&](int, int cl) {
                    const double dx = M::Sub(c.Num(c.Field(cl, "x")), tx), dz = M::Sub(c.Num(c.Field(cl, "z")), tz);
                    if (M::Add(M::Mul(dx, dx), M::Mul(dz, dz)) < M::Mul(nearR, nearR)) { check = true; return false; }
                    return true;
                });
            }
            if (check) {
                const bool hidden = SmokeV2Hidden(c, t, c.Index(ships, inv), now);
                const bool smoked = c.Truthy(c.Field(u, "smoked"));
                if (hidden && !smoked) {
                    c.Call("SetForcedReconLevel", {u, c.PushNum(0), inv}, 0);
                    c.SetFieldBool(u, "smoked", true);
                    const int cls = c.Field(u, "Class");
                    const int nm = c.Truthy(cls) ? c.Field(cls, "Name") : cls;
                    SmokeV2Log(c, c.ToString(nm) + " hidden");
                } else if (!hidden && smoked) {
                    c.Call("ClearForcedReconLevel", {u, inv}, 0);
                    c.SetFieldBool(u, "smoked", false);
                    const int cls = c.Field(u, "Class");
                    const int nm = c.Truthy(cls) ? c.Field(cls, "Name") : cls;
                    SmokeV2Log(c, c.ToString(nm) + " seen");
                }
            }
            if (c.Truthy(c.Field(u, "smoked"))) c.Insert(list, u);
            return true;
        });
        return true;
    });
    // ships that died or left the lists while hidden
    c.Pairs(c.Field(m, "SmokedShips"), [&](int, int u) {
        if (c.Truthy(u) && c.Truthy(c.Field(u, "smoked"))) {
            bool found = false;
            c.Pairs(list, [&](int, int v) { if (c.Eq(v, u)) { found = true; return false; } return true; });
            if (!found) {
                if (!c.Truthy(c.Field(u, "Dead"))) c.Call("ClearForcedReconLevel", {u, SmokeV2Inv(c, c.Field(u, "Party"))}, 0);
                c.SetFieldBool(u, "smoked", false);
            }
        }
        return true;
    });
    c.SetField(m, "SmokedShips", list);
}

// ---------------------------------------------------------------- RELOAD_CUE
template <class A> void ReloadCueLog(Ctx<A>& c, const std::string& s) {
    Keep<A> k(c);
    if (!c.Truthy(c.Field(c.Global("ReloadCue"), "Log"))) return;
    if (!c.Truthy(c.Global("luaSmartLog"))) return;
    const int nv = c.Global("ReloadCueLogN");
    const double n = c.Truthy(nv) ? c.Num(nv) : 0;
    if (!(n < 60)) return;
    const int nv2 = c.Global("ReloadCueLogN");
    c.SetGlobal("ReloadCueLogN", c.PushNum(A::Arith::Add(c.Truthy(nv2) ? c.Num(nv2) : 0, 1)));
    c.Call("luaSmartLog", {c.PushStr("RELOAD " + s)}, 0);
}

// luaReloadCueGuns(u) -> pushes the list
template <class A> int ReloadCueGuns(Ctx<A>& c, int u) {
    const int out = c.NewTable();
    const int base = c.Top();
    const int cls = c.Field(u, "Class");
    if (!c.Truthy(cls) || !c.Truthy(c.Field(cls, "Platforms"))) { c.SetTop(base); return out; }
    const int cfg = c.Global("ReloadCue");
    c.Pairs(c.Field(cls, "Platforms"), [&](int slot, int p) {
        int id = c.Field(p, "Gun");
        if (c.Truthy(id)) id = c.IndexNum(id, 1);
        int dc = id;
        if (c.Truthy(id)) { dc = c.Global("DeviceClass"); if (c.Truthy(dc)) dc = c.Index(dc, id); }
        bool first = false;
        if (c.Truthy(dc)) {
            const int fn = c.Field(dc, "Function");
            if (c.Truthy(fn) && c.Truthy(c.Index(c.Field(cfg, "Funcs"), fn))) first = true;
        }
        if (first) {
            const int fn = c.Field(dc, "Function");
            int rl = c.Field(dc, "Bullet");
            if (c.Truthy(rl)) { rl = c.IndexNum(rl, 1); if (c.Truthy(rl)) rl = c.Field(rl, "ReloadTime"); }
            if (c.Truthy(rl) && c.Num(rl) >= c.Num(c.Field(cfg, "MinReload"))) {
                const int e = c.NewTable(0, 3);
                c.SetField(e, "slot", slot);
                c.SetField(e, "func", fn);
                c.SetField(e, "reload", rl);
                c.Insert(out, e);
            }
        } else if (c.Truthy(id) && !c.Truthy(c.Global("DeviceClass"))) {
            c.Pairs(c.Field(cfg, "Funcs"), [&](int f, int) {
                const int e = c.NewTable(0, 3);
                c.SetField(e, "slot", slot);
                c.SetField(e, "func", f);
                c.SetFieldBool(e, "learn", true);
                c.Insert(out, e);
                return true;
            });
        }
        return true;
    });
    c.SetTop(base);
    return out;
}

template <class A> void ReloadCuePlay(Ctx<A>& c, int u) {
    Keep<A> k(c);
    int pos = c.PushNil();
    int cam = 0;
    const bool okC = c.PCall("GetCameraState", {}, 1, cam);
    if (okC && c.Truthy(cam) && c.Truthy(c.Field(cam, "Position"))) {
        c.Push(c.Field(cam, "Position")); A::replace(c.L, pos);
    } else {
        c.Call("GetPosition", {u}, 1); A::replace(c.L, pos);
    }
    if (c.Truthy(pos)) {
        int err = 0;
        const bool okE = c.PCall("Effect", {c.Field(c.Global("ReloadCue"), "Effect"), pos}, 1, err);
        if (!okE) ReloadCueLog(c, "effect error " + c.ToString(err));
    }
}

template <class A> void ReloadCueThinkBody(Ctx<A>& c) {
    using M = typename A::Arith;
    const int cfg = c.Global("ReloadCue");
    if (!c.Truthy(c.Field(cfg, "Enabled"))) return;
    const double now = c.Num(c.Call("GameTime", {}, 1));
    {
        const int at = c.Global("ReloadCueTickAt");
        if (c.Truthy(at) && now >= c.Num(at) && M::Sub(now, c.Num(at)) < c.Num(c.Field(cfg, "Tick"))) return;
        const int tn = c.Global("ReloadCueThinkN");
        if (c.Truthy(at) && (c.Truthy(tn) ? c.Num(tn) : 0) < 3) {
            c.SetGlobal("ReloadCueThinkN", c.PushNum(M::Add(c.Truthy(tn) ? c.Num(tn) : 0, 1)));
            char b[64];
            std::snprintf(b, sizeof b, "%.3f", M::Sub(now, c.Num(at)));
            ReloadCueLog(c, std::string("think every ") + b + " s");
        }
    }
    c.SetGlobal("ReloadCueTickAt", c.PushNum(now));
    int u = 0;
    const bool okU = c.PCall("GetSelectedUnit", {}, 1, u);
    if (!okU || !c.Truthy(u) || c.Truthy(c.Field(u, "Dead"))) { c.SetGlobal("ReloadCueUnit", c.PushNil()); return; }
    if (!c.Eq(u, c.Global("ReloadCueUnit"))) {   // u ~= ReloadCueUnit (tables: raw identity)
        c.SetGlobal("ReloadCueUnit", u);
        c.SetGlobal("ReloadCueList", ReloadCueGuns(c, u));
        c.SetGlobal("ReloadCueLast", c.PushNum(0));
        std::string txt;
        c.Pairs(c.Global("ReloadCueList"), [&](int, int g) {
            const int rl = c.Field(g, "reload");
            txt += " " + c.ToString(c.Field(g, "slot")) + ":" + (c.Truthy(rl) ? c.ToString(rl) : std::string("?"));
            return true;
        });
        const int cls = c.Field(u, "Class");
        const int nm = c.Truthy(cls) ? c.Field(cls, "Name") : cls;
        ReloadCueLog(c, c.ToString(nm) + " guns" + txt + (c.Truthy(c.Global("DeviceClass")) ? "" : " (no DeviceClass)"));
    }
    bool due = false;
    c.Pairs(c.Global("ReloadCueList"), [&](int, int g) {
        const int gun = c.Call("GetGun", {u, c.Field(g, "slot")}, 1);
        if (c.Truthy(gun) && !c.Truthy(c.Field(gun, "Dead"))) {
            int fired = 0;
            const bool okF = c.PCall("HasFired", {gun, c.Field(g, "func"), c.PushNum(0.3)}, 1, fired);
            if (okF && c.Truthy(fired)) {
                double hold = 1.0;
                const int rl = c.Field(g, "reload");
                if (c.Truthy(rl)) hold = std::max(1.0, M::Mul(0.5, c.Num(rl)));   // math.max(1.0, x): x > 1 ? x : 1 (NaN-free)
                const int shot = c.Field(g, "shot");
                if (!c.Truthy(shot) || M::Sub(now, c.Num(shot)) > hold) {
                    if (c.Truthy(c.Field(g, "learn")) && c.Truthy(shot)) {
                        const double dt = M::Sub(now, c.Num(shot));
                        const int rl2 = c.Field(g, "reload");
                        if (dt >= c.Num(c.Field(cfg, "MinReload")) && dt < 90 && (!c.Truthy(rl2) || dt < c.Num(rl2)))
                            c.SetFieldNum(g, "reload", dt);
                    }
                    c.SetFieldNum(g, "shot", now);
                    const int rl3 = c.Field(g, "reload");
                    if (c.Truthy(rl3)) c.SetFieldNum(g, "ready", M::Sub(M::Add(now, c.Num(rl3)), c.Num(c.Field(cfg, "Lead"))));
                }
            }
        } else {
            c.SetFieldNil(g, "ready");
        }
        const int rd = c.Field(g, "ready");
        if (c.Truthy(rd) && now >= c.Num(rd)) { c.SetFieldNil(g, "ready"); due = true; }
        return true;
    });
    if (due) {
        const int last = c.Global("ReloadCueLast");
        if (M::Sub(now, c.Truthy(last) ? c.Num(last) : 0) >= c.Num(c.Field(cfg, "Gap"))) {
            c.SetGlobal("ReloadCueLast", c.PushNum(now));
            ReloadCuePlay(c, u);
        }
    }
}

// ---------------------------------------------------------------- LIBERTY_BREAK
template <class A> void LibertyBreakLog(Ctx<A>& c, const std::string& s) {
    Keep<A> k(c);
    if (!c.Truthy(c.Field(c.Global("LibertyBreak"), "Log"))) return;
    if (!c.Truthy(c.Global("luaSmartLog"))) return;
    const int nv = c.Global("LibertyBreakLogN");
    if (!((c.Truthy(nv) ? c.Num(nv) : 0) < 60)) return;
    const int nv2 = c.Global("LibertyBreakLogN");
    c.SetGlobal("LibertyBreakLogN", c.PushNum(A::Arith::Add(c.Truthy(nv2) ? c.Num(nv2) : 0, 1)));
    c.Call("luaSmartLog", {c.PushStr("LIBBRK " + s)}, 0);
}

template <class A> void LibertyBreakDo(Ctx<A>& c, int u, const std::string& why) {
    Keep<A> k(c);
    if (c.Truthy(c.Field(u, "libBroken"))) return;
    c.SetFieldBool(u, "libBroken", true);
    int err = 0;
    const bool ok = c.PCall("BreakShip", {u}, 1, err);
    LibertyBreakLog(c, why + " BreakShip " + (ok ? "true" : "false") + (ok ? std::string() : " " + c.ToString(err)));
}

template <class A> void LibertyBreakThinkBody(Ctx<A>& c) {
    using M = typename A::Arith;
    const int cfg = c.Global("LibertyBreak");
    if (!c.Truthy(c.Field(cfg, "Enabled")) || !c.Truthy(c.Global("recon"))) return;
    const double now = c.Num(c.Call("GameTime", {}, 1));
    const int m = c.Global("Mission");
    if (!c.Truthy(c.Field(m, "LibBrk"))) {
        const int st = c.NewTable(0, 3);
        c.SetFieldNum(st, "next", 0);
        c.SetField(st, "units", c.NewTable());
        c.SetFieldNum(st, "n", 0);
        c.SetField(m, "LibBrk", st);
    }
    const int st = c.Field(m, "LibBrk");
    if (now < c.Num(c.Field(st, "next"))) return;
    c.SetFieldNum(st, "next", M::Add(now, c.Num(c.Field(cfg, "Tick"))));
    const int parties = c.NewTable(3, 0);
    c.Push(c.Global("PARTY_ALLIED")); A::rawseti(c.L, parties, 1);
    c.Push(c.Global("PARTY_JAPANESE")); A::rawseti(c.L, parties, 2);
    c.Push(c.Global("PARTY_NEUTRAL")); A::rawseti(c.L, parties, 3);
    c.IPairs(parties, [&](int, int party) {
        const int recon = c.Global("recon");
        int own = party;   // party and recon[party] and recon[party].own
        if (c.Truthy(party)) { own = c.Index(recon, party); if (c.Truthy(own)) own = c.Field(c.Index(recon, party), "own"); }
        if (c.Truthy(own)) {
            c.IPairs(c.Field(cfg, "Cats"), [&](int, int cat) {
                int lst = c.Index(own, cat);
                if (!c.Truthy(lst)) lst = c.NewTable();
                c.Pairs(lst, [&](int, int u) {
                    const int cls = c.Field(u, "Class");
                    bool want = c.Truthy(cls);
                    if (want) want = c.Truthy(c.Index(c.Field(cfg, "Classes"), c.Field(cls, "ID")));
                    if (want) want = !c.Truthy(c.Field(u, "libListen")) && !c.Truthy(c.Field(u, "Dead"));
                    if (want) {
                        c.SetFieldNum(st, "n", M::Add(c.Num(c.Field(st, "n")), 1));
                        const std::string id = "LibertyBreakHit" + c.ConcatPiece(c.Field(st, "n"));
                        c.SetField(u, "libListen", c.PushStr(id));
                        const int spec = c.NewTable(0, 9);
                        c.SetField(spec, "callback", c.PushStr("luaLibertyBreakHit"));
                        const int tg = c.NewTable(1, 0); c.Push(u); A::rawseti(c.L, tg, 1);
                        c.SetField(spec, "target", tg);
                        c.SetField(spec, "targetDevice", c.NewTable());
                        c.SetField(spec, "attacker", c.NewTable());
                        c.SetField(spec, "attackType", c.Field(cfg, "Types"));
                        c.SetField(spec, "attackerPlayerIndex", c.NewTable());
                        c.SetField(spec, "damageCaused", c.NewTable());
                        c.SetField(spec, "fireCaused", c.NewTable());
                        c.SetField(spec, "leakCaused", c.NewTable());
                        c.Call("AddListener", {c.PushStr("hit"), c.Field(u, "libListen"), spec}, 0);
                        c.Insert(c.Field(st, "units"), u);
                        LibertyBreakLog(c, "watch " + c.ConcatPiece(c.Field(u, "libListen")) + " class " + c.ToString(c.Field(cls, "ID")));
                    }
                    return true;
                });
                return true;
            });
        }
        return true;
    });
    const int units = c.Field(st, "units");
    const int base = c.Top();
    for (int i = c.Getn(units); i >= 1; --i) {
        const int u = c.IndexNum(c.Field(st, "units"), i);
        if (c.Truthy(c.Field(u, "Dead"))) {
            const int hv = c.Field(u, "libHeavyAt");
            if (!c.Truthy(c.Field(u, "libBroken")) && c.Truthy(hv) &&
                M::Sub(now, c.Num(hv)) <= M::Add(c.Num(c.Field(cfg, "Window")), c.Num(c.Field(cfg, "Tick"))))
                LibertyBreakDo(c, u, "died after heavy hit");
            int r;
            c.PCall("RemoveListener", {c.PushStr("hit"), c.Field(u, "libListen")}, 0, r);
            c.Remove(c.Field(st, "units"), i);
        }
        c.SetTop(base);
    }
}

// ---------------------------------------------------------------- Lua C functions
template <class A> int SmokeV2Think(typename A::S* L) { return Entry<A>(L, [](Ctx<A>& c) { SmokeV2ThinkBody(c); }); }
template <class A> int ReloadCueThink(typename A::S* L) { return Entry<A>(L, [](Ctx<A>& c) { ReloadCueThinkBody(c); }); }
template <class A> int LibertyBreakThink(typename A::S* L) { return Entry<A>(L, [](Ctx<A>& c) { LibertyBreakThinkBody(c); }); }
}  // namespace luasys
