// xscene7030d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7030d0e_calls.h"
#include "../auto/plain_support.h"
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
        ::game::checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == child_4) {
            auto* child_42 = object->field_4.get();
            auto* child_02 = child_42->field_0.get();
            ::game::checked::checkIterator(child_02 != child_42);
            return &child_02->field_C;
        }
        ::game::checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        if (&child_0->field_14 == to) {
            ::game::checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
            return &child_0->field_C;
        }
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_705C50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::MessageRecordMap_LookupOrInsert;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordA0 = ebp;
    ebp = arg1;
    wordA4 = esi;
    wordA8 = edi;
    wordAC = ebp;
    esi = ecx;
    enter(c, entry - 0xAC, game::exe::fn::other::BSP_MessageRecordMap_LowerBound, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x2D);  // MessageRecordMap_LowerBound
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    if (!zero) goto at705C88;
    enter(c, entry - 0xA8, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x38);  // LIBCRT_unmatched_00bf6713
at705C88:
    if (edi == memory<u32>(esi + 4)) goto at705C9D;
    eax = edi + 0xC;
    wordAC = eax;
    wordB0 = ebp;
    ecx = esi;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x49);  // NativeString_LessCaseInsensitive
    if (u8(eax) == 0) goto at705CFD;
at705C9D:
    ecx = entry - 0x94;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_MessageRecord_Construct, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x56);  // MessageRecord_Construct
    wordAC = eax;
    wordB0 = ebp;
    ecx = entry - 0x54;
    word4 = 0;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_MessageRecordPair_CopyConstruct, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x6C);  // MessageRecordPair_CopyConstruct
    wordAC = eax;
    wordB0 = edi;
    wordB4 = esi;
    ecx = entry - 0x9C;
    wordB8 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xB8, game::exe::fn::other::STL_MessageRecordMap_InsertHint_00705a20, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x83);  // STL_MessageRecordMap_InsertHint_00705a20
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    ecx = entry - 0x54;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_MessageRecordPair_Destroy, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0x99);  // MessageRecordPair_Destroy
    ecx = entry - 0x94;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_MessageRecord_Destroy, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0xAD);  // MessageRecord_Destroy
at705CFD:
    if (esi != 0) goto at705D06;
    enter(c, entry - 0xA8, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0xB6);  // LIBCRT_unmatched_00bf6713
at705D06:
    if (edi != memory<u32>(esi + 4)) goto at705D10;
    enter(c, entry - 0xA8, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::MessageRecordMap_LookupOrInsert + 0xC0);  // LIBCRT_unmatched_00bf6713
at705D10:
    ecx = wordC;
    eax = edi + 0x14;
    edi = wordA8;
    esi = wordA4;
    ebp = wordA0;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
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
    {EXE_ROW(fn::scene::MessageRecordMap_LookupOrInsert), "auto_scene", "MessageRecordMap_LookupOrInsert", enter_705C50},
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
