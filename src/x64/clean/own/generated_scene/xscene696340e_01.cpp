// xscene696340e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene696340e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene696340e {
namespace {
// 696340
s32 ObserverEndpoint_NotifySlot08(ObserverEndpoint* self) {
    return exe::ObserverEdges_DispatchSchedule(self, kFunction_ObserverEndpoint_InvokeCallbackSlot08);
}

// 6AC260
Vec3* Entity_ForwardXZNormalized(Entity* self, EntityPose* entityPose, Vec3* to) {
    if (self->worldIsFresh == 0) exe::EntityPose_RefreshWorld(self, entityPose);
    Vector3f vector3f{};
    vector3f.field_0 = self->field_EC;
    vector3f.field_8 = self->field_F4;
    vector3f.field_4 = 0.0f;
    const float length2 = exe::Vector3f_Length(&vector3f);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    to->x = x * vector3f.field_0;
    to->y = 0.0f * x;
    to->z = x * vector3f.field_8;
    return to;
}

// 6AC490
void BuildingPad_SetOccupant(BuildingPad* self, Observer* observer) {
    auto* object = &self->field_1E4;
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object);
    }
}

// 6AC4D0
void EntryList_RegisterWithManager21D0(EntryList* self) {
    if (g_E188A8->landingTroopManager_21D0) {
        auto* object = &self->field_1FC;
        auto* child_0 = object->field_4->field_0.get();
        for (;;) {
            auto* child_4 = object->field_4.get();
            if (child_0 == child_4) break;
            auto* child_8 = child_0->field_8.get();
            s32 value_0 = child_8->field_0;
            if (value_0 == 0) value_0 = child_8->field_8;
            const s32 value = value_0 == 0 ? 0 : value_0 + 484;
            exe::LandingTroopManager_RemoveShip(g_E188A8->landingTroopManager_21D0, value, 0);
            child_0 = child_0->field_0.get();
        }
    }
}

// 6AE280
// to polish: 4 places without a name, block left with break
void MissionLoad_ResolveEntityRefByStringKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, SizedStoragePool* sizedStoragePool) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    Object_17& local2 = argumentObject<Object_17>(6);
    LuaObject luaObject{};
    exe::LuaObject_GetByNativeString(&luaObject2, &luaObject, &local2);
    Object_14 local{};
    String string{};
    exe::NativeString_Substring(exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject)), &local, 3, 0x7fffffff);
    string.destroy();
    SizedStoragePool* sizedStoragePool_4{};
    bool leave{};
    SizedStoragePool* sizedStoragePool2{};
    SizedStoragePool* singleton{};
    SizedStoragePool* sizedStoragePool_42{};
    s32 value2{};
    SizedStoragePool* sizedStoragePool_43{};
    SizedStoragePool* setLightUserdata{};
    do {
        auto* sizedStoragePool_44 = local.sizedStoragePool_4.get();
        leave = false;
        if (sizedStoragePool_44) {
            if (exe::stricmp(sizedStoragePool_44, s32(game::exe::var::rdata::rdata_CEB488)) == 0) {
                value2 = 0;
                setLightUserdata = exe::LuaObject_SetLightUserdata(&luaObject2, &local2, value2);
                sizedStoragePool_4 = local.sizedStoragePool_4.get();
                if (sizedStoragePool_4) {
                    leave = true;
                    break;
                }
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, setLightUserdata));
                sizedStoragePool_43 = local2.sizedStoragePool_4.get();
                if (sizedStoragePool_43) {
                    sizedStoragePool2 = pointer<SizedStoragePool>(local2.field_0 + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_43);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_43, sizedStoragePool2, 1);
                }
                return;
            }
            sizedStoragePool_42 = local.sizedStoragePool_4.get();
            if (sizedStoragePool_42) break;
        }
        sizedStoragePool_42 = pointer<SizedStoragePool>(game::exe::var::data::data_E198FC);
    } while (false);
    if (!leave) {
        const s32 value = u16(exe::function_BF8417(sizedStoragePool_42));
        if (value >= g_F89A10) {
            value2 = at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12);
            setLightUserdata = exe::LuaObject_SetLightUserdata(&luaObject2, &local2, value2);
            sizedStoragePool_4 = local.sizedStoragePool_4.get();
            if (!sizedStoragePool_4) {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, setLightUserdata));
                sizedStoragePool_43 = local2.sizedStoragePool_4.get();
                if (sizedStoragePool_43) {
                    sizedStoragePool2 = pointer<SizedStoragePool>(local2.field_0 + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_43);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_43, sizedStoragePool2, 1);
                }
                return;
            }
        }
        else {
            value2 = at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12);
            setLightUserdata = exe::LuaObject_SetLightUserdata(&luaObject2, &local2, value2);
            sizedStoragePool_4 = local.sizedStoragePool_4.get();
            if (!sizedStoragePool_4) {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, setLightUserdata));
                sizedStoragePool_43 = local2.sizedStoragePool_4.get();
                if (sizedStoragePool_43) {
                    sizedStoragePool2 = pointer<SizedStoragePool>(local2.field_0 + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_43);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_43, sizedStoragePool2, 1);
                }
                return;
            }
        }
    }
    SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(local.field_0 + 1);
    auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
    setLightUserdata = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_4, sizedStoragePool3, 1);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, setLightUserdata));
    sizedStoragePool_43 = local2.sizedStoragePool_4.get();
    if (sizedStoragePool_43) {
        sizedStoragePool2 = pointer<SizedStoragePool>(local2.field_0 + 1);
        singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_43);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_43, sizedStoragePool2, 1);
    }
}

