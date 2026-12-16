// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h585810_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h585810 {
namespace {
// 585810
bool MainMenu_CheckAccountGate(MainMenu* self) {
    const s32 value = u8(addressOf(self));
    const bool isLiveEnabledAccount = exe::XenonSystemManager_IsLiveEnabledAccount(g_F8ABE8);
    auto* xenonSystemManager = g_F8ABE8.get();
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    s32 length2{};
    char* characters{};
    if (!isLiveEnabledAccount) {
        if (!exe::XenonSystemManager_HasSelectedUser(xenonSystemManager)) {
            exe::NativeString_Assign(&string5, s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string4, kText_FE_xbox_xsm_requiresprofile);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton, 2, &string4, 2, 0, 0, &string5, 0, 0, string.length, string.characters, 1);
            string4.destroy();
            characters = string5.characters.get();
            if (characters) {
                length2 = string5.length;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
            }
            return false;
        }
        exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string3, kText_FE_pc_xsm_requiresmembership);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton2, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, 1);
    }
    else {
        if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2) {
            if (u8(value) == 0 || exe::Platform_SelectedUserLiveByte()) return true;
            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string2, kText_FE_pc_xsm_requiresmultiprivilege);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton3, 2, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
            string2.destroy();
            characters = string3.characters.get();
            if (characters) {
                length2 = string3.length;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
            }
            return false;
        }
        exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string3, kText_FE_pc_xsm_requireslive);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton4, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, 1);
    }
    string3.destroy();
    characters = string2.characters.get();
    if (characters) {
        length2 = string2.length;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_MainMenu_CheckAccountGate), "auto_menu", "MainMenu_CheckAccountGate", GAME_MEMBER(MainMenu_CheckAccountGate)},
};
extern "C" const x32::Fn k3a_00585810 = GAME_MEMBER(MainMenu_CheckAccountGate); extern "C" void k3_00585810(x32::Cpu& c) { k3a_00585810(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
