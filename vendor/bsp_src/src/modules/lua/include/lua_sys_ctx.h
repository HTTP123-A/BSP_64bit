// B4 lua-cpp (08/12): helpers to port Lua 5.1 code to C++ 1:1 on the SAME Lua state (state stays in Lua tables, every
// engine call goes through the Lua global with pcall, iteration order = lua_next = pairs).
// A = Lua API adapter (static functions, see the list below). The DLL's adapter calls the exe's Lua 5.1 by address
// (__fastcall build, lua51.h), the offline test's adapter calls real Lua 5.1.5. Values are absolute stack indices.
// A Lua error that the Lua code would raise (a direct call failing, indexing a non-table) becomes a C++ LuaErr that the
// entry point catches; the entry returns the message and a 2-line Lua shim re-raises it (error(e, 0)), so the caller's
// pcall sees the same message. No Lua error (longjmp) is ever raised through C++ frames.
//
// Adapter: using S; gettop settop type tonumber toboolean tolstring(L,i,&len) pushnil pushnumber pushboolean
//          pushstring pushvalue getfield setfield gettable settable rawgeti rawseti rawequal next createtable objlen
//          pcall(L, nargs, nres) (errfunc 0) getglobal(L, name) checkstack replace insert; using Arith = ArithPC24 | ArithDouble
#pragma once
#include <cstdio>
#include <string>
#include <initializer_list>
#include <cmath>
#include "lua_bind_core.h"

