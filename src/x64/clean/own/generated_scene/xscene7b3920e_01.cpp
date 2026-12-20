// xscene7b3920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7b3920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7b3920e {
namespace {
// 7B3920
void EntityPath_ActivateLoadPoints(EntityPath* self) {
    exe::Entity_InheritRaceAndActivate(self);
    exe::ScenePath_LoadSourceHolder(&self->field_170, self->field_C0);
}

// 7D05E0
void Node_AppendChildrenByNamePrefix(Node* self, s32 extra, Object_4* object) {
    struct { Object_5 part; u8 rest[4]; } local2_{};
    Object_5& local2 = local2_.part;
    exe::Node_CollectChildrenByNamePrefix(self, &local2, extra);
    u32 value = 0u;
    u32 local[2]{};
    for (;;) {
        const s32 value_4 = local2.field_4;
        if (value_4 == 0) return;
        if (value >= u32(local2.field_8 - value_4 >> 2)) {
            exe::free(value_4);
            return;
        }
        const s32 value_42 = object->field_4;
        s32* p = pointer<s32>(u32(value_4) + value * 4);
        const u32 value2 = value_42 != 0 ? u32(s32(object->field_8.address) - value_42 >> 2) : 0u;
        if (value_42 != 0 && value2 < u32(object->field_C - value_42 >> 2)) {
            auto* child_8 = object->field_8.get();
            child_8->field_0 = *p;
            object->field_8.address = addressOf(&child_8->field_4);
            ++value;
        }
        else {
            auto* child_82 = object->field_8.get();
            ::game::checked::checkIteratorRange(value_42, addressOf(child_82));
            exe::STL_CheckedDwordVector_InsertOne(object, local, object, child_82, p);
            ++value;
        }
    }
}

// 7D06A0
void Model_CollectNumberedNoteNodes(Model* self, s32 extra, Object_8* object) {
    s32 value = 0;
    struct { Object_9 part; u8 rest[124]; } local_{};
    Object_9& local = local_.part;
    for (;;) {
        local.field_1C = 15u;
        local.field_18 = 0;
        part<u8>(local.field_8.field_0, 0) = 0;
        exe::CharacterString_AssignCounted(&local.field_4, extra, s32(std::strlen(as<char>(pointer<void>(extra)))));
        exe::function_BF9010(value, &local.field_28, 10);
        exe::STL_String_AppendPtrCount(&local.field_4, &local.field_28, s32(std::strlen(as<char>(&local.field_28))));
        auto* child_0 = local.field_8.field_0.get();
        if (local.field_1C < 16u) child_0 = &local.field_8;
        const s32 noteNode = exe::Model_FindNoteNode(self, child_0);
        local.field_0 = noteNode;
        if (noteNode == 0) break;
        const s32 value_4 = object->field_4;
        const u32 value2 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 2) : 0u;
        if (value_4 != 0 && value2 < u32(object->field_C - value_4 >> 2)) {
            auto* child_8 = object->field_8.get();
            child_8->field_0 = noteNode;
            object->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object->field_8.get();
            ::game::checked::checkIteratorRange(value_4, addressOf(child_82));
            exe::STL_CheckedDwordVector_InsertOne(object, &local.field_20, object, child_82, &local);
        }
        if (local.field_1C >= 16u) exe::free(local.field_8.field_0);
        ++value;
    }
    if (local.field_1C >= 16u) exe::free(local.field_8.field_0);
}

// 7ED380
void EntityGroup_KillMembersArray(EntityGroup* self, s32 arg1) {
    const s32 value_3CC = self->field_3CC;
    s32 value = value_3CC - 1;
    if (value_3CC - 1 >= 0) {
        auto* object = &self->items_3D0[value];
        do {
            exe::MissionEntity_Kill(object->missionEntity_0, arg1);
            --value;
            --object;
        } while (value >= 0);
    }
}

// 7EF8F0
Vec3* World_ClampPointToMapBounds(World* self, Vec3* to, Vec3* to2) {
    to->x = to2->x;
    to->y = to2->y;
    to->z = to2->z;
    const float x = self->field_7128 - 1.0f;
    const float x2 = self->field_711C + 1.0f;
    float x3 = to->x;
    if (x2 > x3) {
        x3 = x2;
    }
    else if (x3 > x) x3 = x;
    to->x = x3;
    const float x4 = self->field_7124 - 1.0f;
    const float x5 = 1.0f + self->field_7130;
    const float z = to->z;
    if (x5 > z) {
        to->z = x5;
        return to;
    }
    if (!(z > x4)) {
        to->z = z;
        return to;
    }
    to->z = x4;
    return to;
}

// 7F7460
void PlayerRecord_SetSceneCheckResult(PlayerRecord* self, s32 flag18) {
    self->ownerPlayer1c = u8(flag18) != 0;
}

// 7F7470
bool PlayerRecord_IsSceneCheckSet(PlayerRecord* self) {
    return self->ownerPlayer1c == 1;
}

// 7F7480
bool PlayerRecord_IsSceneCheckClear(PlayerRecord* self) {
    return self->ownerPlayer1c == 0;
}

