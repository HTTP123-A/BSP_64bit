// xsceneb83be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb83be0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb83be0e {
namespace {
// B83BE0
void SceneRegistry_ClearAndReset(SceneRegistry* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_4;
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    object->field_8 = 0;
    if (child_0 != object->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == object->field_4.get()) break;
            child_0 = child_02;
        }
    }
    Object_3 local{};
    local.field_4.address = object->field_4.address;
    local.field_0.address = addressOf(object);
    exe::SceneRegistry_AssignBucketBoundaries(advance(self, 16), 9, &local);
    self->field_20 = 1;
    self->field_24 = 1;
}

// B83C50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B83C50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::files::BSP_SceneResource_CtorEHBoundary;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    word20 = edi;
    word10 = esi;
    memory<u32>(esi + 4) = 1;
    ebp = arg1;
    edi = esi + 8;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = game::exe::var::rdata::rdata_D63168;
    word4 = 0;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto atB83CCA;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_SceneResource_Construct + 0x61);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto atB83CCA;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_SceneResource_Construct + 0x77);  // _memcpy
atB83CCA:
    edx = entry - 0x12;
    word24 = edx;
    eax = entry - 0x11;
    ecx = esi + 0x14;
    word28 = eax;
    part<u8>(word4, 0) = u8(1);
    memory<u32>(esi + 0x10) = 0;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SceneRegistry_Construct, game::exe::fn::files::BSP_SceneResource_Construct + 0x98);  // SceneRegistry_Construct
    word24 = 0x98u;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x24, game::exe::fn::crt::newMemory, game::exe::fn::files::BSP_SceneResource_Construct + 0xA7);  // operator_new_00bf681b
    arg1 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atB83D12;
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::render::BSP_AmbientLight_Construct, game::exe::fn::files::BSP_SceneResource_Construct + 0xBE);  // AmbientLight_Construct
    edi = eax;
    goto atB83D14;
atB83D12:
    edi = 0;
atB83D14:
    word24 = edi;
    ecx = esi;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x24, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, game::exe::fn::files::BSP_SceneResource_Construct + 0xD1);  // SceneResource_SetAmbientLight
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::files::BSP_SceneResource_Construct + 0xDB);
    if (eax != 0) goto atB83D37;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::files::BSP_SceneResource_Construct + 0xE7);
atB83D37:
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    ebp = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// B83E50
s32 SceneRegistry_EraseKey(SceneRegistry* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    Object_10 local{};
    exe::SceneRegistry_EqualRange(self, &local, local2);
    const s32 value_C = local.field_C;
    const s32 value_8 = local.field_8;
    const s32 value_4 = local.field_4;
    local2 = 0;
    exe::SceneRegistry_CountIteratorRange(local.field_0, value_4, value_8, value_C, &local2);
    exe::SceneRegistry_EraseRange(self, &local, local.field_0, value_4, value_8, value_C);
    return local2;
}

// B869C0
void InitializeSceneResource(InitializeSceneResource_2* self) {
    if (g_109020C != 0) return;
    g_109020C = 1;
    self->field_8 = kText_cSceneResource;
    exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
    self->typeId_4.address = g_109DB84.address;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    self->field_0 = value_4;
}

// B86A00
void FallbackResourceType_InitializeDescriptor(FallbackResourceType* self) {
    if (g_109020D != 0) return;
    g_109020D = 1;
    self->field_C = kText_cNullSceneResource;
    if (g_109020C == 0) {
        g_109020C = 1;
        g_1090218 = kText_cSceneResource;
        exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
        g_1090214.address = g_109DB84.address;
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_1090210 = value_4;
    }
    self->field_4 = g_1090210;
    auto* typeId = g_1090214.get();
    self->typeId_8.address = addressOf(typeId);
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    self->field_0 = value_42;
}

