// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h9481a0_calls.h"

namespace game::h9481a0 {
namespace {
// 9481A0
// the argument is a Lua table handed over by value: it belongs to this function
void SpawnRequest_ReadExcludeRadius(SpawnRequest* self, s32, s32, s32, s32, s32) {
    LuaObject& table = argumentObject<LuaObject>(1);
    if (!exe::LuaObject_IsNil(&table)) {
        LuaReader reader{};
        {
            OnGameStack<LuaObject, 20> copy;
            exe::LuaObject_CopyConstruct(copy.get(), &table);
            exe::LuaReader_Construct_placed(&reader, copy.get());
        }
        const auto read = [&](u32 name, float& value) { exe::LuaReader_ReadFieldOrDefault(&reader, 0, name, 2, &value, 2, value); };         // what the table does not say stays
        read(kText_ownHorizontal, self->ownHorizontal);
        read(kText_enemyHorizontal, self->enemyHorizontal);
        read(kText_ownVertical, self->ownVertical);
        read(kText_enemyVertical, self->enemyVertical);
        read(kText_formationHorizontal, self->formationHorizontal);
        self->ownHorizontalSquared = self->ownHorizontal * self->ownHorizontal;
        self->enemyHorizontalSquared = self->enemyHorizontal * self->enemyHorizontal;
        exe::LuaReader_DestroyStackInstance(&reader);
    }
    exe::LuaObject_Destruct(&table);
}

x32::Rep rows[] = {
    {0x9481A0, "auto_script", "SpawnRequest_ReadExcludeRadius", GAME_MEMBER(SpawnRequest_ReadExcludeRadius)},
};
const bool installed = install(rows);
}  // namespace
}
