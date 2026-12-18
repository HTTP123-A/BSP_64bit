// Lua bridge: a global table "Ultra" with C++ functions in every Lua state of the game (MIGRATE_NEXT step 2, MSL).
// Hook: luaL_register 0xA6AA00 (called by every luaopen_*); right after the "math" library is opened, Ultra is
// registered too. Scripts test "if Ultra and Ultra.X then ... else <Lua version> end", so without the DLL (or with the
// feature off) the Lua code runs unchanged.
#pragma once
#include "lua51.h"

namespace ultra::luab {
void Add(const char* name, lua::CFunction fn);   // before Install()
void OnNewState(void (*fn)());                   // called when a new Lua state opens its libraries (reset per-mission data)
bool Install();                                  // hook luaL_register (once)
void Sandbox();                                  // before Install(): os.execute/os.exit/io.popen/package.loadlib -> logging stubs
long SandboxBlocked();                           // calls blocked so far
}  // namespace ultra::luab
