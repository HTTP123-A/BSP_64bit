// new_functions.h - Lua functions that the game does not have. They appear in scripts as Ultra.Name when [lua_cpp] enabled=1.
//
// HOW TO ADD ONE
//  1. Write it here, like distance() below.
//       arguments (0 = the first):   call.unit(0)  call.number(1)  call.integer(1)  call.boolean(1)  call.count()     const TextArgument text(call, 1)
//                                    a unit that is gone is nullptr: test it. A missing number is 0.
//       results:                     call.push(number / true / integer)   call.pushNil()   LuaTable table(call); table.set(...)
//       units:                       fields of Unit, Ship, Squadron ... in game_types.h;  position(unit)  isKind(unit, kShip)  unit->isActive()
//       functions of the game:       game_calls.h; a missing one gets its line there, not here
//  2. Add one line to new_functions.inc:     LUA_NEW("Name", name)
//  3. In the script:                         if Ultra and Ultra.Name then x = Ultra.Name(unit, 5) end      (so it also runs when the switch is off)
// Keep no LuaValue, no LuaTable and no pointer to a unit longer than the call: units die.
//
// HOW TO REPLACE ONE OF THE GAME: write it in script_bindings.h and add   GUI_ROW(0xADDRESS, "exe", name, "Lua_Name", eax)   to script_bindings.inc
// ("lua_lift" instead of "exe" when the machine translation has it), then run the test and tools/harness/gui_tables.py (FUZZ_MODULE=lua_cpp).
#pragma once
#include "lua_types.h"
#include <cmath>

namespace lua_cpp::new_functions {
// Ultra.Distance(unitA, unitB): metres between two units on the map (height left out); nil when one of them is gone
inline int32_t __fastcall distance(LuaState* L, Edx) {
    BindingCall call(L);
    Unit* const a = call.unit(0);
    Unit* const b = call.unit(1);
    if (a == nullptr || b == nullptr) {
        call.pushNil();
    } else {
        const Vec3 from = position(a), to = position(b);
        call.push(std::hypot(to.x - from.x, to.z - from.z));
    }
    return call.results();
}
}  // namespace lua_cpp::new_functions
