// B4 lua-cpp (lua_smarttick, 08/12): the rest of luaSmartTick (scripts\global\smartweapons.lua) in C++, 1:1.
// Same Lua tables, same engine calls through their Lua globals in the same order with the same arguments, Lua pcalls stay
// pcalls (C++ try/catch of LuaErr for code that is ported), every + - * / of the Lua goes through A::Arith (x87 PC24 in
// the game). No rule is added, removed or changed.
//   TubeDoorTick(now, own)        luaTubeDoorTick   (+ luaTubeDoorAim copied)
//   SubControl(now)               luaSubControl     (+ luaSubMagazine, luaSubHatchClose, luaSmartHoldFire copied)
//   StandardControl(SamProfiles, luaStandardAutoFire, get, set)
//                                 luaStandardControl (+ luaStandardEarly copied); the file-level locals come from the shim
//   MslObserveTick()              luaMslObserveTick
//   JetAiTick(now, luaJetAiLandStep, luaJetAiFightStep)
//                                 luaJetAiTick (JETAI2): NEVER TESTED IN GAME, NOT EVEN THE LUA
// luaSmartSelected / luaSmartParty = the copies of lua_sys_auto.h (MOD\migrate\lua\include).
// Called back to Lua (globals): luaSmartLog, luaSubDeferredTick, luaSubHatchOpen, luaSubSpawnMissile, luaSubSalvo,
// luaFcSeen, luaVlsPlaneLog, luaMslRecord, luaStandardStep, luaMslIsMissile, tostring, math.rad; (arguments)
// luaStandardAutoFire, luaJetAiLandStep, luaJetAiFightStep, standardAutoPending through get / set.
// math.min / math.max are copied (lmathlib.c: no arithmetic, only comparisons).
// Known differences (only on errors the Lua would raise anyway): the error TEXT of a C++-side failure (indexing a
// non-table, arithmetic / comparison on a non-number) differs from Lua's; a numeric string compared with "<" is
// coerced here (Lua would compare strings / raise).
#pragma once
#include <cmath>
#include <string>
#include "lua_sys_ctx.h"
#include "lua_sys_auto.h"

