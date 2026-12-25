// xscene49f9b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/scene/traffic_guard.h"
#include "xscene49f9b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene49f9b0e {
namespace {
// 49F9B0
TrafficRecord* TrafficRecord_Construct(TrafficRecord* self) {
    auto* object = &self->field_34;
    auto* result = exe::function_4858D0();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_40;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object2->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    self->unit = 0;
    self->dir10c = 0;
    self->timer108 = 0;
    self->field_C = 0;
    self->heading118 = 0;
    self->field_30 = 0.0f;
    self->field_2C = 0.0f;
    self->field_28 = 0.0f;
    self->field_24 = 0.0f;
    self->weight120 = 0.0f;
    self->distance11c = 0.0f;
    self->field_20 = 0.0f;
    return self;
}

// 49FA70
TrafficRecord* TrafficRecord_Copy(TrafficRecord* self, Object_6* object) {
    self->unit = object->field_0;
    self->timer108 = object->field_4;
    self->dir10c = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->heading118 = object->field_14;
    self->distance11c = object->field_18;
    self->weight120 = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    exe::STL_Tree_CopyConstruct(&self->field_34, &object->field_34);
    exe::STL_Tree_CopyConstruct_49DEC0(&self->field_40, &object->field_40);
    return self;
}

// 49FB20
void PathRuntime_Destruct(PathRuntime* self) {
    self->field_0 = kTable_PathRuntime;
    exe::TrafficRuntime_KillAllMembers(self);
    const s32 value_124 = self->field_124;
    if (value_124 != 0) exe::free(value_124);
    auto* object = &self->field_110;
    self->field_124 = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_104 = self->field_104;
    if (value_104 != 0) exe::free(value_104);
    self->field_104 = 0;
    self->field_108 = 0;
    self->field_10C = 0;
    const s32 value_F4 = self->field_F4;
    if (value_F4 != 0) exe::free(value_F4);
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_FC = 0;
    const s32 value_E4 = self->field_E4;
    if (value_E4 != 0) exe::free(value_E4);
    self->field_E4 = 0;
    self->field_E8 = 0;
    self->field_EC = 0;
    exe::TrafficRecord_Destruct(&self->field_8C);
    exe::AwardIndexList_DestroyActualStorage(&self->field_78);
    exe::function_485340(&self->field_6C);
    exe::TrafficRecord_Destruct(&self->field_20);
    exe::ListNode_Destruct(self);
}

// 49FC80
// to polish: 50 places without a name
SoldierType* SoldierType_ConstructWithAnims(SoldierType* self, s32 arg1, LuaObject* luaObject) {
    exe::SoldierType_ConstructFromLua(self, arg1, luaObject);
    auto* object = &self->field_3C;
    self->fireChance = kTable_SoldierType;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    auto* object2 = &self->field_4C;
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    auto* object3 = &self->field_6C;
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_4 = object->field_4;
    ::game::checked::checkIteratorRange(value_4, object->field_8);
    String string{};
    exe::STL_CheckedNativeStringVector_EraseRange(object, &string, object, value_4, object, value_8);
    const s32 value_82 = object2->field_8;
    ::game::checked::checkIteratorRange(object2->field_4, value_82);
    const s32 value_42 = object2->field_4;
    ::game::checked::checkIteratorRange(value_42, object2->field_8);
    exe::STL_CheckedNativeStringVector_EraseRange(object2, &string, object2, value_42, object2, value_82);
    const s32 value_64 = self->field_64;
    ::game::checked::checkIteratorRange(self->field_60, value_64);
    const s32 value_60 = self->field_60;
    ::game::checked::checkIteratorRange(value_60, self->field_64);
    void* p = &self->field_5C;
    exe::STL_CheckedNativeStringVector_EraseRange(p, &string, p, value_60, p, value_64);
    struct { LuaObject part; u8 rest[56]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_AnimRun);
    if (!exe::LuaObject_IsNil(&luaObject2)) {
        exe::LuaObject_Construct(advance(&luaObject2, 20));
        exe::LuaObject_Construct(advance(&luaObject2, 40));
        exe::LuaObject_IterateFirst(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
        s32 isUnbound = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        while (u8(isUnbound) == 0) {
            const s32 string2 = exe::LuaObject_GetString(advance(&luaObject2, 40));
            string.construct(pointer<char>(string2));
            auto* characters = string.characters.get();
            exe::STL_CheckedNativeStringVector_Append(object, &string);
            if (characters) {
                const s32 value = string.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
            }
            exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
            isUnbound = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        }
        exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(advance(&luaObject2, 40), isUnbound));
    }
    exe::LuaObject_Destruct(advance(&luaObject2, 40), exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(luaObject, advance(&luaObject2, 40), kText_AnimFire)));
    if (!exe::LuaObject_IsNil(&luaObject2)) {
        exe::LuaObject_Construct(advance(&luaObject2, 20));
        exe::LuaObject_Construct(advance(&luaObject2, 40));
        exe::LuaObject_IterateFirst(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
        s32 isUnbound2 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        while (u8(isUnbound2) == 0) {
            const s32 string3 = exe::LuaObject_GetString(advance(&luaObject2, 40));
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string3)))), 1);
            auto* characters2 = string.characters.get();
            const s32 length2 = string.length;
            if (characters2) std::memcpy(characters2, pointer<void>(string3), u32(length2 + 1));
            exe::STL_CheckedNativeStringVector_Append(object2, &string);
            if (characters2) {
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length2 + 1, 1);
            }
            exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
            isUnbound2 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        }
        exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(advance(&luaObject2, 40), isUnbound2));
    }
    exe::LuaObject_Destruct(advance(&luaObject2, 40), exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(luaObject, advance(&luaObject2, 40), kText_AnimDie)));
    if (!exe::LuaObject_IsNil(&luaObject2)) {
        exe::LuaObject_Construct(advance(&luaObject2, 20));
        exe::LuaObject_Construct(advance(&luaObject2, 40));
        exe::LuaObject_IterateFirst(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
        s32 isUnbound3 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        while (u8(isUnbound3) == 0) {
            const s32 string4 = exe::LuaObject_GetString(advance(&luaObject2, 40));
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string4)))), 1);
            auto* characters3 = string.characters.get();
            const s32 length3 = string.length;
            if (characters3) std::memcpy(characters3, pointer<void>(string4), u32(length3 + 1));
            exe::STL_CheckedNativeStringVector_Append(&self->field_5C, &string);
            if (characters3) {
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length3 + 1, 1);
            }
            exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
            isUnbound3 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        }
        exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(advance(&luaObject2, 40), isUnbound3));
    }
    exe::LuaObject_Destruct(advance(&luaObject2, 40), exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(luaObject, advance(&luaObject2, 40), kText_AnimIdle)));
    s32 isNil = exe::LuaObject_IsNil(&luaObject2);
    if (u8(isNil) == 0) {
        exe::LuaObject_Construct(advance(&luaObject2, 20));
        exe::LuaObject_Construct(advance(&luaObject2, 40));
        exe::LuaObject_IterateFirst(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
        s32 isUnbound4 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        while (u8(isUnbound4) == 0) {
            const s32 string5 = exe::LuaObject_GetString(advance(&luaObject2, 40));
            string.length = 0;
            string.characters.address = 0;
            exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string5)))), 1);
            auto* characters4 = string.characters.get();
            const s32 length4 = string.length;
            if (characters4) std::memcpy(characters4, pointer<void>(string5), u32(length4 + 1));
            exe::STL_CheckedNativeStringVector_Append(&self->field_6C, &string);
            if (characters4) {
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, length4 + 1, 1);
            }
            exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject2, 20), advance(&luaObject2, 40));
            isUnbound4 = exe::LuaObject_IsUnbound(advance(&luaObject2, 20));
        }
        isNil = exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(advance(&luaObject2, 40), isUnbound4));
    }
    // memreview: one of a list is drawn by lot, and the lot of none divides by 0. The name is no movement of a model: startSoldier (4B0F80) takes the first one then
    const auto notEmpty = [&](u32 list, u32 key, const char* name) {
        if (x32::m32(list + 4) != x32::m32(list + 8)) return;
        x32::glog("landing troops: a class without %s", name);
        string.construct(pointer<char>(key));
        exe::STL_CheckedNativeStringVector_Append(list, &string);
        string.destroy();
    };
    notEmpty(addressOf(object), kText_AnimRun, "AnimRun");
    notEmpty(addressOf(object2), kText_AnimFire, "AnimFire");
    notEmpty(addressOf(&self->field_5C), kText_AnimDie, "AnimDie");
    notEmpty(addressOf(object3), kText_AnimIdle, "AnimIdle");
    self->field_38 = 1;
    exe::LuaObject_Destruct(&luaObject2, isNil);
    return self;
}

