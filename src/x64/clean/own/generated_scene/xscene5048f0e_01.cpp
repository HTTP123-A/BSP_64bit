// xscene5048f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5048f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene5048f0e {
namespace {
// 5048F0
void LoadingWorkVector_Append(LoadingWorkVector* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::ReserveNativeLoadingWorkItems(self, value);
    }
    LoadingWork* loadingWork = pointer<LoadingWork>(self->field_4 * 16 + self->field_0);
    if (loadingWork) exe::LoadingWork_CopyConstruct(loadingWork, arg1);
    ++self->field_4;
}

// 504D20
// to polish: 7 places without a name
void LoadingQueue_SubmitWork(LoadingQueue* self, String* string, s32 arg2) {
    const s32 value = pointer<u8>(at<s32>(self->jobs, self->field_14 * 4 + -4))[4];
    if (value == 0) {
        struct { String part; u8 rest[4]; } string2_{};
        String& string2 = string2_.part;
        at<s32>(&string2, 8) = arg2;
        string2.length = 0;
        string2.characters.address = 0;
        string2.assign(*string);
        struct { LoadingWork part; u8 rest[12]; } loadingWork_{};
        LoadingWork& loadingWork = loadingWork_.part;
        const s32 constructByValue = exe::LoadingWork_ConstructByValue(&loadingWork, string2.length, string2.characters, at<s32>(&string2, 8));
        LoadingWorkVector* loadingWorkVector = pointer<LoadingWorkVector>(at<s32>(self->jobs, self->field_14 * 4 + -4) + 8);
        exe::LoadingWorkVector_Append(loadingWorkVector, constructByValue);
        as<String>(&loadingWork)->destroy();
    }
}

// 5051A0
void LoadingJob_DestroyStorage(LoadingJob* self) {
    self->fileName.destroy();
    auto* loadingWorkItems = &self->items;
    exe::LoadingWorkItems_Resize(loadingWorkItems, 0);
    exe::free(loadingWorkItems->field_0);
}

// 505530
BSP* ConstructNativeLoadingJob(BSP* self, String* string) {
    self->model = 0;
    part<u8>(self->order, 0) = 0;
    self->field_8 = 0;
    self->particles = 0;
    self->capacity = 0;
    auto* string2 = &self->count;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_1C = 0;
    self->field_20 = 0;
    return self;
}

// 5055C0
void EnqueueNativeLoadingJob(BSP* self, String* string) {
    auto* allocate2 = as<BSP>(allocate(36u));
    BSP* result{};
    if (!allocate2) {
        result = nullptr;
    }
    else {
        result = exe::ConstructNativeLoadingJob(allocate2, string);
    }
    auto* characters = self->count.characters.get();
    auto* bsp = as<BSP>(&self->capacity);
    if (bsp->order.get() == characters) {
        s32 value = s32(addressOf(characters)) * 2;
        if (value <= 1) value = 1;
        exe::ReserveNativeLoadingJobPointers(bsp, value);
    }
    Ref<BSP>* p = pointer<Ref<BSP>>(bsp->model + s32(bsp->order.address) * 4);
    if (p) (*p).address = addressOf(result);
    bsp->order.address = addressOf(bsp->order.get() + 1);
}

// 505750
bool TMPL_DwordVector_ConstructN(Object_10* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x3FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_CheckedDwordVector_Allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 4);
    return true;
}

// 506BF0
void LoadingQueue_RetireFront(LoadingQueue* self) {
    LoadingJob* loadingJob = pointer<LoadingJob>(part<s32>(self->jobs->items_0, 0));
    auto* child_20 = loadingJob->field_20.get();
    if (child_20) {
        callVirtual(child_20, 1, {1});
        loadingJob->field_20.address = 0;
    }
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), &loadingJob->fileName);
    auto* jobs = self->jobs.get();
    LoadingJob* loadingJob2 = pointer<LoadingJob>(part<s32>(jobs->items_0, 0));
    if (loadingJob2) {
        exe::LoadingJob_DestroyStorage(loadingJob2);
        exe::free_BF65AC(loadingJob2);
        part<s32>(jobs->items_0, 0) = 0;
    }
    for (s32 i = 0; i < self->field_14 - 1; ++i) {
        auto* object = as<Object_6>(self->jobs.get() + i);
        object->field_0 = object->field_4;
    }
    --self->field_14;
}

// 5092E0
void LoadingQueue_StopAndWait(LoadingQueue* self, s32 extra) {
    exe::function_4254B0(extra, kText_GIAchievements_StopLoadingThread);
    if (self->field_14 != 0) {
        callVirtual(g_F8D394.get(), 6);
        pointer<u8>(part<s32>(self->jobs->items_0, 0))[4] = 1;
        if (self->field_14 != 0) {
            const s32 global_CE2230 = g_CE2230;
            do {
                call(u32(global_CE2230), 0, {100});
                exe::VFS_TickProviders(g_109CEEC);
                exe::LoadingQueue_Update(self);
            } while (self->field_14 != 0);
        }
        callVirtual(g_F8D394.get(), 7);
    }
}

// 5097D0
s32 Profile_GetNamedCounter(Profile* self, s32 arg1) {
    const s32 value_A4 = self->field_A4;
    void* p = &self->field_A0;
    u32 local[2]{};
    auto* result = exe::function_4C8B80(p, local, arg1);
    ::game::checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p));
    if (result->field_4 == value_A4) return 0;
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(p, arg1);
    return *index;
}

