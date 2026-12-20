// xscene70bee0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene70bee0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene70bee0e {
namespace {
// 70BEE0
void FlagModel_Setup(FlagModel* self, s32 extra, s32 arg1) {
    exe::FlagParams_Assign(&self->field_184, arg1);
    exe::FlagModel_BuildGeometry(self, extra);
    auto* child_194 = self->field_194.get();
    Object_3 local{};
    local.field_0 = g_F87574;
    local.field_4 = g_F87578;
    local.field_8 = g_F8757C;
    const float x_44 = child_194->field_44;
    float x_48 = child_194->field_48;
    if (x_44 > x_48) x_48 = x_44;
    local.field_C = x_48 * 4.0f;
    exe::NativeParticleGeometry_SetBounds(exe::GeneratedModel_GetGeometry(self, 0), &local);
    exe::MeshElement_SetBounds(exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self, 0), 0), &local);
    exe::GeneratedModel_SetLocalBounds(self, &local);
}

// 711A20
// to polish: block left with break
void SceneNode_SetNumberingRecursive(SceneNode* self, s32 extra) {
    s32* p = pointer<s32>(self->vtable + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType}) && exe::GeneratedModel_HasGeometry(self) != 0u) {
        u32 value = 0u;
        u32 value2 = 0u;
        Object_8* material{};
        s32 strstr{};
        s32 strstr2{};
        Object_9* name{};
        u32 i{};
        s32 value_4{};
        bool leave{};
        LogicalTextureBase* logicalTextureBase{};
        LogicalTextureBase* logicalTextureBase2{};
        s32 strstr3{};
        Object_11* nameAddress{};
        Object_11* nameAddress2{};
        MeshElement* element{};
        s32 value_42{};
        s32 value_43{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, value);
            for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                material = element->material.get();
                name = exe::Effect_GetName(material->effect_7C);
                value_4 = name->field_4;
                if (value_4 != 0) {
                    strstr3 = exe::strstr(value_4, kText_shipnumber);
                    if (strstr3 != 0 && strstr3 - name->field_4 != -1) {
                        logicalTextureBase = s16(material->field_34) <= 0 ? nullptr : material->logicalTextureBase_10.get();
                        leave = false;
                        do {
                            nameAddress2 = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase);
                            value_43 = nameAddress2->field_4;
                            if (value_43 != 0) {
                                strstr2 = exe::strstr(value_43, kText_shipnumber);
                                if (strstr2 != 0 && strstr2 - nameAddress2->field_4 != -1) break;
                            }
                            logicalTextureBase2 = s16(material->field_34) <= 0 ? nullptr : material->logicalTextureBase_10.get();
                            nameAddress = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase2);
                            value_42 = nameAddress->field_4;
                            if (value_42 == 0) {
                                leave = true;
                                break;
                            }
                            strstr = exe::strstr(value_42, kText_num_0);
                            if (strstr == 0 || strstr - nameAddress->field_4 == -1) {
                                leave = true;
                                break;
                            }
                        } while (false);
                        if (!leave) {
                            value2 = (value2 & 0xFF00FFFFu) | 0x10000u;
                            if (extra == 0) value2 = (value2 & 0xFFFFFFu) | 0x1000000u;
                            exe::DrawSection_SetNumbering(geometry, exe::MeshObject_GetElement(geometry, i), extra);
                        }
                    }
                }
            }
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(self));
        if (u8(value2 >> 16) != 0) exe::SceneNode_SetVisibilityFactor(self, float(value2 >> 24 == 0u), 0);
    }
    auto* sceneNode_34 = self->sceneNode_34.get();
    while (sceneNode_34) {
        exe::SceneNode_SetNumberingRecursive(sceneNode_34, extra);
        sceneNode_34 = sceneNode_34->next.get();
    }
}

// 711BE0
void ModelInstance_SetNumbering(ModelInstance* self, s32 value) {
    exe::SceneNode_SetNumberingRecursive(self->field_160->sceneNode_C, value);
}

