// xscene469300e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene469300e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene469300e {
namespace {
// 469300
void SceneHiddenEntityRecord_Destruct(SceneHiddenEntityRecord* self) {
    self->properties = kTable_SceneHiddenEntityRecord;
    auto* myhead = self->myhead.get();
    if (myhead) {
        callVirtual(myhead, 0, {1});
        self->myhead.address = 0;
    }
    const s32 name = self->name;
    if (name != 0) {
        exe::free(name);
        self->name = 0;
    }
    const s32 className = self->className;
    if (className != 0) {
        exe::free(className);
        self->className = 0;
    }
    self->parentName.destroy();
}

// 4693C0
SceneHiddenEntityRecord* SceneHiddenEntityRecord_Construct(SceneHiddenEntityRecord* self, Object_4* object, String* string, String* string2, s32 arg4, s32 arg5, String* string3) {
    auto* string4 = &self->parentName;
    self->properties = kTable_SceneHiddenEntityRecord;
    string4->length = 0;
    string4->characters.address = 0;
    self->myhead.address = addressOf(object);
    self->name = exe::NativeString_Duplicate(string2);
    const s32 duplicate = exe::NativeString_Duplicate(string);
    self->party = arg4;
    self->className = duplicate;
    exe::Matrix_Copy4x4X87(&self->frame, arg5);
    string4->assign(*string3);
    return self;
}

// 469480
u8 SceneDatabase_HasHiddenEntityRecord(SceneDatabase* self, s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    auto* child_4 = self->field_18.field_4.get();
    auto* object = &self->field_18;
    u32 local[2]{};
    auto* find = exe::STL_MapNativeStringPtr_Find(object, local, &string);
    ::game::checked::checkIteratorOwner(part<u32>(*find, 0), addressOf(object));
    auto* characters = string.characters.get();
    const bool yes = find->field_4.get() != child_4;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return yes;
}

// 4694F0
void SceneFile_ReadBrowserGroupEntry(SceneTokenizer* sceneTokenizer) {
    Ref<SceneTokenizer> local{};
    local.address = addressOf(sceneTokenizer);
    auto* local2 = local.get();
    exe::SceneTokenizer_ExpectToken(local2, kText_BrowserGroup);
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4D38));
    exe::SceneTokenizer_ExpectToken(local2, kText_GroupName);
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE55BC));
    String string2{};
    exe::NativeString_Assign(&string2, exe::SceneTokenizer_ReadToken(local2));
    exe::SceneTokenizer_ExpectToken(local2, kText_GroupID);
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE55BC));
    exe::SceneTokenizer_ReadInt(local2, &local);
    exe::SceneTokenizer_ExpectToken(local2, kText_Parent);
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE55BC));
    String string{};
    exe::NativeString_Assign(&string, exe::SceneTokenizer_ReadToken(local2));
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4CD4));
    string.destroy();
    string2.destroy();
}

// 469690
// to polish: 2 places without a name
s32 SceneDatabase_ClassNameToId(SceneDatabase* self, s32 arg1) {
    struct { SceneNameHash part; u8 rest[4]; } sceneNameHash_{};
    SceneNameHash& sceneNameHash = sceneNameHash_.part;
    sceneNameHash.next0c.address = addressOf(&self->field_34);
    exe::SceneNameHash_IteratorBegin(&sceneNameHash);
    String string{};
    exe::NativeString_Assign(&string, arg1);
    auto* child_4 = sceneNameHash.field_4.get();
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (child_4) {
        bool leave = false;
        Object_8* object{};
        for (;;) {
            auto* child_42 = child_4->field_4.get();
            if (!child_42) child_42 = pointer<Object_8>(game::exe::var::data::data_E18560);
            if (!characters) {
                if (!child_42) break;
                auto* object2 = advance(child_42, 1);
                for (;;) {
                    object = advance(child_42, 1);
                    if (part<u8>(child_42->field_0, 0) == 0) break;
                    child_42 = object;
                }
                if (object == object2) break;
            }
            else if (!child_42) {
                if (length2 == 0) break;
            }
            else if (exe::stricmp(characters, child_42) == 0) break;
            exe::SceneNameHash_IteratorNext(&sceneNameHash);
            child_4 = sceneNameHash.field_4.get();
            if (!child_4) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            auto* sizedStoragePool_8 = child_4->sizedStoragePool_8.get();
            const s32 config = sizedStoragePool_8->config;
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_8);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            return config;
        }
    }
    if (characters) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
    }
    return 0;
}