namespace luasys {

namespace tick_detail {
// t[k] = v with Lua's checks on the key (a nil / NaN key would raise inside lua_settable = longjmp through C++)
template <class A> void SetKey(Ctx<A>& c, int t, int k, int v) {
    const int ty = c.Type(k);
    if (ty == Ctx<A>::kNil) c.Raise("table index is nil");
    if (ty == Ctx<A>::kNumber) {
        const double d = A::tonumber(c.L, k);
        if (d != d) c.Raise("table index is NaN");
    }
    c.SetIndex(t, k, v);
}
template <class A> bool IsStr(Ctx<A>& c, int i, const char* s) {
    if (c.Type(i) != Ctx<A>::kString) return false;
    size_t n = 0;
    const char* p = A::tolstring(c.L, i, &n);
    return std::string(p, n) == s;
}
// pcall(fn, args) whose results are dropped
template <class A> bool PCall0(Ctx<A>& c, const char* fn, std::initializer_list<int> args) {
    const int top = c.Top();
    int r = 0;
    const bool ok = c.PCall(fn, args, 0, r);
    c.SetTop(top);
    return ok;
}
template <class A> void Log(Ctx<A>& c, const std::string& m) {
    const int top = c.Top();
    c.Call("luaSmartLog", {c.PushStr(m)}, 0);
    c.SetTop(top);
}
// luaSmartHoldFire(ship): local ok, stance = pcall(UnitGetFireStance, ship) return ok and stance == STANCE_HOLD_FIRE
template <class A> bool HoldFire(Ctx<A>& c, int ship) {
    const int top = c.Top();
    int st = 0;
    const bool ok = c.PCall("UnitGetFireStance", {ship}, 1, st);
    const bool r = ok && c.Eq(st, c.Global("STANCE_HOLD_FIRE"));
    c.SetTop(top);
    return r;
}
}  // namespace tick_detail

// ---------------------------------------------------------------- luaTubeDoorAim(sub, cfg, open)
template <class A> void TubeDoorAim(Ctx<A>& c, int sub, int cfg, bool open) {
    using M = typename A::Arith;
    Keep<A> keep(c);
    const double lim = M::Sub(c.Num(c.Field(cfg, "count")), 1);   // for k = 0, cfg.count - 1 (forprep/forloop: k + 1)
    for (double k = 0; k <= lim; k = M::Add(k, 1)) {
        const int top = c.Top();
        const int gun = c.Call("GetGun", {sub, c.PushNum(M::Add(c.Num(c.Field(cfg, "first")), k))}, 1);
        if (c.Truthy(gun) && !c.Truthy(c.Field(gun, "Dead"))) {
            int pitch = c.PushNum(0);
            if (open) {   // pitch = (cfg.pitch and cfg.pitch[k + 1]) or cfg.open or 90
                int v = c.Field(cfg, "pitch");
                if (c.Truthy(v)) v = c.IndexNum(v, M::Add(k, 1));
                if (!c.Truthy(v)) v = c.Field(cfg, "open");
                if (!c.Truthy(v)) v = c.PushNum(90);
                pitch = v;
            }
            const int rad = c.CallAt(c.Field(c.Global("math"), "rad"), {pitch}, 1);
            int err = 0;
            if (!c.PCall("GunForceFireWithAngle", {gun, c.PushNum(0), rad, c.PushBool(true)}, 1, err)) {
                const std::string m = "SUBERR tube door " + c.ToString(c.PushNum(M::Add(c.Num(c.Field(cfg, "first")), k))) + ": " + c.ToString(err);
                tick_detail::Log(c, m);
            }
        }
        c.SetTop(top);
    }
}

// ---------------------------------------------------------------- luaTubeDoorTick(now, own)
template <class A> void TubeDoorTickBody(Ctx<A>& c, int nowIdx, int own) {
    using M = typename A::Arith;
    auto now = [&] { return c.Num(nowIdx); };
    const int sel = SmartSelected(c);
    const int w = c.PushNil();   // local w = nil
    c.Pairs(own, [&](int, int sub) {
        // local cfg = not sub.Dead and sub.Class and SmartTubeDoor[sub.Class.ID]
        if (c.Truthy(c.Field(sub, "Dead"))) return true;
        if (!c.Truthy(c.Field(sub, "Class"))) return true;
        const int cfg = c.Index(c.Global("SmartTubeDoor"), c.Field(c.Field(sub, "Class"), "ID"));
        if (!c.Truthy(cfg)) return true;
        int torps = 0;
        const bool okT = c.PCall("GetShipTorpedoes", {sub}, 1, torps);
        double n = 0;
        if (okT && c.Truthy(torps)) {
            {   // sub.DoorSeen = sub.DoorSeen or {}
                int ds = c.Field(sub, "DoorSeen");
                if (!c.Truthy(ds)) ds = c.NewTable();
                c.SetField(sub, "DoorSeen", ds);
            }
            c.Pairs(torps, [&](int, int tp) {
                if (c.Truthy(c.Field(tp, "Dead"))) return true;
                n = M::Add(n, 1);
                int key = c.Field(tp, "ID");   // local key = tp.ID or tp
                if (!c.Truthy(key)) key = c.Push(tp);
                if (!c.Truthy(c.Index(c.Field(sub, "DoorSeen"), key))) {
                    tick_detail::SetKey(c, c.Field(sub, "DoorSeen"), key, nowIdx);
                    c.SetFieldNum(sub, "DoorUntil", M::Add(now(), c.Num(c.Field(cfg, "hold"))));
                    int tpp = 0;
                    const bool okP = c.PCall("GetPosition", {tp}, 1, tpp);
                    if (okP && c.Truthy(tpp)) {
                        for (const char* fx : {"BigBubbles", "MuzzleTorpedoTravelUnderwater"}) {
                            const int top = c.Top();
                            const int pos = c.NewTable(0, 3);   // { x = tpp.x, y = math.min(tpp.y, -1), z = tpp.z }
                            c.SetField(pos, "x", c.Field(tpp, "x"));
                            const double y = c.Num(c.Field(tpp, "y"));
                            c.SetFieldNum(pos, "y", (-1 < y) ? -1 : y);   // math_min: dmin = a; if (b < dmin) dmin = b
                            c.SetField(pos, "z", c.Field(tpp, "z"));
                            tick_detail::PCall0(c, "Effect", {c.PushStr(fx), pos});
                            c.SetTop(top);
                        }
                    }
                }
                return true;
            });
            c.Pairs(c.Field(sub, "DoorSeen"), [&](int k, int t0) {
                if (M::Sub(now(), c.Num(t0)) > 60 || now() < c.Num(t0)) c.SetIndex(c.Field(sub, "DoorSeen"), k, c.PushNil());
                return true;
            });
        }
        {
            const int dn = c.Field(sub, "DoorTorpN");
            if (n > (c.Truthy(dn) ? c.Num(dn) : 0)) c.SetFieldNum(sub, "DoorUntil", M::Add(now(), c.Num(c.Field(cfg, "hold"))));
        }
        c.SetFieldNum(sub, "DoorTorpN", n);
        bool want;
        {   // (sub.DoorUntil and now < sub.DoorUntil) and true or false
            const int du = c.Field(sub, "DoorUntil");
            want = c.Truthy(du) && now() < c.Num(du);
        }
        if (c.Eq(sub, sel)) {
            if (c.IsNil(w)) {
                const int top = c.Top();
                int r = 0;
                const bool ok = c.PCall("GetPlayerActWeapon", {}, 1, r);
                const std::string s = ok ? c.ToString(r) : std::string();   // (ok and tostring(r)) or ""
                c.SetTop(top);
                c.PushStr(s);
                A::replace(c.L, w);
            }
            if (c.Truthy(c.Global("SmartTubeDoorOnSelect")) && tick_detail::IsStr(c, w, "torpedorole")) want = true;
        }
        if (want) {
            bool go = !c.Truthy(c.Field(sub, "DoorOpen"));
            if (!go) {
                const int r1 = c.Field(sub, "DoorRefresh");
                go = now() >= (c.Truthy(r1) ? c.Num(r1) : 0);
            }
            if (!go) {
                const int r2 = c.Field(sub, "DoorRefresh");
                go = now() < M::Sub(c.Truthy(r2) ? c.Num(r2) : 0, 60);
            }
            if (go) {
                if (!c.Truthy(c.Field(sub, "DoorOpen"))) tick_detail::Log(c, "SUB tube doors open " + c.ToString(c.Field(sub, "Name")));
                c.SetFieldBool(sub, "DoorOpen", true);
                c.SetFieldNum(sub, "DoorRefresh", M::Add(now(), c.Num(c.Field(cfg, "refresh"))));
                TubeDoorAim(c, sub, cfg, true);
            }
        } else if (c.Truthy(c.Field(sub, "DoorOpen"))) {
            c.SetFieldBool(sub, "DoorOpen", false);
            TubeDoorAim(c, sub, cfg, false);
            tick_detail::Log(c, "SUB tube doors closed " + c.ToString(c.Field(sub, "Name")));
        }
        return true;
    });
}

template <class A> int TubeDoorTick(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { TubeDoorTickBody(c, 1, 2); });
}