// 6AE870
// to polish: 4 places without a name, block left with break
void MissionLoad_ResolveEntityRefByNumberKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    const s32 value = s32(luaObject2.owned);
    LuaObject luaObject{};
    exe::LuaObject_GetByIndex(&luaObject2, &luaObject, value);
    Object_14 local{};
    String string{};
    exe::NativeString_Substring(exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject)), &local, 3, 0x7fffffff);
    string.destroy();
    SizedStoragePool* sizedStoragePool_4{};
    SizedStoragePool* sizedStoragePool_42{};
    s32 value3{};
    bool leave{};
    do {
        auto* sizedStoragePool_43 = local.sizedStoragePool_4.get();
        leave = false;
        if (sizedStoragePool_43) {
            if (exe::stricmp(sizedStoragePool_43, s32(game::exe::var::rdata::rdata_CEB488)) == 0) {
                value3 = 0;
                exe::LuaObject_SetLightUserdataAtIndex(&luaObject2, value, value3);
                sizedStoragePool_4 = local.sizedStoragePool_4.get();
                if (!sizedStoragePool_4) {
                    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, sizedStoragePool_4));
                    return;
                }
                leave = true;
                break;
            }
            sizedStoragePool_42 = local.sizedStoragePool_4.get();
            if (sizedStoragePool_42) break;
        }
        sizedStoragePool_42 = pointer<SizedStoragePool>(game::exe::var::data::data_E198FC);
    } while (false);
    if (!leave) {
        const s32 value2 = u16(exe::function_BF8417(sizedStoragePool_42));
        if (value2 >= g_F89A10) {
            value3 = at<s32>(g_F89AA8, (value2 - g_F89A60) * 16 + 12);
            exe::LuaObject_SetLightUserdataAtIndex(&luaObject2, value, value3);
            sizedStoragePool_4 = local.sizedStoragePool_4.get();
            if (!sizedStoragePool_4) {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, sizedStoragePool_4));
                return;
            }
        }
        else {
            value3 = at<s32>(g_F89A54, (value2 - g_F89A0C) * 16 + 12);
            exe::LuaObject_SetLightUserdataAtIndex(&luaObject2, value, value3);
            sizedStoragePool_4 = local.sizedStoragePool_4.get();
            if (!sizedStoragePool_4) {
                exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, sizedStoragePool_4));
                return;
            }
        }
    }
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_0 + 1);
    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
    sizedStoragePool_4 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, sizedStoragePool, 1);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, sizedStoragePool_4));
}

// 6AF3D0
s32 EntityNetworkId_FromNameStub(s32 arg1, SizedStoragePool* returnBlock) {
    if (returnBlock) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(arg1 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, sizedStoragePool, 1);
    }
    return addressOf(returnBlock) & 0xFFFF0000u;
}

// 6AFE80
MissionEntityNameMap* MissionEntityNameMap_Construct(MissionEntityNameMap* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_MissionEntityNameMap;
    auto* allocateBlankNode = exe::STL_WarningTree28_AllocateBlankNode();
    object->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 6AFEC0
MissionEntityNameMap* MissionEntityNameMap_ScalarDeletingDestructor(MissionEntityNameMap* self, u32 arg1) {
    auto* object = &self->field_4;
    self->field_0 = kTable_MissionEntityNameMap;
    auto* child_4 = object->field_4.get();
    u32 local[2]{};
    exe::STL_NativeStringIntTree_EraseRange(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6BC030
bool Entity_VKindIs1Or2(Entity* self) {
    const s32 result = callVirtual<s32>(self, 3 /* SetName */);
    if (result != 1 && result != 2) return false;
    return true;
}

// 6D2120
s32 Entity_NthPartOfType0C(Entity* self, s32 arg1) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_348 = self->field_348.get();
        if (!child_348 || value >= u32(self->field_34C - s32(addressOf(child_348)) >> 2)) return 0;
        auto* child_3482 = self->field_348.get();
        const s32 value3 = addressOf(child_3482 + s32(value));
        if (child_3482[s32(value)]->field_4 == 12) {
            if (value2 == arg1) return value3;
            ++value2;
        }
        ++value;
    }
}

// 6D2190
ScenePosition* ScenePosition_FromNamedEntity(ScenePosition* self, ScenePropertyBag* scenePropertyBag, s32 arg1, Vec3* to) {
    self->field_0 = to->x;
    self->field_4 = to->y;
    self->field_8 = to->z;
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, arg1);
    if (find) {
        const s32 stringValue = exe::SceneProperty_GetStringValue(find);
        auto* entityByName = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue);
        if (entityByName) {
            if (entityByName->worldValid == 0) exe::EntityPose_RefreshWorld(entityByName, entityByName);
            self->field_0 = entityByName->field_FC;
            self->field_4 = entityByName->field_100;
            self->field_8 = entityByName->field_104;
        }
    }
    return self;
}

