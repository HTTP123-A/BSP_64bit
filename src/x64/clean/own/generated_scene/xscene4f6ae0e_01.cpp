// xscene4f6ae0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4f6ae0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4f6ae0e {
namespace {
// 4F6AE0
s32 function_4F6AE0(Object_1* self, s32 arg1, u32 arg2, Object_2* object) {
    exe::function_4F6930(arg1, arg2, object, self, object, addressOf(self) & 0xFFFFFF00u);
    return s32(arg2 * 16) + arg1;
}

// 4F6B80
void function_4F6B80(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_2 local{};
    local.field_14.address = addressOf(self);
    exe::STL_CheckedDwordVector_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_4F5D10();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_4F6B50(self, value5, value_8, value_8);
                exe::function_4F6A70(arg2, value5, local.field_10);
                exe::function_4F6900(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_4F6B50(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_4F6AE0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::function_4F6900(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_4F2D50(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_4F6AE0(self, exe::function_4F6860(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::function_4F6860(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_41F7B0(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 4FBA10
s32 PointGroup_CountPoints(PointGroup* self) {
    const s32 value_48 = self->field_48;
    if (value_48 == 0) return value_48;
    const s32 value = (self->field_4C - value_48) / 12;
    return value;
}

// 4FC150
s32 FileStoreFactory_GetSingleton() {
    const s32 global_109DB68 = g_109DB68;
    if (global_109DB68 != 0) return global_109DB68;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_109DB68 == 0) {
        auto* allocate2 = as<FileStoreFactory>(allocate(12u));
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::FileStoreFactory_Construct(allocate2);
        }
        g_109DB68 = construct;
        const s32 global_109DB682 = g_109DB68;
        const s32 value = global_109DB682 == 0 ? 0 : global_109DB682 + 4;
        exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), value);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_109DB683 = g_109DB68;
    return global_109DB683;
}

// 4FE700
LoadingWork* LoadingWork_ConstructByValue(LoadingWork* self, s32 arg1, SizedStoragePool* sizedStoragePool, s32 arg3) {
    LoadingWork& loadingWork = argumentObject<LoadingWork>(1);
    auto* sizedStoragePool_4 = loadingWork.sizedStoragePool_4.get();
    const s32 value_0 = loadingWork.field_0;
    self->field_0 = 0;
    self->sizedStoragePool_4.address = 0;
    if (self != &loadingWork) {
        exe::NativeString_Resize(self, value_0, 1);
        if (value_0 != 0) std::memcpy(self->sizedStoragePool_4.get(), sizedStoragePool_4, u32(self->field_0));
    }
    self->field_8 = loadingWork.field_8;
    self->field_C = 0;
    if (sizedStoragePool_4) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value_0 + 1, 1);
    }
    return self;
}

// 501620
void LoadingQueue_StartWork(LoadingQueue* self, Object_12* object) {
    if (self->field_1C == 0) {
        self->field_1C = call<s32>(imported(kImport_CreateThread), 0, {0, 0, kFunction_LoadingQueue_WorkerMain, &self->field_4, 0, 0});
    }
    if (object->field_C != 0) {
        self->field_8.address = addressOf(object);
        callVirtual(self->worker.get(), 1);
    }
}

// 501670
// to polish: 5 places without a name
void LoadingWorkItems_Erase(LoadingWorkItems* self, s32 argument2) {
    s32 value = argument2 * 16;
    for (; argument2 < self->field_4 - 1; ++argument2) {
        String* string = pointer<String>(value + self->field_0);
        auto* string2 = advance(string, 16);
        string->assign(*string2);
        at<s32>(string, 8) = at<s32>(string2, 8);
        at<s32>(string, 12) = at<s32>(string2, 12);
        value += 16;
    }
    String* string3 = pointer<String>(self->field_4 * 16 + self->field_0 - 16);
    string3->destroy();
    --self->field_4;
}

// 501720
// to polish: 2 places without a name
LoadingWork* LoadingWork_CopyConstruct(LoadingWork* self, String* string) {
    self->field_0 = 0;
    self->sizedStoragePool_4.address = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    self->field_C = at<s32>(string, 12);
    return self;
}

// 5018A0
// to polish: 6 places without a name
void ReserveNativeLoadingWorkItems(BSP* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 16);
    for (s32 i = 0; i < self->order; ++i) {
        const s32 value = i * 16;
        auto* string = as<String>(&new_->items_0[value]);
        if (string) {
            auto* string2 = as<String>(&self->model->items_0[value]);
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            at<s32>(string, 12) = at<s32>(string2, 12);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->order; ++j) {
        auto* model = self->model.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(model, j * 16 + 4));
        auto* p = as<s32>(model + j);
        if (sizedStoragePool) {
            const s32 value3 = *p + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free_BF6989(self->model);
    self->model.address = addressOf(new_);
    self->field_8 = arg1;
}

// 504790
void LoadingJob_EnsureFileBlock(LoadingJob* self) {
    if (self->field_20 == 0) {
        auto* string2 = &self->fileName;
        if (self->fileName.length != 0) {
            auto* allocate2 = as<FileBlock>(allocate(28u));
            String string{};
            s32 construct{};
            u32 value{};
            if (!allocate2) {
                value = 0u;
                construct = 0;
            }
            else {
                construct = exe::FileBlock_Construct(allocate2, exe::NativeString_Substring(string2, &string, 13, string2->length - 18), 1);
                value = 1u;
            }
            self->field_20 = construct;
            if (value & 1) string.destroy();
        }
    }
}

// 504850
Ref<s32>* LoadingQueue_OnFileStoreReady(LoadingQueue* self, u32, u32) {
    auto* instance = exe::LoadingQueue_GetInstance(self);
    auto* child_10 = instance->field_10.get();
    *(*child_10).get() = 2;
    return child_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_4F6AE0), "auto_scene", "function_4F6AE0", GAME_MEMBER(function_4F6AE0)},
    {EXE_ROW(fn::scene::function_4F6B80), "auto_scene", "function_4F6B80", GAME_MEMBER(function_4F6B80)},
    {EXE_ROW(fn::other::BSP_PointGroup_CountPoints), "auto_scene", "PointGroup_CountPoints", GAME_MEMBER(PointGroup_CountPoints)},
    {EXE_ROW(fn::menu::files), "auto_scene", "FileStoreFactory_GetSingleton", GAME_STDCALL(FileStoreFactory_GetSingleton)},
    {EXE_ROW(fn::other::BSP_LoadingWork_ConstructByValue), "auto_scene", "LoadingWork_ConstructByValue", GAME_MEMBER(LoadingWork_ConstructByValue)},
    {EXE_ROW(fn::scene::LoadingQueue_StartWork), "auto_scene", "LoadingQueue_StartWork", GAME_MEMBER(LoadingQueue_StartWork)},
    {EXE_ROW(fn::scene::LoadingWorkItems_Erase), "auto_scene", "LoadingWorkItems_Erase", GAME_MEMBER(LoadingWorkItems_Erase)},
    {EXE_ROW(fn::other::BSP_LoadingWork_CopyConstruct), "auto_scene", "LoadingWork_CopyConstruct", GAME_MEMBER(LoadingWork_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_ReserveNativeLoadingWorkItems), "auto_scene", "ReserveNativeLoadingWorkItems", GAME_MEMBER(ReserveNativeLoadingWorkItems)},
    {EXE_ROW(fn::scene::LoadingJob_EnsureFileBlock), "auto_scene", "LoadingJob_EnsureFileBlock", GAME_MEMBER(LoadingJob_EnsureFileBlock)},
    {EXE_ROW(fn::scene::LoadingQueue_OnFileStoreReady), "auto_scene", "LoadingQueue_OnFileStoreReady", GAME_MEMBER(LoadingQueue_OnFileStoreReady)},
};
extern "C" const x32::Fn k3a_004F6AE0 = GAME_MEMBER(function_4F6AE0); extern "C" void k3_004F6AE0(x32::Cpu& c) { k3a_004F6AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC150 = GAME_STDCALL(FileStoreFactory_GetSingleton); extern "C" void k3_004FC150(x32::Cpu& c) { k3a_004FC150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FE700 = GAME_MEMBER(LoadingWork_ConstructByValue); extern "C" void k3_004FE700(x32::Cpu& c) { k3a_004FE700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00501720 = GAME_MEMBER(LoadingWork_CopyConstruct); extern "C" void k3_00501720(x32::Cpu& c) { k3a_00501720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005018A0 = GAME_MEMBER(ReserveNativeLoadingWorkItems); extern "C" void k3_005018A0(x32::Cpu& c) { k3a_005018A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FBA10 = GAME_MEMBER(PointGroup_CountPoints); extern "C" void k3_004FBA10(x32::Cpu& c) { k3a_004FBA10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