// ---------------------------------------------------------------- luaSubMagazine(sub, spec, now) (result unused here)
template <class A> void SubMagazine(Ctx<A>& c, int sub, int spec, int nowIdx) {
    using M = typename A::Arith;
    Keep<A> keep(c);
    if (!c.Truthy(c.Field(sub, "SubMag"))) {
        c.SetField(sub, "SubMag", c.Field(spec, "magazine"));
        c.SetField(sub, "SubMagAt", nowIdx);
    }
    for (;;) {
        const int top = c.Top();
        if (!(c.Num(c.Field(sub, "SubMag")) < c.Num(c.Field(spec, "magazine")))) break;
        if (!(M::Sub(c.Num(nowIdx), c.Num(c.Field(sub, "SubMagAt"))) >= c.Num(c.Field(spec, "reload")))) break;
        c.SetFieldNum(sub, "SubMag", M::Add(c.Num(c.Field(sub, "SubMag")), 1));
        c.SetFieldNum(sub, "SubMagAt", M::Add(c.Num(c.Field(sub, "SubMagAt")), c.Num(c.Field(spec, "reload"))));
        c.SetTop(top);
    }
    if (c.Num(c.Field(sub, "SubMag")) >= c.Num(c.Field(spec, "magazine"))) c.SetField(sub, "SubMagAt", nowIdx);
}

