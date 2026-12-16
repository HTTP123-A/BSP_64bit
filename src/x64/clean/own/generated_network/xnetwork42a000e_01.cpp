// xnetwork42a000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork42a000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork42a000e {
namespace {
// 42A000
void function_42A000() {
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

// 449910
SessionMessageRoot* SessionMessageRoot_ScalarDelete(SessionMessageRoot* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 449940
void SessionMessage_WriteType(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind.field_0, 8);
}

// 449960
void SessionMessage_ReadType(SessionMessage* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->kind, 8);
}

// 449980
SessionMessage* SessionMessage_ConstructModeOne(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, arg1);
    self->vtable = kTable_SessionMessage;
    self->field_4 = 1;
    return self;
}

// 4499A0
bool SessionMessage_TypeEquals(SessionMessage* self, s32 arg1) {
    return arg1 == self->kind.field_0;
}

// 4499E0
SessionMessage* SessionMessageModeOne_ScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 449A70
void SessionMessageE1_WriteBody(SessionMessageE1* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10.field_0, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteByteBits(bitCursor, self->field_20.field_0, 2);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_24);
}

// 449AB0
void SessionMessageE1_ReadBody(SessionMessageE1* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_20, 2);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_24);
}

// 44C970
SessionMessageE1* SessionMessageE1_Construct(SessionMessageE1* self, String* string, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject3 = argumentObject<LuaObject>(2);
    exe::SessionMessage_ConstructBase(self, 225);
    self->field_4 = 1;
    auto* string3 = &self->field_18;
    self->word04 = kTable_SessionMessageE1;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string);
    auto* string4 = &self->field_24;
    at<s32>(&self->field_20, 0) = luaObject3.owned;
    string4->length = 0;
    string4->characters.address = 0;
    struct { StringBuilder part; u8 rest[16]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    auto* appendCString = exe::StringBuilder_AppendCString(exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), self, kText_Dialogues), string), self, kText_sequence);
    const s32 value_0 = appendCString->field_0;
    if (value_0 != 0) {
        const s32 length2 = string4->length;
        exe::NativeString_Resize(string4, length2 + value_0, 1);
        std::memcpy(string4->characters.get() + length2, pointer<void>(appendCString->field_4), u32(value_0));
    }
    exe::StringBuilder_Destroy(&stringBuilder);
    if (exe::LuaObject_IsTable(&luaObject3)) {
        exe::LuaObject_Destruct(&stringBuilder, exe::LuaObject_Assign(&luaObject3, exe::LuaObject_GetByName(&luaObject3, &stringBuilder, kText_sequence_)));
        LuaObject luaObject2{};
        exe::LuaObject_Construct(&luaObject2);
        LuaObject luaObject{};
        exe::LuaObject_Construct(&luaObject);
        exe::LuaObject_IterateFirst(&luaObject3, &luaObject2, &luaObject);
        s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
        struct { StringBuilder part; u8 rest[16]; } stringBuilder2_{};
        StringBuilder& stringBuilder2 = stringBuilder2_.part;
        while (u8(isUnbound) == 0) {
            if (exe::LuaObject_IsTable(&luaObject)) {
                exe::LuaObject_GetByName(&luaObject, &stringBuilder, kText_message);
                s32 isNil = exe::LuaObject_IsNil(&stringBuilder);
                if (u8(isNil) == 0) {
                    auto* construct = exe::StringBuilder_Construct(&stringBuilder2);
                    const s32 string5 = exe::LuaObject_GetString(&stringBuilder);
                    auto* appendCString2 = exe::StringBuilder_AppendCString(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendCString(construct, self, kText_message_), self, string5), self, kText_x);
                    const s32 value_02 = appendCString2->field_0;
                    if (value_02 != 0) {
                        const s32 length3 = string4->length;
                        exe::NativeString_Resize(string4, value_02 + length3, 1);
                        std::memcpy(string4->characters.get() + length3, pointer<void>(appendCString2->field_4), u32(value_02));
                    }
                    isNil = exe::StringBuilder_Destroy(&stringBuilder2);
                }
                exe::LuaObject_Destruct(&stringBuilder, isNil);
            }
            exe::LuaObject_IterateNext(&luaObject3, &luaObject2, &luaObject);
            isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
        }
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isUnbound));
    }
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    s32 resize = exe::NativeString_Resize(&string2, 6, 1);
    auto* characters = string2.characters.get();
    const s32 length4 = string2.length;
    if (characters) resize = addressOf(std::memcpy(characters, pointer<void>(kText_x_), u32(length4 + 1)));
    if (length4 != 0) {
        const s32 length5 = string4->length;
        exe::NativeString_Resize(string4, length5 + length4, 1);
        resize = addressOf(std::memcpy(string4->characters.get() + length5, characters, u32(length4)));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        resize = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length4 + 1, 1);
    }
    exe::LuaObject_Destruct(&luaObject3, resize);
    return self;
}

// 44CCD0
bool SessionMessageE1_TypeEquals(s32 type) {
    return type == 225;
}

// 44CCE0
void SessionMessageE1_Destruct(SessionMessageE1* self) {
    self->word04 = kTable_SessionMessageE1;
    self->field_24.destroy();
    self->field_18.destroy();
    self->word04 = kTable_SessionMessageRoot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_42A000), "auto_network", "function_42A000", GAME_STDCALL(function_42A000)},
    {EXE_ROW(fn::network::SessionMessageRoot_ScalarDelete), "auto_network", "SessionMessageRoot_ScalarDelete", GAME_MEMBER(SessionMessageRoot_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage_WriteType), "auto_network", "SessionMessage_WriteType", GAME_MEMBER(SessionMessage_WriteType)},
    {EXE_ROW(fn::network::SessionMessage_ReadType), "auto_network", "SessionMessage_ReadType", GAME_MEMBER(SessionMessage_ReadType)},
    {EXE_ROW(fn::network::SessionMessage_ConstructModeOne), "auto_network", "SessionMessage_ConstructModeOne", GAME_MEMBER(SessionMessage_ConstructModeOne)},
    {EXE_ROW(fn::network::SessionMessage_TypeEquals), "auto_network", "SessionMessage_TypeEquals", GAME_MEMBER(SessionMessage_TypeEquals)},
    {EXE_ROW(fn::network::SessionMessageModeOne_ScalarDelete), "auto_network", "SessionMessageModeOne_ScalarDelete", GAME_MEMBER(SessionMessageModeOne_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessageE1_WriteBody), "auto_network", "SessionMessageE1_WriteBody", GAME_MEMBER(SessionMessageE1_WriteBody)},
    {EXE_ROW(fn::network::SessionMessageE1_ReadBody), "auto_network", "SessionMessageE1_ReadBody", GAME_MEMBER(SessionMessageE1_ReadBody)},
    {EXE_ROW(fn::network::SessionMessageE1_Construct), "auto_network", "SessionMessageE1_Construct", GAME_MEMBER(SessionMessageE1_Construct)},
    {EXE_ROW(fn::network::SessionMessageE1_TypeEquals), "auto_network", "SessionMessageE1_TypeEquals", GAME_STDCALL(SessionMessageE1_TypeEquals)},
    {EXE_ROW(fn::network::SessionMessageE1_Destruct), "auto_network", "SessionMessageE1_Destruct", GAME_MEMBER(SessionMessageE1_Destruct)},
};
extern "C" const x32::Fn k3a_0042A000 = GAME_STDCALL(function_42A000); extern "C" void k3_0042A000(x32::Cpu& c) { k3a_0042A000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
