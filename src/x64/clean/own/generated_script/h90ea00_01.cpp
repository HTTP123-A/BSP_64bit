// by hand: fix_network, 15.12.2026; the judge: weak
#include "h90ea00_calls.h"

namespace game::h90ea00 {
namespace {
// 90EA00
void MissionScoreRecord_PublishToLua(MissionScoreRecord* self) {
    struct { LuaObjectHolder part; u8 rest[16]; } luaObjectHolder_{};
    LuaObjectHolder& luaObjectHolder = luaObjectHolder_.part;
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObjectHolder.field_14);
    String string{};
    string.construct(pointer<char>(kText_scoring));
    exe::LuaObject_SetNil(&luaObjectHolder.field_14, &string);
    string.destroy();
    string.construct(pointer<char>(kText_scoring));
    exe::LuaObject_SetNewTable(&luaObjectHolder.field_14, &string);
    string.destroy();
    OnGameStack<Object_2, 20> local_;
    Object_2& local = *local_.get();
    exe::LuaObject_GetByName(&luaObjectHolder.field_14, &local, kText_scoring);
    exe::LuaObjectHolder_Construct_placed(&luaObjectHolder, &local);
    exe::MissionScoreRecord_WriteArchive(self, &luaObjectHolder);
    luaObjectHolder.field_0 = kTable_LuaObjectHolder;
    exe::LuaObjectVector_Tidy(&luaObjectHolder.field_4);
    luaObjectHolder.field_0 = kTable_PlayerProfile;
    exe::LuaObject_Destruct(&luaObjectHolder.field_14);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MissionScoreRecord_PublishToLua), "auto_script", "MissionScoreRecord_PublishToLua", GAME_MEMBER(MissionScoreRecord_PublishToLua)},
};
const bool installed = install(rows);
}  // namespace
}
