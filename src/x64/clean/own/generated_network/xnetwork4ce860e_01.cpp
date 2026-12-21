// xnetwork4ce860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4ce860e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4ce860e {
namespace {
// 4D19C0
bool function_4D19C0(Object_14* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x2AAAAAA)) exe::function_4CF790();
    const s32 result = exe::function_4B8B00(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 96 + result;
    return true;
}

// 4D4BB0
// to polish: 5 places without a name
void SessionMessageE4_Read(SessionMessageE4* self, s32 arg1) {
    struct { Object_17 part; u8 rest[3]; } local2_{};
    Object_17& local2 = local2_.part;
    at<s32>(&local2, 0) = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(at<s32>(&local2, 0) + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    auto* object = &self->field_18;
    exe::BitCursor_ReadUnsignedByte(bitCursor, object, 3);
    if (object->field_0 != 3) {
        exe::BitCursor_ReadUnsignedByte(bitCursor, advance(&self->field_18, 1), 4);
        return;
    }
    local2.field_0 = 0;
    exe::BitCursor_ReadUnsignedByte(bitCursor, &local2, 8);
    if (local2.field_0 != 0) {
        auto* length_error_std = &self->field_1C;
        struct { Object_19 part; u8 rest[4]; } local_{};
        Object_19& local = local_.part;
        s32 value{};
        do {
            exe::BitCursor_ReadQword(bitCursor, &local.field_8);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_10, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_14, 32);
            exe::BitCursor_ReadBoolean(bitCursor, &local.field_18);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_1C, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_20, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_24, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_28, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_2C, 32);
            exe::BitCursor_ReadSignedDword(bitCursor, &local.field_30, 32);
            auto* child_4 = length_error_std->field_4.get();
            auto* result = exe::function_4C6090(child_4, child_4->field_4, &local);
            exe::function_4CF800(length_error_std, 1);
            child_4->field_4.address = addressOf(result);
            (*result->field_4.get()).address = addressOf(result);
            value = u8(local2.field_0 + 255);
            local2.field_0 = u8(value);
        } while (value != 0);
    }
}

// 4D7B10
void PromptResult_LeaveSession_4D7B10() {
    auto* game2 = g_E188A8.get();
    g_F1B038 = 2;
    if (game2->field_624 != 0 && game2->sessionMode == 1) {
        exe::Game_EndScene(game2, 0);
        return;
    }
    auto* multiMenu = g_E198B4.get();
    if (multiMenu) exe::MultiMenu_LeaveToMainInterface(multiMenu);
}

// 4D7B50
void PromptResult_LeaveSession_4D7B50() {
    g_F1B038 = 2;
    if (g_E198B4) {
        auto* game2 = g_E188A8.get();
        if (game2->sessionMode != 0 && game2->paused == 0 && game2->sessionMode == 2 && g_E198C4 != 0) exe::Game_EndScene(game2, 0);
        exe::MultiMenu_LeaveToMainInterface(g_E198B4);
    }
}

// 4D7BA0
void Game_ShowSessionLostMessage(Game* self, s32 arg1) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    if (!callVirtual<bool>(g_F8A2FC.get(), 5)) {
        auto* multiMenu = g_E198B4.get();
        while (multiMenu->board == 27) {
            exe::MultiMenu_PopRequestInterface(multiMenu);
            multiMenu = g_E198B4.get();
        }
        exe::NativeString_Resize(&string2, 23, 0);
        auto* characters = string2.characters.get();
        if (characters) std::memcpy(characters, pointer<void>(kText_FE_multi_cablelost_live), u32(string2.length));
    }
    else {
        const s32 value = u8(arg1) == 0 ? kText_FE_multi_conlost : kText_ingame_multi_kicked;
        exe::NativeString_AssignCString(&string2, value);
    }
    self->field_608 = 1;
    exe::Game_SetCinematicMode(self, 1, 0, 1);
    auto* object_26 = g_E19698.get();
    if (object_26) object_26->field_4 = 0;
    g_F1B038 = 1;
    String string3{};
    string3.construct(pointer<char>(game::exe::var::strings::empty));
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 1, &string2, 2, kFunction_PromptResult_LeaveSession, 0, &string3, 0, 0, string.length, string.characters, 1);
    string3.destroy();
    string2.destroy();
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4D19C0), "auto_network", "function_4D19C0", GAME_MEMBER(function_4D19C0)},
    {EXE_ROW(fn::network::SessionMessageE4_Read), "auto_network", "SessionMessageE4_Read", GAME_MEMBER(SessionMessageE4_Read)},
    {EXE_ROW(fn::network::BSP_PromptResult_LeaveSession_004d7b10), "auto_network", "PromptResult_LeaveSession_4D7B10", GAME_STDCALL(PromptResult_LeaveSession_4D7B10)},
    {EXE_ROW(fn::network::BSP_PromptResult_LeaveSession_004d7b50), "auto_network", "PromptResult_LeaveSession_4D7B50", GAME_STDCALL(PromptResult_LeaveSession_4D7B50)},
    {EXE_ROW(fn::network::BSP_Game_ShowSessionLostMessage), "auto_network", "Game_ShowSessionLostMessage", GAME_MEMBER(Game_ShowSessionLostMessage)},
};
extern "C" const x32::Fn k3a_004D19C0 = GAME_MEMBER(function_4D19C0); extern "C" void k3_004D19C0(x32::Cpu& c) { k3a_004D19C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D7BA0 = GAME_MEMBER(Game_ShowSessionLostMessage); extern "C" void k3_004D7BA0(x32::Cpu& c) { k3a_004D7BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