// ---------------------------------------------------------------- luaSubHatchClose(sub, now)
template <class A> void SubHatchClose(Ctx<A>& c, int sub, int nowIdx) {
    Keep<A> keep(c);
    const int hcl = c.Field(sub, "HatchClose");
    if (!c.Truthy(hcl)) return;
    c.Pairs(hcl, [&](int slot, int t) {
        if (!(c.Num(nowIdx) >= c.Num(t))) return true;
        c.SetIndex(c.Field(sub, "HatchClose"), slot, c.PushNil());
        const int gun = c.Call("GetGun", {sub, slot}, 1);
        if (c.Truthy(gun) && !c.Truthy(c.Field(gun, "Dead"))) {
            int res = 0;
            if (!c.PCall("GunForceFireWithAngle", {gun, c.PushNum(0), c.PushNum(0), c.PushBool(true)}, 1, res))
                tick_detail::Log(c, "SUBERR hatch close " + c.ToString(slot) + ": " + c.ToString(res));
        }
        return false;   // return
    });
}

// ---------------------------------------------------------------- luaSubControl(now)
template <class A> void SubControlBody(Ctx<A>& c, int nowIdx) {
    using M = typename A::Arith;
    auto now = [&] { return c.Num(nowIdx); };
    if (!c.Truthy(c.Field(c.Global("SmartSubCfg"), "enabled"))) return;
    tick_detail::PCall0(c, "luaSubDeferredTick", {nowIdx});
    const int sel = SmartSelected(c);
    const int recon = c.Global("recon");
    const int own = c.Field(c.Field(c.Index(recon, SmartParty(c)), "own"), "submarine");
    if (!c.Truthy(own)) return;
    c.Pairs(own, [&](int, int sub) {
        // local spec = not sub.Dead and sub.Class and SmartSub[sub.Class.ID]
        if (c.Truthy(c.Field(sub, "Dead"))) return true;
        if (!c.Truthy(c.Field(sub, "Class"))) return true;
        const int spec = c.Index(c.Global("SmartSub"), c.Field(c.Field(sub, "Class"), "ID"));
        if (!c.Truthy(spec)) return true;
        SubMagazine(c, sub, spec, nowIdx);
        {   // pcall(luaSubHatchClose, sub, now)
            const int top = c.Top();
            try {
                SubHatchClose(c, sub, nowIdx);
            } catch (const LuaErr&) {
            }
            c.SetTop(top);
        }
        const int hc = c.Index(c.Global("SmartHatch"), c.Field(c.Field(sub, "Class"), "ID"));
        auto left = [&] {   // sub.SubLeft and sub.SubLeft > 0
            const int top = c.Top();
            const int v = c.Field(sub, "SubLeft");
            const bool r = c.Truthy(v) && c.Num(v) > 0;
            c.SetTop(top);
            return r;
        };
        auto fireDue = [&] {   // now >= sub.SubFireAt
            const int top = c.Top();
            const bool r = now() >= c.Num(c.Field(sub, "SubFireAt"));
            c.SetTop(top);
            return r;
        };
        if (left() && c.Truthy(hc) && !c.Truthy(c.Field(sub, "HatchReady")) && fireDue()) {
            int err = 0;
            if (!c.PCall("luaSubHatchOpen", {sub, hc, nowIdx}, 1, err)) tick_detail::Log(c, "SUBERR hatch " + c.ToString(err));
            {   // sub.HatchReady = sub.HatchReady or { ["x"] = nil }
                int hr = c.Field(sub, "HatchReady");
                if (!c.Truthy(hr)) hr = c.NewTable(0, 1);
                c.SetField(sub, "HatchReady", hr);
            }
            c.SetFieldNum(sub, "SubFireAt", M::Add(now(), c.Num(c.Field(hc, "delay"))));
        } else if (left()) {
            if (fireDue()) {
                {
                    const int hr = c.Field(sub, "HatchReady");
                    if (c.Truthy(hr) && !c.Truthy(c.Field(c.Field(sub, "HatchReady"), "x"))) c.SetFieldNil(sub, "HatchReady");
                }
                int err = 0;
                if (!c.PCall("luaSubSpawnMissile", {sub, spec}, 1, err)) tick_detail::Log(c, "SUBERR " + c.ToString(err));
                c.SetFieldNum(sub, "SubLeft", M::Sub(c.Num(c.Field(sub, "SubLeft")), 1));
                c.SetFieldNum(sub, "SubFireAt", M::Add(now(), c.Num(c.Field(c.Global("SmartSubCfg"), "spacing"))));
            }
        } else if (c.Truthy(c.Field(c.Global("SmartSubCfg"), "auto"))) {
            const int nx = c.Field(sub, "SubNext");
            if (!(now() >= (c.Truthy(nx) ? c.Num(nx) : 0))) return true;
            if (tick_detail::HoldFire(c, sub)) return true;
            if (c.Eq(sub, sel) &&
                M::Sub(now(), c.Num(c.Global("SmartLastManual"))) < c.Num(c.Field(c.Global("SmartAuto"), "manualHold")))
                return true;
            c.SetFieldNum(sub, "SubNext", M::Add(now(), 5));
            c.Call("luaSubSalvo", {sub, c.Field(spec, "auto"), c.PushBool(false)}, 0);
        }
        return true;
    });
}