// 7F8390
Object_17* AllocateNativeFileblockGateNode(s32 arg1, s32 arg2, u8* to) {
    auto* allocate2 = as<Object_17>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 7F8650
void function_7F8650(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32* to) {
    Object_18& local = argumentObject<Object_18>(1);
    const s32 value_C = local.field_C;
    auto* child_10 = local.field_10.get();
    for (;;) {
        ::game::checked::checkIteratorOwner(at<u32>(&local, 0), arg3);
        if (local.field_4 == value_C) return;
        ++*child_10;
        exe::function_7F78C0(&local);
    }
}

// 7F8890
bool Profile_OwnsContentId(Profile* self, Object_21* object) {
    auto* object2 = &self->field_CC;
    auto* child_0 = self->field_CC.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object2->field_4.get();
        ::game::checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_0 == child_4) return false;
        ::game::checked::checkIterator(child_0 != object2->field_4.get());
        const s32 value_8 = child_0->field_8;
        const s32 value_0 = object->field_0;
        if (value_8 == value_0) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = value_0 != 0 ? -1 : 0;
            }
            else if (value_0 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_C, object->field_4);
            }
            if (stricmp == 0) return true;
        }
        ::game::checked::checkIterator(child_0 != object2->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// 7FC820
bool Profile_TestUnlockRequirements(Profile* self, Object_23* requirements) {
    s32 value_4 = requirements->field_4;
    ::game::checked::checkIteratorRange(value_4, requirements->field_8);
    for (;;) {
        const s32 value_8 = requirements->field_8;
        ::game::checked::checkIteratorRange(requirements->field_4, value_8);
        if (value_4 == value_8) return true;
        ::game::checked::checkIterator(u32(value_4) < u32(requirements->field_8));
        if (!exe::Profile_IsUnlockSatisfied(self, value_4)) return false;
        ::game::checked::checkIterator(u32(value_4) < u32(requirements->field_8));
        value_4 += 8;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EntityPath_ActivateLoadPoints), "auto_scene", "EntityPath_ActivateLoadPoints", GAME_MEMBER(EntityPath_ActivateLoadPoints)},
    {EXE_ROW(fn::other::BSP_Node_AppendChildrenByNamePrefix), "auto_scene", "Node_AppendChildrenByNamePrefix", GAME_REGISTERS(Node_AppendChildrenByNamePrefix)},
    {EXE_ROW(fn::models::BSP_Model_CollectNumberedNoteNodes), "auto_scene", "Model_CollectNumberedNoteNodes", GAME_REGISTERS(Model_CollectNumberedNoteNodes)},
    {EXE_ROW(fn::entityGroup::killMembersArray), "auto_scene", "EntityGroup_KillMembersArray", GAME_MEMBER(EntityGroup_KillMembersArray)},
    {EXE_ROW(fn::other::BSP_World_ClampPointToMapBounds), "auto_scene", "World_ClampPointToMapBounds", GAME_MEMBER(World_ClampPointToMapBounds)},
    {EXE_ROW(fn::other::BSP_PlayerRecord_SetSceneCheckResult), "auto_scene", "PlayerRecord_SetSceneCheckResult", GAME_MEMBER(PlayerRecord_SetSceneCheckResult)},
    {EXE_ROW(fn::other::BSP_PlayerRecord_IsSceneCheckSet), "auto_scene", "PlayerRecord_IsSceneCheckSet", GAME_MEMBER(PlayerRecord_IsSceneCheckSet)},
    {EXE_ROW(fn::other::BSP_PlayerRecord_IsSceneCheckClear), "auto_scene", "PlayerRecord_IsSceneCheckClear", GAME_MEMBER(PlayerRecord_IsSceneCheckClear)},
    {EXE_ROW(fn::other::BSP_AllocateNativeFileblockGateNode), "auto_scene", "AllocateNativeFileblockGateNode", GAME_STDCALL(AllocateNativeFileblockGateNode)},
    {EXE_ROW(fn::scene::fn_7F8650), "auto_scene", "function_7F8650", GAME_CDECL(function_7F8650)},
    {EXE_ROW(fn::files::BSP_Profile_OwnsContentId), "auto_scene", "Profile_OwnsContentId", GAME_MEMBER(Profile_OwnsContentId)},
    {EXE_ROW(fn::scene::Profile_TestUnlockRequirements), "auto_scene", "Profile_TestUnlockRequirements", GAME_MEMBER(Profile_TestUnlockRequirements)},
};
extern "C" const x32::Fn k3a_007D05E0 = GAME_REGISTERS(Node_AppendChildrenByNamePrefix); extern "C" void k3_007D05E0(x32::Cpu& c) { k3a_007D05E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D06A0 = GAME_REGISTERS(Model_CollectNumberedNoteNodes); extern "C" void k3_007D06A0(x32::Cpu& c) { k3a_007D06A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F8390 = GAME_STDCALL(AllocateNativeFileblockGateNode); extern "C" void k3_007F8390(x32::Cpu& c) { k3a_007F8390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F8650 = GAME_CDECL(function_7F8650); extern "C" void k3_007F8650(x32::Cpu& c) { k3a_007F8650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F8890 = GAME_MEMBER(Profile_OwnsContentId); extern "C" void k3_007F8890(x32::Cpu& c) { k3a_007F8890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EF8F0 = GAME_MEMBER(World_ClampPointToMapBounds); extern "C" void k3_007EF8F0(x32::Cpu& c) { k3a_007EF8F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7460 = GAME_MEMBER(PlayerRecord_SetSceneCheckResult); extern "C" void k3_007F7460(x32::Cpu& c) { k3a_007F7460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7470 = GAME_MEMBER(PlayerRecord_IsSceneCheckSet); extern "C" void k3_007F7470(x32::Cpu& c) { k3a_007F7470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7480 = GAME_MEMBER(PlayerRecord_IsSceneCheckClear); extern "C" void k3_007F7480(x32::Cpu& c) { k3a_007F7480(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
