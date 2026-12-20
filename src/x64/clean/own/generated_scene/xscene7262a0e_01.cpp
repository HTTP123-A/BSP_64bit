// xscene7262a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7262a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7262a0e {
namespace {
// 7262A0
void function_7262A0(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x2AAAAAAA)) exe::function_725CC0();
    u32 value_4 = self->field_4;
    if (value_4 != 0u) {
        const u32 value = (self->field_C - s32(value_4)) / 6;
        value_4 = value;
    }
    if (value_4 >= addressOf(bad_alloc_std)) return;
    const u32 result = exe::function_722840(bad_alloc_std);
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const u32 value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, at<u32>(self, 8));
    exe::STL_UninitCopy6(value_42, value_8, result, self, bad_alloc_std, 0);
    const u32 value_43 = self->field_4;
    s32 value2{};
    if (value_43 == 0u) {
        value2 = 0;
    }
    else {
        const s32 value3 = (self->field_8 - s32(value_43)) / 6;
        value2 = value3;
    }
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 6;
    self->field_8 = s32(result) + value2 * 6;
    self->field_4 = result;
}

// 726490
Object_4* function_726490(Object_3* self, Object_4* object, Object_3* object2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 6;
        if (value3 != 0) {
            ::game::checked::checkIteratorRange(value_4, value_8);
            ::game::checked::checkIteratorOwner(addressOf(object2), addressOf(self));
            const s32 value4 = (arg3 - value_4) / 6;
            value2 = value4;
            exe::STL_Vector_InsertN6(self, object2, arg3, 1, arg4);
            value_42 = self->field_4;
            ::game::checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value_42) + u32(value2) * 6u);
            ::game::checked::checkIteratorPoint(self, value);
            object->field_4 = value;
            object->field_0.address = addressOf(self);
            return object;
        }
    }
    value2 = 0;
    exe::STL_Vector_InsertN6(self, object2, arg3, 1, arg4);
    value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value_42) + u32(value2) * 6u);
    ::game::checked::checkIteratorPoint(self, value);
    object->field_4 = value;
    object->field_0.address = addressOf(self);
    return object;
}

// 726670
void function_726670(Object_3* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 6;
        value = value2;
    }
    Object_4 local{};
    if (value_4 != 0) {
        const u32 value3 = (self->field_C - value_4) / 6;
        if (value < value3) {
            const s32 value_8 = self->field_8;
            part<u8>(local.field_0, 0) = 0;
            exe::STL_UninitFillN6(value_8, 1, arg1, self, arg1, local.field_0);
            self->field_8 = value_8 + 6;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    ::game::checked::checkIteratorRange(value_4, value_82);
    exe::function_726490(self, &local, self, value_82, arg1);
}

// 7268D0
GeomMeshResourceItem* GeomMeshResourceItem_Construct(GeomMeshResourceItem* self) {
    exe::ResourceItem_ConstructReferenceBase(self);
    self->field_0 = kTable_GeomMeshResourceItem;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    return self;
}

// 726C80
s32 function_726C80(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_GeomMeshElements(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 44 + arg1;
}

// 726D80
void GeomMeshElementVector_Reserve(GeomMeshElementVector* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x5D1745D)) exe::function_725C50();
    u32 value_4 = self->field_4;
    if (value_4 != 0u) {
        const u32 value = (self->field_C - s32(value_4)) / 44;
        value_4 = value;
    }
    if (value_4 >= addressOf(bad_alloc_std)) return;
    const u32 result = exe::function_7227E0(bad_alloc_std);
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const u32 value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, at<u32>(self, 8));
    exe::STL_UninitCopy_GeomMeshElements(value_42, value_8, result, self, bad_alloc_std, 0);
    const u32 value_43 = self->field_4;
    s32 value2{};
    if (value_43 == 0u) {
        value2 = 0;
    }
    else {
        const s32 value3 = (self->field_8 - s32(value_43)) / 44;
        value2 = value3;
    }
    if (value_43 != 0u) {
        exe::STL_DestroyRange_GeomMeshElement(value_43, self->field_8);
        exe::free(self->field_4);
    }
    self->field_C = s32(addressOf(bad_alloc_std)) * 44 + s32(result);
    self->field_8 = value2 * 44 + s32(result);
    self->field_4 = result;
}

