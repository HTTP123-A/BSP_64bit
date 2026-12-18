// vdr_walk.h - B10 REPLACE: read DeviceClass[id] from the game's Lua heap without calling Lua (claude2
// b10_class_replace, 09/12/2026). CHUA THU trong game. x86 (32-bit pointers in the Lua structures).
//
// Same walker as MOD\migrate\b10\vehicle_device\adapter32\vdclass.cpp (checked there against lua_next on a real
// Lua 5.1.5 x86 heap: 4900+ rows, identical bytes), with the lua_State chain fixed as found by
// review_shadow_ai_load_new (tests\vd_luastate_proof.py): 0x443090 does `lea ecx,[world+1A0Ch]; call B67980`, i.e.
// world+1A0Ch is an embedded LuaStateOwner whose +4 is the lua_State*: L = [[0xE188A8] + 1A10h]. The old chain
// [[world+1A0Ch]+4] read no row at all in game.
//
// Lua 5.1 layout of the exe: globals TValue at L+48h (tt at +50h); TValue 16 bytes (value +0, tt +8); Table:
// metatable +8, array +0Ch, node +10h, lsizenode +7, sizearray +1Ch; Node 32 bytes (val +0, key +10h, key tt +18h);
// TString len +0Ch, chars +10h. next() order: array part 1..sizearray, then nodes 0..2^lsizenode-1.
// Mem: static bool Copy(void* dst, uint32_t src, uint32_t n) (false = unreadable; the DLL uses SEH).
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>

