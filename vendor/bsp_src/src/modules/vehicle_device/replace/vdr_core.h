// vdr_core.h - B10 REPLACE planner (claude2 b10_class_replace, 09/12/2026). CHUA THU trong game.
// C++20, header-only, x86 (bsp_ultra.dll) and x64 (tools). No game memory is touched here.
//
//   BuildPlan(row bytes, id, retain) -> Ok (plan bytes), Null (plan: Got + return 0) or Fallback (reason: the exe runs)
//
// Input: DeviceClass[id] serialized in the exe's next() order (the 'VROW' value encoding of vdclass.cpp:
// u8 tt; 0 nil; 1 u8 bool; 3 f64; 4 u32 len + bytes; 5 u8 hasMetatable, u32 count, count x (key, value); 0xFE opaque;
// other tt: the tt only). In the DLL the bytes come from the live Lua heap (vdr_walk.h); in the tools from a capture,
// from Lua 5.1.5 or from vd_dump values.
// The port of the exe reader (vd_classes.h, patched copy with X87Div) runs on SnapLua (an ordered snapshot with the
// Lua 5.1 stack API, same as vd_replay.cpp) with PlanHost, which records the host calls (effect / mesh / bullet class
// / soldier) in order instead of making them. The plan then lists every exe call and store of 0x443090 in exe order;
// the recorded host order is checked against the plan's host ops (a mismatch = Fallback).
// Anything the port cannot reproduce exactly is a Fallback, decided before the first side effect:
//   row not a table / Type not a string / metatable anywhere in the row / opaque value (cycle, depth, size limits) /
//   the exe would crash (b10vdr::Crash) / Emberkek keys that collide after toint / plan limits.
#pragma once
#include <algorithm>
#include <cstdint>
#include <exception>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "vd_classes.h"
#include "vdr_plan.h"