// 4A43C0
TrafficConfig* TrafficConfig_Construct(TrafficConfig* self) {
    auto* object = &self->field_10;
    self->nativeVtable00 = kTable_TrafficManager;
    auto* allocate2 = exe::STL_TrafficTree24_Allocate();
    object->field_4.address = addressOf(allocate2);
    allocate2->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_1C;
    auto* allocate3 = exe::STL_TrafficTree36_Allocate();
    object2->field_4.address = addressOf(allocate3);
    allocate3->field_21 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_28;
    auto* allocate4 = exe::STL_TrafficTree24_Allocate_486180();
    object3->field_4.address = addressOf(allocate4);
    allocate4->field_15 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    auto* object4 = &self->field_34;
    auto* allocate5 = exe::STL_TrafficTree28_Allocate();
    object4->field_4.address = addressOf(allocate5);
    allocate5->field_19 = 1;
    auto* child_410 = object4->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object4->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object4->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object4->field_8 = 0;
    auto* object5 = &self->field_40;
    auto* allocate6 = exe::STL_TrafficStringTree_Allocate();
    object5->field_4.address = addressOf(allocate6);
    allocate6->field_1D = 1;
    auto* child_413 = object5->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object5->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object5->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object5->field_8 = 0;
    auto* object6 = &self->field_4C;
    auto* allocate7 = as<Object_29>(exe::STL_TrafficStringTree_Allocate());
    object6->field_4.address = addressOf(allocate7);
    allocate7->field_1D = 1;
    auto* child_416 = object6->field_4.get();
    child_416->field_4.address = addressOf(child_416);
    auto* child_417 = object6->field_4.get();
    child_417->field_0.address = addressOf(child_417);
    auto* child_418 = object6->field_4.get();
    child_418->field_8.address = addressOf(child_418);
    object6->field_8 = 0;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 4A50D0
SceneTrafficRuntime* SceneTrafficRuntime_Construct(SceneTrafficRuntime* self, s32 arg1, s32 arg2) {
    exe::PathRuntime_Construct(self, arg1, arg2);
    self->field_0 = kText_TJ;
    self->field_14C = arg2;
    s32 value_24 = self->field_24;
    s32 value_28 = self->field_28;
    if (value_24 < value_28) value_28 = value_24;
    const s32 value_282 = self->field_28;
    if (value_24 <= value_282) value_24 = value_282;
    Vec3 place{};
    auto* transformPointToWorld = exe::ScenePath_TransformPointToWorld(self->scenePath_20, &place, value_28);
    self->field_150.field_C = transformPointToWorld->x;
    auto* aabb3 = &self->field_150;
    s32 i = value_28 + 1;
    self->field_150.field_10 = transformPointToWorld->y;
    self->field_150.field_14 = transformPointToWorld->z;
    aabb3->field_0 = self->field_150.field_C;
    aabb3->field_4 = self->field_150.field_10;
    aabb3->field_8 = self->field_150.field_14;
    for (; i <= value_24; ++i) exe::Aabb3_IncludePoint(aabb3, exe::ScenePath_TransformPointToWorld(self->scenePath_20, &place, i));
    aabb3->field_0 -= self->field_138;
    aabb3->field_4 -= self->field_13C;
    aabb3->field_8 -= self->field_140;
    self->field_150.field_C = self->field_138 + self->field_150.field_C;
    self->field_150.field_10 = self->field_13C + self->field_150.field_10;
    self->field_150.field_14 = self->field_140 + self->field_150.field_14;
    auto* child_D8 = self->field_D8.get();
    self->field_168.address = 0;
    if (child_D8) {
        auto* child_48 = child_D8->field_48.get();
        float x = 1e+06f;
        Vec3 place2{};
        u32 local[16]{};
        EntityPose* entityPose_3C{};
        s32 value{};
        float y{};
        Matrix* multiply4x4{};
        float x2{};
        ScenePath* scenePath_20{};
        float z{};
        s32 value_4{};
        Vec3* transformPointToWorld2{};
        float x3{};
        EntityPose* entityPose_3C2{};
        Object_37* object{};
        while (child_48) {
            if (callVirtual<bool>(child_48, 23, {28})) {
                s32 value2 = 0;
                float x4 = 1e+10f;
                for (;;) {
                    scenePath_20 = self->scenePath_20.get();
                    value_4 = scenePath_20->pointers.field_4;
                    object = &scenePath_20->pointers;
                    value = value_4 != 0 ? object->field_8 - value_4 >> 2 : 0;
                    if (value2 >= value) break;
                    if (child_48->field_C8 == 0) {
                        entityPose_3C = child_48->entityPose_3C.get();
                        if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, value);
                        entityPose_3C2 = child_48->entityPose_3C.get();
                        if (!entityPose_3C2) {
                            multiply4x4 = &child_48->field_74;
                        }
                        else {
                            multiply4x4 = exe::Matrix_Multiply4x4(&child_48->field_74, local, &entityPose_3C2->world);
                        }
                        child_48->field_CC = multiply4x4->row;
                        child_48->field_D0 = multiply4x4->field_4;
                        child_48->field_D4 = multiply4x4->field_8;
                        child_48->field_D8 = multiply4x4->w0;
                        child_48->field_DC = multiply4x4->up;
                        child_48->field_E0 = multiply4x4->field_14;
                        child_48->field_E4 = multiply4x4->field_18;
                        child_48->field_E8 = multiply4x4->w1;
                        child_48->field_EC = multiply4x4->forward;
                        child_48->field_F0 = multiply4x4->field_24;
                        child_48->field_F4 = multiply4x4->field_28;
                        child_48->field_F8 = multiply4x4->w2;
                        child_48->field_FC = multiply4x4->place;
                        child_48->field_100 = multiply4x4->field_34;
                        child_48->field_104 = multiply4x4->field_38;
                        child_48->field_108 = multiply4x4->one;
                        child_48->field_C8 = 1;
                        child_48->field_10C = 0;
                    }
                    transformPointToWorld2 = exe::ScenePath_TransformPointToWorld(self->scenePath_20, &place2, value2);
                    place.x = transformPointToWorld2->x - child_48->field_FC;
                    place.y = transformPointToWorld2->y - child_48->field_100;
                    place.z = transformPointToWorld2->z - child_48->field_104;
                    y = place.y;
                    x2 = place.x;
                    z = place.z;
                    x3 = y * y + x2 * x2 + z * z;
                    if (x4 > x3) x4 = x3;
                    ++value2;
                }
                if (x > x4) {
                    self->field_168.address = addressOf(child_48);
                    x = x4;
                }
            }
            child_48 = child_48->field_44.get();
        }
    }
    self->field_16C = 0;
    exe::SceneTrafficRuntime_RemapSideTemplates(self);
    self->field_16C = 1;
    exe::SceneTrafficRuntime_RemapSideTemplates(self);
    self->field_16C = 3;
    return self;
}

