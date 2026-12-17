// by hand: fix_rest, 15.12.2026; the judge: proven
#include "spawn_request_read_exclude_radius_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::script_spawn_request_read_exclude_radius {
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
        read(game::exe::var::text::ownHorizontal, self->ownHorizontal);
        read(game::exe::var::text::enemyHorizontal, self->enemyHorizontal);
        read(game::exe::var::text::ownVertical, self->ownVertical);
        read(game::exe::var::text::enemyVertical, self->enemyVertical);
        read(game::exe::var::text::formationHorizontal, self->formationHorizontal);
        self->ownHorizontalSquared = self->ownHorizontal * self->ownHorizontal;
        self->enemyHorizontalSquared = self->enemyHorizontal * self->enemyHorizontal;
        exe::LuaReader_DestroyStackInstance(&reader);
    }
    exe::LuaObject_Destruct(&table);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SpawnRequest_ReadExcludeRadius), "script_spawn_request_read_exclude_radius", "SpawnRequest_ReadExcludeRadius", GAME_MEMBER(SpawnRequest_ReadExcludeRadius)},
};
extern "C" const x32::Fn k3a_009481A0 = GAME_MEMBER(SpawnRequest_ReadExcludeRadius); extern "C" void k3_009481A0(x32::Cpu& c) { k3a_009481A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