// B86AE0
ResourceInterface* ResourceInterface_ScalarDelete(ResourceInterface* self, u32 arg1) {
    self->field_0 = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B886B0
void function_B886B0() {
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

// B88DE0
// to polish: block left with break, long
Object_20* function_B88DE0(Out_of_range_std* self, Object_20* object, s32 arg2, ResourceInstanceTypeTree* resourceInstanceTypeTree) {
    Object_21& local = argumentObject<Object_21>(2);
    auto* resourceInstanceTypeTree_4 = local.resourceInstanceTypeTree_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (resourceInstanceTypeTree_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        resourceInstanceTypeTree_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    ResourceInstanceTypeTree* resourceInstanceTypeTree_8{};
    ResourceInstanceTypeTree* resourceInstanceTypeTree_43{};
    do {
        exe::STL_ResourceInstanceTypeTree_IteratorIncrement(&local);
        auto* resourceInstanceTypeTree_0 = resourceInstanceTypeTree_4->resourceInstanceTypeTree_0.get();
        if (resourceInstanceTypeTree_0->field_21 == 0) {
            if (resourceInstanceTypeTree_4->resourceInstanceTypeTree_8->field_21 == 0) {
                auto* resourceInstanceTypeTree_42 = local.resourceInstanceTypeTree_4.get();
                resourceInstanceTypeTree_8 = resourceInstanceTypeTree_42->resourceInstanceTypeTree_8.get();
                if (resourceInstanceTypeTree_42 != resourceInstanceTypeTree_4) {
                    resourceInstanceTypeTree_0->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_42);
                    resourceInstanceTypeTree_42->resourceInstanceTypeTree_0.address = resourceInstanceTypeTree_4->resourceInstanceTypeTree_0.address;
                    if (resourceInstanceTypeTree_42 == resourceInstanceTypeTree_4->resourceInstanceTypeTree_8.get()) {
                        resourceInstanceTypeTree_43 = resourceInstanceTypeTree_42;
                    }
                    else {
                        resourceInstanceTypeTree_43 = resourceInstanceTypeTree_42->resourceInstanceTypeTree_4.get();
                        if (resourceInstanceTypeTree_8->field_21 == 0) {
                            resourceInstanceTypeTree_8->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_43);
                        }
                        resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.address = addressOf(resourceInstanceTypeTree_8);
                        resourceInstanceTypeTree_42->resourceInstanceTypeTree_8.address = resourceInstanceTypeTree_4->resourceInstanceTypeTree_8.address;
                        resourceInstanceTypeTree_4->resourceInstanceTypeTree_8->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_42);
                    }
                    auto* child_4 = self->field_4.get();
                    if (child_4->resourceInstanceTypeTree_4.get() == resourceInstanceTypeTree_4) {
                        child_4->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_42);
                    }
                    else {
                        auto* resourceInstanceTypeTree_44 = resourceInstanceTypeTree_4->resourceInstanceTypeTree_4.get();
                        if (resourceInstanceTypeTree_44->resourceInstanceTypeTree_0.get() == resourceInstanceTypeTree_4) {
                            resourceInstanceTypeTree_44->resourceInstanceTypeTree_0.address = addressOf(resourceInstanceTypeTree_42);
                        }
                        else {
                            resourceInstanceTypeTree_44->resourceInstanceTypeTree_8.address = addressOf(resourceInstanceTypeTree_42);
                        }
                    }
                    resourceInstanceTypeTree_42->resourceInstanceTypeTree_4.address = resourceInstanceTypeTree_4->resourceInstanceTypeTree_4.address;
                    const s32 value_20 = resourceInstanceTypeTree_42->field_20;
                    resourceInstanceTypeTree_42->field_20 = resourceInstanceTypeTree_4->field_20;
                    resourceInstanceTypeTree_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                resourceInstanceTypeTree_8 = resourceInstanceTypeTree_0;
            }
        }
        else {
            resourceInstanceTypeTree_8 = resourceInstanceTypeTree_4->resourceInstanceTypeTree_8.get();
        }
        resourceInstanceTypeTree_43 = resourceInstanceTypeTree_4->resourceInstanceTypeTree_4.get();
        if (resourceInstanceTypeTree_8->field_21 == 0) {
            resourceInstanceTypeTree_8->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_43);
        }
        auto* child_42 = self->field_4.get();
        if (child_42->resourceInstanceTypeTree_4.get() == resourceInstanceTypeTree_4) {
            child_42->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_8);
        }
        else if (resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.get() == resourceInstanceTypeTree_4) {
            resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.address = addressOf(resourceInstanceTypeTree_8);
        }
        else {
            resourceInstanceTypeTree_43->resourceInstanceTypeTree_8.address = addressOf(resourceInstanceTypeTree_8);
        }
        auto* child_43 = self->field_4.get();
        if (child_43->resourceInstanceTypeTree_0.get() == resourceInstanceTypeTree_4) {
            ResourceInstanceTypeTree* result{};
            if (resourceInstanceTypeTree_8->field_21 == 0) {
                result = exe::function_B86E10(resourceInstanceTypeTree_8);
            }
            else {
                result = resourceInstanceTypeTree_43;
            }
            child_43->resourceInstanceTypeTree_0.address = addressOf(result);
        }
        auto* child_44 = self->field_4.get();
        if (child_44->resourceInstanceTypeTree_8.get() == resourceInstanceTypeTree_4) {
            if (resourceInstanceTypeTree_8->field_21 == 0) {
                child_44->resourceInstanceTypeTree_8.address = addressOf(exe::ResourceInstanceTypeTree_Maximum(resourceInstanceTypeTree_8));
            }
            else {
                child_44->resourceInstanceTypeTree_8.address = addressOf(resourceInstanceTypeTree_43);
            }
        }
    } while (false);
    if (resourceInstanceTypeTree_4->field_20 == 1) {
        if (resourceInstanceTypeTree_8 == self->field_4->resourceInstanceTypeTree_4.get()) {
            resourceInstanceTypeTree_8->field_20 = 1;
        }
        else {
            bool leave = false;
            ResourceInstanceTypeTree* resourceInstanceTypeTree_02{};
            while (resourceInstanceTypeTree_8->field_20 == 1) {
                do {
                    resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.get();
                    if (resourceInstanceTypeTree_8 == resourceInstanceTypeTree_02) {
                        resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_8.get();
                        if (resourceInstanceTypeTree_02->field_20 == 0) {
                            resourceInstanceTypeTree_02->field_20 = 1;
                            resourceInstanceTypeTree_43->field_20 = 0;
                            exe::STL_ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_43);
                            resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_8.get();
                        }
                        if (resourceInstanceTypeTree_02->field_21 != 0) break;
                        if (resourceInstanceTypeTree_02->resourceInstanceTypeTree_0->field_20 != 1 || resourceInstanceTypeTree_02->resourceInstanceTypeTree_8->field_20 != 1) {
                            if (resourceInstanceTypeTree_02->resourceInstanceTypeTree_8->field_20 == 1) {
                                resourceInstanceTypeTree_02->resourceInstanceTypeTree_0->field_20 = 1;
                                resourceInstanceTypeTree_02->field_20 = 0;
                                exe::ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_02);
                                resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_8.get();
                            }
                            resourceInstanceTypeTree_02->field_20 = resourceInstanceTypeTree_43->field_20;
                            resourceInstanceTypeTree_43->field_20 = 1;
                            resourceInstanceTypeTree_02->resourceInstanceTypeTree_8->field_20 = 1;
                            exe::STL_ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_43);
                            resourceInstanceTypeTree_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (resourceInstanceTypeTree_02->field_20 == 0) {
                            resourceInstanceTypeTree_02->field_20 = 1;
                            resourceInstanceTypeTree_43->field_20 = 0;
                            exe::ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_43);
                            resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.get();
                        }
                        if (resourceInstanceTypeTree_02->field_21 != 0) break;
                        if (resourceInstanceTypeTree_02->resourceInstanceTypeTree_8->field_20 != 1 || resourceInstanceTypeTree_02->resourceInstanceTypeTree_0->field_20 != 1) {
                            if (resourceInstanceTypeTree_02->resourceInstanceTypeTree_0->field_20 == 1) {
                                resourceInstanceTypeTree_02->resourceInstanceTypeTree_8->field_20 = 1;
                                resourceInstanceTypeTree_02->field_20 = 0;
                                exe::STL_ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_02);
                                resourceInstanceTypeTree_02 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_0.get();
                            }
                            resourceInstanceTypeTree_02->field_20 = resourceInstanceTypeTree_43->field_20;
                            resourceInstanceTypeTree_43->field_20 = 1;
                            resourceInstanceTypeTree_02->resourceInstanceTypeTree_0->field_20 = 1;
                            exe::ResourceInstanceTypeTree_RotateLeft(self, resourceInstanceTypeTree_43);
                            resourceInstanceTypeTree_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    resourceInstanceTypeTree_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* resourceInstanceTypeTree_45 = resourceInstanceTypeTree_43->resourceInstanceTypeTree_4.get();
                if (resourceInstanceTypeTree_43 == self->field_4->resourceInstanceTypeTree_4.get()) {
                    resourceInstanceTypeTree_8 = resourceInstanceTypeTree_43;
                    resourceInstanceTypeTree_8->field_20 = 1;
                    leave = true;
                    break;
                }
                resourceInstanceTypeTree_8 = resourceInstanceTypeTree_43;
                resourceInstanceTypeTree_43 = resourceInstanceTypeTree_45;
            }
            if (!leave) resourceInstanceTypeTree_8->field_20 = 1;
        }
    }
    const s32 value_14 = resourceInstanceTypeTree_4->field_14;
    if (value_14 != 0) exe::free(value_14);
    resourceInstanceTypeTree_4->field_14 = 0;
    resourceInstanceTypeTree_4->field_18 = 0;
    resourceInstanceTypeTree_4->field_1C = 0;
    exe::free(resourceInstanceTypeTree_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* resourceInstanceTypeTree_46 = local.resourceInstanceTypeTree_4.get();
    object->field_0 = local.field_0;
    object->resourceInstanceTypeTree_4.address = addressOf(resourceInstanceTypeTree_46);
    return object;
}

