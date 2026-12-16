// xscene719fa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene719fa0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene719fa0e {
namespace {
// 719FA0
ModelNoteList* ModelNoteList_FindIfNameEquals(ModelNoteList* self, ModelNoteList* modelNoteList, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7) {
    ModelNoteNameEquals& modelNoteNameEquals = argumentObject<ModelNoteNameEquals>(1);
    if (self != modelNoteList) {
        while (!exe::ModelNoteNameEquals_Predicate(&modelNoteNameEquals, self)) {
            self = advance(self, 8);
            if (self == modelNoteList) break;
        }
    }
    if (modelNoteNameEquals.field_18 >= 16u) exe::free(modelNoteNameEquals.field_4);
    return self;
}

// 71AAE0
ModelNoteList* ModelNoteList_FindByName(ModelNoteList* self, s32 arg1, ModelNoteList* modelNoteList, u32, ModelNoteList* modelNoteList2, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u32 arg11) {
    Object_4& local = argumentObject<Object_4>(5);
    OnGameStack<LegacySboString, 28> legacySboString_;
    LegacySboString& legacySboString = *legacySboString_.get();
    legacySboString.field_14 = 0;
    legacySboString.field_18 = 15u;
    legacySboString.field_4 = 0;
    exe::LegacySboString_AssignSubstring(&legacySboString, &local, 0, -1);
    auto* ifNameEquals = exe::ModelNoteList_FindIfNameEquals_placed(modelNoteList, modelNoteList2, &legacySboString);
    const u32 value_18 = local.field_18;
    self->field_0 = arg1;
    self->field_4.address = addressOf(ifNameEquals);
    if (value_18 >= 16u) exe::free(local.field_4);
    return self;
}

// 71AC40
void ResourceItemAux_Destruct(ResourceItemAux* self) {
    const s32 value_48 = self->field_48;
    if (value_48 != 0) exe::free(value_48);
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    if (self->field_40 >= 16u) exe::free(self->field_2C);
    self->field_40 = 15u;
    self->field_3C = 0;
    part<u8>(self->field_2C, 0) = 0;
    if (self->field_20 >= 16u) exe::free(self->field_C);
    self->field_1C = 0;
    self->field_20 = 15u;
    part<u8>(self->field_C, 0) = 0;
    exe::ResourceItem_DestroyReferenceBase(self);
}

// 71B810
GameResource* GameResource_Construct(GameResource* self, s32 arg1) {
    exe::Resource_ConstructBase(self, arg1);
    self->other = kTable_GameResource;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    return self;
}

// 71B870
GameResource* GameResourceFactory_Create(s32 arg1) {
    auto* allocate2 = as<GameResource>(allocate(116u));
    if (!allocate2) return nullptr;
    return exe::GameResource_Construct(allocate2, arg1);
}

// 71BA20
Object_9* Node_CollectChildrenByNamePrefix(Node* self, Object_9* object, s32 arg2) {
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, arg2, s32(std::strlen(as<char>(pointer<void>(arg2)))));
    auto* modelNoteList_4 = self->field_7C.modelNoteList_4.get();
    auto* object2 = &self->field_7C;
    for (;;) {
        auto* modelNoteList_8 = object2->modelNoteList_8.get();
        if (modelNoteList_4 == modelNoteList_8) break;
        if (exe::ModelNoteNameEquals_Predicate(&characterString, modelNoteList_4)) {
            exe::STL_CheckedDwordVector_Append(object, &modelNoteList_4->field_4);
        }
        modelNoteList_4 = advance(modelNoteList_4, 8);
    }
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    return object;
}

// 71BB40
// to polish: 3 places without a name, block left with break
Object_11* GameResource_AppendAndClassifyItem(GameResource* self, Object_11* object) {
    Ref<Object_11> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    exe::Resource_AppendRawItem(self, local2);
    Object_11* object2{};
    if (local2 && callVirtual<bool>(local2, 3, {g_E19B64})) {
        object2 = local2;
    }
    else {
        object2 = nullptr;
    }
    local.address = addressOf(object2);
    if (object2) return exe::GameResource_Type64List_AppendRawPointer(advance(self, 100), &local);
    Object_11* result{};
    if (local2 && callVirtual<bool>(local2, 3, {exe::GameResource_Type54Token()})) {
        result = local2;
    }
    else {
        result = nullptr;
    }
    local.address = addressOf(result);
    if (result) return exe::GameResource_Type54List_AppendRawPointer(advance(self, 84), &local);
    do {
        if (local2) {
            result = callVirtual<Object_11*>(local2, 3, {exe::GameResource_Type44Token()});
            if (u8(addressOf(result)) != 0) break;
        }
        local2 = nullptr;
    } while (false);
    local.address = addressOf(local2);
    if (!local2) return result;
    auto* appendRawPointer = exe::GameResource_Type44List_AppendRawPointer(advance(self, 68), &local);
    return appendRawPointer;
}