// 4A5470
// to polish: 12 places without a name
UnitPathRuntime* UnitPathRuntime_Construct(UnitPathRuntime* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::PathRuntime_Construct(self, arg1, arg3);
    self->field_0 = kText__0kJ;
    self->field_14C = arg2;
    s32 value_24 = self->field_24;
    s32 value_28 = self->field_28;
    if (value_24 < value_28) value_28 = value_24;
    const s32 value_282 = self->field_28;
    if (value_24 <= value_282) value_24 = value_282;
    u32 local[3]{};
    auto* pointToWorldCached = exe::ScenePath_PointToWorldCached(self->scenePath_20, local, value_28);
    float x = pointToWorldCached->x;
    float z = pointToWorldCached->z;
    float y = pointToWorldCached->y;
    s32 value = value_28 + 1;
    Aabb3 aabb3{};
    aabb3.field_C = x;
    aabb3.field_10 = y;
    aabb3.field_14 = z;
    aabb3.field_0 = x;
    aabb3.field_4 = y;
    aabb3.field_8 = z;
    float x_14{};
    float x_C{};
    if (value > value_24) {
        x_14 = z;
        x_C = x;
    }
    else {
        do {
            exe::Aabb3_IncludePoint(&aabb3, exe::ScenePath_PointToWorldCached(self->scenePath_20, local, value));
            ++value;
        } while (value <= value_24);
        x_14 = aabb3.field_14;
        x_C = aabb3.field_C;
        z = aabb3.field_8;
        y = aabb3.field_4;
        x = aabb3.field_0;
    }
    self->field_150 = x;
    self->field_154 = y;
    self->field_158 = z;
    self->field_15C = x;
    self->field_160 = y;
    self->field_164 = x_14;
    self->field_168 = x_C;
    self->field_16C = y;
    self->field_170 = x_14;
    self->field_174 = x_C;
    self->field_178 = y;
    self->field_17C = z;
    const float x2 = float(s32(u32(at<u16>(pointer<u8>(arg2), 372) * 0x7b913 + 0x67933) % 0x5A1C9u)) / 369097.0f * 6e+01f;
    self->field_84 = x2;
    return self;
}

