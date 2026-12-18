// B4 lua-cpp S1 (08/12): luaSmartAutoControl(now) of scripts\global\smartweapons.lua (~line 1175, called by luaSmartTick
// every 0.25 s under pcall) in C++, 1:1: automatic missile salvos of the player's missile ships. Since 17/12, with our missile code
// (Ultra.SalvoRoom) the salvo size comes from the salvo plan and the targets from each launch tick: not 1:1 there; without it 1:1.
// Ported (as C++ copies; the Lua functions stay for their other callers): luaSmartAutoControl, luaSmartAutoShip,
// luaSmartAutoShot, luaSmartShipList, luaSmartSelected, luaSmartParty, luaSmartDist, luaSmartHoldFire.
// Called back through their Lua globals (same order, same arguments): luaSmartPickTargets (or Ultra.SalvoRoom), luaFcManualOk,
// luaTomahawkTargetAllowed, luaSmartLog, GetSelectedUnit, UnitGetFireStance, GetPosition, GetRotation, GetGun,
// GunForceFireWithAngle, tostring, math.rad / math.tan / math.deg, string.format (Lua's own: exact in every build).
// Assumes nobody replaces the ported Lua globals (luaSmartAutoShip, luaSmartParty...) at run time.
// Lua shim: luaSmartAutoControl = function(now) local e = Ultra.SmartAutoControl(now) if e then error(e, 0) end end
#pragma once
#include <cmath>
#include <string>
#include <vector>
#include "lua_sys_ctx.h"

