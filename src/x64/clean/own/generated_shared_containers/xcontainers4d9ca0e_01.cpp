// xcontainers4d9ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers4d9ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4d9ca0e {
namespace {
// 4D9CA0
s32 LocalisedEntryVector_ReleaseStorage(Object_1* self, s32 free) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        exe::function_4D0B80(child_4, self->field_8, self, self);
        free = exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C.address = 0;
    return free;
}

// 4D9E80
// to polish: 7 places without a name
void LocalisedEntryVector_InsertN(Object_1* self, u32, Object_1* object, u32 arg3, s32 arg4) {
    struct { LocalisedEntry part; u8 rest[4]; } localisedEntry_{};
    LocalisedEntry& localisedEntry = localisedEntry_.part;
    localisedEntry.field_64.address = addressOf(self);
    exe::LocalisedEntry_CopyConstruct(&localisedEntry, arg4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 96;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 96;
            value3 = value4;
        }
        if (u32(s32(maxItems(96)) - value3) < arg3) exe::function_4CF790();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 96;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 96;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 96;
                Object_1* object2 = pointer<Object_1>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_4D7440(self, object2, child_8, child_8));
                exe::function_4D0920(object, object2, child_8);
                exe::function_4CE210(object, advance(object, value8), &localisedEntry);
            }
            else {
                const s32 value9 = arg3 * 96;
                exe::function_4D7440(self, object, child_8, advance(object, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 96;
                exe::function_4D46E0(self, child_82, s32(arg3) - value10, &localisedEntry);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_4CE210(object, s32(self->field_8.address) - value9, &localisedEntry);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(96)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 96;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4B5800(self) + s32(arg3));
            }
            auto* result = exe::function_4B8B00(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            localisedEntry.field_60 = 0;
            auto* result2 = exe::function_4D46E0(self, exe::function_4CE860(child_42, object, result, self, result, at<s32>(&localisedEntry, 96)), arg3, &localisedEntry);
            auto* child_83 = self->field_8.get();
            localisedEntry.field_60 = 0;
            exe::function_4CE860(object, child_83, result2, self, result2, at<s32>(&localisedEntry, 96));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 96;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::function_4D0B80(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 96));
            self->field_8.address = addressOf(advance(result, value16 * 96));
            self->field_4.address = addressOf(result);
        }
    }
    const s32 text2 = localisedEntry.text;
    if (text2 != 0) {
        auto* length2 = localisedEntry.length.get();
        auto* singleton = exe::SizedStoragePool_GetSingleton(length2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, s32(addressOf(length2)) * 2 + 2, 1);
    }
}

// 4EFED0
void PropertyVector_ThrowLengthError() {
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

void enter_4D9CA0(Cpu& c) { enterPrivate(c, 0, [&] { return LocalisedEntryVector_ReleaseStorage(incoming<Object_1*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::fn_4D9CA0), "auto_shared_containers", "LocalisedEntryVector_ReleaseStorage", enter_4D9CA0},
    {EXE_ROW(fn::network::fn_4D9E80), "auto_shared_containers", "LocalisedEntryVector_InsertN", GAME_MEMBER(LocalisedEntryVector_InsertN)},
    {EXE_ROW(fn::network::function_4EFED0), "auto_shared_containers", "PropertyVector_ThrowLengthError", GAME_STDCALL(PropertyVector_ThrowLengthError)},
};
extern "C" const x32::Fn k3a_004D9E80 = GAME_MEMBER(LocalisedEntryVector_InsertN); extern "C" void k3_004D9E80(x32::Cpu& c) { k3a_004D9E80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
