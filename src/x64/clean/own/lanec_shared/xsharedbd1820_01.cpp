// xsharedbd1820_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xsharedbd1820_calls.h"

namespace game::xsharedbd1820 {
namespace {
// BD1820
void owner_default_slot3() {

}

// BD1830
bool NativeTaggedBCBD_ReturnByteOneRetainUpperEAX() {
    return true;
}

// BD2390
String* NativeString_CopyConstructInto(String* self, String* string) {
    string->length = 0;
    string->characters.address = 0;
    string->assign(*self);
    return string;
}

// BD23E0
String* AssertionRecord_FormatContext(AssertionRecord* self, String* string) {
    string->length = 0;
    string->characters.address = 0;
    auto* child_0 = self->field_18->field_0.get();
    void* child_02 = &self->field_14;
    Object_3 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    String string2{};
    String string3{};
    struct { String part; u8 rest[8]; } string4_{};
    String& string4 = string4_.part;
    for (;;) {
        at<s32>(&string4, 12) = self->field_18.address;
        checked::checkIteratorOwner(addressOf(child_02), addressOf(&self->field_14));
        if (addressOf(child_0) == u32(at<s32>(&string4, 12))) break;
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 1, 1);
        auto* characters = string2.characters.get();
        const s32 length2 = string2.length;
        if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CFD354), u32(length2 + 1));
        if (length2 != 0) {
            const s32 length3 = string->length;
            exe::NativeString_Resize(string, length2 + length3, 1);
            std::memcpy(string->characters.get() + length3, characters, u32(length2));
            child_0 = local.field_4.get();
        }
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        const s32 value_C = child_0->field_C;
        if (value_C != 0) {
            const s32 length4 = string->length;
            exe::NativeString_Resize(string, value_C + length4, 1);
            std::memcpy(string->characters.get() + length4, pointer<void>(child_0->field_10), u32(value_C));
        }
        string3.length = 0;
        string3.characters.address = 0;
        exe::NativeString_Resize(&string3, 1, 1);
        auto* characters2 = string3.characters.get();
        const s32 length5 = string3.length;
        if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE55BC), u32(length5 + 1));
        if (length5 != 0) {
            const s32 length6 = string->length;
            exe::NativeString_Resize(string, length6 + length5, 1);
            std::memcpy(string->characters.get() + length6, characters2, u32(length5));
            child_0 = local.field_4.get();
        }
        if (characters2) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length5 + 1, 1);
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
        const s32 value_14 = child_0->field_14;
        if (value_14 != 0) {
            const s32 length7 = string->length;
            exe::NativeString_Resize(string, value_14 + length7, 1);
            std::memcpy(string->characters.get() + length7, pointer<void>(child_0->field_18), u32(value_14));
        }
        string4.length = 0;
        string4.characters.address = 0;
        exe::NativeString_Resize(&string4, 2, 1);
        auto* characters3 = string4.characters.get();
        const s32 length8 = string4.length;
        if (characters3) std::memcpy(characters3, pointer<void>(kText_x), u32(length8 + 1));
        if (length8 != 0) {
            const s32 length9 = string->length;
            exe::NativeString_Resize(string, length9 + length8, 1);
            std::memcpy(string->characters.get() + length9, characters3, u32(length8));
        }
        if (characters3) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length8 + 1, 1);
        }
        exe::function_480620(&local);
        child_0 = local.field_4.get();
        child_02 = local.field_0.get();
    }
    const s32 value_20 = self->field_20;
    if (value_20 != 0) {
        const s32 length10 = string->length;
        exe::NativeString_Resize(string, value_20 + length10, 1);
        std::memcpy(string->characters.get() + length10, pointer<void>(self->field_24), u32(value_20));
    }
    return string;
}

// BD30E0
void RefCounted_InvokeDeletingDestructor(CameraMover* self) {
    if (self) callVirtual(self, 1 /* ReturnThis */, {1});
}

// BD53C0
void StorageOperation_EmptyContinuation() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::owner_default_slot3), "lanec_shared", "owner_default_slot3", GAME_STDCALL(owner_default_slot3)},
    {EXE_ROW(fn::shared::NativeTaggedBCBD_ReturnByteOneRetainUpperEAX), "lanec_shared", "NativeTaggedBCBD_ReturnByteOneRetainUpperEAX", GAME_STDCALL(NativeTaggedBCBD_ReturnByteOneRetainUpperEAX)},
    {EXE_ROW(fn::shared::NativeString_CopyConstructInto), "lanec_shared", "NativeString_CopyConstructInto", GAME_MEMBER(NativeString_CopyConstructInto)},
    {EXE_ROW(fn::shared::AssertionRecord_FormatContext), "lanec_shared", "AssertionRecord_FormatContext", GAME_MEMBER(AssertionRecord_FormatContext)},
    {EXE_ROW(fn::shared::RefCounted_InvokeDeletingDestructor), "lanec_shared", "RefCounted_InvokeDeletingDestructor", GAME_MEMBER(RefCounted_InvokeDeletingDestructor)},
    {EXE_ROW(fn::session::nothingToDo), "lanec_shared", "StorageOperation_EmptyContinuation", GAME_STDCALL(StorageOperation_EmptyContinuation)},
};
const bool installed = install(rows);
}  // namespace
}