namespace luasys {

namespace auto_detail {
inline bool IsFalse(int type, bool truthy) { return type == 1 && !truthy; }   // value == false (boolean false only)
}  // namespace auto_detail

// luaSmartSelected(): selected unit when alive, else nil (pushed; returns its index)
template <class A> int SmartSelected(Ctx<A>& c) {
    const int base = c.Top();
    int r = 0;
    const bool ok = c.PCall("GetSelectedUnit", {}, 1, r);   // r = base + 1
    if (ok && c.Truthy(r) && !c.Truthy(c.Field(r, "Dead"))) {
        c.SetTop(r);
        return r;
    }
    c.SetTop(base);
    return c.PushNil();
}

// luaSmartParty() (pushed)
template <class A> int SmartParty(Ctx<A>& c) {
    const int base = c.Top();
    const int mission = c.Global("Mission");
    if (c.Truthy(mission)) {
        const int party = c.Field(mission, "Party");
        if (c.Eq(party, c.Global("PARTY_JAPANESE")) || c.Eq(party, c.Global("PARTY_ALLIED"))) {
            A::pushvalue(c.L, party);
            A::replace(c.L, base + 1);
            c.SetTop(base + 1);
            return base + 1;
        }
    }
    c.SetTop(base);
    const int u = SmartSelected(c);
    const bool jap = c.Truthy(u) && c.Eq(c.Field(u, "Party"), c.Global("PARTY_JAPANESE"));
    c.SetTop(base);
    return c.Global(jap ? "PARTY_JAPANESE" : "PARTY_ALLIED");
}

// luaSmartShipList(false): living missile ships of the player's side (new table, pushed)
template <class A> int SmartShipList(Ctx<A>& c) {
    const int out = c.NewTable();
    const int party = SmartParty(c);
    const int own = c.Field(c.Index(c.Global("recon"), party), "own");
    const int ships = c.Global("SmartShips");
    for (const char* cat : {"destroyer", "cruiser", "battleship"}) {
        const int top = c.Top();
        const int list = c.Field(own, cat);
        if (c.Truthy(list)) {
            c.Pairs(list, [&](int, int unit) {
                if (c.Truthy(c.Field(unit, "Dead"))) return true;
                const int cls = c.Field(unit, "Class");
                if (!c.Truthy(cls)) return true;
                if (!c.Truthy(c.Index(ships, c.Field(cls, "ID")))) return true;
                c.Insert(out, unit);
                return true;
            });
        }
        c.SetTop(top);
    }
    c.SetTop(out);
    return out;
}

// Ultra.SalvoRoom (own/weapons/missiles/missile_flight.cpp), or 0 when this build has no such function
template <class A> int SalvoRoomFn(Ctx<A>& c) {
    const int ultra = c.Global("Ultra");
    if (c.Type(ultra) != Ctx<A>::kTable) return 0;
    const int f = c.Field(ultra, "SalvoRoom");
    return c.Type(f) == Ctx<A>::kFunction ? f : 0;
}

// luaSmartAutoShot(ship, now): true when one missile of the salvo left
template <class A> bool SmartAutoShot(Ctx<A>& c, int ship) {
    using M = typename A::Arith;
    Keep<A> keep(c);
    const int cfg = c.Global("SmartAuto");
    const int clsId = c.Field(c.Field(ship, "Class"), "ID");
    const int slots = c.Index(c.Field(cfg, "slots"), clsId);
    const int si = c.Field(ship, "SmartSlot");
    double i = c.Truthy(si) ? c.Num(si) : 1;
    const int mathT = c.Global("math");
    while (i <= c.Getn(slots)) {
        const int top = c.Top();
        const int slot = c.IndexNum(slots, i);
        const int gunSlot = c.IndexNum(slot, 1);
        const int gun = c.Call("GetGun", {ship, gunSlot}, 1);
        if (c.Truthy(gun) && !c.Truthy(c.Field(gun, "Dead"))) {
            if (!c.Truthy(c.Call("luaFcManualOk", {ship, c.IndexNum(slot, 2), c.PushBool(true)}, 1))) return false;
            int bow = c.Field(cfg, "bowYaw");
            if (c.Truthy(bow)) bow = c.Index(bow, clsId);
            int tube = c.Field(cfg, "tubes");
            if (c.Truthy(tube)) tube = c.Index(tube, clsId);
            double yaw = 0, pitch = 0;
            bool hasSide = false;
            double side = 0;
            const double pi = c.Num(c.Field(mathT, "pi"));
            auto mod = [](double a, double b) { return M::Sub(a, M::Mul(std::floor(M::Div(a, b)), b)); };   // luai_nummod
            if (c.Truthy(tube) && c.Truthy(c.Index(tube, gunSlot))) {
                const int ts = c.Field(ship, "SmartTubeSide");
                side = -(c.Truthy(ts) ? c.Num(ts) : -1);
                hasSide = true;
                double train = M::Div(M::Mul(side, pi), 2);
                const int mode = c.Field(cfg, "tubeMode");
                if (c.Type(mode) == Ctx<A>::kString && c.ConcatPiece(mode) == "fwd") train = 0;
                const int rot = c.Call("GetRotation", {ship}, 1);
                const double r = c.Num(c.CallAt(c.Field(mathT, "rad"), {c.Field(rot, "y")}, 1));
                yaw = M::Sub(mod(M::Add(M::Sub(M::Add(r, train), M::Div(pi, 2)), pi), M::Mul(2, pi)), pi);
                const int rr = c.CallAt(c.Field(mathT, "rad"), {c.Index(tube, gunSlot)}, 1);
                pitch = c.Num(c.CallAt(c.Field(mathT, "tan"), {rr}, 1));
            } else if (c.Truthy(bow) && c.Truthy(c.Index(bow, gunSlot))) {
                const int rot = c.Call("GetRotation", {ship}, 1);
                const double r = c.Num(c.CallAt(c.Field(mathT, "rad"), {c.Field(rot, "y")}, 1));
                yaw = M::Sub(mod(M::Add(M::Sub(r, M::Div(pi, 2)), pi), M::Mul(2, pi)), pi);
            }
            int res = 0;
            const bool ok = c.PCall("GunForceFireWithAngle", {gun, c.PushNum(yaw), c.PushNum(pitch)}, 1, res);
            const bool fired = ok && !auto_detail::IsFalse(c.Type(res), c.Truthy(res));
            if (hasSide && fired) {
                c.SetFieldNum(ship, "SmartTubeSide", side);
                std::string m = "AUTO tube " + c.ToString(c.Field(ship, "Name")) + " slot " + c.ToString(gunSlot) +
                                (side > 0 ? " starboard" : " port");
                const int deg = c.CallAt(c.Field(mathT, "deg"), {c.PushNum(yaw)}, 1);
                const int f = c.CallAt(c.Field(c.Global("string"), "format"), {c.PushStr(" yaw %.1f pitch %.1f"), deg, c.Index(tube, gunSlot)}, 1);
                m += c.ConcatPiece(f);
                c.Call("luaSmartLog", {c.PushStr(m)}, 0);
            }
            if (fired) {
                c.SetFieldNum(ship, "SmartSlot", i);
                return true;
            }
            const std::string m = "AUTOERR " + c.ToString(c.Field(ship, "Name")) + " slot " + c.ToString(gunSlot) + ": " + c.ToString(res);
            c.Call("luaSmartLog", {c.PushStr(m)}, 0);
        }
        i = M::Add(i, 1);
        c.SetFieldNum(ship, "SmartSlot", i);
        c.SetTop(top);
    }
    return false;
}

// luaSmartAutoShip(ship, now, selected)
template <class A> void SmartAutoShip(Ctx<A>& c, int ship, int nowIdx, bool selected) {
    using M = typename A::Arith;
    Keep<A> keep(c);
    const double now = c.Num(nowIdx);
    const int cfg = c.Global("SmartAuto");
    const int slots = c.Index(c.Field(cfg, "slots"), c.Field(c.Field(ship, "Class"), "ID"));
    if (!c.Truthy(slots)) return;
    const int left = c.Field(ship, "SmartLeft");
    if (c.Truthy(left) && c.Num(left) > 0) {
        if (now < c.Num(c.Field(ship, "SmartFireAt"))) return;
        if (SmartAutoShot(c, ship)) {
            c.SetFieldNum(ship, "SmartLeft", M::Sub(c.Num(c.Field(ship, "SmartLeft")), 1));
            c.SetFieldNum(ship, "SmartFireAt", M::Add(now, c.Num(c.Field(cfg, "spacing"))));
        } else {
            c.Call("luaSmartLog", {c.PushStr("AUTO " + c.ToString(c.Field(ship, "Name")) + " no launcher ready, salvo stopped")}, 0);
            c.SetFieldNum(ship, "SmartLeft", 0);
            c.SetFieldNum(ship, "SmartNext", M::Add(now, 15));
        }
        return;
    }
    const int nx = c.Field(ship, "SmartNext");
    if (now < (c.Truthy(nx) ? c.Num(nx) : 0)) return;
    {   // luaSmartHoldFire(ship)
        int st = 0;
        const bool ok = c.PCall("UnitGetFireStance", {ship}, 1, st);
        if (ok && c.Eq(st, c.Global("STANCE_HOLD_FIRE"))) return;
    }
    if (selected && M::Sub(now, c.Num(c.Global("SmartLastManual"))) < c.Num(c.Field(cfg, "manualHold"))) return;
    const int ns = c.Getn(slots);
    const int first = c.IndexNum(slots, 1);
    const int cls1 = c.IndexNum(first, 2), cnt = c.Field(cfg, "count");
    if (const int room = SalvoRoomFn(c)) {
        // the salvo plan (shared/salvo_plan.h, owner 17/12): Ultra.SalvoRoom says how many (what the ship may still guide and what its
        // targets in reach still need); each launch tick picks the target (missile_host.h planTargets), so no target is planned twice
        auto size = [&](int cls) { const double k = c.Num(c.CallAt(room, {ship, cls}, 1)), n = c.Num(cnt); return static_cast<int>(k < n ? k : n); };
        int nt = size(cls1);
        if (nt == 0 && ns > 1) {
            const int last = c.IndexNum(slots, ns);
            const int lastCls = c.IndexNum(last, 2);
            if (!c.Eq(lastCls, c.IndexNum(first, 2))) nt = size(lastCls);
        }
        c.SetFieldNum(ship, "SmartNext", M::Add(now, 3));
        if (nt == 0) return;
        c.SetFieldNil(ship, "SmartQueue");
        c.SetFieldNum(ship, "SmartLeft", nt);
        c.SetField(ship, "SmartFireAt", nowIdx);
        c.SetFieldNum(ship, "SmartSlot", 1);
        c.SetFieldNum(ship, "SmartNext", M::Add(now, c.Num(c.Field(cfg, "cooldown"))));
        c.Call("luaSmartLog", {c.PushStr("AUTO " + c.ToString(c.Field(ship, "Name")) + " salvo " + Ctx<A>::NumStr(nt) + " (targets chosen at launch)")}, 0);
        return;
    }
    // a build without our missile code: the Lua's own choice, 1:1 (luaSmartPickTargets, the queue the Lua launch tick reads)
    int targets = c.Call("luaSmartPickTargets", {ship, cls1, cnt, c.Call("GetPosition", {ship}, 1)}, 1);
    if (c.Getn(targets) == 0 && ns > 1) {
        const int last = c.IndexNum(slots, ns);
        const int lastCls = c.IndexNum(last, 2);
        if (!c.Eq(lastCls, c.IndexNum(first, 2))) {
            const int cnt2 = c.Field(cfg, "count");
            targets = c.Call("luaSmartPickTargets", {ship, lastCls, cnt2, c.Call("GetPosition", {ship}, 1)}, 1);
        }
    }
    c.SetFieldNum(ship, "SmartNext", M::Add(now, 3));
    const int nt = c.Getn(targets);
    if (nt == 0) return;
    c.SetField(ship, "SmartQueue", targets);
    c.SetFieldNum(ship, "SmartQueueUntil", M::Add(M::Add(now, M::Mul(nt, c.Num(c.Field(cfg, "spacing")))), 20));
    c.SetFieldNum(ship, "SmartLeft", nt);
    c.SetField(ship, "SmartFireAt", nowIdx);
    c.SetFieldNum(ship, "SmartSlot", 1);
    c.SetFieldNum(ship, "SmartNext", M::Add(now, c.Num(c.Field(cfg, "cooldown"))));
    std::string names;
    bool firstName = true;
    c.Pairs(targets, [&](int, int t) {
        if (!firstName) names += ", ";
        names += c.ToString(c.Field(t, "Name"));
        firstName = false;
        return true;
    });
    c.Call("luaSmartLog", {c.PushStr("AUTO " + c.ToString(c.Field(ship, "Name")) + " salvo " + Ctx<A>::NumStr(nt) + " -> " + names)}, 0);
}

template <class A> void SmartAutoControlBody(Ctx<A>& c, int nowIdx) {
    if (!c.Truthy(c.Field(c.Global("SmartAuto"), "enabled"))) return;
    const int sel = SmartSelected(c);
    const int list = SmartShipList(c);
    c.Pairs(list, [&](int, int ship) {
        const bool isSel = c.Eq(ship, sel);
        const int top = c.Top();
        try {
            SmartAutoShip(c, ship, nowIdx, isSel);   // pcall(luaSmartAutoShip, ship, now, ship == sel)
        } catch (const LuaErr& e) {
            c.SetTop(top);
            c.Call("luaSmartLog", {c.PushStr("AUTOERR " + e.msg)}, 0);
        }
        c.SetTop(top);
        return true;
    });
}

template <class A> int SmartAutoControl(typename A::S* L) {
    return Entry<A>(L, [](Ctx<A>& c) { SmartAutoControlBody(c, 1); });
}

}  // namespace luasys