namespace vdr {

// ------------------------------------------------------------------ SnapLua (ordered snapshot, Lua 5.1 stack API)
struct STab;
struct SV {
    int t = b10vdr::kNil;
    bool b = false;
    double n = 0;
    std::shared_ptr<const std::string> s;
    STab* tab = nullptr;
    int other = 0;   // tt of a value kept as a type only (function, userdata, thread)
};
inline bool SameKey(const SV& a, const SV& b) {
    if (a.t != b.t) return false;
    switch (a.t) {
    case b10vdr::kNil: return true;
    case b10vdr::kBoolean: return a.b == b.b;
    case b10vdr::kNumber: return a.n == b.n;
    case b10vdr::kString: return *a.s == *b.s;
    case b10vdr::kTable: return a.tab == b.tab;
    default: return false;
    }
}
struct STab {
    std::vector<std::pair<SV, SV>> kv;   // exe next() order
    bool meta = false;
    int find(const SV& k) const {
        for (size_t i = 0; i < kv.size(); ++i)
            if (SameKey(kv[i].first, k)) return int(i);
        return -1;
    }
    SV get(const SV& k) const { int i = find(k); return i < 0 ? SV{} : kv[size_t(i)].second; }
    void set(const SV& k, const SV& v) {
        int i = find(k);
        if (i >= 0) kv[size_t(i)].second = v;
        else if (v.t != b10vdr::kNil) kv.emplace_back(k, v);
    }
};
struct SnapState {
    std::vector<SV> st;
    std::vector<std::unique_ptr<STab>> pool;
    STab* G = nullptr;
    STab* NewTab() { pool.push_back(std::make_unique<STab>()); return pool.back().get(); }
};
inline SV Str(const std::string& s) { SV v; v.t = b10vdr::kString; v.s = std::make_shared<const std::string>(s); return v; }
inline SV Num(double d) { SV v; v.t = b10vdr::kNumber; v.n = d; return v; }

struct SnapA {
    using S = SnapState;
    static int abs(S* L, int i) { return i > 0 ? i : int(L->st.size()) + i + 1; }
    static SV* at(S* L, int i) {
        int a = abs(L, i);
        return (a >= 1 && a <= int(L->st.size())) ? &L->st[size_t(a - 1)] : nullptr;
    }
    static int gettop(S* L) { return int(L->st.size()); }
    static void settop(S* L, int i) { L->st.resize(size_t(i >= 0 ? i : int(L->st.size()) + i + 1)); }
    static int type(S* L, int i) { SV* v = at(L, i); return v ? (v->t == -2 ? v->other : v->t) : -1; }
    static double tonumber(S* L, int i) {
        SV* v = at(L, i);
        if (!v) return 0;
        if (v->t == b10vdr::kNumber) return v->n;
        if (v->t == b10vdr::kString) { double d = 0; return b10vdr::ExeStr2d(v->s->c_str(), &d) ? d : 0.0; }
        return 0;
    }
    static int toboolean(S* L, int i) { SV* v = at(L, i); return v && !(v->t == b10vdr::kNil || (v->t == b10vdr::kBoolean && !v->b)); }
    static const char* tolstring(S* L, int i, size_t* n) {
        SV* v = at(L, i);
        if (!v) { if (n) *n = 0; return nullptr; }
        if (v->t == b10vdr::kNumber) {   // lua_tolstring converts the stack slot in place ("%.14g")
            char b[64];
            std::snprintf(b, sizeof b, "%.14g", v->n);
            *v = Str(b);
        }
        if (v->t != b10vdr::kString) { if (n) *n = 0; return nullptr; }
        if (n) *n = v->s->size();
        return v->s->c_str();
    }
    static STab* tab(S* L, int i, const char* what) {
        SV* v = at(L, i);
        if (!v || v->t != b10vdr::kTable) throw b10vdr::Crash{std::string("SnapLua: ") + what + " on a non-table"};
        if (v->tab->meta) throw b10vdr::Crash{"SnapLua: table with a metatable"};
        return v->tab;
    }
    static void getfield(S* L, int i, const char* k) { STab* t = tab(L, i, "getfield"); L->st.push_back(t->get(Str(k))); }
    static void setfield(S* L, int i, const char* k) {
        STab* t = tab(L, i, "setfield");
        SV v = L->st.back();
        L->st.pop_back();
        t->set(Str(k), v);
    }
    static void getglobal(S* L, const char* k) { L->st.push_back(L->G->get(Str(k))); }
    static void gettable(S* L, int i) {
        STab* t = tab(L, i, "gettable");
        SV k = L->st.back();
        L->st.back() = t->get(k);
    }
    static void pushnil(S* L) { L->st.push_back(SV{}); }
    static void pushnumber(S* L, double v) { L->st.push_back(Num(v)); }
    static void pushboolean(S* L, int b) { SV v; v.t = b10vdr::kBoolean; v.b = b != 0; L->st.push_back(v); }
    static void pushvalue(S* L, int i) { SV* v = at(L, i); L->st.push_back(v ? *v : SV{}); }
    static int next(S* L, int i) {
        STab* t = tab(L, i, "next");
        SV k = L->st.back();
        L->st.pop_back();
        size_t j = 0;
        if (k.t != b10vdr::kNil) {
            int f = t->find(k);
            if (f < 0) throw b10vdr::Crash{"SnapLua: invalid key to next"};
            j = size_t(f) + 1;
        }
        while (j < t->kv.size() && t->kv[j].second.t == b10vdr::kNil) ++j;
        if (j >= t->kv.size()) return 0;
        L->st.push_back(t->kv[j].first);
        L->st.push_back(t->kv[j].second);
        return 1;
    }
};

// ------------------------------------------------------------------ row bytes -> snapshot
struct RowReader {
    const uint8_t* p;
    size_t n, i = 0;
    bool bad = false, opaque = false, meta = false;
    bool need(size_t k) { if (i + k > n) { bad = true; return false; } return true; }
    uint8_t u8() { if (!need(1)) return 0; return p[i++]; }
    uint32_t u32() { uint32_t v = 0; if (need(4)) { std::memcpy(&v, p + i, 4); i += 4; } return v; }
    double f64() { double v = 0; if (need(8)) { std::memcpy(&v, p + i, 8); i += 8; } return v; }
    SV Value(SnapState& S, int depth = 0) {
        SV v;
        if (bad) return v;
        const uint8_t tt = u8();
        switch (tt) {
        case 0: return v;
        case 1: v.t = b10vdr::kBoolean; v.b = u8() != 0; return v;
        case 3: return Num(f64());
        case 4: {
            const uint32_t k = u32();
            if (!need(k)) return v;
            v = Str(std::string(reinterpret_cast<const char*>(p + i), k));
            i += k;
            return v;
        }
        case 5: {
            if (depth > 40) { opaque = true; bad = true; return v; }
            v.t = b10vdr::kTable;
            v.tab = S.NewTab();
            v.tab->meta = u8() != 0;
            if (v.tab->meta) meta = true;
            const uint32_t cnt = u32();
            if (cnt > n) { bad = true; return v; }
            for (uint32_t k = 0; k < cnt && !bad; ++k) {
                SV key = Value(S, depth + 1);
                SV val = Value(S, depth + 1);
                v.tab->kv.emplace_back(key, val);
            }
            return v;
        }
        case 0xFE: opaque = true; return v;
        default: v.t = -2; v.other = tt; return v;
        }
    }
};

// ------------------------------------------------------------------ PlanHost: records host calls instead of making them
enum HostKind : uint8_t { HK_EFX = 1, HK_EFXNAME = 2, HK_MESH = 3, HK_BULLET = 4, HK_SOLDIER = 5 };
struct HostEvent {
    uint8_t kind;
    int32_t id;        // effect / bullet id
    std::string s;     // name for EFXNAME / MESH / SOLDIER
    int32_t flag;
    int32_t condOn;    // EFXNAME: the Effect event it falls back from (made only when that handle is null)
};
struct PlanHost {
    struct Handle { int32_t ev = -1; };
    std::vector<HostEvent> ev;
    static Handle Null() { return Handle{}; }
    // Only Damage.Sections[] FireEfx asks (BigFire fallback). The answer is known only when the plan runs, so the
    // reader always records EffectByName, as a conditional event the executor makes only if the Effect gave null.
    static bool IsNull(const Handle&) { return true; }
    Handle add(HostEvent e) { ev.push_back(std::move(e)); return Handle{int32_t(ev.size()) - 1}; }
    Handle Effect(int32_t id, int flag) { return add(HostEvent{HK_EFX, id, {}, flag, -1}); }
    Handle EffectByName(const std::string& s, int flag) {
        const int32_t prev = int32_t(ev.size()) - 1;   // the reader calls it right after the Effect it falls back from
        return add(HostEvent{HK_EFXNAME, 0, s, flag, prev});
    }
    Handle Mesh(const std::string& s) { return add(HostEvent{HK_MESH, 0, s, 0, -1}); }
    Handle BulletClass(int32_t id) { return add(HostEvent{HK_BULLET, id, {}, 0, -1}); }
    Handle Soldier(const std::string& s) { return add(HostEvent{HK_SOLDIER, 0, s, 0, -1}); }
    template <class D> void Activate10(D&) {}
    template <class D> void Activate14(D&) {}
};

// ------------------------------------------------------------------ plan writer
struct PlanOut {
    std::vector<uint8_t> ops;
    std::string pool;
    std::vector<int32_t> hostSeq;   // event index of every host op, in plan order (checked against PlanHost)
    uint32_t nops = 0;
    uint32_t S(const std::string& s) {   // returns the pool offset
        const uint32_t at = uint32_t(pool.size());
        pool.append(s);
        pool.push_back('\0');
        return at;
    }
    void Op(uint8_t op, uint8_t base, uint32_t off, uint32_t a = 0, uint32_t b = 0, uint32_t c = 0) {
        uint8_t r[kOpSize];
        r[0] = op;
        r[1] = base;
        const uint16_t o = uint16_t(off);
        std::memcpy(r + 2, &o, 2);
        std::memcpy(r + 4, &a, 4);
        std::memcpy(r + 8, &b, 4);
        std::memcpy(r + 12, &c, 4);
        ops.insert(ops.end(), r, r + kOpSize);
        ++nops;
    }
    void W32(uint8_t base, uint32_t off, uint32_t v) { Op(OP_W32, base, off, v); }
    void F32(uint8_t base, uint32_t off, float f) { uint32_t v; std::memcpy(&v, &f, 4); Op(OP_W32, base, off, v); }
    void W8(uint8_t base, uint32_t off, bool v) { Op(OP_W8, base, off, v ? 1u : 0u); }
    std::vector<uint8_t> Finish(int32_t id, bool retain) const {
        std::vector<uint8_t> out(kHeader);
        const uint32_t h[8] = {kMagic, kVersion, nops + 1, kHeader, kHeader + (nops + 1) * kOpSize, uint32_t(pool.size()),
                               uint32_t(id), retain ? 1u : 0u};
        std::memcpy(out.data(), h, sizeof h);
        out.insert(out.end(), ops.begin(), ops.end());
        out.insert(out.end(), kOpSize, 0);   // OP_END
        out.insert(out.end(), pool.begin(), pool.end());
        return out;
    }
};

enum class Verdict { Ok, Null, Fallback };
struct PlanResult {
    Verdict verdict = Verdict::Fallback;
    std::string why;              // Fallback reason
    int typeIndex = -1;
    std::vector<uint8_t> plan;    // Ok / Null
    std::vector<HostEvent> host;  // recorded host calls (Ok)
};

namespace detail {
using Desc = b10vdr::DeviceClassDesc<PlanHost>;

inline void EmitEfx(PlanOut& o, const PlanHost& h, uint8_t base, uint32_t off, PlanHost::Handle x) {
    if (x.ev < 0) return;   // Null: the exe assigns null to a field that is already null
    const HostEvent& e = h.ev[size_t(x.ev)];
    o.Op(OP_EFX, base, off, uint32_t(e.id), uint32_t(e.flag));
    o.hostSeq.push_back(x.ev);
}

// Damage.Sections / FakeExplosionEffects / Emberkek / ExplosionEfx / gun fields / bullets / platform fields
inline bool Emit(PlanOut& o, const PlanHost& h, const Desc& d, int32_t id, int typeIndex, uint32_t platforms,
                 std::string& why) {
    o.Op(OP_SETGOT, BASE_OBJ, 0, uint32_t(id));
    o.Op(OP_NEW, BASE_OBJ, 0, uint32_t(typeIndex));
    // 0087CA80 damageable base
    o.Op(OP_STRDUP, BASE_OBJ, 0x54, d.name ? o.S(*d.name) : kNoStr);
    o.W8(BASE_OBJ, 0x34, d.unique);
    o.Op(OP_NSSET, BASE_OBJ, 0x38, o.S(d.mesh), uint32_t(d.mesh.size()));
    o.Op(OP_NSSET, BASE_OBJ, 0x58, o.S(d.comment), uint32_t(d.comment.size()));
    o.F32(BASE_OBJ, 0x48, d.hp);
    o.F32(BASE_OBJ, 0x4C, d.armour);
    o.W32(BASE_OBJ, 0x40, uint32_t(d.explosionType));   // ctor value -1 = the port default when not an integer
    for (const auto& s : d.sections) {
        o.Op(OP_SECPUSH, BASE_OBJ, 0);
        o.W32(BASE_ELEM, 0x08, uint32_t(s.index));
        o.W32(BASE_ELEM, 0x04, uint32_t(s.mshCategory));
        if (s.fireEfx.ev < 0) { why = "section without a FireEfx event"; return false; }
        const HostEvent& byName = h.ev[size_t(s.fireEfx.ev)];
        if (byName.kind != HK_EFXNAME || byName.condOn < 0 || h.ev[size_t(byName.condOn)].kind != HK_EFX) {
            why = "section FireEfx events out of order";
            return false;
        }
        EmitEfx(o, h, BASE_ELEM, 0x24, PlanHost::Handle{byName.condOn});
        o.Op(OP_EFXNAME_IFNULL, BASE_ELEM, 0x24, o.S(byName.s), uint32_t(byName.s.size()), uint32_t(byName.flag));
        o.hostSeq.push_back(s.fireEfx.ev);
        o.F32(BASE_ELEM, 0x28, s.failureChance);
        o.F32(BASE_ELEM, 0x2C, s.failureDamageThreshold);
    }
    for (const auto& f : d.fakeExplosions) {
        o.Op(OP_FAKEPUSH, BASE_OBJ, 0);
        o.F32(BASE_ELEM, 0x00, f.f0);
        o.W32(BASE_ELEM, 0x08, uint32_t(f.i8));
        o.W32(BASE_ELEM, 0x04, uint32_t(f.i4));
        if (f.efx.ev < 0) { why = "fake explosion without an Effect event"; return false; }
        EmitEfx(o, h, BASE_ELEM, 0x0C, f.efx);
    }
    {   // Emberkek: soldier calls in next() order (= event order); the map keeps one value per integer key
        std::vector<std::pair<int32_t, int32_t>> em;   // (event, key)
        for (const auto& [key, hv] : d.emberkek) em.emplace_back(hv.ev, key);
        size_t soldiers = 0;
        for (const HostEvent& e : h.ev) soldiers += e.kind == HK_SOLDIER;
        if (soldiers != em.size()) { why = "Emberkek keys collide after toint"; return false; }
        std::sort(em.begin(), em.end());
        for (const auto& [evi, key] : em) {
            const HostEvent& e = h.ev[size_t(evi)];
            o.Op(OP_EMBER, BASE_OBJ, 0, uint32_t(key), o.S(e.s), uint32_t(e.s.size()));
            o.hostSeq.push_back(evi);
        }
    }
    EmitEfx(o, h, BASE_OBJ, 0x70, d.explosionEfx);   // 00440AC0
    // 007327B0 gun
    if (d.function) o.W32(BASE_OBJ, 0x80, uint32_t(*d.function));
    o.W8(BASE_OBJ, 0x85, d.reflectionEnable);
    o.W8(BASE_OBJ, 0x84, d.shadowCastEnable);
    o.F32(BASE_OBJ, 0x88, d.horzRotSpeed);
    o.F32(BASE_OBJ, 0x8C, d.vertRotSpeed);
    o.F32(BASE_OBJ, 0x90, d.slowRotLimit);
    o.W32(BASE_OBJ, 0xCC, uint32_t(d.oneTimeBulletAmount));
    o.F32(BASE_OBJ, 0xD0, d.multiBulletConeAngle);
    if (d.loadedBulletMesh.ev >= 0) {
        const HostEvent& e = h.ev[size_t(d.loadedBulletMesh.ev)];
        o.Op(OP_MESH, BASE_OBJ, 0xC8, o.S(e.s), uint32_t(e.s.size()));
        o.hostSeq.push_back(d.loadedBulletMesh.ev);
    } else {
        o.W32(BASE_OBJ, 0xC8, 0);
    }
    o.W8(BASE_OBJ, 0x94, d.aimFeedback);
    o.W8(BASE_OBJ, 0x95, d.addsSpeed);
    for (const auto& b : d.bullets) {   // 007313E0
        o.Op(OP_BULPUSH, BASE_OBJ, 0);
        o.F32(BASE_ELEM, 0x08, b.wind);
        o.F32(BASE_ELEM, 0x04, b.throw_);
        o.W32(BASE_ELEM, 0x20, uint32_t(b.ammo));
        o.W32(BASE_ELEM, 0x24, uint32_t(b.tracerRatio));
        o.F32(BASE_ELEM, 0x28, b.reloadTime0);
        o.F32(BASE_ELEM, 0x2C, b.reloadTime1);
        o.F32(BASE_ELEM, 0x30, b.barrelDelayTime);
        EmitEfx(o, h, BASE_ELEM, 0x0C, b.fireEfx);
        EmitEfx(o, h, BASE_ELEM, 0x10, b.contFireEfx);
        EmitEfx(o, h, BASE_ELEM, 0x14, b.fireRumble);
        EmitEfx(o, h, BASE_ELEM, 0x18, b.contFireRumble);
        o.F32(BASE_ELEM, 0x1C, b.playerCameraShake);
        if (b.bullet.ev < 0) { why = "bullet entry without a BulletClass event"; return false; }
        const HostEvent& e = h.ev[size_t(b.bullet.ev)];
        o.Op(OP_BULLETCLS, BASE_ELEM, 0x34, uint32_t(e.id));
        o.hostSeq.push_back(b.bullet.ev);
    }
    if (d.backSpeedStart) o.F32(BASE_OBJ, 0xA8, *d.backSpeedStart);
    if (d.backSpeedFact) o.F32(BASE_OBJ, 0xAC, *d.backSpeedFact);
    o.F32(BASE_OBJ, 0xB0, d.distMax);
    if (d.frontSpeedStart) o.F32(BASE_OBJ, 0xB4, *d.frontSpeedStart);
    o.F32(BASE_OBJ, 0xD4, d.heatUpRate);
    o.F32(BASE_OBJ, 0xD8, d.coolDownRate);
    const b10vdr::DeviceKind k = d.info->kind;
    if (k == b10vdr::DeviceKind::BombPlatform || k == b10vdr::DeviceKind::MultiBombPlatform) {   // 006E01C0
        o.F32(BASE_OBJ, 0xDC, d.launchSpeed);
        o.F32(BASE_OBJ, 0xE0, d.repeatTime);
        o.W8(BASE_OBJ, 0xE4, d.hideAmmo);
    }
    if (k == b10vdr::DeviceKind::MultiBombPlatform) {   // 006E02C0: slot n written for n < 40, +188h = the count word
        const uint32_t written = platforms < 40 ? platforms : 40;
        for (uint32_t i = 0; i < written; ++i) o.W32(BASE_OBJ, 0xE8 + 4 * i, d.platformWords[i]);
        o.W32(BASE_OBJ, 0x188, d.platformWords[40]);
    }
    if (k == b10vdr::DeviceKind::Catapult) {   // 006EB6B0
        o.F32(BASE_OBJ, 0xE0, d.catapultE0);
        o.F32(BASE_OBJ, 0xDC, d.vertRotAngle);
        o.F32(BASE_OBJ, 0xE4, d.planeStartPosZ);
        o.F32(BASE_OBJ, 0xE8, d.planeStartPosY);
    }
    o.Op(OP_PUBLISH, BASE_OBJ, 0, uint32_t(id));
    // the host calls of the plan must be exactly the recorded ones, in the recorded order
    if (o.hostSeq.size() != h.ev.size()) { why = "host call count differs from the reader"; return false; }
    for (size_t i = 0; i < o.hostSeq.size(); ++i)
        if (o.hostSeq[i] != int32_t(i)) { why = "host call order differs from the reader"; return false; }
    return true;
}

// 006E02C0 loop count (entries read; the reader itself throws on the 42nd)
inline uint32_t CountPlatforms(SnapState& S, int row) {
    b10vdr::Lua<SnapA> l{&S};
    const int top = l.top();
    uint32_t n = 0;
    try {
        const int p = l.get(row, "Platforms");
        for (int i = 1; n < 64; ++i) {
            const int e = l.geti(p, i);
            if (l.isnil(e)) break;
            ++n;
            l.settop(p);
        }
    } catch (const b10vdr::Crash&) {
    }
    l.settop(top);
    return n;
}
}  // namespace detail

// id / retain = ECX / DL of 0x443090. Not cached in the registry (the hook checks that first).
inline PlanResult BuildPlan(const uint8_t* rowBytes, size_t rowLen, int32_t id, bool retain) {
    PlanResult r;
    if (id < 0) { r.why = "negative id"; return r; }
    SnapState S;
    RowReader rr{rowBytes, rowLen};
    SV row = rr.Value(S);
    if (rr.bad || rr.opaque) { r.why = "row not readable (opaque / truncated)"; return r; }
    if (rr.i != rowLen) { r.why = "trailing bytes after the row"; return r; }
    if (rr.meta) { r.why = "metatable in the row"; return r; }
    if (row.t != b10vdr::kTable) { r.why = "DeviceClass[id] is not a table"; return r; }
    S.G = S.NewTab();
    STab* dc = S.NewTab();
    SV dcv;
    dcv.t = b10vdr::kTable;
    dcv.tab = dc;
    S.G->set(Str("DeviceClass"), dcv);
    dc->set(Num(double(id)), row);
    try {
        b10vdr::Lua<SnapA> l{&S};
        SnapA::getglobal(&S, "DeviceClass");
        const int dcx = l.top();
        const int rx = l.geti(dcx, id);
        const int tx = l.get(rx, "Type");
        if (l.type(tx) != b10vdr::kString) {   // a number would be converted inside the game's Lua (a new string)
            r.why = "Type is not a string";
            return r;
        }
        const std::string type = l.str_or_crash(tx, "Type");
        l.settop(rx);
        int ti = -1;
        for (int i = 0; i < 7; ++i)
            if (b10vdr::NsEq(type, b10vdr::kDeviceTypes[i].type)) { ti = i; break; }
        PlanOut o;
        if (ti < 0) {
            o.Op(OP_SETGOT, BASE_OBJ, 0, uint32_t(id));
            o.Op(OP_RETNULL, BASE_OBJ, 0);
            r.plan = o.Finish(id, retain);
            r.verdict = Verdict::Null;
            return r;
        }
        PlanHost h;
        detail::Desc d;
        d.info = &b10vdr::kDeviceTypes[ti];
        if (d.info->function != INT32_MIN) d.function = d.info->function;
        switch (d.info->kind) {   // vtable +8h
        case b10vdr::DeviceKind::BombPlatform: b10vdr::ReadBombPlatform(l, h, rx, d); break;
        case b10vdr::DeviceKind::MultiBombPlatform: b10vdr::ReadMultiBombPlatform(l, h, rx, d); break;
        case b10vdr::DeviceKind::Catapult: b10vdr::ReadCatapult(l, h, rx, d); break;
        default: b10vdr::ReadGun(l, h, rx, d); break;
        }
        const uint32_t platforms = d.info->kind == b10vdr::DeviceKind::MultiBombPlatform ? detail::CountPlatforms(S, rx) : 0;
        if (!detail::Emit(o, h, d, id, ti, platforms, r.why)) return r;
        if (o.nops > 60000 || o.pool.size() > (8u << 20)) { r.why = "plan too large"; return r; }
        r.plan = o.Finish(id, retain);
        r.host = std::move(h.ev);
        r.typeIndex = ti;
        r.verdict = Verdict::Ok;
        return r;
    } catch (const b10vdr::Crash& c) {
        r.why = "the exe would crash: " + c.why;
    } catch (const std::exception& e) {
        r.why = std::string("planner exception: ") + e.what();
    }
    r.verdict = Verdict::Fallback;
    r.plan.clear();
    return r;
}

}  // namespace vdr