// 4697B0
void SceneDatabase_DestroyPendingObjects(SceneDatabase* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_28 = self->field_28.get();
        if (!child_28 || value >= u32(s32(self->field_2C.address - addressOf(child_28)) >> 2)) break;
        ::game::checked::checkIndex<4>(advance(self, 0x24), value);
        auto* child_0 = advance(&self->field_28->items_0[0], s32(value * 4))->get();
        if (child_0) callVirtual(child_0, 0, {1});
        ++value;
    }
    auto* child_2C = self->field_2C.get();
    ::game::checked::checkIteratorRange(self->field_28.address, addressOf(child_2C));
    auto* child_282 = self->field_28.get();
    ::game::checked::checkIteratorRange(addressOf(child_282), self->field_2C.address);
    if (child_282 == child_2C) return;
    const s32 value2 = s32(self->field_2C.address - addressOf(child_2C)) >> 2;
    const s32 value3 = value2 * 4;
    auto* object = advance(child_282, value3);
    if (value2 > 0) exe::memmove_s(child_282, value3, child_2C, value3);
    self->field_2C.address = addressOf(object);
}

// 469B60
s32 SceneDatabase_LookupNameTableValue(SceneDatabase* self, s32 arg1) {
    s32 local{};
    local = arg1;
    String string{};
    exe::NativeString_Assign(&string, local);
    auto* node = exe::SceneNameHash_FindNode(&self->field_4, &string, &local);
    if (!node) x32::glog("scene text: no template \"%s\" in the .props files, it is passed over", as<char>(pointer<u8>(arg1)));   // memreview: the exe read address 8; MergeFrom (8F54F0) takes 0
    const s32 value_8 = node ? node->field_8 : 0;
    string.destroy();
    return value_8;
}

// 469E40
void SceneFile_ReadBrowserGroupsBlock(s32 extra, SceneTokenizer* sceneTokenizer) {
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, kText_SceneBrowserGroups);
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4D38));
    while (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(sceneTokenizer), kText_BrowserGroup) == 0) {
        exe::SceneFile_ReadBrowserGroupEntry(extra, sceneTokenizer);
    }
    exe::SceneTokenizer_ExpectToken(sceneTokenizer, s32(game::exe::var::rdata::rdata_CE4CD4));
}

// 46A9F0
void SceneDatabase_ClearPendingReferences(SceneDatabase* self) {
    while (self->field_0 != 0) {
        auto* next0c = self->field_4.next0c.get();
        auto* sceneRecord_8 = next0c->sceneRecord_8.get();
        if (sceneRecord_8) {
            exe::SceneRecord_DestructFields(sceneRecord_8);
            exe::free_BF65AC(sceneRecord_8);
            next0c->sceneRecord_8.address = 0;
        }
        auto* child_0 = next0c->field_0.get();
        if (!child_0) {
            self->field_4.next0c.address = next0c->field_4.address;
        }
        else {
            child_0->field_4.address = next0c->field_4.address;
        }
        if (!next0c->field_4) {
            self->field_4.field_4.address = next0c->field_0.address;
        }
        else {
            next0c->field_4->field_0.address = next0c->field_0.address;
        }
        --self->field_0;
        exe::free_BF65AC(next0c);
    }
}

// 46AAB0
void SceneDatabase_ResolveDeferredReferences(SceneDatabase* self) {
    auto* child_150 = self->field_150.get();
    Object_19 local{};
    if (child_150) {
        for (;;) {
            auto* child_8 = child_150->field_8.get();
            auto* entityPose_0 = child_8->entityPose_0.get();
            auto* cString_8 = child_8->cString_8.get();
            if (!cString_8) cString_8 = pointer<CString>(game::exe::var::data::data_E18560);
            auto* object_23 = g_E19A70.get();
            if (!object_23) {
                child_150 = child_150->field_4.get();
                if (!child_150) break;
            }
            else {
                bool leave = false;
                do {
                    if (exe::CString_CompareInsensitive(cString_8, callVirtual<s32>(object_23->field_8.get(), 1)) == 0) {
                        leave = true;
                        break;
                    }
                    object_23 = object_23->field_4.get();
                } while (object_23);
                if (!leave) {
                    child_150 = child_150->field_4.get();
                    if (!child_150) break;
                }
                else {
                    auto* child_82 = object_23->field_8.get();
                    if (!child_82) {
                        child_150 = child_150->field_4.get();
                        if (!child_150) break;
                    }
                    else {
                        auto* child_83 = child_150->field_8.get();
                        if (child_83->field_C == 0) {
                            const s32 result = callVirtual<s32>(child_82, 2);
                            if (u8(result) != 0) {
                                child_150 = child_150->field_4.get();
                                if (child_150) continue;
                                break;
                            }
                            if (entityPose_0->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_0, result);
                            local.field_8 = entityPose_0->field_FC;
                            const float x_100 = entityPose_0->field_100;
                            local.field_0 = 0;
                            local.field_C = x_100;
                            const float x_104 = entityPose_0->field_104;
                            part<u8>(local.field_0, 1) = 1;
                            local.field_10 = x_104;
                            local.field_4.address = 0;
                            part<u8>(local.field_0, 0) = 0;
                            local.field_2 = 0;
                        }
                        else {
                            s32 value_10 = child_83->field_10;
                            if (value_10 == 0) value_10 = game::exe::var::data::data_E18560;
                            auto* entityByName = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, value_10);
                            if (!entityByName) {
                                child_150 = child_150->field_4.get();
                                if (child_150) continue;
                                break;
                            }
                            local.field_8 = g_F87574;
                            local.field_C = g_F87578;
                            local.field_0 = 0;
                            local.field_10 = g_F8757C;
                            local.field_4.address = addressOf(entityByName);
                            part<u8>(local.field_0, 0) = 1;
                            local.field_2 = entityByName->field_174;
                        }
                        local.field_14 = 0.0f;
                        exe::Entity_IssueCommand(entityPose_0, child_82, &local, 1);
                        child_150 = child_150->field_4.get();
                        if (!child_150) break;
                    }
                }
            }
        }
    }
    exe::SceneDatabase_ClearPendingReferences(advance(self, 332));
}

