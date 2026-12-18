// luasys64.h - B4 luasys in the 64-bit worker (lua-cpp, 09/12/2026). CHƯA THỬ trong game.
// The 10 C++ system ports (include\lua_sys_*.h, 1:1 with the Lua, proved by sys_diff) run in the worker on a MIRROR of
// the game's Lua data; the game side (Server<A>, 32-bit DLL) answers on the real lua_State. Portable C++17, no WinAPI,
// no pointers across the boundary: every table / function / userdata is a session id (u32).
//
//   worker (Mirror, adapter MirrorAT)                   game (Server<A>, A = ExeAdapt in the DLL, Adapt in tests)
//   stack of Values, table cache by id    -- request -->  applies the write log, then FETCH / INDEX / NEXT / CALL / DONE
//   reads: cached table                   <-- reply ---   on the real lua_State (meta-aware ops in pcall)
//   writes: log (NEWT / SET / RAWSETI), sent in front of the next request
//
// Batching (one session = START + one round trip per Lua call the port makes, in the steady state):
//  - START carries the args, the globals this system read last time (learned per system) and the tables reachable from
//    both, breadth first, up to `bfsBytes` (TL = table list). FETCH / INDEX replies carry the same kind of TL.
//  - CALL (pcall of a Lua function: runs in the game) replies with the tables the worker holds that the call changed
//    (the server keeps the bytes it sent of each one and compares) and the changed globals. Tables the worker wrote
//    through the log are always resent after a call.
//  - A key the worker holds no more (t[k] = nil inside a call, then pairs goes on) is asked with NEXT (real lua_next).
// Cache rules: a table with a metatable is read raw from the cache and through INDEX (meta-aware) when the raw value is
// nil; a write to one with a missing key drops it from the cache (__newindex may run).
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace luasys64 {

// ---- value encoding (both sides)
enum : uint8_t { V_NIL = 0, V_FALSE, V_TRUE, V_NUM, V_STR, V_TABLE, V_FUNC, V_USER, V_LIGHT, V_THREAD };
enum : uint8_t { WL_NEWT = 1, WL_SET = 2, WL_RAWSETI = 3 };
enum : uint8_t { Q_FETCH = 1, Q_INDEX = 2, Q_CALL = 3, Q_DONE = 4, Q_NEXT = 5 };
constexpr uint32_t kTmpBase = 0x40000000u;   // ids of tables the worker created (server ids stay below)
constexpr int kGlobalsIndex = -10002;        // LUA_GLOBALSINDEX (Lua 5.1)
constexpr size_t kLearnMax = 96;             // globals remembered per system

struct Buf {
    std::vector<uint8_t> b;
    void u8(uint8_t v) { b.push_back(v); }
    void u32(uint32_t v) { const uint8_t* p = reinterpret_cast<const uint8_t*>(&v); b.insert(b.end(), p, p + 4); }
    void i32(int32_t v) { u32(static_cast<uint32_t>(v)); }
    void f64(double v) { const uint8_t* p = reinterpret_cast<const uint8_t*>(&v); b.insert(b.end(), p, p + 8); }
    void bytes(const char* s, size_t n) { u32(static_cast<uint32_t>(n)); b.insert(b.end(), s, s + n); }
    void raw(const uint8_t* p, size_t n) { b.insert(b.end(), p, p + n); }
    void set32(size_t at, uint32_t v) { std::memcpy(b.data() + at, &v, 4); }
};
struct Rd {
    const uint8_t* p; const uint8_t* e; bool bad = false;
    Rd(const uint8_t* a, size_t n) : p(a), e(a + n) {}
    bool need(size_t n) { if (static_cast<size_t>(e - p) < n) { bad = true; return false; } return true; }
    bool end() const { return p >= e; }
    uint8_t u8() { if (!need(1)) return 0; return *p++; }
    uint32_t u32() { uint32_t v = 0; if (!need(4)) return 0; std::memcpy(&v, p, 4); p += 4; return v; }
    int32_t i32() { return static_cast<int32_t>(u32()); }
    double f64() { double v = 0; if (!need(8)) return 0; std::memcpy(&v, p, 8); p += 8; return v; }
    std::string str() { const uint32_t n = u32(); if (!need(n)) return {}; std::string s(reinterpret_cast<const char*>(p), n); p += n; return s; }
};

// ================================================================== worker side
struct Value {
    uint8_t t = V_NIL;
    double n = 0;
    uint32_t id = 0;
    std::shared_ptr<std::string> s;
    static Value Nil() { return {}; }
    static Value Bool(bool b) { Value v; v.t = b ? V_TRUE : V_FALSE; return v; }
    static Value Num(double d) { Value v; v.t = V_NUM; v.n = d; return v; }
    static Value Str(std::string x) { Value v; v.t = V_STR; v.s = std::make_shared<std::string>(std::move(x)); return v; }
    static Value Obj(uint8_t t, uint32_t id) { Value v; v.t = t; v.id = id; return v; }
    bool IsObj() const { return t >= V_TABLE; }
    bool Truthy() const { return t != V_NIL && t != V_FALSE; }
};
inline void Put(Buf& b, const Value& v) {
    b.u8(v.t);
    if (v.t == V_NUM) b.f64(v.n);
    else if (v.t == V_STR) b.bytes(v.s->data(), v.s->size());
    else if (v.IsObj()) b.u32(v.id);
}
inline Value Get(Rd& r) {
    Value v;
    v.t = r.u8();
    if (v.t == V_NUM) v.n = r.f64();
    else if (v.t == V_STR) v.s = std::make_shared<std::string>(r.str());
    else if (v.t >= V_TABLE && v.t <= V_THREAD) v.id = r.u32();
    else if (v.t > V_THREAD) { r.bad = true; v.t = V_NIL; }
    return v;
}
inline bool RawEq(const Value& a, const Value& b) {
    if (a.t != b.t) return false;
    if (a.t == V_NUM) return a.n == b.n;
    if (a.t == V_STR) return *a.s == *b.s;
    if (a.IsObj()) return a.id == b.id;
    return true;
}
struct KeyHash {
    size_t operator()(const Value& v) const {
        if (v.t == V_NUM) { double d = v.n == 0 ? 0.0 : v.n; uint64_t u; std::memcpy(&u, &d, 8); return std::hash<uint64_t>()(u) ^ 3; }
        if (v.t == V_STR) return std::hash<std::string>()(*v.s);
        if (v.IsObj()) return std::hash<uint32_t>()(v.id) ^ (size_t(v.t) << 20);
        return v.t;
    }
};
struct KeyEq { bool operator()(const Value& a, const Value& b) const { return RawEq(a, b); } };

// Lua 5.1 luaO_str2d (lobject.c): strtod, else hex via strtoul; trailing spaces allowed
inline bool Str2d(const std::string& s, double& out) {
    const char* p = s.c_str();
    char* end = nullptr;
    out = std::strtod(p, &end);
    if (end == p) return false;
    if (*end == 'x' || *end == 'X') out = static_cast<double>(std::strtoul(p, &end, 16));
    if (end == p) return false;
    while (*end == ' ' || (*end >= '\t' && *end <= '\r')) ++end;
    return *end == '\0' && end == p + s.size();
}

struct Stats {
    uint64_t sessions = 0, trips = 0, fetches = 0, indexes = 0, nexts = 0, calls = 0, writes = 0, bytesOut = 0, bytesIn = 0,
             tablesIn = 0;
};

// The link: send one request, get its reply (worker: park the kernel until the game answers; tests: direct call)
using Link = std::function<std::vector<uint8_t>(const std::vector<uint8_t>&)>;

class Mirror {
public:
    explicit Mirror(Link l) : link_(std::move(l)) {}
    bool trace = false;
    bool finishing = false;   // set while the final DONE goes out
    Stats st;

    struct Tab {
        bool fetched = false, meta = false;
        uint32_t len = 0;
        std::vector<std::pair<Value, Value>> ent;   // lua_next order (from the game) / + keys the worker added
        std::unordered_map<Value, size_t, KeyHash, KeyEq> at;
    };

    // one session: `start` = Server::Begin's blob; runs `port` (luasys::X<MirrorAT<..>>); the write log and the results
    // go out with the final DONE. Returns the results.
    template <class F> std::vector<Value> Run(const std::vector<uint8_t>& start, F port) {
        ++st.sessions;
        stack_.clear(); cache_.clear(); touched_.clear(); gcache_.clear(); log_.b.clear(); nlog_ = 0; nextTmp_ = kTmpBase; strs_.clear();
        Rd r(start.data(), start.size());
        g_ = Get(r);
        const uint32_t n = r.u32();
        for (uint32_t k = 0; k < n && !r.bad; ++k) stack_.push_back(Get(r));
        ReadTL(r);
        ReadGL(r);
        const int nres = port(this);
        std::vector<Value> res;
        for (int i = static_cast<int>(stack_.size()) - nres; i < static_cast<int>(stack_.size()); ++i) res.push_back(stack_[i]);
        Buf q; Begin(q); q.u8(Q_DONE); q.u32(static_cast<uint32_t>(res.size())); for (const Value& v : res) Put(q, v);
        finishing = true;   // the link sends this one and does not wait (there is no reply to DONE)
        Trip(q);
        return res;
    }

    // ---- Lua API (adapter MirrorAT forwards here)
    int gettop() const { return static_cast<int>(stack_.size()); }
    void settop(int i) { if (i >= 0) stack_.resize(static_cast<size_t>(i)); else stack_.resize(stack_.size() + 1 + i); }
    Value& at(int i) {
        static Value none;
        if (i == kGlobalsIndex) return g_;
        const int a = i > 0 ? i - 1 : static_cast<int>(stack_.size()) + i;
        if (a < 0 || a >= static_cast<int>(stack_.size())) { none = Value(); return none; }
        return stack_[static_cast<size_t>(a)];
    }
    int type(int i) {
        const Value& v = at(i);
        switch (v.t) { case V_NIL: return 0; case V_FALSE: case V_TRUE: return 1; case V_LIGHT: return 2; case V_NUM: return 3;
                       case V_STR: return 4; case V_TABLE: return 5; case V_FUNC: return 6; case V_USER: return 7; default: return 8; }
    }
    double tonumber(int i) { const Value& v = at(i); double d = 0; if (v.t == V_NUM) return v.n; if (v.t == V_STR && Str2d(*v.s, d)) return d; return 0; }
    int toboolean(int i) { return at(i).Truthy() ? 1 : 0; }
    const char* tolstring(int i, size_t* len) {
        Value& v = at(i);
        if (v.t == V_NUM) { char b[64]; std::snprintf(b, sizeof b, "%.14g", v.n); v = Value::Str(b); }   // in place, as Lua
        if (v.t != V_STR) { if (len) *len = 0; return nullptr; }
        if (len) *len = v.s->size();
        strs_.push_back(v.s);   // keep alive for the session (Lua: while on the stack)
        return v.s->c_str();
    }
    void pushnil() { stack_.push_back(Value()); }
    void pushnumber(double d) { stack_.push_back(Value::Num(d)); }
    void pushboolean(int b) { stack_.push_back(Value::Bool(b != 0)); }
    void pushstring(const char* s) { stack_.push_back(s ? Value::Str(s) : Value()); }
    void pushvalue(int i) { stack_.push_back(at(i)); }
    void replace(int i) { Value v = stack_.back(); stack_.pop_back(); at(i) = v; }
    void insert(int i) {
        Value v = stack_.back(); stack_.pop_back();
        const int a = i > 0 ? i - 1 : static_cast<int>(stack_.size()) + 1 + i;
        stack_.insert(stack_.begin() + a, v);
    }
    int rawequal(int a, int b) { return RawEq(at(a), at(b)) ? 1 : 0; }
    void getfield(int i, const char* k) { Value t = at(i); stack_.push_back(GetV(t, Value::Str(k), true)); }
    void gettable(int i) { Value t = at(i); Value k = stack_.back(); stack_.pop_back(); stack_.push_back(GetV(t, k, true)); }
    void rawgeti(int i, int n) { Value t = at(i); stack_.push_back(GetV(t, Value::Num(n), false)); }
    void setfield(int i, const char* k) { Value t = at(i); Value v = stack_.back(); stack_.pop_back(); SetV(t, Value::Str(k), v, true); }
    void settable(int i) {
        Value t = at(i); Value v = stack_.back(); stack_.pop_back(); Value k = stack_.back(); stack_.pop_back();
        SetV(t, k, v, true);
    }
    void rawseti(int i, int n) { Value t = at(i); Value v = stack_.back(); stack_.pop_back(); SetV(t, Value::Num(n), v, false); }
    void createtable(int, int) {
        const uint32_t id = nextTmp_++;
        Tab& tb = cache_[id];
        tb.fetched = true;
        log_.u8(WL_NEWT); log_.u32(id); ++nlog_;
        stack_.push_back(Value::Obj(V_TABLE, id));
    }
    size_t objlen(int i) {
        const Value& v = at(i);
        if (v.t == V_STR) return v.s->size();
        if (v.t != V_TABLE) return 0;
        return Fetch(v.id).len;
    }
    int next(int i) {
        Value t = at(i);
        Value k = stack_.back(); stack_.pop_back();
        if (t.t != V_TABLE) return 0;
        Tab& tb = Fetch(t.id);
        size_t p = 0;
        if (k.t != V_NIL) {
            auto it = tb.at.find(k);
            if (it == tb.at.end()) {   // dead key (set to nil by a call, gone from the refresh): the real lua_next knows it
                Buf q; Begin(q); q.u8(Q_NEXT); Put(q, t); Put(q, k);
                ++st.nexts;
                std::vector<uint8_t> rep = Trip(q);
                Rd r(rep.data(), rep.size());
                if (r.u8() != 1) return 0;
                Value nk = Get(r); Value nv = Get(r);
                if (r.bad) return 0;
                stack_.push_back(nk); stack_.push_back(nv);
                return 1;
            }
            p = it->second + 1;
        }
        for (; p < tb.ent.size(); ++p)
            if (tb.ent[p].second.t != V_NIL) { stack_.push_back(tb.ent[p].first); stack_.push_back(tb.ent[p].second); return 1; }
        return 0;
    }
    int pcall(int na, int nr) {
        const size_t base = stack_.size() - static_cast<size_t>(na) - 1;
        Buf q; Begin(q); q.u8(Q_CALL);
        Put(q, stack_[base]); q.u32(static_cast<uint32_t>(na));
        for (size_t k = base + 1; k < stack_.size(); ++k) Put(q, stack_[k]);
        q.i32(nr);
        // keep = tables read since the last call (the working set): the server rescans those, the rest are dropped here
        q.u32(static_cast<uint32_t>(touched_.size()));
        for (uint32_t id : touched_) q.u32(id);
        for (auto it = cache_.begin(); it != cache_.end();) it = touched_.count(it->first) ? std::next(it) : cache_.erase(it);
        touched_.clear();
        stack_.resize(base);
        ++st.calls;
        std::vector<uint8_t> rep = Trip(q);
        Rd r(rep.data(), rep.size());
        const uint8_t ok = r.u8();
        const uint32_t n = r.u32();
        for (uint32_t k = 0; k < n && !r.bad; ++k) stack_.push_back(Get(r));
        ReadTL(r);   // tables the call changed (+ reachable from the results)
        ReadGL(r);   // globals the call changed
        if (r.bad) { stack_.resize(base); stack_.push_back(Value::Str("luasys64: bad CALL reply")); return 2; }
        if (trace && !ok) std::printf("  [64] CALL error: %s\n", stack_.size() > base && stack_[base].t == V_STR ? stack_[base].s->c_str() : "?");
        return ok ? 0 : 2;   // LUA_ERRRUN
    }

private:
    Link link_;
    std::vector<Value> stack_;
    Value g_;
    std::unordered_map<uint32_t, Tab> cache_;
    std::unordered_set<uint32_t> touched_;                      // tables read since the last CALL
    std::unordered_map<Value, Value, KeyHash, KeyEq> gcache_;   // globals known this session
    Buf log_;
    uint32_t nlog_ = 0, nextTmp_ = kTmpBase;
    std::vector<std::shared_ptr<std::string>> strs_;

    void Begin(Buf& q) { q.u32(nlog_); q.raw(log_.b.data(), log_.b.size()); log_.b.clear(); nlog_ = 0; }
    std::vector<uint8_t> Trip(const Buf& q) {
        ++st.trips;
        st.bytesOut += q.b.size();
        std::vector<uint8_t> r = link_(q.b);
        st.bytesIn += r.size();
        return r;
    }
    static void Add(Tab& tb, const Value& k, const Value& v) {
        auto it = tb.at.find(k);
        if (it != tb.at.end()) { tb.ent[it->second].second = v; return; }
        if (v.t == V_NIL) return;
        tb.at.emplace(k, tb.ent.size());
        tb.ent.emplace_back(k, v);
    }
    static Value RawGet(const Tab& tb, const Value& k) { auto it = tb.at.find(k); return it == tb.at.end() ? Value() : tb.ent[it->second].second; }
    // TL: u32 n, n x (u32 id, u8 meta, u32 len, u32 nent, nent x (key, value)); replaces what the cache holds
    void ReadTL(Rd& r) {
        const uint32_t n = r.u32();
        for (uint32_t k = 0; k < n && !r.bad; ++k) {
            const uint32_t id = r.u32();
            Tab tb;
            tb.fetched = true;
            tb.meta = r.u8() != 0;
            tb.len = r.u32();
            const uint32_t ne = r.u32();
            tb.ent.reserve(ne);
            for (uint32_t j = 0; j < ne && !r.bad; ++j) { Value key = Get(r); Value v = Get(r); Add(tb, key, v); }
            cache_[id] = std::move(tb);
            ++st.tablesIn;
            if (trace) std::printf("  [64] table %u: %u entries, len %u\n", id, ne, cache_[id].len);
        }
    }
    // GL: u32 n, n x (key, value): globals
    void ReadGL(Rd& r) {
        const uint32_t n = r.u32();
        for (uint32_t k = 0; k < n && !r.bad; ++k) { Value key = Get(r); Value v = Get(r); gcache_[key] = v; }
    }
    Tab& Fetch(uint32_t id) {
        touched_.insert(id);
        {
            auto it = cache_.find(id);
            if (it != cache_.end() && it->second.fetched) return it->second;
        }
        Buf q; Begin(q); q.u8(Q_FETCH); q.u32(id);
        ++st.fetches;
        std::vector<uint8_t> rep = Trip(q);
        Rd r(rep.data(), rep.size());
        r.u8();
        ReadTL(r);
        Tab& tb = cache_[id];   // not a table any more: stays empty
        tb.fetched = true;
        return tb;
    }
    Value Index(const Value& t, const Value& k) {
        Buf q; Begin(q); q.u8(Q_INDEX); Put(q, t); Put(q, k);
        ++st.indexes;
        std::vector<uint8_t> rep = Trip(q);
        Rd r(rep.data(), rep.size());
        r.u8();
        Value v = Get(r);
        ReadTL(r);
        if (trace) std::printf("  [64] INDEX %u.%s -> type %d id %u\n", t.id, k.t == V_STR ? k.s->c_str() : "?", int(v.t), v.id);
        return v;
    }
    Value GetV(const Value& t, const Value& k, bool meta) {
        if (t.t == V_TABLE && t.id == g_.id && g_.t == V_TABLE) {   // globals: key by key
            auto it = gcache_.find(k);
            if (it != gcache_.end()) return it->second;
            Value v = Index(t, k);
            gcache_.emplace(k, v);
            return v;
        }
        if (t.t != V_TABLE) return meta ? Index(t, k) : Value();
        Tab& tb = Fetch(t.id);
        Value v = RawGet(tb, k);
        if (v.t == V_NIL && meta && tb.meta) return Index(t, k);
        return v;
    }
    void SetV(const Value& t, const Value& k, const Value& v, bool meta) {
        ++st.writes;
        if (meta) { log_.u8(WL_SET); Put(log_, t); Put(log_, k); Put(log_, v); }
        else { log_.u8(WL_RAWSETI); Put(log_, t); log_.i32(static_cast<int32_t>(k.n)); Put(log_, v); }
        ++nlog_;
        if (t.t != V_TABLE) return;
        if (t.id == g_.id && g_.t == V_TABLE) { gcache_[k] = v; return; }
        auto it = cache_.find(t.id);
        if (it == cache_.end() || !it->second.fetched) return;
        Tab& tb = it->second;
        if (meta && tb.meta && RawGet(tb, k).t == V_NIL) { cache_.erase(it); return; }   // __newindex may run: refetch
        Add(tb, k, v);
        if (k.t == V_NUM && k.n >= 1 && k.n == std::floor(k.n)) {   // sequence border after the write
            if (v.t != V_NIL) { while (RawGet(tb, Value::Num(tb.len + 1.0)).t != V_NIL) ++tb.len; }
            else if (k.n <= tb.len) { tb.len = static_cast<uint32_t>(k.n) - 1; }
        }
    }
};

// adapter for the ports: luasys::X<MirrorAT<Arith>>(Mirror*)
template <class Ar> struct MirrorAT {
    using S = Mirror;
    using Arith = Ar;
    static int gettop(S* L) { return L->gettop(); }
    static void settop(S* L, int i) { L->settop(i); }
    static int type(S* L, int i) { return L->type(i); }
    static double tonumber(S* L, int i) { return L->tonumber(i); }
    static int toboolean(S* L, int i) { return L->toboolean(i); }
    static const char* tolstring(S* L, int i, size_t* n) { return L->tolstring(i, n); }
    static void pushnil(S* L) { L->pushnil(); }
    static void pushnumber(S* L, double v) { L->pushnumber(v); }
    static void pushboolean(S* L, int b) { L->pushboolean(b); }
    static void pushstring(S* L, const char* s) { L->pushstring(s); }
    static void pushvalue(S* L, int i) { L->pushvalue(i); }
    static void getfield(S* L, int i, const char* k) { L->getfield(i, k); }
    static void setfield(S* L, int i, const char* k) { L->setfield(i, k); }
    static void gettable(S* L, int i) { L->gettable(i); }
    static void settable(S* L, int i) { L->settable(i); }
    static void rawgeti(S* L, int i, int n) { L->rawgeti(i, n); }
    static void rawseti(S* L, int i, int n) { L->rawseti(i, n); }
    static int rawequal(S* L, int a, int b) { return L->rawequal(a, b); }
    static int next(S* L, int i) { return L->next(i); }
    static void createtable(S* L, int a, int r) { L->createtable(a, r); }
    static size_t objlen(S* L, int i) { return L->objlen(i); }
    static int pcall(S* L, int na, int nr) { return L->pcall(na, nr); }
    static void getglobal(S* L, const char* n) { L->getfield(kGlobalsIndex, n); }
    static int checkstack(S*, int) { return 1; }
    static void replace(S* L, int i) { L->replace(i); }
    static void insert(S* L, int i) { L->insert(i); }
};

// ================================================================== game side
// What the game side keeps between sessions of one system: the globals it read (prefetched with the next START)
struct Learn { std::vector<std::string> globals; };

// A = Lua adapter on the real state (same static API as the ports use). One Server per session, on the thunk's stack:
// slots objs / rev hold the session's id <-> object maps (freed when the thunk returns).
template <class A> class Server {
public:
    using S = typename A::S;
    S* L;
    int objs = 0, rev = 0, helpers = 0;
    uint32_t nextId = 1, gid = 0;
    uint64_t errors = 0;
    size_t bfsBytes = 32768;   // per reply, beyond the asked table
    Learn* learn = nullptr;

    explicit Server(S* l, Learn* lr = nullptr) : L(l), learn(lr) {}

    // push the session slots; `out` = START blob: globals, args (stack 1..nargs), TL, GL
    void Begin(int nargs, std::vector<uint8_t>& out) {
        A::createtable(L, 0, 0); objs = A::gettop(L);
        A::createtable(L, 0, 0); rev = A::gettop(L);
        EnsureHelpers();
        Buf b;
        A::pushvalue(L, kGlobalsIndex); PutAt(b, A::gettop(L)); gid = lastId_; A::settop(L, -2);
        b.u32(static_cast<uint32_t>(nargs));
        std::vector<uint32_t> roots;
        for (int i = 1; i <= nargs; ++i) { PutAt(b, i); if (A::type(L, i) == 5) roots.push_back(lastId_); }
        Buf gl;
        uint32_t ng = 0;
        gl.u32(0);
        if (learn) {
            for (const std::string& k : learn->globals) {
                A::getfield(L, kGlobalsIndex, k.c_str());
                Buf v; PutAt(v, A::gettop(L));
                if (A::type(L, -1) == 5) roots.push_back(lastId_);
                A::settop(L, -2);
                gl.u8(V_STR); gl.bytes(k.data(), k.size()); gl.raw(v.b.data(), v.b.size());
                gsnap_[k] = std::move(v.b);
                ++ng;
            }
        }
        gl.set32(0, ng);
        Tables(b, roots, {});
        b.raw(gl.b.data(), gl.b.size());
        out = std::move(b.b);
    }
    // one request -> reply. Q_DONE: the results are pushed on top (count in `nres`), reply empty.
    std::vector<uint8_t> Handle(const std::vector<uint8_t>& req, bool& done, int& nres) {
        Rd r(req.data(), req.size());
        Buf out;
        done = false;
        ApplyLog(r);
        const uint8_t op = r.u8();
        if (op == Q_FETCH) {
            const uint32_t id = r.u32();
            PushId(id);
            const bool ok = A::type(L, -1) == 5;
            A::settop(L, -2);
            out.u8(ok ? 1 : 0);
            std::vector<uint32_t> roots;
            if (ok) roots.push_back(id);
            Tables(out, roots, roots);
        } else if (op == Q_INDEX) {
            const int base = A::gettop(L);
            A::rawgeti(L, helpers, 1);   // function(t, k) return t[k] end
            const Value t = PushV(r);
            const Value k = PushV(r);
            std::vector<uint32_t> roots;
            if (A::pcall(L, 2, 1) != 0) { ++errors; out.u8(0); out.u8(V_NIL); }
            else { out.u8(1); PutAt(out, A::gettop(L)); if (A::type(L, -1) == 5) roots.push_back(lastId_); }
            A::settop(L, base);
            if (t.t == V_TABLE && t.id == gid && k.t == V_STR) {
                gsnap_[*k.s] = std::vector<uint8_t>(out.b.begin() + 1, out.b.end());
                if (learn && learn->globals.size() < kLearnMax) {
                    bool have = false;
                    for (const std::string& g : learn->globals) if (g == *k.s) { have = true; break; }
                    if (!have) learn->globals.push_back(*k.s);
                }
            }
            Tables(out, roots, {});
        } else if (op == Q_NEXT) {
            const int base = A::gettop(L);
            PushV(r);
            const int t = A::gettop(L);
            PushV(r);
            if (A::type(L, t) == 5 && A::next(L, t)) { out.u8(1); PutAt(out, A::gettop(L) - 1); PutAt(out, A::gettop(L)); }
            else out.u8(0);
            A::settop(L, base);
        } else if (op == Q_CALL) {
            const int base = A::gettop(L);
            PushV(r);
            const uint32_t na = r.u32();
            for (uint32_t k = 0; k < na; ++k) PushV(r);
            const int nr = r.i32();
            const uint32_t nk = r.u32();
            std::unordered_set<uint32_t> keep;
            for (uint32_t k = 0; k < nk && !r.bad; ++k) keep.insert(r.u32());
            for (auto it = sent_.begin(); it != sent_.end();) it = keep.count(it->first) ? std::next(it) : sent_.erase(it);
            const int rc = A::pcall(L, static_cast<int>(na), nr);
            const int top = A::gettop(L);
            out.u8(rc == 0 ? 1 : 0);
            out.u32(static_cast<uint32_t>(top - base));
            std::vector<uint32_t> roots;
            for (int k = base + 1; k <= top; ++k) { PutAt(out, k); if (A::type(L, k) == 5) roots.push_back(lastId_); }
            A::settop(L, base);
            Changed(out, roots);
        } else if (op == Q_DONE) {
            const uint32_t n = r.u32();
            const int base = A::gettop(L);
            for (uint32_t k = 0; k < n; ++k) PushV(r);
            nres = static_cast<int>(A::gettop(L) - base);
            done = true;
        } else {
            ++errors;
        }
        if (r.bad) ++errors;
        return out.b;
    }

private:
    uint32_t lastId_ = 0;                                         // id of the last object PutAt wrote
    std::unordered_map<uint32_t, std::vector<uint8_t>> sent_;     // table id -> bytes the worker holds (empty: dirty)
    std::unordered_map<std::string, std::vector<uint8_t>> gsnap_; // global name -> value bytes the worker holds
    std::unordered_map<uint32_t, bool> meta_;                     // table id -> has a metatable

    void EnsureHelpers() {
        A::getglobal(L, "luaUltraSys64H");
        if (A::type(L, -1) != 5) {
            A::settop(L, -2);
            // helpers[1] = meta-aware get, [2] = meta-aware set, [3] = has a metatable (created once per Lua state)
            A::getglobal(L, "loadstring");
            A::pushstring(L, "return { function(t, k) return t[k] end, function(t, k, v) t[k] = v end, "
                             "function(t) return getmetatable(t) ~= nil end }");
            if (A::pcall(L, 1, 1) != 0 || A::type(L, -1) != 6 || A::pcall(L, 0, 1) != 0) { A::settop(L, -2); A::createtable(L, 0, 0); }
            A::pushvalue(L, -1);
            A::setfield(L, kGlobalsIndex, "luaUltraSys64H");
        }
        helpers = A::gettop(L);
    }
    bool HasMeta(int t) {
        A::rawgeti(L, helpers, 3);
        A::pushvalue(L, t);
        const bool ok = A::pcall(L, 1, 1) == 0 && A::toboolean(L, -1) != 0;
        A::settop(L, -2);
        return ok;
    }
    uint32_t IdOf(int i) {
        A::pushvalue(L, i);
        A::gettable(L, rev);   // rev has no metatable: raw
        uint32_t id = 0;
        if (A::type(L, -1) == 3) id = static_cast<uint32_t>(A::tonumber(L, -1));
        A::settop(L, -2);
        if (id) return id;
        id = nextId++;
        A::pushvalue(L, i); A::pushnumber(L, id); A::settable(L, rev);
        A::pushvalue(L, i); A::rawseti(L, objs, static_cast<int>(id));
        return id;
    }
    void PutAt(Buf& b, int i) {
        if (i < 0 && i > kGlobalsIndex) i = A::gettop(L) + 1 + i;
        const int ty = A::type(L, i);
        switch (ty) {
        case 0: b.u8(V_NIL); break;
        case 1: b.u8(A::toboolean(L, i) ? V_TRUE : V_FALSE); break;
        case 3: b.u8(V_NUM); b.f64(A::tonumber(L, i)); break;
        case 4: { size_t n = 0; const char* s = A::tolstring(L, i, &n); b.u8(V_STR); b.bytes(s, n); break; }
        default: {
            const uint8_t tag = ty == 5 ? V_TABLE : ty == 6 ? V_FUNC : ty == 7 ? V_USER : ty == 2 ? V_LIGHT : V_THREAD;
            lastId_ = IdOf(i);
            b.u8(tag); b.u32(lastId_); break;
        }
        }
    }
    void PushId(uint32_t id) { A::rawgeti(L, objs, static_cast<int>(id)); }
    Value PushV(Rd& r) {
        Value v;
        v.t = r.u8();
        switch (v.t) {
        case V_FALSE: A::pushboolean(L, 0); break;
        case V_TRUE: A::pushboolean(L, 1); break;
        case V_NUM: v.n = r.f64(); A::pushnumber(L, v.n); break;
        case V_STR: { v.s = std::make_shared<std::string>(r.str()); A::pushstring(L, v.s->c_str()); break; }
        case V_TABLE: case V_FUNC: case V_USER: case V_LIGHT: case V_THREAD: v.id = r.u32(); PushId(v.id); break;
        default: v.t = V_NIL; A::pushnil(L); break;
        }
        return v;
    }
    // encode table `id` (on top of the stack) as TL entry body: meta, len, nent, entries; child table ids -> kids
    void Encode(Buf& b, int t, uint32_t id, std::vector<uint32_t>* kids) {
        auto m = meta_.find(id);   // once per table per session (no setmetatable inside the scripts' calls)
        if (m == meta_.end()) m = meta_.emplace(id, HasMeta(t)).first;
        b.u8(m->second ? 1 : 0);
        b.u32(static_cast<uint32_t>(A::objlen(L, t)));
        const size_t cntAt = b.b.size();
        b.u32(0);
        uint32_t n = 0;
        A::pushnil(L);
        while (A::next(L, t)) {
            const int top = A::gettop(L);
            PutAt(b, top - 1);
            if (kids && A::type(L, top - 1) == 5) kids->push_back(lastId_);
            PutAt(b, top);
            if (kids && A::type(L, top) == 5) kids->push_back(lastId_);
            A::settop(L, top - 1);
            ++n;
        }
        b.set32(cntAt, n);
    }
    // TL of `roots` (always, if `force` lists them) + what is reachable from them that the worker does not hold, breadth
    // first, while the reply stays under bfsBytes
    void Tables(Buf& out, const std::vector<uint32_t>& roots, const std::vector<uint32_t>& force) {
        const size_t cntAt = out.b.size();
        out.u32(0);
        const size_t start = out.b.size();
        uint32_t n = 0;
        std::vector<uint32_t> queue(roots.begin(), roots.end());
        std::unordered_set<uint32_t> seen;
        for (size_t qi = 0; qi < queue.size(); ++qi) {
            const uint32_t id = queue[qi];
            if (id == gid || !seen.insert(id).second) continue;
            bool forced = false;
            for (uint32_t f : force) if (f == id) forced = true;
            if (!forced && (sent_.count(id) || out.b.size() - start > bfsBytes)) continue;
            PushId(id);
            const int t = A::gettop(L);
            if (A::type(L, t) != 5) { A::settop(L, t - 1); continue; }
            Buf body;
            std::vector<uint32_t> kids;
            Encode(body, t, id, &kids);
            A::settop(L, t - 1);
            out.u32(id);
            out.raw(body.b.data(), body.b.size());
            sent_[id] = std::move(body.b);
            ++n;
            queue.insert(queue.end(), kids.begin(), kids.end());
        }
        out.set32(cntAt, n);
    }
    // after a CALL: TL of the held tables whose bytes changed (+ reachable from the results), GL of changed globals
    void Changed(Buf& out, const std::vector<uint32_t>& roots) {
        const size_t cntAt = out.b.size();
        out.u32(0);
        uint32_t n = 0;
        std::vector<uint32_t> kidsAll;
        for (auto& kv : sent_) {
            PushId(kv.first);
            const int t = A::gettop(L);
            if (A::type(L, t) != 5) { A::settop(L, t - 1); continue; }
            Buf body;
            Encode(body, t, kv.first, nullptr);
            A::settop(L, t - 1);
            if (body.b == kv.second) continue;
            out.u32(kv.first);
            out.raw(body.b.data(), body.b.size());
            kv.second = std::move(body.b);
            ++n;
        }
        out.set32(cntAt, n);
        // the results' tables (and theirs) the worker does not hold: a second TL merged into the first by the reader
        Buf more;
        Tables(more, roots, {});
        uint32_t m = 0;
        std::memcpy(&m, more.b.data(), 4);
        out.set32(cntAt, n + m);
        out.raw(more.b.data() + 4, more.b.size() - 4);
        Buf gl;
        uint32_t ng = 0;
        gl.u32(0);
        for (auto& kv : gsnap_) {
            A::getfield(L, kGlobalsIndex, kv.first.c_str());
            Buf v; PutAt(v, A::gettop(L));
            A::settop(L, -2);
            if (v.b == kv.second) continue;
            gl.u8(V_STR); gl.bytes(kv.first.data(), kv.first.size()); gl.raw(v.b.data(), v.b.size());
            kv.second = std::move(v.b);
            ++ng;
        }
        gl.set32(0, ng);
        out.raw(gl.b.data(), gl.b.size());
    }
    void Dirty(const Value& t, const Value& k) {
        if (t.t != V_TABLE) return;
        if (t.id == gid) { if (k.t == V_STR) { auto it = gsnap_.find(*k.s); if (it != gsnap_.end()) it->second.clear(); } return; }
        auto it = sent_.find(t.id);
        if (it != sent_.end()) it->second.clear();
    }
    void ApplyLog(Rd& r) {
        const uint32_t n = r.u32();
        for (uint32_t k = 0; k < n && !r.bad; ++k) {
            const uint8_t kind = r.u8();
            const int base = A::gettop(L);
            if (kind == WL_NEWT) {
                const uint32_t id = r.u32();
                A::createtable(L, 0, 0);
                const int t = A::gettop(L);
                A::pushvalue(L, t); A::rawseti(L, objs, static_cast<int>(id));
                A::pushvalue(L, t); A::pushnumber(L, id); A::settable(L, rev);
                sent_[id].clear();   // the worker holds it (written below): resent after a call
            } else if (kind == WL_SET) {
                A::rawgeti(L, helpers, 2);
                const Value t = PushV(r);
                const Value key = PushV(r);
                PushV(r);
                Dirty(t, key);
                if (A::pcall(L, 3, 0) != 0) ++errors;
            } else if (kind == WL_RAWSETI) {
                const Value t = PushV(r);
                const int ti = A::gettop(L);
                const int i = r.i32();
                PushV(r);
                Dirty(t, Value());
                if (A::type(L, ti) == 5) A::rawseti(L, ti, i); else ++errors;
            } else {
                ++errors;
                r.bad = true;
            }
            A::settop(L, base);
        }
    }
};

// game side, after DONE: move the results (pushed above the session slots) down to nargs+1.., return their count
template <class A> int Finish(typename A::S* L, int nargs, int sessTop, int nres) {
    for (int k = 0; k < nres; ++k) { A::pushvalue(L, sessTop + 1 + k); A::replace(L, nargs + 1 + k); }
    A::settop(L, nargs + nres);
    return nres;
}

}  // namespace luasys64