// B8A1B0
float SkinItem_GetScalar(SkinItem* self) {
    return self->field_28;
}

// B8F8C0
Group* Group_DeletingDestructor(Group* self, s32 extra, u32 arg1) {
    exe::Group_Destroy(self, extra);
    if (arg1 & 1) exe::GroupPool_ReturnRawSlot(game::exe::var::scene::backValue, self);
    return self;
}

// B915A0
BoneModel* BoneModel_ScalarDelete(BoneModel* self, s32 extra, u32 arg1) {
    exe::BoneModel_Destruct(self, extra);
    if (arg1 & 1) exe::Mit_PoolAllocator_400_32_Free(game::exe::var::scene::backValue2, self);
    return self;
}

// B916C0
SkinModel* SkinModel_ScalarDelete(SkinModel* self, u32 arg1) {
    exe::SkinModel_Destruct(self);
    if (arg1 & 1) exe::Mit_PoolAllocator_404_32_Free(game::exe::var::scene::backValue3, self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_B8F8C0(Cpu& c) { enterPrivate(c, 1, [&] { return Group_DeletingDestructor(incoming<Group*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_B915A0(Cpu& c) { enterPrivate(c, 1, [&] { return BoneModel_ScalarDelete(incoming<BoneModel*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneRegistry_ClearAndReset), "auto_scene", "SceneRegistry_ClearAndReset", GAME_MEMBER(SceneRegistry_ClearAndReset)},
    {EXE_ROW(fn::files::BSP_SceneResource_Construct), "auto_scene", "SceneResource_Construct", enter_B83C50},
    {EXE_ROW(fn::sceneRegistry::eraseKey), "auto_scene", "SceneRegistry_EraseKey", GAME_MEMBER(SceneRegistry_EraseKey)},
    {EXE_ROW(fn::files::BSP_InitializeSceneResource_00b869c0), "auto_scene", "InitializeSceneResource", GAME_MEMBER(InitializeSceneResource)},
    {EXE_ROW(fn::script::BSP_FallbackResourceType_InitializeDescriptor), "auto_scene", "FallbackResourceType_InitializeDescriptor", GAME_MEMBER(FallbackResourceType_InitializeDescriptor)},
    {EXE_ROW(fn::scene::ResourceInterface_ScalarDelete), "auto_scene", "ResourceInterface_ScalarDelete", GAME_MEMBER(ResourceInterface_ScalarDelete)},
    {EXE_ROW(fn::scene::fn_B886B0), "auto_scene", "function_B886B0", GAME_STDCALL(function_B886B0)},
    {EXE_ROW(fn::scene::function_B88DE0), "auto_scene", "function_B88DE0", GAME_MEMBER(function_B88DE0)},
    {EXE_ROW(fn::models::BSP_SkinItem_GetScalar), "auto_scene", "SkinItem_GetScalar", GAME_MEMBER(SkinItem_GetScalar)},
    {s32(game::exe::fn::other::BSP_Group_DeletingDestructor), "auto_scene", "Group_DeletingDestructor", enter_B8F8C0},
    {s32(game::exe::fn::models::BSP_BoneModel_ScalarDelete), "auto_scene", "BoneModel_ScalarDelete", enter_B915A0},
    {EXE_ROW(fn::scene::SkinModel_ScalarDelete), "auto_scene", "SkinModel_ScalarDelete", GAME_MEMBER(SkinModel_ScalarDelete)},
};
extern "C" const x32::Fn k3a_00B83BE0 = GAME_MEMBER(SceneRegistry_ClearAndReset); extern "C" void k3_00B83BE0(x32::Cpu& c) { k3a_00B83BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B83C50 = enter_B83C50; extern "C" void k3_00B83C50(x32::Cpu& c) { k3a_00B83C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B869C0 = GAME_MEMBER(InitializeSceneResource); extern "C" void k3_00B869C0(x32::Cpu& c) { k3a_00B869C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B86A00 = GAME_MEMBER(FallbackResourceType_InitializeDescriptor); extern "C" void k3_00B86A00(x32::Cpu& c) { k3a_00B86A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B886B0 = GAME_STDCALL(function_B886B0); extern "C" void k3_00B886B0(x32::Cpu& c) { k3a_00B886B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8A1B0 = GAME_MEMBER(SkinItem_GetScalar); extern "C" void k3_00B8A1B0(x32::Cpu& c) { k3a_00B8A1B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
