// xscene7030d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7030d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7030d0e {
namespace {
// 7030D0
void* MessageRefMap_FindKeyByValue(MessageRefMap* self, void* to) {
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    Object_3 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) {
            auto* child_42 = object->field_4.get();
            auto* child_02 = child_42->field_0.get();
            return &child_02->field_C;
        }
        if (&child_0->field_14 == to) return &child_0->field_C;
        exe::function_701FC0(&local);
        child_0 = local.field_4.get();
    }
}

// 703B90
void MessageTimedKeys_Destroy(MessageTimedKeys* self) {
    auto* messageTimedKey_4 = self->messageTimedKey_4.get();
    if (messageTimedKey_4) {
        auto* messageTimedKey_8 = self->messageTimedKey_8.get();
        for (; messageTimedKey_4 != messageTimedKey_8; messageTimedKey_4 += 7) exe::MessageTimedKey_Destroy(messageTimedKey_4);
        exe::free(self->messageTimedKey_4);
    }
    self->messageTimedKey_4.address = 0;
    self->messageTimedKey_8.address = 0;
    self->field_C = 0;
}

// 704060
void MessageRecord_Destroy(MessageRecord* self) {
    exe::MessageTimedKeys_Destroy(&self->field_30);
    exe::destroyArray(&self->field_20, 4, 4, kFunction_RefCountedPointerSlot_Destroy);
    self->field_18.destroy();
    self->field_C.destroy();
    as<String>(self)->destroy();
}

// 704120
void MessageRecordPair_Destroy(MessageRecordPair* self) {
    exe::MessageRecord_Destroy(advance(self, 8));
    as<String>(self)->destroy();
}

// 7042B0
// to polish: 6 places without a name
MessageRecord* MessageRecord_CopyConstruct(MessageRecord* self, String* from) {
    self->left = 0;
    self->parent = 0;
    as<String>(self)->assign(*from);
    auto* string = &self->field_C;
    auto* string2 = advance(from, 12);
    self->right = at<s32>(from, 8);
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_18;
    auto* string4 = advance(from, 24);
    self->field_14 = at<u8>(from, 20);
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    exe::function_BF9A96(&self->field_20, advance(from, 32), 4, 4, kFunction_MessageResourceReference_CopyConstruct, kFunction_RefCountedPointerSlot_Destroy);
    exe::STL_MessageTimedKeys_CopyConstruct(&self->field_30, advance(from, 48));
    return self;
}

// 7043E0
// to polish: 2 places without a name
MessageRecordPair* MessageRecordPair_CopyConstruct_7043E0(MessageRecordPair* self, String* string) {
    self->key = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::MessageRecord_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 7044A0
MessageRecordPair* MessageRecordPair_CopyConstruct_7044A0(MessageRecordPair* self, String* string, String* string2) {
    self->key = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::MessageRecord_CopyConstruct(advance(self, 8), string2);
    return self;
}

// 705C50
s32 MessageRecordMap_LookupOrInsert(MessageRecordMap* self, String* string) {
    s32 lowerBound = exe::MessageRecordMap_LowerBound(self, string);
    u32 local[2]{};
    struct { MessageRecord part; u8 rest[64]; } messageRecord_{};
    MessageRecord& messageRecord = messageRecord_.part;
    if (lowerBound == self->field_4 || exe::NativeString_LessCaseInsensitive(string, lowerBound + 12)) {
        auto* insertHint = exe::STL_MessageRecordMap_InsertHint(self, local, self, lowerBound, exe::MessageRecordPair_CopyConstruct(&messageRecord.field_40, string, exe::MessageRecord_Construct(&messageRecord)));
        self = insertHint->messageRecordMap_0.get();
        lowerBound = insertHint->field_4;
        exe::MessageRecordPair_Destroy(&messageRecord.field_40);
        exe::MessageRecord_Destroy(&messageRecord);
    }
    return lowerBound + 20;
}

// 7065E0
// to polish: 5 places without a name
void MessageManager_LoadMessages(MessageManager* self, s32 arg1) {
    auto* object_17 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(object_17, object_17->field_18EC * 4 + 6348)), 40);
    Object_16 local{};
    part<s32>(local.items_0, 0) = 0;
    const s32 value2 = value != 0 ? (value != 1) + 2 : 1;
    Object_18* object = pointer<Object_18>(object_17->field_5FC + 4196);
    local.items_0[value2] = 1;
    void* p = &object->field_4;
    if (value != 0) p = &object->field_10;
    exe::MessageLoad_InitRecord(&self->field_20, &self->field_59, p, object->field_0);
    void* p2 = &object->field_10;
    if (value != 0) p2 = &object->field_4;
    exe::MessageLoad_InitRecord(&self->field_33, advance(&self->field_59, 3), p2, object->field_0);
    exe::MessageLoad_InitRecord(&self->field_46, &self->field_5F, &object->field_1C, object->field_0);
    local.field_4.construct(pointer<char>(kText_Scripts_datatables_Messages_lua));
    exe::MessageManager_LoadActorsAndMessages(self, arg1, &local.field_4, &local, -1);
    local.field_4.destroy();
}

