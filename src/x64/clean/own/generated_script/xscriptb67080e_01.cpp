// xscriptb67080e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb67080e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb67080e {
namespace {
// B67080
void LuaObject_IterateFirst(LuaObject* self, Object_2* key, Object_2* value) {
    if (value->field_4 != 0) {
        exe::LuaStateOwner_ReleaseTrackedObject(value->luaStateOwner_0, value, value, value->field_8, 1);
        value->field_4 = 0;
    }
    if (key->field_4 != 0) {
        exe::LuaStateOwner_ReleaseTrackedObject(key->luaStateOwner_0, value, key, key->field_8, 1);
        key->field_4 = 0;
    }
    exe::lua_checkstack(self->words->state, 2);
    exe::function_A679C0(self->words->state);
    if (exe::lua_next(self->words->state, self->index) == 0) return;
    const s32 result = exe::function_A673D0(self->words->state);
    auto* words = self->words.get();
    const s32 value2 = result - 1;
    key->luaStateOwner_0.address = addressOf(words);
    key->field_4 = 2;
    key->field_8 = value2;
    key->field_10 = 1;
    const s32 value3 = words->placeShift + value2;
    exe::function_122F5E7(value3, words, value3, key);
    const s32 result2 = exe::function_A673D0(self->words->state);
    auto* words2 = self->words.get();
    value->luaStateOwner_0.address = addressOf(words2);
    value->field_4 = 2;
    value->field_8 = result2;
    value->field_10 = 1;
    const s32 value4 = words2->placeShift + result2;
    exe::function_122F5E7(value4, words2, value4, value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::firstPair), "auto_script", "LuaObject_IterateFirst", GAME_MEMBER(LuaObject_IterateFirst)},
};
extern "C" const x32::Fn k3a_00B67080 = GAME_MEMBER(LuaObject_IterateFirst); extern "C" void k3_00B67080(x32::Cpu& c) { k3a_00B67080(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