// 714910
CG* function_714910(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 714960
CG* function_714960(CG* self, u32 arg1) {
    self->vtable = kText_Iq;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 717E80
void GameResourceParsers_Register(GameResourceParsers* self) {
    auto* singleton = exe::ResourceManager_GetSingleton(self);
    exe::ResourceManager_RegisterTypeParser(singleton, exe::AuxResourceParser_GetSingleton(0));
    auto* singleton2 = exe::ResourceManager_GetSingleton(0);
    exe::ResourceManager_RegisterTypeParser(singleton2, exe::ZoneDescResourceParser_GetSingleton(0));
    auto* singleton3 = exe::ResourceManager_GetSingleton(0);
    exe::ResourceManager_RegisterTypeParser(singleton3, exe::NoteResourceParser_GetSingleton(0));
    auto* singleton4 = exe::ResourceManager_GetSingleton(0);
    exe::ResourceManager_RegisterTypeParser(singleton4, exe::GeomMeshResourceParser_GetSingleton(0));
    auto* singleton5 = exe::ResourceManager_GetSingleton(0);
    exe::ResourceManager_RegisterTypeParser(singleton5, exe::ConvexObjectResourceParser_GetSingleton(0));
}

// 717F20
bool GameResource_ContainsNamedPointGroup(GameResource* self, Object_19* object, s32 arg2) {
    auto* child_4 = self->field_64.field_4.get();
    auto* object2 = &self->field_64;
    s32 value = 0;
    ::game::checked::checkIteratorRange(addressOf(child_4), at<u32>(object2, 8));
    for (;;) {
        auto* child_8 = object2->field_8.get();
        ::game::checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_8));
        ::game::checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_4 == child_8) return value != 0;
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        auto* child_0 = child_4->field_0.get();
        const u32 value_14 = object->field_14;
        auto* object3 = object->field_18 < 16u ? &object->field_4 : object->field_4.field_0.get();
        const u32 value_1C = child_0->field_1C;
        const u32 value2 = value_1C < value_14 ? value_1C : value_14;
        auto* object4 = child_0->field_20 < 16u ? &child_0->field_C : child_0->field_C.field_0.get();
        const u32 compare = exe::STL_UnsignedByteSequence_Compare(object4, object3, value2);
        if (compare == 0u && value_1C >= value_14 && ((compare & 0xFFFFFF00u) | (value_1C != value_14)) == 0u && child_0->field_24 == arg2) {
            ++value;
        }
        ::game::checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        child_4 = advance(child_4, 4);
    }
}

// 718710
ResourceItemNote* CG_scalar_deleting_dtor(ResourceItemNote* self, u32 flags) {
    if (self->field_20 >= 16u) exe::free(self->field_C);
    self->field_20 = 15u;
    self->field_1C = 0;
    part<u8>(self->field_C, 0) = 0;
    exe::ResourceItem_DestroyReferenceBase(self);
    if (flags & 1) exe::free(self);
    return self;
}

// 718790
ResourceItemZoneDesc* function_718790(ResourceItemZoneDesc* self, u32 arg1) {
    if (self->field_30 >= 16u) exe::free(self->field_1C);
    self->field_30 = 15u;
    self->field_2C = 0;
    part<u8>(self->field_1C, 0) = 0;
    exe::ResourceItem_DestroyReferenceBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 718810
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_718810(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    word8 = edi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CFD8CC;
    eax = memory<u32>(esi + 0x68);
    edi = 0;
    if (eax == edi) goto at71882C;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::GameResource_Destroy + 0x19);  // _free
at71882C:
    memory<u32>(esi + 0x68) = edi;
    memory<u32>(esi + 0x6C) = edi;
    memory<u32>(esi + 0x70) = edi;
    eax = memory<u32>(esi + 0x58);
    if (eax == edi) goto at718845;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::GameResource_Destroy + 0x32);  // _free
