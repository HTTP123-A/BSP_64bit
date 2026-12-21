// xcontainers4ce860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers4ce860e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4ce860e {
namespace {
// 4CE860
Object_3* LocalisedEntryRange_UninitializedCopy(Object_1* self, Object_1* object, Object_3* object2, u32, u32, u32) {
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
void LocalisedEntryVector_ThrowLengthError() {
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
void LocalisedEntryRange_Destroy(s32 value, s32 extra, u32, u32) {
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
void LocalisedEntryRange_UninitializedFillN(Object_9* self, s32 extra, Object_10* object, u32, u32, u32) {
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
Object_12* RefPtrVector_EraseRange(Object_11* self, Object_12* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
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

// 4D4580
void LocalisedEntryVector_DestroyRange(s32 value, s32 arg1, s32 arg2) {
    exe::function_4D0B80(arg1, arg2, value, arg2);
}

// 4D46E0
void* LocalisedEntryVector_FillAndAdvance(u32 value, Object_9* object, s32 arg2, Object_10* object2) {
    exe::function_4D0BC0(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 96));
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4CE860), "auto_shared_containers", "LocalisedEntryRange_UninitializedCopy", GAME_REGISTERS(LocalisedEntryRange_UninitializedCopy)},
    {EXE_ROW(fn::network::fn_4CF790), "auto_shared_containers", "LocalisedEntryVector_ThrowLengthError", GAME_STDCALL(LocalisedEntryVector_ThrowLengthError)},
    {EXE_ROW(fn::network::fn_4D0B80), "auto_shared_containers", "LocalisedEntryRange_Destroy", GAME_REGISTERS(LocalisedEntryRange_Destroy)},
    {EXE_ROW(fn::network::fn_4D0BC0), "auto_shared_containers", "LocalisedEntryRange_UninitializedFillN", GAME_REGISTERS(LocalisedEntryRange_UninitializedFillN)},
    {EXE_ROW(fn::network::fn_4D17C0), "auto_shared_containers", "RefPtrVector_EraseRange", GAME_MEMBER(RefPtrVector_EraseRange)},
    {EXE_ROW(fn::network::fn_4D4580), "auto_shared_containers", "LocalisedEntryVector_DestroyRange", GAME_MEMBER(LocalisedEntryVector_DestroyRange)},
    {EXE_ROW(fn::network::fn_4D46E0), "auto_shared_containers", "LocalisedEntryVector_FillAndAdvance", GAME_MEMBER(LocalisedEntryVector_FillAndAdvance)},
};
extern "C" const x32::Fn k3a_004CE860 = GAME_REGISTERS(LocalisedEntryRange_UninitializedCopy); extern "C" void k3_004CE860(x32::Cpu& c) { k3a_004CE860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF790 = GAME_STDCALL(LocalisedEntryVector_ThrowLengthError); extern "C" void k3_004CF790(x32::Cpu& c) { k3a_004CF790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0B80 = GAME_REGISTERS(LocalisedEntryRange_Destroy); extern "C" void k3_004D0B80(x32::Cpu& c) { k3a_004D0B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0BC0 = GAME_REGISTERS(LocalisedEntryRange_UninitializedFillN); extern "C" void k3_004D0BC0(x32::Cpu& c) { k3a_004D0BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D17C0 = GAME_MEMBER(RefPtrVector_EraseRange); extern "C" void k3_004D17C0(x32::Cpu& c) { k3a_004D17C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D4580 = GAME_MEMBER(LocalisedEntryVector_DestroyRange); extern "C" void k3_004D4580(x32::Cpu& c) { k3a_004D4580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D46E0 = GAME_MEMBER(LocalisedEntryVector_FillAndAdvance); extern "C" void k3_004D46E0(x32::Cpu& c) { k3a_004D46E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
