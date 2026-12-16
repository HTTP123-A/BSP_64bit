// xnetwork4ce860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4ce860e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork4ce860e {
namespace {
// 4CE860
Object_3* function_4CE860(Object_1* self, Object_1* object, Object_3* object2, u32, u32, u32) {
    s32 value_0{};
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            auto* wideString2 = &object2->field_8;
            auto* wideString = &self->field_8;
            object2->field_4 = self->field_4;
            wideString2->length = 0;
            wideString2->text.address = 0;
            if (wideString2 != wideString) {
                exe::WideString_Resize(wideString2, wideString->length, 1);
                if (wideString->length != 0) {
                    auto* text2 = wideString->text.get();
                    auto* text3 = wideString2->text.get();
                    do {
                        value_0 = text2->field_0;
                        text3->field_0 = u16(value_0);
                        text2 = advance(text2, 2);
                        text3 = advance(text3, 2);
                    } while (u16(value_0) != 0);
                }
            }
            object2->field_10 = self->field_10;
            object2->field_14 = self->field_14;
            std::memcpy(&object2->field_18, &self->field_18, 32u);
            std::memcpy(&object2->field_38, &self->field_38, 32u);
            object2->field_58 = self->field_58;
            object2->field_5C = self->field_5C;
        }
        object2 = advance(object2, 96);
        self = advance(self, 96);
    }
}

// 4CF790
void function_4CF790() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4D0B80
// to polish: 4 places without a name
void function_4D0B80(s32 value, s32 extra, u32, u32) {
    Object_7* object = pointer<Object_7>(value + 12);
    for (; value != extra; value += 96) {
        const s32 value_0 = object->field_0;
        if (value_0 != 0) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(object, -4) * 2 + 2);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_0, sizedStoragePool, 1);
        }
        object = advance(object, 96);
    }
}

// 4D0BC0
void function_4D0BC0(Object_9* self, s32 extra, Object_10* object, u32, u32, u32) {
    s32 value_0{};
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = object->field_0;
            auto* wideString = &self->field_8;
            auto* wideString2 = &object->field_8;
            self->field_4 = object->field_4;
            wideString->length = 0;
            wideString->text.address = 0;
            if (wideString != wideString2) {
                exe::WideString_Resize(wideString, wideString2->length, 1);
                if (object->field_8.length != 0) {
                    auto* text2 = object->field_8.text.get();
                    auto* text3 = wideString->text.get();
                    do {
                        value_0 = text2->field_0;
                        text3->field_0 = u16(value_0);
                        text2 = advance(text2, 2);
                        text3 = advance(text3, 2);
                    } while (u16(value_0) != 0);
                }
            }
            self->field_10 = object->field_10;
            self->field_14 = object->field_14;
            std::memcpy(&self->field_18, &object->field_18, 32u);
            std::memcpy(&self->field_38, &object->field_38, 32u);
            self->field_58 = object->field_58;
            self->field_5C = object->field_5C;
        }
        --extra;
        self = advance(self, 96);
    }
}

// 4D17C0
Object_12* function_4D17C0(Object_11* self, Object_12* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        auto* referencePointerRange_8 = self->referencePointerRange_8.get();
        exe::TMPL_RefPtrRange_Copy(arg5, referencePointerRange_8, arg3);
        ReferencePointerRange* referencePointerRange = pointer<ReferencePointerRange>(arg3 + (s32(addressOf(referencePointerRange_8)) - arg5 >> 2) * 4);
        exe::ReferencePointerRange_Release(referencePointerRange, self->referencePointerRange_8, self, object);
        self->referencePointerRange_8.address = addressOf(referencePointerRange);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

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

// 4D4580
void function_4D4580(s32 value, s32 arg1, s32 arg2) {
    exe::function_4D0B80(arg1, arg2, value, arg2);
}

// 4D46E0
void* function_4D46E0(u32 value, Object_9* object, s32 arg2, Object_10* object2) {
    exe::function_4D0BC0(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 96));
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
    {EXE_ROW(fn::network::fn_4CE860), "auto_network", "function_4CE860", GAME_REGISTERS(function_4CE860)},
    {EXE_ROW(fn::network::fn_4CF790), "auto_network", "function_4CF790", GAME_STDCALL(function_4CF790)},
    {EXE_ROW(fn::network::fn_4D0B80), "auto_network", "function_4D0B80", GAME_REGISTERS(function_4D0B80)},
    {EXE_ROW(fn::network::fn_4D0BC0), "auto_network", "function_4D0BC0", GAME_REGISTERS(function_4D0BC0)},
    {EXE_ROW(fn::network::fn_4D17C0), "auto_network", "function_4D17C0", GAME_MEMBER(function_4D17C0)},
    {EXE_ROW(fn::network::fn_4D19C0), "auto_network", "function_4D19C0", GAME_MEMBER(function_4D19C0)},
    {EXE_ROW(fn::network::fn_4D4580), "auto_network", "function_4D4580", GAME_MEMBER(function_4D4580)},
    {EXE_ROW(fn::network::fn_4D46E0), "auto_network", "function_4D46E0", GAME_MEMBER(function_4D46E0)},
    {EXE_ROW(fn::network::SessionMessageE4_Read), "auto_network", "SessionMessageE4_Read", GAME_MEMBER(SessionMessageE4_Read)},
    {EXE_ROW(fn::network::BSP_PromptResult_LeaveSession_004d7b10), "auto_network", "PromptResult_LeaveSession_4D7B10", GAME_STDCALL(PromptResult_LeaveSession_4D7B10)},
    {EXE_ROW(fn::network::BSP_PromptResult_LeaveSession_004d7b50), "auto_network", "PromptResult_LeaveSession_4D7B50", GAME_STDCALL(PromptResult_LeaveSession_4D7B50)},
    {EXE_ROW(fn::network::BSP_Game_ShowSessionLostMessage), "auto_network", "Game_ShowSessionLostMessage", GAME_MEMBER(Game_ShowSessionLostMessage)},
};
extern "C" const x32::Fn k3a_004CE860 = GAME_REGISTERS(function_4CE860); extern "C" void k3_004CE860(x32::Cpu& c) { k3a_004CE860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF790 = GAME_STDCALL(function_4CF790); extern "C" void k3_004CF790(x32::Cpu& c) { k3a_004CF790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0B80 = GAME_REGISTERS(function_4D0B80); extern "C" void k3_004D0B80(x32::Cpu& c) { k3a_004D0B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0BC0 = GAME_REGISTERS(function_4D0BC0); extern "C" void k3_004D0BC0(x32::Cpu& c) { k3a_004D0BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D17C0 = GAME_MEMBER(function_4D17C0); extern "C" void k3_004D17C0(x32::Cpu& c) { k3a_004D17C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D19C0 = GAME_MEMBER(function_4D19C0); extern "C" void k3_004D19C0(x32::Cpu& c) { k3a_004D19C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D4580 = GAME_MEMBER(function_4D4580); extern "C" void k3_004D4580(x32::Cpu& c) { k3a_004D4580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D46E0 = GAME_MEMBER(function_4D46E0); extern "C" void k3_004D46E0(x32::Cpu& c) { k3a_004D46E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D7BA0 = GAME_MEMBER(Game_ShowSessionLostMessage); extern "C" void k3_004D7BA0(x32::Cpu& c) { k3a_004D7BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
