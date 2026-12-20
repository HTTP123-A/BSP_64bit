// lua_math.h - the numbers of the Lua library functions (math.cos, math.min ...) as the exe has them: DOUBLES on the x87 from luaL_checknumber to
// lua_pushnumber (fstp qword). DIFFS1219: the generated bodies kept them in floats, so a script got 24 of the 53 bits back.
#pragma once
#include "own/shared/k3_direct.h"
#include "own/auto/auto_support.h"

namespace game::lua_math {
inline double pop() {
    Cpu& c = cpu();
    const double value = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return value;
}
inline double check(Word state, Word index) {
    callRegistersVia<u32>(k3_00A6A5A0, ::game::exe::fn::other::luaL_checknumber, state, index);
    return pop();
}
inline double option(Word state, Word index, double otherwise) {
    callRegistersVia<u32>(k3_00A6A620, ::game::exe::fn::other::luaL_optnumber, state, index, {lowWord(otherwise), highWord(otherwise)});
    return pop();
}
// a _CI function of the game's C library: its numbers lie on the x87 (the last one on top), the result comes back there
inline double viaCrt(u32 function, std::initializer_list<double> numbers) {
    Cpu& c = cpu();
    for (const double number : numbers) {
        c.top = (c.top - 1) & 7;
        c.st[c.top] = number;
    }
    call(function, 0);
    return pop();
}
inline s32 push(Word state, double number) {
    callVia<s32>(k3_00A679D0, ::game::exe::fn::other::fn_A679D0, state, {lowWord(number), highWord(number)});
    return 1;
}
}  // namespace game::lua_math
