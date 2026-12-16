// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h803a40_calls.h"

namespace game::h803a40 {
namespace {
// 803A40
void leave(ReconTableScope& scope) {                                      // end of the scope: the table leaves the Lua stack
    scope.vtable00 = kTable_ReconTableScope;
    exe::lua_settop(scope.field_4->field_4, -2);
}

void ReconTables_Install() {
    auto* lua = g_E188A8->field_1A08->luaInstance_4.get();
    exe::LuaInstance_PushGlobalTableIfNil(lua, kText_recon);
    for (s32 party = 0; party < 3; ++party) {
        ReconTableScope table{};
        exe::ReconTableScope_ConstructIndexed(&table, lua, party);
        for (const u32 name : {kText_enemy, kText_neutral, kText_unknown, kText_own}) {
            ReconTableScope part{};
            exe::ReconTableScope_ConstructNamed(&part, lua, name);
            exe::ReconTables_InstallCategories();
            leave(part);
        }
        leave(table);
    }
    exe::LuaInstance_PopTable(lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ReconTables_Install), "auto_ships", "ReconTables_Install", GAME_STDCALL(ReconTables_Install)},
};
const bool installed = install(rows);
}  // namespace
}