template <class A> int SubControl(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { SubControlBody(c, 1); });
}

// ---------------------------------------------------------------- luaStandardEarly(list, now) (pushed result)
// sam = the local SamProfiles, get = function() return standardAutoPending end
template <class A> int StandardEarly(Ctx<A>& c, int list, int nowIdx, int sam, int get) {
    using M = typename A::Arith;
    auto now = [&] { return c.Num(nowIdx); };
    if (c.Type(c.Global("thisTable")) != Ctx<A>::kTable) return c.Push(list);
    int early = c.Global("SmartSamEarly");   // local early = SmartSamEarly or {}
    if (!c.Truthy(early)) early = c.NewTable();
    const int seen = c.NewTable(), out = c.NewTable();
    c.Pairs(list, [&](int, int u) {
        tick_detail::SetKey(c, seen, u, c.PushBool(true));
        c.Insert(out, u);
        return true;
    });
    bool scan = c.Truthy(c.CallAt(get, {}, 1));
    if (!scan) {
        const int a1 = c.Global("SmartSamEarlyAt");
        scan = now() >= (c.Truthy(a1) ? c.Num(a1) : 0);
    }
    if (!scan) {
        const int a2 = c.Global("SmartSamEarlyAt");
        scan = now() < M::Sub(c.Truthy(a2) ? c.Num(a2) : 0, 1);
    }
    if (scan) {
        c.SetGlobal("SmartSamEarlyAt", c.PushNum(M::Add(now(), 0.25)));
        const int party = SmartParty(c);
        const int fresh = c.NewTable();
        c.Pairs(c.Global("thisTable"), [&](int, int u) {
            if (c.Type(u) != Ctx<A>::kTable) return true;
            if (c.Truthy(c.Index(seen, u))) return true;
            if (!tick_detail::IsStr(c, c.Field(u, "Type"), "PLANESQUADRON")) return true;
            if (!c.Truthy(c.Field(u, "Class"))) return true;
            if (!c.Truthy(c.Index(sam, c.Field(c.Field(u, "Class"), "ID")))) return true;
            if (!c.Eq(c.Field(u, "Party"), party)) return true;
            if (c.Truthy(c.Field(u, "Dead"))) return true;
            if (c.Truthy(c.Field(u, "SmKilled"))) return true;
            int v = c.Index(early, u);   // early[u] or now
            if (!c.Truthy(v)) v = nowIdx;
            tick_detail::SetKey(c, fresh, u, v);
            return true;
        });
        early = fresh;
    }
    c.SetGlobal("SmartSamEarly", early);
    c.Pairs(early, [&](int u, int t0) {
        bool drop = c.Truthy(c.Field(u, "Dead")) || c.Truthy(c.Field(u, "SmKilled"));
        if (!drop) drop = M::Sub(now(), c.Num(t0)) > 10 || now() < c.Num(t0);
        if (drop) {
            c.SetIndex(early, u, c.PushNil());
        } else if (!c.Truthy(c.Index(seen, u))) {
            tick_detail::SetKey(c, seen, u, c.PushBool(true));
            c.Insert(out, u);
        }
        return true;
    });
    return out;
}