at718845:
    memory<u32>(esi + 0x58) = edi;
    memory<u32>(esi + 0x5C) = edi;
    memory<u32>(esi + 0x60) = edi;
    eax = memory<u32>(esi + 0x48);
    if (eax == edi) goto at71885E;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::GameResource_Destroy + 0x4B);  // _free
at71885E:
    memory<u32>(esi + 0x48) = edi;
    memory<u32>(esi + 0x4C) = edi;
    memory<u32>(esi + 0x50) = edi;
    edi = word8;
    ecx = esi;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::files::BSP_Resource_Destroy); return; }  // Resource_Destroy
}


// 718870
s32 GameResource_LookupNamedPointGroup(GameResource* self, Object_19* name, s32 index) {
    if (!exe::GameResource_ContainsNamedPointGroup(self, name, index)) return 0;
    return exe::GameResource_FindLastNamedPointGroup(self, name, index);
}

// 7188A0
s32 Resource_LoadWithGameFactory(Resource* self) {
    const s32 singleton = exe::GameResourceFactory_GetSingleton(self);
    return exe::ResourceManager_LoadAndCache(exe::ResourceManager_GetSingleton(0), self, singleton);
}

// ---- functions whose arguments come in registers
void enter_70BEE0(Cpu& c) { enterPrivate(c, 1, [&] { return FlagModel_Setup(incoming<FlagModel*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_FlagModel_Setup), "auto_scene", "FlagModel_Setup", enter_70BEE0},
    {EXE_ROW(fn::other::BSP_SceneNode_SetNumberingRecursive), "auto_scene", "SceneNode_SetNumberingRecursive", GAME_REGISTERS(SceneNode_SetNumberingRecursive)},
    {EXE_ROW(fn::modelInstance::setNumbering), "auto_scene", "ModelInstance_SetNumbering", GAME_MEMBER(ModelInstance_SetNumbering)},
    {EXE_ROW(fn::scene::function_714910), "auto_scene", "function_714910", GAME_MEMBER(function_714910)},
    {EXE_ROW(fn::scene::function_714960), "auto_scene", "function_714960", GAME_MEMBER(function_714960)},
    {EXE_ROW(fn::scene::GameResourceParsers_Register), "auto_scene", "GameResourceParsers_Register", GAME_MEMBER(GameResourceParsers_Register)},
    {EXE_ROW(fn::files::BSP_GameResource_ContainsNamedPointGroup), "auto_scene", "GameResource_ContainsNamedPointGroup", GAME_MEMBER(GameResource_ContainsNamedPointGroup)},
    {EXE_ROW(fn::scene::CG_scalar_deleting_dtor_718710), "auto_scene", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::scene::function_718790), "auto_scene", "function_718790", GAME_MEMBER(function_718790)},
    {EXE_ROW(fn::scene::GameResource_Destroy), "auto_scene", "GameResource_Destroy", enter_718810},
    {EXE_ROW(fn::files::BSP_GameResource_LookupNamedPointGroup), "auto_scene", "GameResource_LookupNamedPointGroup", GAME_MEMBER(GameResource_LookupNamedPointGroup)},
    {EXE_ROW(fn::effect::load), "auto_scene", "Resource_LoadWithGameFactory", GAME_MEMBER(Resource_LoadWithGameFactory)},
};
extern "C" const x32::Fn k3a_00711A20 = GAME_REGISTERS(SceneNode_SetNumberingRecursive); extern "C" void k3_00711A20(x32::Cpu& c) { k3a_00711A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00711BE0 = GAME_MEMBER(ModelInstance_SetNumbering); extern "C" void k3_00711BE0(x32::Cpu& c) { k3a_00711BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00717F20 = GAME_MEMBER(GameResource_ContainsNamedPointGroup); extern "C" void k3_00717F20(x32::Cpu& c) { k3a_00717F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00718870 = GAME_MEMBER(GameResource_LookupNamedPointGroup); extern "C" void k3_00718870(x32::Cpu& c) { k3a_00718870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007188A0 = GAME_MEMBER(Resource_LoadWithGameFactory); extern "C" void k3_007188A0(x32::Cpu& c) { k3a_007188A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
