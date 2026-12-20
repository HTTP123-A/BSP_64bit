// xshared4c8b80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared4c8b80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared4c8b80e {
namespace {
// 4C8B80
Object_2* function_4C8B80(Object_1* self, Object_2* object, s32 arg2) {
    const s32 lowerBound = exe::STL_CaseInsensitiveStringIntMap_LowerBound(self, arg2);
    Object_3 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 4C95D0
LocalisedEntry* LocalisedEntry_Construct(LocalisedEntry* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = &self->text;
    self->flag00 = arg1;
    self->field_4 = arg2;
    self->length = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_14 = u8(arg5);
    self->field_15 = 0;
    return self;
}

// 4C9A60
void thunk_BSP_GamePointerBlocks_DestroyActualStorage(GamePointerBlocks* self) {
    exe::GamePointerBlocks_DestroyActualStorage(self);
}

// 4CC970
LocalisedEntry* function_4CC970(s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* allocate2 = as<LocalisedEntry>(allocate(24u));
    if (allocate2) exe::LocalisedEntry_Construct(allocate2, arg1, arg2, arg3, string, arg5);
    return allocate2;
}

// 4CDC20
void NativeStringVector_Append(Object_7* self, String* string) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::NativeStringVector_Reserve(self, value);
    }
    String* string2 = pointer<String>(self->field_0 + self->field_4 * 8);
    if (string2) {
        string2->length = 0;
        string2->characters.address = 0;
        string2->assign(*string);
    }
    ++self->field_4;
}

// 4D05E0
void PooledStringList_ClearStorage(PooledStringList* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* sizedStoragePool_C = child_0->sizedStoragePool_C.get();
            auto* child_02 = child_0->field_0.get();
            if (sizedStoragePool_C) {
                const s32 value = child_0->field_8 + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_C);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_C, value, 1);
            }
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 4D0760
// to polish: 8 places without a name
void EnumTable_ClearCEnums(EnumTable* self) {
    auto* object = &self->field_8;
    s32 value = 64;
    String* string{};
    u32 value2{};
    s32 value3{};
    Object_13* object2{};
    Object_14* object3{};
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            for (;;) {
                object3 = pointer<Object_14>(at<s32>(child_0, 8));
                string = pointer<String>(at<s32>(child_0, 12));
                if (object3) {
                    callVirtual(object3, 0, {1});
                    at<s32>(child_0, 8) = 0;
                }
                child_0->destroy();
                call(imported(kImport_EnterCriticalSection), 0, {game::exe::var::data::data_E175F4});
                ++g_E1760C;
                value2 = at<s32>(child_0, 16);
                object2 = g_E17610.get()[s32(value2)].get();
                value3 = s32(addressOf(child_0) - addressOf(object2)) / 20;
                at<u16>(object2, object2->field_580 * 2 + 1280) = u16(value3);
                object2->field_580 = u16(object2->field_580 + 1);
                if (value2 < g_E1761C) g_E1761C = value2;
                --g_E1760C;
                call(imported(kImport_LeaveCriticalSection), 0, {game::exe::var::data::data_E175F4});
                if (!string) break;
                child_0 = string;
            }
        }
        object->field_0.address = 0;
        object = advance(object, 4);
        const s32 value4 = value - 1;
        if (value == 1) {
            self->field_4 = 0;
            return;
        }
        value = value4;
    }
}

// 4D0A10
void PooledStringList_DestroyStorage(PooledStringList* self) {
    exe::PooledStringList_ClearStorage(self);
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 4D0A90
Object_15* function_4D0A90(Object_15* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4D0EB0
CG* CG_scalar_deleting_dtor(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    exe::EnumTable_ClearCEnums(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4D3A30
void ReferencePointerVector_Tidy(ReferencePointerVector* self) {
    auto* referencePointerRange_4 = self->referencePointerRange_4.get();
    if (referencePointerRange_4) {
        exe::ReferencePointerRange_Release(referencePointerRange_4, self->field_8, self, self);
        exe::free(self->referencePointerRange_4);
    }
    self->referencePointerRange_4.address = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_4C8B80), "auto_mixed", "function_4C8B80", GAME_MEMBER(function_4C8B80)},
    {EXE_ROW(fn::other::BSP_LocalisedEntry_Construct), "auto_mixed", "LocalisedEntry_Construct", GAME_MEMBER(LocalisedEntry_Construct)},
    {EXE_ROW(fn::mixed::thunk_BSP_GamePointerBlocks_DestroyActualStorage), "auto_mixed", "thunk_BSP_GamePointerBlocks_DestroyActualStorage", GAME_MEMBER(thunk_BSP_GamePointerBlocks_DestroyActualStorage)},
    {EXE_ROW(fn::mixed::function_4CC970), "auto_mixed", "function_4CC970", GAME_STDCALL(function_4CC970)},
    {EXE_ROW(fn::stringArray::append), "auto_mixed", "NativeStringVector_Append", GAME_MEMBER(NativeStringVector_Append)},
    {EXE_ROW(fn::other::BSP_PooledStringList_ClearStorage), "auto_mixed", "PooledStringList_ClearStorage", GAME_MEMBER(PooledStringList_ClearStorage)},
    {EXE_ROW(fn::other::BSP_EnumTable_ClearCEnums), "auto_mixed", "EnumTable_ClearCEnums", GAME_MEMBER(EnumTable_ClearCEnums)},
    {EXE_ROW(fn::mixed::PooledStringList_DestroyStorage), "auto_mixed", "PooledStringList_DestroyStorage", GAME_MEMBER(PooledStringList_DestroyStorage)},
    {EXE_ROW(fn::mixed::function_4D0A90), "auto_mixed", "function_4D0A90", GAME_MEMBER(function_4D0A90)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_4D0EB0), "auto_mixed", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::mixed::ReferencePointerVector_Tidy), "auto_mixed", "ReferencePointerVector_Tidy", GAME_MEMBER(ReferencePointerVector_Tidy)},
};
extern "C" const x32::Fn k3a_004C8B80 = GAME_MEMBER(function_4C8B80); extern "C" void k3_004C8B80(x32::Cpu& c) { k3a_004C8B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C95D0 = GAME_MEMBER(LocalisedEntry_Construct); extern "C" void k3_004C95D0(x32::Cpu& c) { k3a_004C95D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CDC20 = GAME_MEMBER(NativeStringVector_Append); extern "C" void k3_004CDC20(x32::Cpu& c) { k3a_004CDC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D05E0 = GAME_MEMBER(PooledStringList_ClearStorage); extern "C" void k3_004D05E0(x32::Cpu& c) { k3a_004D05E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0760 = GAME_MEMBER(EnumTable_ClearCEnums); extern "C" void k3_004D0760(x32::Cpu& c) { k3a_004D0760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