// ---------------------------------------------------------------- luaStandardControl()
template <class A> void StandardControlBody(Ctx<A>& c, int sam, int autoFire, int get, int set) {
    using M = typename A::Arith;
    const int nowIdx = c.Call("GameTime", {}, 1);
    auto now = [&] { return c.Num(nowIdx); };
    {
        const int top = c.Top();
        const int p = c.CallAt(get, {}, 1);
        if (c.Truthy(p)) {
            bool stale = c.Truthy(c.Field(c.Field(p, "ship"), "Dead"));
            if (!stale) stale = now() > c.Num(c.Field(p, "expires"));
            if (stale) {
                const int ship = c.Field(p, "ship");
                if (!c.Truthy(c.Field(ship, "Dead"))) {
                    const int mag = c.Field(ship, "SmAutoMagazine");
                    const double a = c.Num(c.Field(c.Field(ship, "SmAutoMagazine"), "ready"));
                    const double b = M::Add(now(), 6);
                    c.SetFieldNum(mag, "ready", (b > a) ? b : a);   // math_max: dmax = a; if (b > dmax) dmax = b
                    tick_detail::Log(c, "SM auto unconfirmed " + c.ToString(c.Field(ship, "Name")));
                }
                c.CallAt(set, {c.PushNil()}, 0);
            }
        }
        c.SetTop(top);
    }
    const int busy = c.NewTable();
    {
        const int top = c.Top();
        const int p = c.CallAt(get, {}, 1);
        if (c.Truthy(p)) tick_detail::SetKey(c, busy, c.Field(c.CallAt(get, {}, 1), "group"), c.PushBool(true));
        c.SetTop(top);
    }
    const int recon = c.Global("recon");
    int kam = c.Field(c.Field(c.Index(recon, SmartParty(c)), "own"), "kamikaze");
    if (!c.Truthy(kam)) kam = c.NewTable();
    const int list = StandardEarly(c, kam, nowIdx, sam, get);
    c.Pairs(list, [&](int, int unit) {
        if (c.Truthy(c.Field(unit, "Dead"))) return true;
        if (!c.Truthy(c.Field(unit, "Class"))) return true;
        if (!c.Truthy(c.Index(sam, c.Field(c.Field(unit, "Class"), "ID")))) return true;
        if (c.Truthy(c.Field(unit, "SmSpentSince"))) return true;
        if (!c.Truthy(c.Field(unit, "SmTargetGroup"))) return true;
        if (c.Truthy(c.Field(c.Field(unit, "SmTargetGroup"), "Dead"))) return true;
        if (!c.Truthy(c.Field(unit, "SmTargetPlane"))) return true;
        if (c.Truthy(c.Field(c.Field(unit, "SmTargetPlane"), "Dead"))) return true;
        tick_detail::SetKey(c, busy, c.Field(unit, "SmTargetGroup"), c.PushBool(true));
        return true;
    });
    c.Pairs(list, [&](int, int unit) {
        if (c.Truthy(c.Field(unit, "Dead"))) return true;
        if (c.Truthy(c.Field(unit, "SmKilled"))) return true;
        if (!c.Truthy(c.Field(unit, "Class"))) return true;
        if (!c.Truthy(c.Index(sam, c.Field(c.Field(unit, "Class"), "ID")))) return true;
        c.Call("luaFcSeen", {unit}, 0);
        const int ok = c.PushBool(true);   // local ok, err = true, nil
        const int err = c.PushNil();
        const int sm = c.Field(c.Global("SmartSamStep"), "native");
        if (c.Truthy(c.Field(unit, "SmVlsUntil")) && !c.Truthy(c.Field(unit, "SmVlsLogged")) && !c.Truthy(c.Field(unit, "Dead"))) {
            c.SetFieldBool(unit, "SmVlsLogged", true);
            tick_detail::PCall0(c, "luaVlsPlaneLog", {unit});
        }
        bool native = c.Truthy(sm) && c.Truthy(c.Field(unit, "SmBorn"));
        if (native) {
            const int u = c.Global("Ultra");
            native = c.Truthy(u) && c.Truthy(c.Field(u, "SamStep"));
        }
        auto step = [&] {   // ok, err = pcall(luaStandardStep, unit, busy)
            const int top = c.Top();
            int r = 0;
            const bool k = c.PCall("luaStandardStep", {unit, busy}, 1, r);
            c.PushBool(k);
            A::replace(c.L, ok);
            c.Push(r);
            A::replace(c.L, err);
            c.SetTop(top);
        };
        if (native) {
            if (c.Type(sm) == Ctx<A>::kBool && c.Truthy(sm)) {   // sm == true
                const int top = c.Top();
                c.CallAt(c.Field(c.Global("Ultra"), "SamStep"), {unit}, 1);
                A::replace(c.L, ok);
                c.SetTop(top);
                if (!c.Truthy(ok)) {
                    c.PushStr("c++ SAM step stopped (bsp_ultra.log)");
                    A::replace(c.L, err);
                }
            } else {
                const int top = c.Top();
                c.CallAt(c.Field(c.Global("Ultra"), "SamStepDry"), {unit}, 0);
                c.Call("luaMslRecord", {c.PushBool(true)}, 0);
                step();
                c.Call("luaMslRecord", {c.PushBool(false)}, 0);
                c.CallAt(c.Field(c.Global("Ultra"), "MslStepCheck"), {unit, ok}, 0);
                c.SetTop(top);
            }
        } else {
            step();
        }
        if (!c.Truthy(ok)) tick_detail::Log(c, "SMERR " + c.ToString(err));
        return true;
    });
    c.CallAt(autoFire, {nowIdx, busy}, 0);
}

