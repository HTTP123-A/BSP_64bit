// xscene696340e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene696340e_calls.h"
#include "../auto/plain_support.h"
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
            ::game::checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_4) break;
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            auto* child_8 = child_0->field_8.get();
            s32 value_0 = child_8->field_0;
            if (value_0 == 0) value_0 = child_8->field_8;
            const s32 value = value_0 == 0 ? 0 : value_0 + 484;
            exe::LandingTroopManager_RemoveShip(g_E188A8->landingTroopManager_21D0, value, 0);
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 6AE280
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_6AE280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionLoad_ResolveEntityRefByStringKey;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = entry + 0x18;
    word34 = eax;
    ecx = entry - 0x20;
    word38 = ecx;
    ecx = entry + 4;
    word4 = 1;
    enter(c, entry - 0x38, game::exe::fn::units::valueAtString, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x33);  // LuaObject_GetByNativeString_00b68100
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x30, game::exe::fn::lua::text, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x41);  // LuaObject_GetString
    word34 = eax;
    ecx = entry - 0x28;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x4B);  // NativeString_Assign
    word34 = 0x7FFFFFFFu;
    word38 = 3;
    edx = entry - 0x30;
    word3C = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x63);  // NativeString_Substring
    eax = word24;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at6AE307;
    ecx = word28;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x80);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x87);  // SizedStoragePool_ReturnBlock
at6AE307:
    eax = word2C;
    if (eax == 0) goto at6AE332;
    word34 = game::exe::var::rdata::rdata_CEB488;
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::stricmp, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x9A);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at6AE32A;
    eax = 0;
    goto at6AE373;
at6AE32A:
    eax = word2C;
    if (eax != 0) goto at6AE337;
at6AE332:
    eax = game::exe::var::data::data_E198FC;
at6AE337:
    word34 = eax;
    enter(c, entry - 0x34, game::exe::fn::other::fn_BF8417, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0xBD);
    eax = u16(eax);
    if (s32(eax) >= s32(memory<u32>(game::exe::var::data::endOfFirstUnits))) goto at6AE360;
    eax -= memory<u32>(game::exe::var::planes::lowNumbers);
    ecx = memory<u32>(game::exe::var::data::firstUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + ecx + 0xC);
    goto at6AE373;
at6AE360:
    eax -= memory<u32>(game::exe::var::planes::highNumbers);
    edx = memory<u32>(game::exe::var::data::secondUnitTable);
    eax = eax << 4;
    eax = memory<u32>(eax + edx + 0xC);
at6AE373:
    word34 = eax;
    eax = entry + 0x18;
    word38 = eax;
    ecx = entry + 4;
    enter(c, entry - 0x38, game::exe::fn::mission::setUserdataAtName, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x102);  // LuaObject_SetLightUserdata
    ecx = word2C;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6AE3A5;
    eax = word30;
    word34 = 1;
    eax += 1;
    word38 = eax;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x11E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x125);  // SizedStoragePool_ReturnBlock
at6AE3A5:
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x30, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x133);  // LuaObject_Destruct
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x30, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x141);  // LuaObject_Destruct
    ecx = arg7;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at6AE3E8;
    eax = arg6;
    word34 = 1;
    eax += 1;
    word38 = eax;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x161);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey + 0x168);  // SizedStoragePool_ReturnBlock
at6AE3E8:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x20; return;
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
        ::game::checked::checkIndex<4>(advance(self, 0x344), value);
        auto* child_3482 = self->field_348.get();
        auto* slot = advance(child_3482, s32(value * 4u));
        const s32 value3 = addressOf(slot);
        if ((*slot)->field_4 == 12) {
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
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey), "auto_scene", "MissionLoad_ResolveEntityRefByStringKey", enter_6AE280},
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
