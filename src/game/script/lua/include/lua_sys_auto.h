// B4 lua-cpp S1 (08/12): luaSmartAutoControl(now) of scripts\global\smartweapons.lua (~line 1175, called by luaSmartTick
// every 0.25 s under pcall) in C++, 1:1: automatic missile salvos of the player's missile ships.
// Ported (as C++ copies; the Lua functions stay for their other callers): luaSmartAutoControl, luaSmartAutoShip,
// luaSmartAutoShot, luaSmartPickTargets, luaSmartShipList, luaSmartSelected, luaSmartParty, luaSmartDist, luaSmartHoldFire.
// Called back through their Lua globals (same order, same arguments): luaSmartLocked, luaSmartInFlight, luaFcManualOk,
// luaTomahawkTargetAllowed, luaSmartLog, GetSelectedUnit, UnitGetFireStance, GetPosition, GetRotation, GetGun,
// GunForceFireWithAngle, tostring, math.rad / math.tan / math.deg, string.format (Lua's own: exact in every build).
// table.sort(cands, a.score > b.score): Lua 5.1's auxsort (ltablib.c) replayed on the scores; the result order depends
// only on the comparisons, so it is the same permutation (ties included).
// Assumes nobody replaces the ported Lua globals (luaSmartAutoShip, luaSmartParty...) at run time.
// Lua shim: luaSmartAutoControl = function(now) local e = Ultra.SmartAutoControl(now) if e then error(e, 0) end end
#pragma once
#include <cmath>
#include <string>
#include <vector>
#include "lua_sys_ctx.h"

namespace luasys {

namespace auto_detail {
// ltablib.c auxsort (Lua 5.1.5) on an array a[1..n]; lt(x, y) = sort_comp = "x before y"
template <class T, class Lt> void AuxSort(std::vector<T>& a, int l, int u, Lt lt) {
    const int n = static_cast<int>(a.size()) - 1;   // Lua would read nil past the ends and fail in the comparator
    while (l < u) {
        int i, j;
        if (lt(a[u], a[l])) std::swap(a[l], a[u]);
        if (u - l == 1) break;
        i = (l + u) / 2;
        if (lt(a[i], a[l])) std::swap(a[i], a[l]);
        else if (lt(a[u], a[i])) std::swap(a[i], a[u]);
        if (u - l == 2) break;
        const T p = a[i];
        std::swap(a[i], a[u - 1]);
        i = l;
        j = u - 1;
        for (;;) {
            while (++i <= n && lt(a[i], p)) {
                if (i > u) throw LuaErr{"invalid order function for sorting"};
            }
            while (--j >= 1 && lt(p, a[j])) {
                if (j < l) throw LuaErr{"invalid order function for sorting"};
            }
            if (j < i) break;
            std::swap(a[i], a[j]);
        }
        std::swap(a[u - 1], a[i]);
        if (i - l < u - i) {
            j = l;
            i = i - 1;
            l = i + 2;
        } else {
            j = i + 1;
            i = u;
            u = j - 2;
        }
        AuxSort(a, j, i, lt);
    }
}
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

// luaSmartPickTargets(ship, cls, n, p): new table of targets (pushed)
template <class A> int SmartPickTargets(Ctx<A>& c, int ship, int cls, int n, int p) {
    using M = typename A::Arith;
    const int out = c.NewTable();
    const int spec = c.Index(c.Global("SmartMissile"), cls);
    const int side = SmartParty(c);
    const int locked = c.Call("luaSmartLocked", {ship}, 1);
    int cats = c.Global("MissileShipTypes");
    if (c.Truthy(c.Field(spec, "land"))) {
        const int src = cats;
        const int nt = c.Getn(src);                 // { unpack(MissileShipTypes) }
        const int copy = c.NewTable(nt, 0);
        for (int k = 1; k <= nt; ++k) {
            c.RawGeti(src, k);
            A::rawseti(c.L, copy, k);
        }
        c.Insert(copy, c.PushStr("landfort"));      // table.insert(cats, "landfort")
        cats = copy;
    }
    struct Cand { double score, left; int slot; };   // slot = index in the anchor table (keeps e alive)
    std::vector<Cand> cands(1);                      // 1-based like the Lua table
    const int anchor = c.NewTable();
    const bool tomahawk = c.Type(cls) == Ctx<A>::kNumber && A::tonumber(c.L, cls) == 972;
    c.Pairs(cats, [&](int, int cat) {
        const int list = c.Index(c.Field(c.Index(c.Global("recon"), side), "enemy"), cat);   // recon[side].enemy[cat]
        if (!c.Truthy(list)) return true;
        c.Pairs(list, [&](int, int e) {
            if (c.Truthy(c.Field(e, "Dead"))) return true;
            if (tomahawk && !c.Truthy(c.Call("luaTomahawkTargetAllowed", {e}, 1))) return true;
            const int a = c.Call("GetPosition", {e}, 1);                 // luaSmartDist(GetPosition(e), p)
            const double dx = M::Sub(c.Num(c.Field(a, "x")), c.Num(c.Field(p, "x")));
            const double dz = M::Sub(c.Num(c.Field(a, "z")), c.Num(c.Field(p, "z")));
            const double d = M::Sqrt(M::Add(M::Mul(dx, dx), M::Mul(dz, dz)));
            if (!(d <= c.Num(c.Field(spec, "range")) && d >= c.Num(c.Field(c.Global("SmartAuto"), "minRange")))) return true;
            const int w = c.Index(c.Global("SmartAutoWeight"), cat);
            double score = M::Sub(c.Truthy(w) ? c.Num(w) : 1, M::Div(d, c.Num(c.Field(spec, "range"))));
            if (c.Eq(e, locked)) score = M::Add(score, 10);
            const int cap = c.Index(c.Global("SmartAutoCap"), cat);
            const double capv = c.Truthy(cap) ? c.Num(cap) : 1;
            const double left = M::Sub(capv, c.Num(c.Call("luaSmartInFlight", {e}, 1)));
            const int slot = static_cast<int>(cands.size());
            c.Push(e);
            A::rawseti(c.L, anchor, slot);
            cands.push_back({score, left, slot});
            return true;
        });
        return true;
    });
    const int nc = static_cast<int>(cands.size()) - 1;
    if (nc > 1) auto_detail::AuxSort(cands, 1, nc, [](const Cand& x, const Cand& y) { return x.score > y.score; });
    const double want = c.Num(n);
    bool again = true;
    while (c.Getn(out) < want && again) {
        again = false;
        for (int k = 1; k <= nc; ++k) {
            if (c.Getn(out) < want && cands[k].left > 0) {
                c.Insert(out, c.RawGeti(anchor, cands[k].slot));
                c.SetTop(c.Top() - 1);
                cands[k].left = M::Sub(cands[k].left, 1);
                again = true;
            }
        }
    }
    c.SetTop(out);
    return out;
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
    int targets = SmartPickTargets(c, ship, cls1, cnt, c.Call("GetPosition", {ship}, 1));
    if (c.Getn(targets) == 0 && ns > 1) {
        const int last = c.IndexNum(slots, ns);
        const int lastCls = c.IndexNum(last, 2);
        if (!c.Eq(lastCls, c.IndexNum(first, 2))) {
            const int cnt2 = c.Field(cfg, "count");
            targets = SmartPickTargets(c, ship, lastCls, cnt2, c.Call("GetPosition", {ship}, 1));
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