// 46B680
void SceneDatabase_ClearHiddenRecords(SceneDatabase* self) {
    if (self->field_18.field_8 == 0) return;
    auto* child_0 = self->field_18.field_4->field_0.get();
    auto* object = &self->field_18;
    Object_30 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* child_4 = object->field_4.get();
        ::game::checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == child_4) break;
        ::game::checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        ::game::checked::checkIterator(child_0 != local.field_0->field_4.get());
        child_0->field_14.address = 0;
        if (child_14) callVirtual(child_14, 0, {1});
        exe::STL_TreeIter_Inc(&local);
        child_0 = local.field_4.get();
    }
    exe::STL_Tree_Erase(object, object->field_4->field_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    object->field_8 = 0;
    child_43->field_0.address = addressOf(child_43);
    auto* child_44 = object->field_4.get();
    child_44->field_8.address = addressOf(child_44);
}

// ---- functions whose arguments come in registers
void enter_469E40(Cpu& c) { enterPrivate(c, 1, [&] { return SceneFile_ReadBrowserGroupsBlock(incoming<s32>(c.ebx), incomingArgument<SceneTokenizer*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::SceneHiddenEntityRecord_Destruct), "auto_scene", "SceneHiddenEntityRecord_Destruct", GAME_MEMBER(SceneHiddenEntityRecord_Destruct)},
    {EXE_ROW(fn::other::BSP_SceneHiddenEntityRecord_Construct), "auto_scene", "SceneHiddenEntityRecord_Construct", GAME_MEMBER(SceneHiddenEntityRecord_Construct)},
    {EXE_ROW(fn::sceneDatabase::hasHiddenEntityRecord), "auto_scene", "SceneDatabase_HasHiddenEntityRecord", GAME_MEMBER(SceneDatabase_HasHiddenEntityRecord)},
    {EXE_ROW(fn::files::BSP_SceneFile_ReadBrowserGroupEntry), "auto_scene", "SceneFile_ReadBrowserGroupEntry", GAME_STDCALL(SceneFile_ReadBrowserGroupEntry)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_ClassNameToId), "auto_scene", "SceneDatabase_ClassNameToId", GAME_MEMBER(SceneDatabase_ClassNameToId)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_DestroyPendingObjects), "auto_scene", "SceneDatabase_DestroyPendingObjects", GAME_MEMBER(SceneDatabase_DestroyPendingObjects)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_LookupNameTableValue), "auto_scene", "SceneDatabase_LookupNameTableValue", GAME_MEMBER(SceneDatabase_LookupNameTableValue)},
    {s32(game::exe::fn::files::BSP_SceneFile_ReadBrowserGroupsBlock), "auto_scene", "SceneFile_ReadBrowserGroupsBlock", enter_469E40},
    {EXE_ROW(fn::other::BSP_SceneDatabase_ClearPendingReferences), "auto_scene", "SceneDatabase_ClearPendingReferences", GAME_MEMBER(SceneDatabase_ClearPendingReferences)},
    {EXE_ROW(fn::sceneDatabase::resolveDeferredReferences), "auto_scene", "SceneDatabase_ResolveDeferredReferences", GAME_MEMBER(SceneDatabase_ResolveDeferredReferences)},
    {EXE_ROW(fn::scene::SceneDatabase_ClearHiddenRecords), "auto_scene", "SceneDatabase_ClearHiddenRecords", GAME_MEMBER(SceneDatabase_ClearHiddenRecords)},
};
extern "C" const x32::Fn k3a_004693C0 = GAME_MEMBER(SceneHiddenEntityRecord_Construct); extern "C" void k3_004693C0(x32::Cpu& c) { k3a_004693C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046A9F0 = GAME_MEMBER(SceneDatabase_ClearPendingReferences); extern "C" void k3_0046A9F0(x32::Cpu& c) { k3a_0046A9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046AAB0 = GAME_MEMBER(SceneDatabase_ResolveDeferredReferences); extern "C" void k3_0046AAB0(x32::Cpu& c) { k3a_0046AAB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