// 4A5620
void TrafficManager_BuildRuntime(TrafficManager* self) {
    auto* object_41 = g_F8A08C.get();
    auto* object_412 = g_F8A088.get();
    ::game::checked::checkIteratorRange(addressOf(object_412), addressOf(object_41));
    Object_40 local{};
    for (;;) {
        ::game::checked::checkIteratorRange(g_F8A088.address, addressOf(object_41));
        if (object_412 == object_41) return;
        ::game::checked::checkIterator(addressOf(object_412) < addressOf(object_41));
        const s32 value_0 = object_412->field_0;
        if (const char* no = pointer<traffic::Record>(value_0)->missing()) {   // memreview: the exe read from address 3Ch, 0Ch or outside the points
            x32::glog("scene traffic: an item has no %s, it is left out", no);
            object_412 = advance(object_412, 4);
            continue;
        }
        pointer<traffic::Record>(value_0)->keepOnPath();
        void* p = &self->field_10;
        local.field_0 = value_0;
        auto* result = exe::function_499320(p, &local);
        if (!*result) {
            auto* allocate2 = as<SceneTrafficRuntime>(allocate(368u));
            local.sceneTrafficRuntime_4.address = addressOf(allocate2);
            SceneTrafficRuntime* construct{};
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::SceneTrafficRuntime_Construct(allocate2, self->field_8, value_0);
            }
            (*exe::function_499320(p, &local)).address = addressOf(construct);
        }
        object_41 = g_F8A08C.get();
        ::game::checked::checkIterator(addressOf(object_412) < addressOf(object_41));
        object_412 = advance(object_412, 4);
    }
}

