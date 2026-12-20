// xmenubf1b50_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenubf1b50_lc2_calls.h"

namespace game::xmenubf1b50_lc2 {
namespace {
// BF1B50
String* ErrorReporter_ComposeMessage(ErrorReporter* self, String* out, Object_4* text2) {
    Object_5 local{};
    local.field_4 = 0;
    auto* child_4 = self->field_4.get();
    local.field_8.address = addressOf(child_4);
    struct { String part; u8 rest[8]; } string4_{};
    String& string4 = string4_.part;
    at<s32>(&string4, 8) = kTable_WarningManager;
    at<s32>(&string4, 12) = addressOf(child_4);
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    local.field_0 = call<s32>(imported(kImport_GetCurrentThreadId), 0);
    Object_6 local2{};
    exe::ErrorContextMap_FindThread(&self->field_C, &local2, &local);
    out->length = 0;
    out->characters.address = 0;
    local.field_4 = 1;
    local.field_0 = 0;
    s32 value_0 = 0;
    String string{};
    String string2{};
    String string3{};
    for (;;) {
        const u32 owner = part<u32>(local2, 0);
        checked::checkIterator(owner != 0);
        auto* child_42 = local2.field_4.get();
        checked::checkIterator(addressOf(child_42) != at<u32>(owner, 4));
        if (value_0 >= child_42->field_14) break;
        checked::checkIterator(addressOf(child_42) != at<u32>(owner, 4));
        String* string5 = pointer<String>(u32(child_42->field_10) + u32(value_0) * 8);
        string.length = 0;
        string.characters.address = 0;
        char* characters{};
        if (&string == string5) {
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string, string5->length, 1);
            if (string5->length != 0) std::memcpy(string.characters.get(), string5->characters.get(), u32(string.length));
            characters = string.characters.get();
        }
        s32 result{};
        if (value_0 == 0) {
            result = exe::function_BF924E(s8(*characters));
        }
        else {
            result = exe::function_BF9611(s8(*characters));
        }
        const s32 length2 = string.length;
        *characters = u8(result);
        const s32 characters2 = characters[length2 - 1];
        if (u8(characters2) == 46 || u8(characters2) == 33) {
            auto* substring = exe::NativeString_Substring(&string, &string3, 0, length2 - 1);
            if (&string != substring) {
                exe::NativeString_Resize(&string, substring->length, 1);
                if (substring->length != 0) std::memcpy(string.characters.get(), substring->characters.get(), u32(string.length));
                characters = string.characters.get();
            }
            string3.destroy();
        }
        string2.construct(pointer<char>(kText_because));
        auto* characters3 = string2.characters.get();
        auto* concat = exe::NativeString_Concat(&string, &string4, &string2);
        const s32 value_02 = concat->field_0;
        if (value_02 != 0) {
            const s32 length3 = out->length;
            exe::NativeString_Resize(out, value_02 + length3, 1);
            std::memcpy(out->characters.get() + length3, pointer<void>(concat->field_4), u32(value_02));
            characters = string.characters.get();
        }
        string4.destroy();
        if (characters3) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters3, value, 1);
        }
        if (characters) {
            const s32 value2 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
        }
        ++local.field_0;
        value_0 = local.field_0;
    }
    const s32 value_03 = text2->field_0;
    if (value_03 == 0) {
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 19, 1);
        auto* characters4 = string2.characters.get();
        const s32 length4 = string2.length;
        if (characters4) std::memcpy(characters4, pointer<void>(kText_Empty_error_message), u32(length4 + 1));
        if (length4 != 0) {
            const s32 length5 = out->length;
            exe::NativeString_Resize(out, length4 + length5, 1);
            std::memcpy(out->characters.get() + length5, characters4, u32(length4));
        }
        if (characters4) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, length4 + 1, 1);
        }
    }
    else {
        const s32 length6 = out->length;
        exe::NativeString_Resize(out, value_03 + length6, 1);
        std::memcpy(out->characters.get() + length6, pointer<void>(text2->field_4), u32(value_03));
    }
    const s32 value3 = out->characters.get()[out->length - 1];
    if (u8(value3) != 46 && u8(value3) != 33) {
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 1, 1);
        auto* characters5 = string2.characters.get();
        const s32 length7 = string2.length;
        if (characters5) std::memcpy(characters5, pointer<void>(game::exe::var::strings::dot), u32(length7 + 1));
        if (length7 != 0) {
            const s32 length8 = out->length;
            exe::NativeString_Resize(out, length7 + length8, 1);
            std::memcpy(out->characters.get() + length8, characters5, u32(length7));
        }
        if (characters5) {
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters5, length7 + 1, 1);
        }
    }
    auto* child_8 = local.field_8.get();
    if (child_8) {
        --child_8->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_8});
    }
    return out;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ErrorReporter_ComposeMessage), "lanec_menu", "ErrorReporter_ComposeMessage", GAME_MEMBER(ErrorReporter_ComposeMessage)},
};
const bool installed = install(rows);
}  // namespace
}