// 5457C0
bool Entity_IsHostileToParty(Entity* self, s32 party) {
    if (self->side != party && party != 2) return true;
    return false;
}

// 54AA70
void NativeString_AppendByte(String* self, s32 arg1) {
    String string{};
    exe::NativeString_ConstructByte(&string, arg1);
    const s32 length2 = string.length;
    auto* characters = string.characters.get();
    if (length2 != 0) {
        const s32 length3 = self->length;
        exe::NativeString_Resize(self, length2 + length3, 1);
        std::memcpy(self->characters.get() + length3, characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 557250
bool TMPL_Vector_ConstructN(Object_18* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0xFFFFFFFu) exe::STL_xlen_throw_556C90();
    const s32 allocate2 = exe::STL_allocator_allocate(arg1);
    self->field_C = s32(arg1 * 16) + allocate2;
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    return true;
}

// ---- functions whose arguments come in registers
void enter_5092E0(Cpu& c) { enterPrivate(c, 0, [&] { return LoadingQueue_StopAndWait(incoming<LoadingQueue*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LoadingWorkVector_Append), "auto_scene", "LoadingWorkVector_Append", GAME_MEMBER(LoadingWorkVector_Append)},
    {EXE_ROW(fn::other::BSP_LoadingQueue_SubmitWork), "auto_scene", "LoadingQueue_SubmitWork", GAME_MEMBER(LoadingQueue_SubmitWork)},
    {EXE_ROW(fn::other::BSP_LoadingJob_DestroyStorage), "auto_scene", "LoadingJob_DestroyStorage", GAME_MEMBER(LoadingJob_DestroyStorage)},
    {EXE_ROW(fn::other::BSP_ConstructNativeLoadingJob), "auto_scene", "ConstructNativeLoadingJob", GAME_MEMBER(ConstructNativeLoadingJob)},
    {EXE_ROW(fn::other::BSP_EnqueueNativeLoadingJob), "auto_scene", "EnqueueNativeLoadingJob", GAME_MEMBER(EnqueueNativeLoadingJob)},
    {EXE_ROW(fn::other::TMPL_DwordVector_ConstructN_00505750), "auto_scene", "TMPL_DwordVector_ConstructN", GAME_MEMBER(TMPL_DwordVector_ConstructN)},
    {EXE_ROW(fn::scene::LoadingQueue_RetireFront), "auto_scene", "LoadingQueue_RetireFront", GAME_MEMBER(LoadingQueue_RetireFront)},
    {s32(game::exe::fn::other::BSP_LoadingQueue_StopAndWait), "auto_scene", "LoadingQueue_StopAndWait", enter_5092E0},
    {EXE_ROW(fn::files::BSP_Profile_GetNamedCounter), "auto_scene", "Profile_GetNamedCounter", GAME_MEMBER(Profile_GetNamedCounter)},
    {EXE_ROW(fn::entity::isHostileTo), "auto_scene", "Entity_IsHostileToParty", GAME_MEMBER(Entity_IsHostileToParty)},
    {EXE_ROW(fn::other::BSP_NativeString_AppendByte), "auto_scene", "NativeString_AppendByte", GAME_MEMBER(NativeString_AppendByte)},
    {EXE_ROW(fn::other::TMPL_Vector_ConstructN_00557250), "auto_scene", "TMPL_Vector_ConstructN", GAME_MEMBER(TMPL_Vector_ConstructN)},
};
extern "C" const x32::Fn k3a_005048F0 = GAME_MEMBER(LoadingWorkVector_Append); extern "C" void k3_005048F0(x32::Cpu& c) { k3a_005048F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00504D20 = GAME_MEMBER(LoadingQueue_SubmitWork); extern "C" void k3_00504D20(x32::Cpu& c) { k3a_00504D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005051A0 = GAME_MEMBER(LoadingJob_DestroyStorage); extern "C" void k3_005051A0(x32::Cpu& c) { k3a_005051A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505530 = GAME_MEMBER(ConstructNativeLoadingJob); extern "C" void k3_00505530(x32::Cpu& c) { k3a_00505530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005055C0 = GAME_MEMBER(EnqueueNativeLoadingJob); extern "C" void k3_005055C0(x32::Cpu& c) { k3a_005055C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505750 = GAME_MEMBER(TMPL_DwordVector_ConstructN); extern "C" void k3_00505750(x32::Cpu& c) { k3a_00505750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005097D0 = GAME_MEMBER(Profile_GetNamedCounter); extern "C" void k3_005097D0(x32::Cpu& c) { k3a_005097D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054AA70 = GAME_MEMBER(NativeString_AppendByte); extern "C" void k3_0054AA70(x32::Cpu& c) { k3a_0054AA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00557250 = GAME_MEMBER(TMPL_Vector_ConstructN); extern "C" void k3_00557250(x32::Cpu& c) { k3a_00557250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005457C0 = GAME_MEMBER(Entity_IsHostileToParty); extern "C" void k3_005457C0(x32::Cpu& c) { k3a_005457C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005092E0 = &::game::xscene5048f0e::enter_5092E0; extern "C" void k3_005092E0(x32::Cpu& c) { k3a_005092E0(c); }   // K3 direct target (batch 6: adapter of this module)