// 4A5750
Object_47* function_4A5750(Object_42* self, Object_43* object) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const s32 value_0 = object->field_0;
        do {
            if (child_42->field_C >= u32(value_0)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_44 local2{};
    Object_45 local3{};
    if (child_4 == self->field_4.get() || u32(object->field_0) < child_4->field_C) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = object->field_0;
        exe::function_496580(&local3.field_4, &local2);
        auto* insertHint = exe::STL_Tree_InsertHint(self, local, self, child_4, &local3);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
        const s32 value_8 = local3.field_8;
        if (value_8 != 0) exe::free(value_8);
        const s32 value_4 = local2.field_4;
        local3.field_8 = 0;
        local3.field_C = 0;
        local3.field_10 = 0;
        if (value_4 != 0) exe::free(value_4);
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
    }
    ::game::checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 4A5B30
void function_4A5B30(s32 value, s32 arg1, Aabb* aabb) {
    Object_43& local = argumentObject<Object_43>(1);
    Object_42* object = pointer<Object_42>(value + 28);
    auto* result = exe::function_4A5750(object, &local);
    auto* child_4 = result->field_4.get();
    if (addressOf(child_4) > u32(result->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);   // 4A5B49: the exe's checked iterator (begin() past end()) stops the game before the erase
    auto* result2 = exe::function_4A5750(object, &local);
    const s32 value2 = addressOf(child_4 + 1);
    const s32 value3 = result2->field_8 - value2 >> 2;
    if (value3 > 0) {
        const s32 value4 = value3 * 4;
        exe::memmove_s(child_4, value4, value2, value4);
    }
    result2->field_8 -= 4;
}

// 4A5C60
void UnitTraffic_KillInBox(UnitTraffic* self, s32 arg1, Aabb* aabb) {
    Object_43& local5 = argumentObject<Object_43>(1);
    auto* result = exe::function_4A5750(&self->field_1C, &local5);
    auto* child_4 = result->field_4.get();
    const s32 value = child_4 ? result->field_8 - s32(addressOf(child_4)) >> 2 : 0;
    if (value <= 0) return;
    s32 value2 = 0;
    for (;;) {
        ::game::checked::checkIndex<4>(result, value2);
        child_4 = result->field_4.get();
        if ((*advance(child_4, s32(u32(value2) * 4u)))->field_4 == 3) break;
        ++value2;
        if (value2 >= value) return;
    }
    ::game::checked::checkIndex<4>(result, value2);
    auto* object = advance(result->field_4.get(), s32(u32(value2) * 4u))->get();
    const s32 value_24 = object->field_24;
    local5.field_0 = 0;
    if (value_24 > 0) {
        s32 value3 = 0;
        Object_52 local{};
        u32 local2[3]{};
        u32 local3[3]{};
        u32 local4[16]{};
        for (;;) {
            auto* child_88 = object->field_88.get();
            void* p = advance(object, 0x80);
            ::game::checked::checkIteratorRange(addressOf(child_88), at<u32>(object, 0x8C));
            ::game::checked::checkIterator(p != nullptr);
            local.field_4.address = addressOf(child_88);
            local.field_8 = 0u;
            ::game::checked::checkIterator(p != nullptr);
            local.field_0.address = addressOf(p);
            exe::STL_BitIterator_Advance(&local, local5.field_0);
            auto* child_42 = local.field_4.get();
            const u32 owner = local.field_0.address;
            if (!owner) {
                ::game::checked::checkIterator(false);
                ::game::checked::checkIterator(false);
            }
            ::game::checked::checkIterator(owner && child_42);
            const u32 first = at<u32>(owner, 8);
            ::game::checked::checkIteratorRange(first, at<u32>(owner, 12));
            const u32 value_8 = local.field_8;
            ::game::checked::checkIterator((u32(s32(addressOf(child_42) - first) >> 2) << 5) + value_8 < at<u32>(owner, 0));
            const s32 value4 = 1u << s32(value_8 & 0x1Fu);
            if (!(*child_42 & value4)) {
                auto* child_20 = object->field_20.get();
                Matrix* matrix{};
                if (child_20->field_C8 == 0) {
                    auto* entityPose_3C = child_20->entityPose_3C.get();
                    if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, value4);
                    auto* entityPose_3C2 = child_20->entityPose_3C.get();
                    Matrix* multiply4x4{};
                    if (!entityPose_3C2) {
                        multiply4x4 = &child_20->field_74;
                    }
                    else {
                        multiply4x4 = exe::Matrix_Multiply4x4(&child_20->field_74, local4, &entityPose_3C2->world);
                    }
                    matrix = &child_20->field_CC;
                    exe::Matrix_Copy4x4X87(matrix, multiply4x4);
                    child_20->field_C8 = 1;
                    child_20->field_10C = 0;
                }
                else {
                    matrix = &child_20->field_CC;
                }
                const s32 value_538 = object->field_20->field_538;
                Object_54* object2 = pointer<Object_54>(value_538 + 1772);
                ::game::checked::checkIndexShift<6>(object2, local5.field_0);
                exe::Vector3f_TransformAffinePoint(value3 + object2->field_4 + 48, local2, matrix);
                auto* aabb_4 = local5.aabb_4.get();
                if (exe::Aabb_Overlaps(aabb_4, &aabb_4->hi, local2, local2)) {
                    auto* result2 = exe::function_48F930(&object->field_80, local3, local5.field_0);
                    const u32 writeOwner = at<u32>(result2, 0);
                    ::game::checked::checkIterator(writeOwner && result2->field_4.address);
                    const u32 writeFirst = at<u32>(writeOwner, 8);
                    const u32 bit = result2->field_8;
                    ::game::checked::checkIteratorRange(writeFirst, at<u32>(writeOwner, 12));
                    ::game::checked::checkIterator((u32(s32(result2->field_4.address - writeFirst) >> 2) << 5) + bit < at<u32>(writeOwner, 0));
                    auto* child_43 = result2->field_4.get();
                    *child_43 = *child_43 | (1u << s32(result2->field_8 & 0x1Fu));
                    ::game::checked::checkIndex<4>(advance(object, 0x70), local5.field_0);
                    Ref<MissionEntity>* p2 = pointer<Ref<MissionEntity>>(object->field_74 + u32(local5.field_0) * 4u);
                    auto* p22 = (*p2).get();
                    if (p22) {
                        callVirtual(p22, 69, {0});
                        exe::MissionEntity_Kill(*p2, 2);
                        (*p2).address = 0;
                    }
                }
            }
            value3 += 64;
            const s32 value5 = local5.field_0 + 1;
            const s32 value_242 = object->field_24;
            local5.field_0 = value5;
            if (value5 >= value_242) return;
        }
    }
}

// 4A6510
void OwnedPathRuntime_Destruct(OwnedPathRuntime* self) {
    self->field_0 = kText__0kJ;
    exe::function_4A5B30(g_E188A8->field_21D0, self->field_14C, self);
    exe::PathRuntime_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TrafficRecord_Construct), "auto_scene", "TrafficRecord_Construct", GAME_MEMBER(TrafficRecord_Construct)},
    {EXE_ROW(fn::other::BSP_TrafficRecord_Copy), "auto_scene", "TrafficRecord_Copy", GAME_MEMBER(TrafficRecord_Copy)},
    {EXE_ROW(fn::other::BSP_PathRuntime_Destruct), "auto_scene", "PathRuntime_Destruct", GAME_MEMBER(PathRuntime_Destruct)},
    {EXE_ROW(fn::models::BSP_SoldierType_ConstructWithAnims), "auto_scene", "SoldierType_ConstructWithAnims", GAME_MEMBER(SoldierType_ConstructWithAnims)},
    {EXE_ROW(fn::scene::TrafficConfig_Construct), "auto_scene", "TrafficConfig_Construct", GAME_MEMBER(TrafficConfig_Construct)},
    {EXE_ROW(fn::other::BSP_SceneTrafficRuntime_Construct), "auto_scene", "SceneTrafficRuntime_Construct", GAME_MEMBER(SceneTrafficRuntime_Construct)},
    {EXE_ROW(fn::other::BSP_UnitPathRuntime_Construct), "auto_scene", "UnitPathRuntime_Construct", GAME_MEMBER(UnitPathRuntime_Construct)},
    {EXE_ROW(fn::other::BSP_TrafficManager_BuildRuntime), "auto_scene", "TrafficManager_BuildRuntime", GAME_MEMBER(TrafficManager_BuildRuntime)},
    {EXE_ROW(fn::scene::fn_4A5750), "auto_scene", "function_4A5750", GAME_MEMBER(function_4A5750)},
    {EXE_ROW(fn::scene::fn_4A5B30), "auto_scene", "function_4A5B30", GAME_MEMBER(function_4A5B30)},
    {EXE_ROW(fn::scene::UnitTraffic_KillInBox), "auto_scene", "UnitTraffic_KillInBox", GAME_MEMBER(UnitTraffic_KillInBox)},
    {EXE_ROW(fn::other::BSP_OwnedPathRuntime_Destruct), "auto_scene", "OwnedPathRuntime_Destruct", GAME_MEMBER(OwnedPathRuntime_Destruct)},
};
extern "C" const x32::Fn k3a_0049FC80 = GAME_MEMBER(SoldierType_ConstructWithAnims); extern "C" void k3_0049FC80(x32::Cpu& c) { k3a_0049FC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A50D0 = GAME_MEMBER(SceneTrafficRuntime_Construct); extern "C" void k3_004A50D0(x32::Cpu& c) { k3a_004A50D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049F9B0 = GAME_MEMBER(TrafficRecord_Construct); extern "C" void k3_0049F9B0(x32::Cpu& c) { k3a_0049F9B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049FA70 = GAME_MEMBER(TrafficRecord_Copy); extern "C" void k3_0049FA70(x32::Cpu& c) { k3a_0049FA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049FB20 = GAME_MEMBER(PathRuntime_Destruct); extern "C" void k3_0049FB20(x32::Cpu& c) { k3a_0049FB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A5470 = GAME_MEMBER(UnitPathRuntime_Construct); extern "C" void k3_004A5470(x32::Cpu& c) { k3a_004A5470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A5620 = GAME_MEMBER(TrafficManager_BuildRuntime); extern "C" void k3_004A5620(x32::Cpu& c) { k3a_004A5620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A5750 = GAME_MEMBER(function_4A5750); extern "C" void k3_004A5750(x32::Cpu& c) { k3a_004A5750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A5B30 = GAME_MEMBER(function_4A5B30); extern "C" void k3_004A5B30(x32::Cpu& c) { k3a_004A5B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004A6510 = GAME_MEMBER(OwnedPathRuntime_Destruct); extern "C" void k3_004A6510(x32::Cpu& c) { k3a_004A6510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