// 7071F0
void MessageManager_Destruct(MessageManager* self) {
    self->vtable00 = kText_up;
    auto* child_4 = self->field_64.field_4.get();
    auto* rawStringTree = &self->field_64;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_4->field_0, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    const s32 value_4 = self->field_10.field_4;
    auto* object = &self->field_10;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    auto* child_42 = self->field_4.field_4.get();
    auto* object2 = &self->field_4;
    exe::function_705D30(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
}

// 707480
MessageManager* MessageManager_Construct(MessageManager* self) {
    auto* object = &self->field_4;
    self->vtable00 = kText_up;
    auto* result = exe::function_702480();
    object->field_4.address = addressOf(result);
    result->field_55 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_10.field_4 = 0;
    self->field_10.field_8 = 0;
    self->field_10.field_C = 0;
    auto* rawStringTree = &self->field_64;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    rawStringTree->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_44 = rawStringTree->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = rawStringTree->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = rawStringTree->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    rawStringTree->field_8 = 0;
    return self;
}

// 707570
void FishSchoolModel_Destruct(FishSchoolModel* self) {
    self->field_0 = kTable_FishSchoolModel;
    auto* child_184 = self->field_184.get();
    if (child_184) callVirtual(child_184, 0, {1});
    exe::Model_Destroy(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MessageRefMap_FindKeyByValue), "auto_scene", "MessageRefMap_FindKeyByValue", GAME_MEMBER(MessageRefMap_FindKeyByValue)},
    {EXE_ROW(fn::other::BSP_MessageTimedKeys_Destroy), "auto_scene", "MessageTimedKeys_Destroy", GAME_MEMBER(MessageTimedKeys_Destroy)},
    {EXE_ROW(fn::other::BSP_MessageRecord_Destroy), "auto_scene", "MessageRecord_Destroy", GAME_MEMBER(MessageRecord_Destroy)},
    {EXE_ROW(fn::other::BSP_MessageRecordPair_Destroy), "auto_scene", "MessageRecordPair_Destroy", GAME_MEMBER(MessageRecordPair_Destroy)},
    {EXE_ROW(fn::other::BSP_MessageRecord_CopyConstruct), "auto_scene", "MessageRecord_CopyConstruct", GAME_MEMBER(MessageRecord_CopyConstruct)},
    {EXE_ROW(fn::scene::MessageRecordPair_CopyConstruct_7043E0), "auto_scene", "MessageRecordPair_CopyConstruct_7043E0", GAME_MEMBER(MessageRecordPair_CopyConstruct_7043E0)},
    {EXE_ROW(fn::other::BSP_MessageRecordPair_CopyConstruct), "auto_scene", "MessageRecordPair_CopyConstruct_7044A0", GAME_MEMBER(MessageRecordPair_CopyConstruct_7044A0)},
    {EXE_ROW(fn::scene::MessageRecordMap_LookupOrInsert), "auto_scene", "MessageRecordMap_LookupOrInsert", GAME_MEMBER(MessageRecordMap_LookupOrInsert)},
    {EXE_ROW(fn::other::BSP_MessageManager_LoadMessages), "auto_scene", "MessageManager_LoadMessages", GAME_MEMBER(MessageManager_LoadMessages)},
    {EXE_ROW(fn::scene::MessageManager_Destruct), "auto_scene", "MessageManager_Destruct", GAME_MEMBER(MessageManager_Destruct)},
    {EXE_ROW(fn::scene::MessageManager_Construct), "auto_scene", "MessageManager_Construct", GAME_MEMBER(MessageManager_Construct)},
    {EXE_ROW(fn::models::BSP_FishSchoolModel_Destruct), "auto_scene", "FishSchoolModel_Destruct", GAME_MEMBER(FishSchoolModel_Destruct)},
};
extern "C" const x32::Fn k3a_007030D0 = GAME_MEMBER(MessageRefMap_FindKeyByValue); extern "C" void k3_007030D0(x32::Cpu& c) { k3a_007030D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00703B90 = GAME_MEMBER(MessageTimedKeys_Destroy); extern "C" void k3_00703B90(x32::Cpu& c) { k3a_00703B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00704060 = GAME_MEMBER(MessageRecord_Destroy); extern "C" void k3_00704060(x32::Cpu& c) { k3a_00704060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00704120 = GAME_MEMBER(MessageRecordPair_Destroy); extern "C" void k3_00704120(x32::Cpu& c) { k3a_00704120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007042B0 = GAME_MEMBER(MessageRecord_CopyConstruct); extern "C" void k3_007042B0(x32::Cpu& c) { k3a_007042B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007044A0 = GAME_MEMBER(MessageRecordPair_CopyConstruct_7044A0); extern "C" void k3_007044A0(x32::Cpu& c) { k3a_007044A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007065E0 = GAME_MEMBER(MessageManager_LoadMessages); extern "C" void k3_007065E0(x32::Cpu& c) { k3a_007065E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00707570 = GAME_MEMBER(FishSchoolModel_Destruct); extern "C" void k3_00707570(x32::Cpu& c) { k3a_00707570(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