template <class A> int StandardControl(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { StandardControlBody(c, 1, 2, 3, 4); });
}

// ---------------------------------------------------------------- luaMslObserveTick()
template <class A> void MslObserveTickBody(Ctx<A>& c) {
    {
        const int so = c.Global("SmartObserve");
        if (!c.Truthy(so) || !c.Truthy(c.Field(so, "enabled"))) return;
    }
    const int u = SmartSelected(c);
    const int want = c.Call("luaMslIsMissile", {u}, 1);
    {
        const int top = c.Top();
        int b = c.Global("SmartObserveBlocked");   // SmartObserveBlocked or false
        if (!c.Truthy(b)) b = c.PushBool(false);
        const bool same = c.Eq(want, b);
        c.SetTop(top);
        if (same) return;
    }
    c.SetGlobal("SmartObserveBlocked", want);
    const bool w = c.Truthy(want);
    c.Pairs(c.Global("SmartObserveInputs"), [&](int, int ic) {
        tick_detail::PCall0(c, "ForceEnableInput", {ic, c.PushBool(!w)});
        return true;
    });
    c.Pairs(c.Global("SmartObserveFire"), [&](int, int ic) {
        bool go = w;
        if (!go) {   // not (Mission and Mission.SmartAam and Mission.SmartAam.active)
            const int m = c.Global("Mission");
            bool act = c.Truthy(m);
            if (act) act = c.Truthy(c.Field(m, "SmartAam"));
            if (act) act = c.Truthy(c.Field(c.Field(m, "SmartAam"), "active"));
            go = !act;
        }
        if (go) tick_detail::PCall0(c, "ForceEnableInput", {ic, c.PushBool(!w)});
        return true;
    });
    std::string m = "OBSERVE ";
    if (w) {   // operands of ".." left to right (C++ leaves the order of the two calls in one "+" chain open)
        const std::string name = c.ToString(c.Field(u, "Name"));
        const std::string id = c.ToString(c.Field(c.Field(u, "Class"), "ID"));
        m += "on " + name + " class " + id;
    } else {
        m += "off";
    }
    tick_detail::Log(c, m);
}

