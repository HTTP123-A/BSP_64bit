// xscriptbd47b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscriptbd47b0e_calls.h"
#include "../auto/plain_support.h"

namespace game::xscriptbd47b0e {
namespace {
// BD47B0
LuaStateOwner* LuaStateOwner_ConstructBase(LuaStateOwner* self) {
    exe::SingletonLifetimeClient_Construct(self);
    self->ownsState = kTable_LuaStateOwner;
    self->state = 0;
    self->stackTop = 0;
    self->placeShift = 0;
    self->field_10 = 0;
    self->places = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_21 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_30 = 0;
    exe::LuaStateOwner_Construct(advance(self, 56));
    self->field_500 = 0;
    self->field_504 = 0;
    self->field_514 = 0;
    self->field_518 = 0;
    self->field_51C = 0;
    self->field_524 = 0;
    self->field_528 = 0;
    self->field_52C = 0;
    return self;
}

// BD7A40
s32 function_BD7A40(LuaObjectHolder* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    auto* object = &self->field_4;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), u32(value_8));
    LuaObject* luaObject = pointer<LuaObject>(value_8 - 20);
    checked::checkIteratorPoint(object, addressOf(luaObject));
    checked::checkIterator(addressOf(luaObject) < at<u32>(object, 8));
    return exe::LuaObject_SetTypedValue(luaObject, arg1, arg2, arg3, arg4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::storageBase), "auto_script", "LuaStateOwner_ConstructBase", GAME_MEMBER(LuaStateOwner_ConstructBase)},
    {EXE_ROW(fn::script::function_BD7A40), "auto_script", "function_BD7A40", GAME_MEMBER(function_BD7A40)},
};
const bool installed = install(rows);
}  // namespace
}
