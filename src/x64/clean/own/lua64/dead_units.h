// dead_units.h - a script function that is given a unit which is gone. Part of own/lua64.cpp (it uses that file's Lua).
// Mission scripts keep the tables of their units. When a unit has left the game its table stays: Dead = true, and the object behind Ptr is gone. Most of the
// game's script functions take the object of their unit without asking whether there is one and then read through address 0 (the exe as well; its scripts were
// tuned until it no longer showed). Here, at the one place where Lua calls the game, such a call does nothing and gives the script an answer it can go on with:
// 0 for a number, false for a yes or no, an empty table for a list, else nothing (nil). These are the answers of our own versions in own/script.
// The table dead_units.inc = every function and argument that cannot do without the object. It is made from a run of the exe's functions with such a unit
// (tests/dead_units/make.py), not from crashes that were met; a function that asks by itself is not in it and still runs.
#pragma once

enum class GoneAnswer : unsigned char { nothing, zero, no, list };
struct GoneRow { u32 function; unsigned arguments; GoneAnswer answer; const char* name; };      // arguments: bit 0 = the first
static constexpr GoneRow kGone[] = {
#include "dead_units.inc"
};
static constexpr u32 kGoneFirst = 0x88B000, kGoneEnd = 0x94D000;                // all script functions lie here, at multiples of 16
static constexpr auto kGoneAt = [] {                                          // address -> row + 1: the question costs one read for each call from a script
    struct { unsigned short row[(kGoneEnd - kGoneFirst) >> 4]; } t{};
    for (unsigned i = 0; i < std::size(kGone); ++i) t.row[(kGone[i].function - kGoneFirst) >> 4] = static_cast<unsigned short>(i + 1);
    return t;
}();

// the table of a unit without its object: Ptr finds none, or there is no Ptr and the table says Dead. A place {x, y, z} is no such table
static bool isGoneUnit(lua_State* L, int argument) {
    if (lua_type(L, argument) != LUA_TTABLE) return false;
    lua_pushliteral(L, "Dead"); lua_rawget(L, argument);
    lua_pushliteral(L, "Ptr"); lua_rawget(L, argument);
    const bool isDead = lua_toboolean(L, -2) != 0, isPointer = lua_type(L, -1) == LUA_TLIGHTUSERDATA, isNil = lua_type(L, -1) == LUA_TNIL;
    const u32 word = isPointer ? static_cast<u32>(reinterpret_cast<uintptr_t>(lua_touserdata(L, -1))) : 0;
    lua_pop(L, 2);
    if (isPointer) return word == 0 || (script::hasObject && !script::hasObject(word));
    return isNil && isDead;
}
// true: the call is done, *results values are on the stack
static bool answersForGoneUnit(lua_State* L, u32 function, int* results) {
    const u32 k = (function - kGoneFirst) >> 4;
    if (k >= std::size(kGoneAt.row) || kGoneAt.row[k] == 0) return false;
    const unsigned at = kGoneAt.row[k] - 1u;
    const GoneRow& row = kGone[at];
    if (row.function != function) return false;
    int argument = 1;
    for (unsigned bits = row.arguments; bits; bits >>= 1, ++argument) {
        if (!(bits & 1) || !isGoneUnit(L, argument)) continue;
        static bool said[std::size(kGone)];
        if (!said[at]) { said[at] = true; x32::glog("lua: %s: argument %d is a unit that is gone, the call does nothing (said once)", row.name, argument); }
        *results = row.answer != GoneAnswer::nothing;
        if (row.answer == GoneAnswer::zero) lua_pushinteger(L, 0);
        else if (row.answer == GoneAnswer::no) lua_pushboolean(L, 0);
        else if (row.answer == GoneAnswer::list) lua_createtable(L, 0, 0);
        return true;
    }
    return false;
}
