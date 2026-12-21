// xscene943ec0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the spawn request of a unit lives in the owner of the role owner layer
#include "xscene943ec0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene943ec0e {
namespace {
// 943EC0
void SpawnManager_RemoveRequestForEntity(SpawnManager* self, Object_2* object) {
    const s32 value_28C = ::units::roleOf(object).spawnRequest;
    if (value_28C != 0) {
        auto* child_0 = self->field_4->field_0.get();
        u32 local[2]{};
        for (;;) {
            auto* child_4 = self->field_4.get();
            ::game::checked::checkIteratorOwner(addressOf(self), addressOf(self));
            if (child_0 == child_4) break;
            ::game::checked::checkIteratorNode(addressOf(self), addressOf(child_0));
            if (child_0->field_8->field_7C == value_28C) {
                exe::function_9439B0(self, local, self, child_0);
                return;
            }
            ::game::checked::checkIterator(child_0 != self->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 945820
Object_5* spawn_manager_construct(Object_5* self) {
    self->field_4.address = addressOf(exe::function_943B90());
    self->field_8 = 0;
    g_F89B3C.address = addressOf(self);
    self->field_C = -1e+10f;
    return self;
}

// 9467B0
float members_resource_usage(Object_7* self) {
    auto* child_4 = self->field_4.get();
    float x = 0.0f;
    ::game::checked::checkIteratorRange(addressOf(child_4), self->field_8.address);
    for (;;) {
        auto* child_8 = self->field_8.get();
        ::game::checked::checkIteratorRange(self->field_4.address, addressOf(child_8));
        ::game::checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_4 == child_8) return x;
        ::game::checked::checkIterator(addressOf(self) != 0);
        ::game::checked::checkIterator(addressOf(child_4) < self->field_8.address);
        auto* scenePropertyBag_C = child_4->scenePropertyBag_C.get();
        float x2{};
        if (!exe::ScenePropertyBag_Contains(scenePropertyBag_C, self, kText_ResourceUsage)) {
            x2 = 0.0f;
        }
        else {
            auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_ResourceUsage);
            x2 = find->field_4 != 1 ? float(find->field_C) : floatOf(find->field_C);
        }
        x = x2 + x;
        ::game::checked::checkIterator(addressOf(child_4) < self->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

// 946870
float members_resource_usage_for_player(Object_7* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    float x = 0.0f;
    ::game::checked::checkIteratorRange(addressOf(child_4), self->field_8.address);
    for (;;) {
        auto* child_8 = self->field_8.get();
        ::game::checked::checkIteratorRange(self->field_4.address, addressOf(child_8));
        ::game::checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_4 == child_8) return x;
        ::game::checked::checkIterator(addressOf(self) != 0);
        ::game::checked::checkIterator(addressOf(child_4) < self->field_8.address);
        auto* scenePropertyBag_C = child_4->scenePropertyBag_C.get();
        s32 value_C{};
        if (!exe::ScenePropertyBag_Contains(scenePropertyBag_C, self, kText_OwnerPlayer)) {
            value_C = -1;
        }
        else {
            auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_OwnerPlayer);
            value_C = find->field_C;
        }
        if (value_C == arg1) {
            ::game::checked::checkIterator(addressOf(child_4) < self->field_8.address);
            auto* scenePropertyBag_C2 = child_4->scenePropertyBag_C.get();
            float x2{};
            if (!exe::ScenePropertyBag_Contains(scenePropertyBag_C2, self, kText_ResourceUsage)) {
                x2 = 0.0f;
            }
            else {
                auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_C2, kText_ResourceUsage);
                x2 = find2->field_4 != 1 ? float(find2->field_C) : floatOf(find2->field_C);
            }
            x = x2 + x;
        }
        ::game::checked::checkIterator(addressOf(child_4) < self->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

// 9469F0
float queued_resource_usage_for_team(s32 team) {
    auto* object_5 = g_F89B3C.get();
    auto* child_0 = object_5->field_4->field_0.get();
    auto* object_52 = object_5;
    float x = 0.0f;
    for (;;) {
        auto* child_4 = object_52->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(object_5), addressOf(object_52));
        if (child_0 == child_4) return x;
        ::game::checked::checkIteratorNode(addressOf(object_5), addressOf(child_0));
        if (child_0->field_8->field_78 == team) {
            ::game::checked::checkIterator(child_0 != object_5->field_4.get());
            x = exe::members_resource_usage(child_0->field_8) + x;
        }
        ::game::checked::checkIterator(child_0 != object_5->field_4.get());
        child_0 = child_0->field_0.get();
        object_52 = g_F89B3C.get();
    }
}

// 9496A0
void spawn_manager_destroy(Object_11* self) {
    g_F89B3C.address = 0;
    for (auto* child_0 = self->field_4->field_0.get(); child_0 != self->field_4.get(); child_0 = child_0->field_0.get()) {
        const s32 value_8 = child_0->field_8;
        exe::function_9442A0(value_8);
        if (value_8 != 0) {
            exe::spawn_request_destroy(value_8);
            exe::free(value_8);
        }
        ::game::checked::checkIterator(child_0 != self->field_4.get());
    }
    auto* child_4 = self->field_4.get();
    auto* child_02 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_02 != self->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == self->field_4.get()) break;
            child_02 = child_03;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// 94CA10
void ordered_map_delete_subtree(ZMemoryPooledObject_iostdnet* self, Object_14* object) {
    if (object) {
        exe::ordered_map_delete_subtree(self, object->field_4);
        exe::ordered_map_delete_subtree(self, object->field_8);
        callVirtual(object, 0, {1});
    }
}

// 94CA40
void ordered_map_destruct(ZMemoryPooledObject_iostdnet* self) {
    self->field_0 = kTable___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        exe::ordered_map_delete_subtree(self, child_4->field_4);
        exe::ordered_map_delete_subtree(self, child_4->field_8);
        callVirtual(child_4, 0, {1});
    }
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
}

// 950240
void scene_text_chunk_list_write(SceneTokenizer* self, s32 arg1, u32 arg2) {
    self->field_1C += s32(arg2);
    if (arg2 != 0u) {
        for (;;) {
            if (self->float_->field_804 >= 2048u) {
                auto* allocate2 = as<Object_17>(allocate(2060u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->field_0 = kTable_SceneTextChunkList;
                    allocate2->field_804 = 0u;
                    allocate2->field_808.address = 0;
                }
                self->float_->field_808.address = addressOf(allocate2);
                self->float_.address = addressOf(allocate2);
            }
            auto* float_ = self->float_.get();
            const u32 value_804 = float_->field_804;
            const u32 value = 2048 - s32(value_804);
            const u32 value2 = value > arg2 ? arg2 : value;
            std::memcpy(advance(float_, s32(value_804) + 4), pointer<void>(arg1), value2);
            auto* float_2 = self->float_.get();
            float_2->field_804 += value2;
            arg1 += s32(value2);
            const u32 value3 = arg2 - value2;
            if (arg2 == value2) break;
            arg2 = value3;
        }
    }
}

// 950C90
void function_950C90() {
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

// 951220
TrafficRecord* TrafficRecordVector_CreateRecord(TrafficRecordVector* self, u32, TrafficRecord* trafficRecord) {
    Ref<TrafficRecord> local{};
    local.address = addressOf(trafficRecord);
    auto* allocate2 = as<TrafficRecord>(allocate(76u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::TrafficRecord_Construct(allocate2);
        auto* local2 = local.get();
        allocate2->weight120 = 1e+01f;
        allocate2->distance11c = 4e+01f;
        allocate2->unit.address = addressOf(local2);
        allocate2->timer108 = -1;
        allocate2->dir10c = -1;
        allocate2->heading118 = 1;
        allocate2->field_10 = 0;
        allocate2->field_2C = 0.0f;
        allocate2->field_30 = 0.0f;
        allocate2->field_24 = 5.0f;
        allocate2->field_28 = 0.0f;
        allocate2->field_C = 0;
    }
    local.address = addressOf(allocate2);
    exe::function_950FC0(self, &local);
    return allocate2;
}

// 9512F0
void SceneFile_ReadTrafficItem(SceneFile* self, SceneTokenizer* sceneTokenizer) {
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, kText_item);
    String string{};
    exe::NativeString_Assign(&string, exe::SceneTokenizer_ReadToken(sceneTokenizer));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4D38));
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, kText_path);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE55BC));
    auto* token = exe::SceneTokenizer_ReadToken(sceneTokenizer);
    TrafficRecord* pathInterfaceForKind{};
    if (token && *token != 0) {
        pathInterfaceForKind = exe::Entity_PathInterfaceForKind(exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, token));
    }
    else {
        pathInterfaceForKind = nullptr;
    }
    auto* record = exe::TrafficRecordVector_CreateRecord(self, &string, pathInterfaceForKind);
    if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), kText_properties) == 0) {
        exe::SceneTokenizer_ExpectToken(sceneTokenizer, kText_properties);
        struct { ScenePropertyBag part; u8 rest[272]; } scenePropertyBag_{};
        ScenePropertyBag& scenePropertyBag = scenePropertyBag_.part;
        exe::ScenePropertyBag_Construct(&scenePropertyBag, 0);
        exe::ScenePropertyBag_Parse(&scenePropertyBag, sceneTokenizer, 1, 0);
        exe::TrafficRecord_ApplyProperties(record, &scenePropertyBag);
        exe::ScenePropertyBag_DestroyOwnedRecords(&scenePropertyBag);
    }
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4CD4));
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SpawnManager_RemoveRequestForEntity), "auto_scene", "SpawnManager_RemoveRequestForEntity", GAME_MEMBER(SpawnManager_RemoveRequestForEntity)},
    {EXE_ROW(fn::scene::spawn_manager_construct), "auto_scene", "spawn_manager_construct", GAME_MEMBER(spawn_manager_construct)},
    {EXE_ROW(fn::scene::members_resource_usage_009467b0), "auto_scene", "members_resource_usage", GAME_MEMBER(members_resource_usage)},
    {EXE_ROW(fn::units::pointsOfRequest), "auto_scene", "members_resource_usage_for_player", GAME_MEMBER(members_resource_usage_for_player)},
    {EXE_ROW(fn::files::queued_resource_usage_for_team_009469f0), "auto_scene", "queued_resource_usage_for_team", GAME_STDCALL(queued_resource_usage_for_team)},
    {EXE_ROW(fn::scene::spawn_manager_destroy), "auto_scene", "spawn_manager_destroy", GAME_MEMBER(spawn_manager_destroy)},
    {EXE_ROW(fn::other::ordered_map_delete_subtree_0094ca10), "auto_scene", "ordered_map_delete_subtree", GAME_MEMBER(ordered_map_delete_subtree)},
    {EXE_ROW(fn::ordered::mapDestruct), "auto_scene", "ordered_map_destruct", GAME_MEMBER(ordered_map_destruct)},
    {EXE_ROW(fn::scene::scene_text_chunk_list_write), "auto_scene", "scene_text_chunk_list_write", GAME_MEMBER(scene_text_chunk_list_write)},
    {EXE_ROW(fn::scene::function_950C90), "auto_scene", "function_950C90", GAME_STDCALL(function_950C90)},
    {EXE_ROW(fn::other::BSP_TrafficRecordVector_CreateRecord), "auto_scene", "TrafficRecordVector_CreateRecord", GAME_MEMBER(TrafficRecordVector_CreateRecord)},
    {EXE_ROW(fn::files::BSP_SceneFile_ReadTrafficItem), "auto_scene", "SceneFile_ReadTrafficItem", GAME_MEMBER(SceneFile_ReadTrafficItem)},
};
extern "C" const x32::Fn k3a_009467B0 = GAME_MEMBER(members_resource_usage); extern "C" void k3_009467B0(x32::Cpu& c) { k3a_009467B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00946870 = GAME_MEMBER(members_resource_usage_for_player); extern "C" void k3_00946870(x32::Cpu& c) { k3a_00946870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009469F0 = GAME_STDCALL(queued_resource_usage_for_team); extern "C" void k3_009469F0(x32::Cpu& c) { k3a_009469F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094CA10 = GAME_MEMBER(ordered_map_delete_subtree); extern "C" void k3_0094CA10(x32::Cpu& c) { k3a_0094CA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094CA40 = GAME_MEMBER(ordered_map_destruct); extern "C" void k3_0094CA40(x32::Cpu& c) { k3a_0094CA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951220 = GAME_MEMBER(TrafficRecordVector_CreateRecord); extern "C" void k3_00951220(x32::Cpu& c) { k3a_00951220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