// 71BC70
s32 DirectorPathBase_VSlot10_MinusOne() {
    return -1;
}

// 71BCB0
CG* CG_DirectorPathBase_ScalarDelete(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71C4F0
bool Game_PointOutsideMapBounds(Game* self, Vec3* point) {
    const float x = point->x;
    if (!(self->box > x) && !(x > self->field_7128)) {
        const float z = point->z;
        if (!(z > self->field_7124) && !(self->field_7130 > z)) return false;
    }
    return true;
}

// 71CDD0
void PathListener_SendSetCurPathIndex(DirectorPathObject* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 96);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage96;
    sessionMessage.entries = arg1;
    exe::Session_RouteMessage(self->field_14->session_34, &sessionMessage, 7, 0);
}

// 71CE60
Vec3* PathListener_PointWithOffset(DirectorPathObject* self, Vec3* to, s32 arg2) {
    exe::PathCursor_PointAtIndex(self, to, arg2);
    if (self->flag20 != 0) {
        to->x = self->flag28 + to->x;
        to->y = self->field_24 + to->y;
        to->z = self->field_28 + to->z;
    }
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_ModelNoteList_FindIfNameEquals), "auto_scene", "ModelNoteList_FindIfNameEquals", GAME_REGISTERS(ModelNoteList_FindIfNameEquals)},
    {EXE_ROW(fn::models::BSP_ModelNoteList_FindByName), "auto_scene", "ModelNoteList_FindByName", GAME_MEMBER(ModelNoteList_FindByName)},
    {EXE_ROW(fn::scene::ResourceItemAux_Destruct), "auto_scene", "ResourceItemAux_Destruct", GAME_MEMBER(ResourceItemAux_Destruct)},
    {EXE_ROW(fn::files::BSP_GameResource_Construct), "auto_scene", "GameResource_Construct", GAME_MEMBER(GameResource_Construct)},
    {EXE_ROW(fn::scene::GameResourceFactory_Create), "auto_scene", "GameResourceFactory_Create", GAME_STDCALL(GameResourceFactory_Create)},
    {EXE_ROW(fn::other::BSP_Node_CollectChildrenByNamePrefix), "auto_scene", "Node_CollectChildrenByNamePrefix", GAME_MEMBER(Node_CollectChildrenByNamePrefix)},
    {EXE_ROW(fn::scene::GameResource_AppendAndClassifyItem), "auto_scene", "GameResource_AppendAndClassifyItem", GAME_MEMBER(GameResource_AppendAndClassifyItem)},
    {EXE_ROW(fn::scene::DirectorPathBase_VSlot10_MinusOne), "auto_scene", "DirectorPathBase_VSlot10_MinusOne", GAME_STDCALL(DirectorPathBase_VSlot10_MinusOne)},
    {EXE_ROW(fn::scene::CG_DirectorPathBase_ScalarDelete), "auto_scene", "CG_DirectorPathBase_ScalarDelete", GAME_MEMBER(CG_DirectorPathBase_ScalarDelete)},
    {EXE_ROW(fn::planes::isOutsideMap), "auto_scene", "Game_PointOutsideMapBounds", GAME_MEMBER(Game_PointOutsideMapBounds)},
    {EXE_ROW(fn::scene::PathListener_SendSetCurPathIndex), "auto_scene", "PathListener_SendSetCurPathIndex", GAME_MEMBER(PathListener_SendSetCurPathIndex)},
    {EXE_ROW(fn::scene::PathListener_PointWithOffset), "auto_scene", "PathListener_PointWithOffset", GAME_MEMBER(PathListener_PointWithOffset)},
};
extern "C" const x32::Fn k3a_0071B810 = GAME_MEMBER(GameResource_Construct); extern "C" void k3_0071B810(x32::Cpu& c) { k3a_0071B810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071BA20 = GAME_MEMBER(Node_CollectChildrenByNamePrefix); extern "C" void k3_0071BA20(x32::Cpu& c) { k3a_0071BA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071C4F0 = GAME_MEMBER(Game_PointOutsideMapBounds); extern "C" void k3_0071C4F0(x32::Cpu& c) { k3a_0071C4F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