namespace vdr {

constexpr uint32_t kRowMaxBytes = 4u << 20;

template <class Mem> struct Walker {
    std::vector<uint8_t>& o;
    int budget = 200000;
    uint32_t path[24];
    int depth = 0;
    bool bad = false;   // unreadable memory or limits
    bool mt = false;    // a metatable somewhere in the row

    uint32_t RU(uint32_t a) { uint32_t v = 0; if (!Mem::Copy(&v, a, 4)) bad = true; return v; }
    void U8(uint8_t v) { o.push_back(v); }
    void U32(uint32_t v) { const uint8_t* p = reinterpret_cast<const uint8_t*>(&v); o.insert(o.end(), p, p + 4); }
    void Raw(uint32_t a, uint32_t n) {
        const size_t at = o.size();
        o.resize(at + n);
        if (n && !Mem::Copy(o.data() + at, a, n)) bad = true;
    }
    bool Full() { if (o.size() > kRowMaxBytes) bad = true; return bad; }
    void Str(uint32_t ts) {
        const uint32_t len = RU(ts + 0xC);
        if (bad || len > (1u << 20)) { bad = true; U32(0); return; }
        U32(len);
        Raw(ts + 0x10, len);
    }
    void Value(uint32_t tv) {
        const uint32_t tt = RU(tv + 8);
        if (bad || Full()) { U8(0); return; }
        switch (tt) {
        case 0: U8(0); break;
        case 1: U8(1); U8(RU(tv) ? 1 : 0); break;
        case 3: { U8(3); Raw(tv, 8); break; }
        case 4: U8(4); Str(RU(tv)); break;
        case 5: Table(RU(tv)); break;
        default: U8(uint8_t(tt)); break;
        }
    }
    void Table(uint32_t t) {
        for (int i = 0; i < depth; ++i)
            if (path[i] == t) { U8(0xFE); bad = true; return; }
        if (depth >= 24) { U8(0xFE); bad = true; return; }
        const uint32_t meta = RU(t + 8), arr = RU(t + 0xC), node = RU(t + 0x10), sizearray = RU(t + 0x1C);
        uint8_t lsz = 0;
        if (!Mem::Copy(&lsz, t + 7, 1)) bad = true;
        if (bad || sizearray > (1u << 20) || lsz > 20) { U8(0xFE); bad = true; return; }
        if (meta) mt = true;
        U8(5);
        U8(meta ? 1 : 0);
        const size_t countAt = o.size();
        U32(0);
        uint32_t count = 0;
        path[depth++] = t;
        for (uint32_t i = 0; i < sizearray && !bad; ++i) {   // array part: keys 1..sizearray
            const uint32_t tv = arr + 16 * i;
            if (RU(tv + 8) == 0) continue;
            if (--budget < 0) { bad = true; break; }
            U8(3);
            const double k = double(i) + 1.0;
            const uint8_t* kp = reinterpret_cast<const uint8_t*>(&k);
            o.insert(o.end(), kp, kp + 8);
            Value(tv);
            ++count;
        }
        const uint32_t nn = 1u << lsz;
        for (uint32_t i = 0; i < nn && !bad; ++i) {   // hash part in node order (luaH_next)
            const uint32_t nd = node + 32 * i;
            if (RU(nd + 8) == 0) continue;              // nil value: next() skips it
            if (--budget < 0) { bad = true; break; }
            Value(nd + 0x10);                           // TKey: value +0, tt +8 (same as a TValue)
            Value(nd);
            ++count;
        }
        --depth;
        std::memcpy(o.data() + countAt, &count, 4);
    }
};

template <class Mem> uint32_t FindStrKey(uint32_t t, const char* key, bool* ok) {
    auto RU = [&](uint32_t a) { uint32_t v = 0; if (!Mem::Copy(&v, a, 4)) *ok = false; return v; };
    const uint32_t klen = uint32_t(std::strlen(key)), node = RU(t + 0x10);
    uint8_t lsz = 0;
    if (!Mem::Copy(&lsz, t + 7, 1) || lsz > 24) { *ok = false; return 0; }
    for (uint32_t i = 0, nn = 1u << lsz; i < nn && *ok; ++i) {
        const uint32_t nd = node + 32 * i;
        if (RU(nd + 0x18) != 4) continue;
        const uint32_t ts = RU(nd + 0x10);
        if (RU(ts + 0xC) != klen) continue;
        char tmp[64];
        if (klen < sizeof tmp && Mem::Copy(tmp, ts + 0x10, klen) && !std::memcmp(tmp, key, klen)) return nd;
    }
    return 0;
}
template <class Mem> uint32_t FindNumKey(uint32_t t, double key, bool* ok) {
    auto RU = [&](uint32_t a) { uint32_t v = 0; if (!Mem::Copy(&v, a, 4)) *ok = false; return v; };
    const uint32_t arr = RU(t + 0xC), sizearray = RU(t + 0x1C), node = RU(t + 0x10);
    if (key >= 1.0 && key <= double(sizearray) && key == double(int64_t(key))) return arr + 16 * (uint32_t(key) - 1);
    uint8_t lsz = 0;
    if (!Mem::Copy(&lsz, t + 7, 1) || lsz > 24) { *ok = false; return 0; }
    for (uint32_t i = 0, nn = 1u << lsz; i < nn && *ok; ++i) {
        const uint32_t nd = node + 32 * i;
        if (RU(nd + 0x18) != 3) continue;
        double d = 0;
        if (Mem::Copy(&d, nd + 0x10, 8) && d == key) return nd;
    }
    return 0;
}

enum RowStatus : uint8_t { ROW_OK = 0, ROW_NO_STATE = 1, ROW_NO_GLOBALS = 2, ROW_NO_TABLE = 3, ROW_LIMITS = 4, ROW_NIL = 5 };

// DeviceClass[id] of lua_State L -> row bytes (vdr_core.h RowReader encoding). ROW_NIL: the value is nil.
template <class Mem> RowStatus SerializeRow(uint32_t L, int32_t id, std::vector<uint8_t>& out, bool* meta) {
    out.clear();
    *meta = false;
    bool ok = true;
    auto RU = [&](uint32_t a) { uint32_t v = 0; if (!Mem::Copy(&v, a, 4)) ok = false; return v; };
    if (!L) return ROW_NO_STATE;
    if (RU(L + 0x50) != 5 || !ok) return ROW_NO_GLOBALS;
    const uint32_t G = RU(L + 0x48);
    const uint32_t dcNode = FindStrKey<Mem>(G, "DeviceClass", &ok);
    if (!ok || !dcNode || RU(dcNode + 8) != 5) return ROW_NO_TABLE;
    const uint32_t dc = RU(dcNode);
    const uint32_t tv = FindNumKey<Mem>(dc, double(id), &ok);
    if (!ok) return ROW_LIMITS;
    if (!tv || RU(tv + 8) == 0) return ROW_NIL;
    Walker<Mem> w{out};
    w.Value(tv);
    *meta = w.mt;
    return (w.bad || !ok) ? ROW_LIMITS : ROW_OK;
}

// L of the game: [[0xE188A8] + 1A10h] (worldPtr: the selftest points it at its own block)
template <class Mem> uint32_t GameLuaState(uint32_t worldPtr = ::game::exe::var::theGame) {
    uint32_t world = 0, L = 0;
    if (!Mem::Copy(&world, worldPtr, 4) || !world) return 0;
    if (!Mem::Copy(&L, world + 0x1A10u, 4)) return 0;
    return L;
}

}  // namespace vdr