namespace luasys {

// Arithmetic of the Lua being replaced. The exe's Lua VM computes on the x87 with PC24 (see lua_bind_core.h):
// ArithPC24 reproduces it bit for bit. ArithDouble = a Lua built for SSE / x64 (plain IEEE double).
struct ArithPC24 {
    static double Add(double a, double b) { return luabind::Add24(a, b); }
    static double Sub(double a, double b) { return luabind::Sub24(a, b); }
    static double Mul(double a, double b) { return luabind::Mul24(a, b); }
    static double Div(double a, double b) { return luabind::Div24(a, b); }
    static double Sqrt(double a) { return luabind::Sqrt24(a); }
};
struct ArithDouble {
    static double Add(double a, double b) { return a + b; }
    static double Sub(double a, double b) { return a - b; }
    static double Mul(double a, double b) { return a * b; }
    static double Div(double a, double b) { return a / b; }
    static double Sqrt(double a) { return std::sqrt(a); }
};

struct LuaErr { std::string msg; };

template <class A> struct Ctx {
    using S = typename A::S;
    static constexpr int kNil = 0, kBool = 1, kLight = 2, kNumber = 3, kString = 4, kTable = 5, kFunction = 6, kUser = 7;
    S* L;
    explicit Ctx(S* l) : L(l) {}

    int Top() { return A::gettop(L); }
    void SetTop(int t) { A::settop(L, t); }
    int Type(int i) { return A::type(L, i); }
    bool IsNil(int i) { return Type(i) == kNil; }
    bool Truthy(int i) { return A::toboolean(L, i) != 0; }
    [[noreturn]] void Raise(const std::string& m) { throw LuaErr{m}; }

    int PushNil() { A::pushnil(L); return Top(); }
    int PushNum(double v) { A::pushnumber(L, v); return Top(); }
    int PushBool(bool b) { A::pushboolean(L, b ? 1 : 0); return Top(); }
    int PushStr(const std::string& s) { A::pushstring(L, s.c_str()); return Top(); }
    int Push(int i) { A::pushvalue(L, i); return Top(); }
    int NewTable(int narr = 0, int nrec = 0) { A::createtable(L, narr, nrec); return Top(); }
    int Global(const char* n) { A::getglobal(L, n); return Top(); }

    void NeedIndexable(int t, const char* what) {
        const int ty = Type(t);
        if (ty != kTable && ty != kUser) Raise(std::string("attempt to index ") + what);   // text differs from Lua's
    }
    int Field(int t, const char* k) { NeedIndexable(t, k); A::getfield(L, t, k); return Top(); }   // t.k (metamethods)
    int Index(int t, int key) { NeedIndexable(t, "[]"); A::pushvalue(L, key); A::gettable(L, t); return Top(); }   // t[key]
    int IndexNum(int t, double key) { NeedIndexable(t, "[n]"); A::pushnumber(L, key); A::gettable(L, t); return Top(); }
    void SetField(int t, const char* k, int v) { NeedIndexable(t, k); A::pushvalue(L, v); A::setfield(L, t, k); }
    void SetFieldNum(int t, const char* k, double v) { NeedIndexable(t, k); A::pushnumber(L, v); A::setfield(L, t, k); }
    void SetFieldBool(int t, const char* k, bool v) { NeedIndexable(t, k); A::pushboolean(L, v); A::setfield(L, t, k); }
    void SetFieldNil(int t, const char* k) { NeedIndexable(t, k); A::pushnil(L); A::setfield(L, t, k); }
    void SetIndex(int t, int key, int v) { NeedIndexable(t, "[]="); A::pushvalue(L, key); A::pushvalue(L, v); A::settable(L, t); }
    void SetGlobal(const char* n, int v) { A::pushvalue(L, v); A::setfield(L, -10002, n); }   // LUA_GLOBALSINDEX

    // arithmetic operand: number, or a string Lua would coerce
    double Num(int i) {
        const int ty = Type(i);
        if (ty == kNumber) return A::tonumber(L, i);
        if (ty == kString) {
            const double v = A::tonumber(L, i);
            if (v != 0 || IsZeroString(i)) return v;
        }
        Raise("attempt to perform arithmetic on a non-number value");
    }
    bool IsZeroString(int i) {   // tonumber returns 0 for "0" and for non-numbers: tell them apart
        const char* s = A::tolstring(L, i, nullptr);
        double d = 0;
        char c;
        return s && std::sscanf(s, " %lf %c", &d, &c) == 1;
    }
    // Lua's "==" for the values used here (numbers, strings, booleans, tables without __eq): raw equality
    bool Eq(int a, int b) { return A::rawequal(L, a, b) != 0; }

    // Lua number -> string as the VM concatenates (LUAI_NUMFFORMAT "%.14g")
    static std::string NumStr(double v) {
        char b[64];
        std::snprintf(b, sizeof b, "%.14g", v);
        return b;
    }
    std::string ConcatPiece(int i) {   // a value used in ".." (string or number, else Lua raises)
        const int ty = Type(i);
        if (ty == kNumber) return NumStr(A::tonumber(L, i));
        if (ty == kString) { size_t n = 0; const char* s = A::tolstring(L, i, &n); return std::string(s, n); }
        Raise("attempt to concatenate a non-string value");
    }
    std::string ToString(int i) {   // tostring(v) through the Lua global (exact text, incl. tables / booleans / nil)
        const int top = Top();
        Global("tostring");
        Push(i);
        if (A::pcall(L, 1, 1) != 0) { std::string m = ConcatPieceSafe(-1); SetTop(top); Raise(m); }
        size_t n = 0;
        const char* s = A::tolstring(L, -1, &n);
        std::string r = s ? std::string(s, n) : std::string("?");
        SetTop(top);
        return r;
    }
    std::string ConcatPieceSafe(int i) { size_t n = 0; const char* s = A::tolstring(L, i, &n); return s ? std::string(s, n) : "?"; }

    // f(args): Lua direct call. Results pushed (nres), index of the first returned; an error -> LuaErr (as Lua would raise)
    int Call(const char* fn, std::initializer_list<int> args, int nres) {
        const int base = Top();
        Global(fn);
        for (int a : args) Push(a);
        if (A::pcall(L, static_cast<int>(args.size()), nres) != 0) {
            std::string m = ConcatPieceSafe(-1);
            SetTop(base);
            Raise(m);
        }
        return base + 1;
    }
    // same for a function value already on the stack (e.g. math.rad, string.format fetched with Field)
    int CallAt(int f, std::initializer_list<int> args, int nres) {
        const int base = Top();
        Push(f);
        for (int a : args) Push(a);
        if (A::pcall(L, static_cast<int>(args.size()), nres) != 0) {
            std::string m = ConcatPieceSafe(-1);
            SetTop(base);
            Raise(m);
        }
        return base + 1;
    }
    // pcall(f, args): ok + results (nres) or false + error message at the returned index
    bool PCall(const char* fn, std::initializer_list<int> args, int nres, int& first) {
        const int base = Top();
        Global(fn);
        for (int a : args) Push(a);
        const bool ok = A::pcall(L, static_cast<int>(args.size()), nres) == 0;
        first = base + 1;
        if (!ok) { /* message at base+1; pad like pcall would return (false, msg) */
            for (int i = 1; i < nres; ++i) PushNil();
        }
        return ok;
    }

    // table.getn / table.insert / table.remove of Lua 5.1 (ltablib.c: aux_getn = luaL_getn = lua_objlen)
    int Getn(int t) { if (Type(t) != kTable) Raise("table expected"); return static_cast<int>(A::objlen(L, t)); }
    void Insert(int t, int v) {   // tinsert(t, v): rawseti(t, n + 1)
        const int e = Getn(t) + 1;
        A::pushvalue(L, v);
        A::rawseti(L, t, e);
    }
    void Remove(int t, int pos) {   // tremove(t, pos) (result dropped)
        const int e = Getn(t);
        if (e == 0) return;
        const int top = Top();
        A::rawgeti(L, t, pos);
        for (; pos < e; ++pos) { A::rawgeti(L, t, pos + 1); A::rawseti(L, t, pos); }
        A::pushnil(L);
        A::rawseti(L, t, e);
        SetTop(top);
    }
    int RawGeti(int t, int i) { A::rawgeti(L, t, i); return Top(); }

    // for k, v in pairs(t) do body(k, v) end ; body returns false to break. The stack above the key is reset each turn.
    template <class F> void Pairs(int t, F body) {
        if (Type(t) != kTable) Raise("bad argument #1 to 'pairs' (table expected)");
        const int base = Top();
        A::pushnil(L);
        while (A::next(L, t)) {
            const int k = Top() - 1, v = Top();
            const bool go = body(k, v);
            if (!go) { SetTop(base); return; }
            SetTop(k);
        }
        SetTop(base);
    }
    // for i, v in ipairs(t) (stops at the first nil)
    template <class F> void IPairs(int t, F body) {
        if (Type(t) != kTable) Raise("bad argument #1 to 'ipairs' (table expected)");
        const int base = Top();
        for (int i = 1;; ++i) {
            const int v = RawGeti(t, i);
            if (IsNil(v)) break;
            const bool go = body(i, v);
            SetTop(base);
            if (!go) break;
        }
        SetTop(base);
    }
};

// RAII stack reset (only around code that cannot longjmp: we never let Lua errors through)
template <class A> struct Keep {
    Ctx<A>& c;
    int top;
    explicit Keep(Ctx<A>& cc) : c(cc), top(cc.Top()) {}
    ~Keep() { c.SetTop(top); }
};

// entry wrapper: runs body; a LuaErr returns its message as 1 string result (the Lua shim raises it), else 0 results
template <class A, class F> int Entry(typename A::S* L, F body) {
    Ctx<A> c(L);
    const int top = c.Top();
    if (!A::checkstack(L, 200)) { A::pushstring(L, "stack overflow (C++ port)"); return 1; }
    std::string err;
    bool failed = false;
    try {
        body(c);
    } catch (const LuaErr& e) {
        err = e.msg;
        failed = true;
    }
    c.SetTop(top);
    if (!failed) return 0;
    A::pushstring(L, err.c_str());
    return 1;
}
}  // namespace luasys