// 7271B0
Object_8* function_7271B0(Object_7* self, Object_8* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 44;
        if (value3 != 0) {
            ::game::checked::checkIteratorRange(value_4, value_8);
            ::game::checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 44;
            value2 = value4;
            exe::STL_Vector_InsertN_GeomMeshElements(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            ::game::checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value_42) + u32(value2) * 44u);
            ::game::checked::checkIteratorPoint(self, value);
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::STL_Vector_InsertN_GeomMeshElements(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value_42) + u32(value2) * 44u);
    ::game::checked::checkIteratorPoint(self, value);
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// 728340
void SceneNode_ClearFlagsRecursive(SceneNode* self, s32 flags) {
    auto* sceneNode_34 = self->sceneNode_34.get();
    self->mask &= ~flags;
    while (sceneNode_34) {
        exe::SceneNode_ClearFlagsRecursive(sceneNode_34, flags);
        sceneNode_34 = sceneNode_34->next.get();
    }
}

// 72A090
bool Entity_GetDestroyedProperty(TurningGunBase* self, Object_11* object, u32, u8* to) {
    const s32 value_4 = object->field_4;
    if (value_4 == 0 || exe::stricmp(value_4, kText_destroyed) != 0) return false;
    *to = self->field_3B8;
    return true;
}

// 735990
FileStoreFactory* Vt00CFE9F4_ScalarDeletingDestruct(FileStoreFactory* self, u32 arg1) {
    self->field_0 = kTable_FileStoreFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 737CE0
// to polish: 4 places without a name
void StringMapNode_DestroyPayloads(StringMapNode* self) {
    const s32 value_C = self->field_C;
    if (value_C != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(self, 8) * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_C, sizedStoragePool, 1);
    }
    as<String>(self)->destroy();
}

// 73C330
void StringMap_DestroyBuckets(StringMap* self) {
    exe::StringMap_Clear(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_7262A0), "auto_scene", "function_7262A0", GAME_MEMBER(function_7262A0)},
    {EXE_ROW(fn::scene::fn_726490), "auto_scene", "function_726490", GAME_MEMBER(function_726490)},
    {EXE_ROW(fn::scene::fn_726670), "auto_scene", "function_726670", GAME_MEMBER(function_726670)},
    {EXE_ROW(fn::scene::GeomMeshResourceItem_Construct), "auto_scene", "GeomMeshResourceItem_Construct", GAME_MEMBER(GeomMeshResourceItem_Construct)},
    {EXE_ROW(fn::scene::fn_726C80), "auto_scene", "function_726C80", GAME_MEMBER(function_726C80)},
    {EXE_ROW(fn::models::BSP_GeomMeshElementVector_Reserve), "auto_scene", "GeomMeshElementVector_Reserve", GAME_MEMBER(GeomMeshElementVector_Reserve)},
    {EXE_ROW(fn::scene::function_7271B0), "auto_scene", "function_7271B0", GAME_MEMBER(function_7271B0)},
    {EXE_ROW(fn::node::clearFlags), "auto_scene", "SceneNode_ClearFlagsRecursive", GAME_MEMBER(SceneNode_ClearFlagsRecursive)},
    {EXE_ROW(fn::scene::Entity_GetDestroyedProperty), "auto_scene", "Entity_GetDestroyedProperty", GAME_MEMBER(Entity_GetDestroyedProperty)},
    {EXE_ROW(fn::scene::Vt00CFE9F4_ScalarDeletingDestruct), "auto_scene", "Vt00CFE9F4_ScalarDeletingDestruct", GAME_MEMBER(Vt00CFE9F4_ScalarDeletingDestruct)},
    {EXE_ROW(fn::weapons::BSP_StringMapNode_DestroyPayloads), "auto_scene", "StringMapNode_DestroyPayloads", GAME_MEMBER(StringMapNode_DestroyPayloads)},
    {EXE_ROW(fn::scene::StringMap_DestroyBuckets), "auto_scene", "StringMap_DestroyBuckets", GAME_MEMBER(StringMap_DestroyBuckets)},
};
extern "C" const x32::Fn k3a_007262A0 = GAME_MEMBER(function_7262A0); extern "C" void k3_007262A0(x32::Cpu& c) { k3a_007262A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726490 = GAME_MEMBER(function_726490); extern "C" void k3_00726490(x32::Cpu& c) { k3a_00726490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726670 = GAME_MEMBER(function_726670); extern "C" void k3_00726670(x32::Cpu& c) { k3a_00726670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726C80 = GAME_MEMBER(function_726C80); extern "C" void k3_00726C80(x32::Cpu& c) { k3a_00726C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00726D80 = GAME_MEMBER(GeomMeshElementVector_Reserve); extern "C" void k3_00726D80(x32::Cpu& c) { k3a_00726D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00728340 = GAME_MEMBER(SceneNode_ClearFlagsRecursive); extern "C" void k3_00728340(x32::Cpu& c) { k3a_00728340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00737CE0 = GAME_MEMBER(StringMapNode_DestroyPayloads); extern "C" void k3_00737CE0(x32::Cpu& c) { k3a_00737CE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
