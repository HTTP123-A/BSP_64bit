// MSL2 step 2a: C++ calls the game's own Lua bindings (GetPosition, EntityTurnToPosition, ...) through lua_pcall, so C++
// code can drive units with the engine's semantics before each binding is reversed. Never raises a Lua error: a failing
// call returns false and logs the message (first 50 only). Unit objects stay on the Lua stack / in Lua tables; C++ keeps ids.
#pragma once
#include "lua51.h"

namespace ultra::luac {
struct Vec3 { double x, y, z; };

int Abs(lua::State* L, int idx);                                    // stack index -> absolute (positive) index
bool PushGlobal(lua::State* L, const char* name);                   // pushes the global; false (nothing pushed) if not a function
bool CallGlobal(lua::State* L, const char* fn, int nargs, int nres); // fn(args already on top), results replace the args
bool ReadVec3(lua::State* L, int idx, Vec3& out);                   // table {x=,y=,z=} -> out (stack unchanged)
void PushVec3(lua::State* L, const Vec3& v);                        // new table {x=,y=,z=}
bool GetPosition(lua::State* L, int unitIdx, Vec3& out);           // GetPosition(unit)
bool TurnToPosition(lua::State* L, int unitIdx, const Vec3& p);     // EntityTurnToPosition(unit, p, true)
uint32_t Errors();
}  // namespace ultra::luac
