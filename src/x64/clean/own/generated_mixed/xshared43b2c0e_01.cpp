// xshared43b2c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared43b2c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared43b2c0e {
namespace {
// 43B2C0
ScopedByteOverride* scoped_byte_override_scalar_delete(ScopedByteOverride* self, u32 arg1) {
    self->field_0 = kTable_ScopedByteOverride;
    g_F8D394->field_10 = self->field_4;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 43BF10
Object_4* function_43BF10(Object_3* self, Object_4* object, Object_3* object2, s32 arg3, Object_3* object3, s32 arg5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (arg3 != arg5) self->field_8 = exe::STL_Pod8Range_Copy(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0.address = addressOf(object2);
    return object;
}

// 43D1F0
void function_43D1F0() {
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

// 43D260
void function_43D260() {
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

// 43DAB0
void function_43DAB0(Object_3* self, u32 arg1, Object_3* object, s32 arg3) {
    Object_4& local = argumentObject<Object_4>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 3) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::function_420B60(self, self, value_8, s32(arg1) - value2, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        if (arg1 < u32(value_82 - value_4 >> 3)) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            local.field_4 = value_42;
            const s32 value3 = s32(u32(value_42) + arg1 * 8);
            checked::checkIteratorPoint(self, value3);
            exe::function_43BF10(self, &local, self, value3, self, value_82);
        }
    }
}

// 43DBF0
s32 function_43DBF0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Record10hRange_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 43E800
// to polish: 3 places without a name
s32 DownloadManager_SetEnabledAt(ContentPackageList* self, s32 arg1, s32 arg2) {
    if (u8(arg2) != 0 && at<u8>(self->field_4, arg1 * 24 + 18) == 0) {
        const s32 value = arg1 * 3;
        at<u8>(self->field_4, value * 8 + 16) = 1;
        return value;
    }
    const s32 value2 = arg1 * 3;
    at<u8>(self->field_4, value2 * 8 + 16) = 0;
    return value2;
}

// 43E8F0
s32 DownloadManager_EnableOnly(ContentPackageList* self, Object_10* object) {
    s32 value{};
    if (self->field_8 <= 0) {
        value = 0;
    }
    else {
        s32 value2 = 0;
        value = 0;
        do {
            self->field_4->items_10[value2] = 0;
            ++value;
            value2 += 24;
        } while (value < self->field_8);
    }
    if (object->field_4 <= 0) return value;
    s32 value3 = 0;
    for (;;) {
        const s32 result = callVirtual<s32>(self, 2 /* SetEnabledByName */, {object->field_0 + value3 * 8, 1});
        ++value3;
        if (value3 >= object->field_4) return result;
    }
}

// 43E940
void DownloadManager_DisableOnly(ContentPackageList* self, Object_11* object) {
    s32 value = 0;
    s32 value2 = 0;
    while (value2 < self->field_8) {
        auto* object2 = as<Object_9>(advance(self->field_4.get(), value));
        ++value2;
        object2->field_10 = object2->field_12 == 0;
        value += 24;
    }
    for (s32 i = 0; i < object->field_4; ++i) callVirtual(self, 2 /* SetEnabledByName */, {object->field_0 + i * 8, 0});
}

// 440490
Ref<Object_12>* function_440490(Ref<Object_12>* self, Ref<Object_12>* source) {
    (*self).address = 0;
    auto* source2 = (*source).get();
    if (source2) {
        (*self).address = addressOf(source2);
        hold(source2);
    }
    return self;
}

// 440580
Ref<Object_13>* function_440580(Ref<Object_13>* self, Ref<Object_13>* source) {
    auto* source2 = (*source).get();
    auto* object = (*self).get();
    if (object != source2) {
        (*self).address = addressOf(source2);
        hold(source2);
        if (object && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object->field_4}) == 0) callVirtual(object, 0);
    }
    return self;
}

// 4407D0
s32 function_4407D0() {
    return 30;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::scoped_byte_override_scalar_delete), "auto_mixed", "scoped_byte_override_scalar_delete", GAME_MEMBER(scoped_byte_override_scalar_delete)},
    {EXE_ROW(fn::shared::fn_43BF10), "auto_mixed", "function_43BF10", GAME_MEMBER(function_43BF10)},
    {EXE_ROW(fn::mixed::function_43D1F0), "auto_mixed", "function_43D1F0", GAME_STDCALL(function_43D1F0)},
    {EXE_ROW(fn::mixed::function_43D260), "auto_mixed", "function_43D260", GAME_STDCALL(function_43D260)},
    {EXE_ROW(fn::mixed::function_43DAB0), "auto_mixed", "function_43DAB0", GAME_MEMBER(function_43DAB0)},
    {EXE_ROW(fn::mixed::function_43DBF0), "auto_mixed", "function_43DBF0", GAME_MEMBER(function_43DBF0)},
    {EXE_ROW(fn::mixed::DownloadManager_SetEnabledAt), "auto_mixed", "DownloadManager_SetEnabledAt", GAME_MEMBER(DownloadManager_SetEnabledAt)},
    {EXE_ROW(fn::mixed::DownloadManager_EnableOnly), "auto_mixed", "DownloadManager_EnableOnly", GAME_MEMBER(DownloadManager_EnableOnly)},
    {EXE_ROW(fn::mixed::DownloadManager_DisableOnly), "auto_mixed", "DownloadManager_DisableOnly", GAME_MEMBER(DownloadManager_DisableOnly)},
    {EXE_ROW(fn::shared::fn_440490), "auto_mixed", "function_440490", GAME_MEMBER(function_440490)},
    {EXE_ROW(fn::shared::fn_440580), "auto_mixed", "function_440580", GAME_MEMBER(function_440580)},
    {EXE_ROW(fn::mixed::function_4407D0), "auto_mixed", "function_4407D0", GAME_STDCALL(function_4407D0)},
};
extern "C" const x32::Fn k3a_0043BF10 = GAME_MEMBER(function_43BF10); extern "C" void k3_0043BF10(x32::Cpu& c) { k3a_0043BF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00440490 = GAME_MEMBER(function_440490); extern "C" void k3_00440490(x32::Cpu& c) { k3a_00440490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00440580 = GAME_MEMBER(function_440580); extern "C" void k3_00440580(x32::Cpu& c) { k3a_00440580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
