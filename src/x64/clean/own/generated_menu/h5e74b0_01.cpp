// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h5e74b0_calls.h"

namespace game::h5e74b0 {
namespace {
// 5E74B0
bool MainMenu_CheckLiveConnection() {
    if (!callVirtual<bool>(g_F8A2FC.get(), 5)) {
        String string4{};
        exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
        String string3{};
        exe::NativeString_Assign(&string3, kText_FE_multi_cablelost_live);
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 2, &string3, 2, 0, 0, &string4, 0, 0, string.length, string.characters, 1);
        string3.destroy();
        string4.destroy();
        return false;
    }
    callVirtual(g_F8A2FC.get(), 104, {1});
    g_F8A2FC->field_4D = 0;
    callVirtual(g_F8A2FC.get(), 53, {1});
    Object_4* table = pointer<Object_4>(g_F8A2FC->table);
    const s32 result = exe::function_4BC830();
    call(u32(table->field_E0), g_F8A2FC, {result});
    auto* result2 = callVirtual<Object_5*>(g_F8A2FC.get(), 32);
    auto* child_4 = result2->field_4.get();
    auto* child_42 = (*child_4).get();
    if (addressOf(child_42) == addressOf(child_4)) call(::game::exe::fn::crt::invalidParameter, 0);   // 5E760F: the checked iterator (*begin() of an empty list) stops the game
    const s32 value_2C = child_42->field_2C;
    auto* object = as<Object_9>(&g_E188A8->profile);
    object->field_48 = child_42->field_28;
    object->field_4C = value_2C;
    g_E188A8->field_6A9 = 0;
    g_E188A8->field_6A8 = child_42->field_38;
    String string2{};
    exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
    exe::PlayerProfile_SetDisplayName(&g_E188A8->profile, &string2);
    string2.destroy();
    exe::Game_RequestState(g_E188A8, 6);
    exe::Game_RequestState(g_E188A8, 7);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenu_CheckLiveConnection), "auto_menu", "MainMenu_CheckLiveConnection", GAME_STDCALL(MainMenu_CheckLiveConnection)},
};
const bool installed = install(rows);
}  // namespace
}