// ---- functions whose arguments come in registers
void enter_6AC260(Cpu& c) { enterPrivate(c, 1, [&] { return Entity_ForwardXZNormalized(incoming<Entity*>(c.ecx), incoming<EntityPose*>(c.eax), incomingArgument<Vec3*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ObserverEndpoint_NotifySlot08), "auto_scene", "ObserverEndpoint_NotifySlot08", GAME_MEMBER(ObserverEndpoint_NotifySlot08)},
    {s32(game::exe::fn::other::BSP_Entity_ForwardXZNormalized), "auto_scene", "Entity_ForwardXZNormalized", enter_6AC260},
    {EXE_ROW(fn::buildingPad::setOccupant), "auto_scene", "BuildingPad_SetOccupant", GAME_MEMBER(BuildingPad_SetOccupant)},
    {EXE_ROW(fn::other::BSP_EntryList_RegisterWithManager21D0), "auto_scene", "EntryList_RegisterWithManager21D0", GAME_MEMBER(EntryList_RegisterWithManager21D0)},
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey), "auto_scene", "MissionLoad_ResolveEntityRefByStringKey", GAME_STDCALL(MissionLoad_ResolveEntityRefByStringKey)},
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveEntityRefByNumberKey), "auto_scene", "MissionLoad_ResolveEntityRefByNumberKey", GAME_STDCALL(MissionLoad_ResolveEntityRefByNumberKey)},
    {EXE_ROW(fn::units::numberForName), "auto_scene", "EntityNetworkId_FromNameStub", GAME_STDCALL(EntityNetworkId_FromNameStub)},
    {EXE_ROW(fn::script::BSP_MissionEntityNameMap_Construct), "auto_scene", "MissionEntityNameMap_Construct", GAME_MEMBER(MissionEntityNameMap_Construct)},
    {EXE_ROW(fn::scene::MissionEntityNameMap_ScalarDeletingDestructor), "auto_scene", "MissionEntityNameMap_ScalarDeletingDestructor", GAME_MEMBER(MissionEntityNameMap_ScalarDeletingDestructor)},
    {EXE_ROW(fn::planes::isAttackOrder), "auto_scene", "Entity_VKindIs1Or2", GAME_MEMBER(Entity_VKindIs1Or2)},
    {EXE_ROW(fn::other::BSP_Entity_NthPartOfType0C), "auto_scene", "Entity_NthPartOfType0C", GAME_MEMBER(Entity_NthPartOfType0C)},
    {EXE_ROW(fn::other::BSP_ScenePosition_FromNamedEntity), "auto_scene", "ScenePosition_FromNamedEntity", GAME_REGISTERS(ScenePosition_FromNamedEntity)},
};
extern "C" const x32::Fn k3a_00696340 = GAME_MEMBER(ObserverEndpoint_NotifySlot08); extern "C" void k3_00696340(x32::Cpu& c) { k3a_00696340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AC490 = GAME_MEMBER(BuildingPad_SetOccupant); extern "C" void k3_006AC490(x32::Cpu& c) { k3a_006AC490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AC4D0 = GAME_MEMBER(EntryList_RegisterWithManager21D0); extern "C" void k3_006AC4D0(x32::Cpu& c) { k3a_006AC4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AF3D0 = GAME_STDCALL(EntityNetworkId_FromNameStub); extern "C" void k3_006AF3D0(x32::Cpu& c) { k3a_006AF3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AFE80 = GAME_MEMBER(MissionEntityNameMap_Construct); extern "C" void k3_006AFE80(x32::Cpu& c) { k3a_006AFE80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006BC030 = GAME_MEMBER(Entity_VKindIs1Or2); extern "C" void k3_006BC030(x32::Cpu& c) { k3a_006BC030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D2190 = GAME_REGISTERS(ScenePosition_FromNamedEntity); extern "C" void k3_006D2190(x32::Cpu& c) { k3a_006D2190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006AC260 = &::game::xscene696340e::enter_6AC260; extern "C" void k3_006AC260(x32::Cpu& c) { k3a_006AC260(c); }   // K3 direct target (batch 6: adapter of this module)