template <class A> int MslObserveTick(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { MslObserveTickBody(c); });
}

// ---------------------------------------------------------------- luaJetAiTick(now) -- JETAI2, NEVER TESTED IN GAME
template <class A> void JetAiTickBody(Ctx<A>& c, int nowIdx, int landStep, int fightStep) {
    using M = typename A::Arith;
    const int jet = c.Global("JetAi");
    if (!c.Truthy(c.Field(jet, "enabled"))) return;
    c.Pairs(c.Field(c.Global("JetAi"), "land"), [&](int id, int L) {
        const int top = c.Top();
        const int f = c.Push(landStep);
        c.Push(id);
        c.Push(L);
        c.Push(nowIdx);
        if (A::pcall(c.L, 3, 1) != 0) {   // pcall(luaJetAiLandStep, id, L, now)
            const int err = f;
            c.SetIndex(c.Field(c.Global("JetAi"), "land"), id, c.PushNil());
            tick_detail::Log(c, "JETAI land " + c.ToString(err));
        }
        c.SetTop(top);
        return true;
    });
    if (c.Num(nowIdx) < c.Num(c.Field(c.Global("JetAi"), "nextScan"))) return;
    c.SetFieldNum(c.Global("JetAi"), "nextScan", M::Add(c.Num(nowIdx), 0.5));
    if (c.Type(c.Global("thisTable")) != Ctx<A>::kTable) return;
    c.Pairs(c.Global("thisTable"), [&](int, int sq) {
        // luaJetAiIsJet(sq): type(sq) == "table" and not sq.Dead and sq.Type == "PLANESQUADRON" and sq.Class and JetAi.classes[sq.Class.ID]
        if (c.Type(sq) != Ctx<A>::kTable) return true;
        if (c.Truthy(c.Field(sq, "Dead"))) return true;
        if (!tick_detail::IsStr(c, c.Field(sq, "Type"), "PLANESQUADRON")) return true;
        if (!c.Truthy(c.Field(sq, "Class"))) return true;
        if (!c.Truthy(c.Index(c.Field(c.Global("JetAi"), "classes"), c.Field(c.Field(sq, "Class"), "ID")))) return true;
        // not JetAi.land[tostring(sq.ID)]
        if (c.Truthy(c.Index(c.Field(c.Global("JetAi"), "land"), c.PushStr(c.ToString(c.Field(sq, "ID")))))) return true;
        {   // luaJetAiPlayer(sq): sel and (sel == sq or tostring(sel.ID) == tostring(sq.ID))
            const int top = c.Top();
            const int sel = SmartSelected(c);
            bool player = c.Truthy(sel);
            if (player) player = c.Eq(sel, sq) || c.ToString(c.Field(sel, "ID")) == c.ToString(c.Field(sq, "ID"));
            c.SetTop(top);
            if (player) return true;
        }
        const int top = c.Top();
        const int f = c.Push(fightStep);
        c.Push(sq);
        c.Push(nowIdx);
        if (A::pcall(c.L, 2, 1) != 0) tick_detail::Log(c, "JETAI fight " + c.ToString(f));   // pcall(luaJetAiFightStep, sq, now)
        c.SetTop(top);
        return true;
    });
}

template <class A> int JetAiTick(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { JetAiTickBody(c, 1, 2, 3); });
}

}  // namespace luasys
