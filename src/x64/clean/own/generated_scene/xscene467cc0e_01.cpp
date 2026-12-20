// xscene467cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene467cc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene467cc0e {
namespace {
// 467CC0
bool SceneTokenizer_MatchAndConsumeKeyword(SceneTokenizer* self, s32 arg1) {
    if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(self), arg1) != 0) return false;
    exe::SceneTokenizer_ConsumeToken(self);
    return true;
}

// 467D90
s32 NativeDword_MoveRange(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 467E10
void SceneFile_ReadGroupsBlock(SceneTokenizer* sceneTokenizer) {
    Ref<SceneTokenizer> local{};
    local.address = addressOf(sceneTokenizer);
    auto* local2 = local.get();
    exe::SceneTokenizer_ExpectToken(local2, kText_groups);
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4D38));
    while (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(local2), kText_group) == 0) {
        exe::SceneTokenizer_ExpectToken(local2, kText_group);
        exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4D38));
        exe::SceneTokenizer_ExpectToken(local2, kText_GroupName);
        exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE55BC));
        exe::SceneTokenizer_ReadToken(local2);
        exe::SceneTokenizer_ExpectToken(local2, kText_Index);
        exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE55BC));
        exe::SceneTokenizer_ReadInt(local2, &local);
        exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4CD4));
    }
    exe::SceneTokenizer_ExpectToken(local2, s32(game::exe::var::rdata::rdata_CE4CD4));
}

// 467EE0
s32* SceneNameHash_FindByValue(SceneNameHash* self, s32 arg1) {
    SceneNameHash sceneNameHash{};
    sceneNameHash.next0c.address = addressOf(&self->field_34);
    exe::SceneNameHash_IteratorBegin(&sceneNameHash);
    auto* child_4 = sceneNameHash.field_4.get();
    while (child_4) {
        auto* child_8 = child_4->field_8.get();
        if (*child_8 == arg1) return child_8;
        exe::SceneNameHash_IteratorNext(&sceneNameHash);
        child_4 = sceneNameHash.field_4.get();
    }
    return nullptr;
}

// 467F30
Object_6* SceneNodeList_ChildAt(SceneNodeList* self, s32 arg1) {
    if (arg1 < 0 || self->field_8 <= arg1) return nullptr;
    auto* child_0 = self->field_0.get();
    if (child_0) {
        while (arg1 != 0) {
            child_0 = child_0->field_44.get();
            --arg1;
            if (!child_0) break;
        }
    }
    return child_0;
}

// 468350
s32 SceneCommandList_PushBack(SceneCommandList* self, s32 arg1) {
    auto* allocate2 = as<Object_8>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->field_8.address;
    if (self->field_0 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->field_0;
        return arg1;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->field_0;
    return arg1;
}

// 4683B0
void RawList_ClearStorage(RawList* self) {
    while (self->prev != 0) {
        auto* next = self->next.get();
        auto* child_0 = next->field_0.get();
        if (!child_0) {
            self->next.address = next->field_4.address;
        }
        else {
            child_0->field_4.address = next->field_4.address;
        }
        if (!next->field_4) {
            self->field_8.address = next->field_0.address;
        }
        else {
            next->field_4->field_0.address = next->field_0.address;
        }
        --self->prev;
        exe::free(next);
    }
}

// 468600
u32 SceneProperty_CollectArrayElements(SceneProperty* self, PodPointerArray* podPointerArray) {
    auto* child_20 = self->field_20.get();
    const u32 arrayElementCount = exe::SceneProperty_ArrayElementCount(self);
    if (arrayElementCount == 0u) return arrayElementCount;
    u32 value = 0u;
    for (;;) {
        const s32 capacity = podPointerArray->capacity;
        if (podPointerArray->size == capacity) {
            s32 value2 = capacity * 2;
            if (value2 <= 1) value2 = 1;
            exe::PodPointerArray_Reserve(podPointerArray, value2);
        }
        s32* p = pointer<s32>(podPointerArray->data + podPointerArray->size * 4);
        if (p) *p = child_20->field_0;
        ++podPointerArray->size;
        ++value;
        child_20 = advance(child_20, 4);
        const u32 arrayElementCount2 = exe::SceneProperty_ArrayElementCount(self);
        if (value >= arrayElementCount2) return arrayElementCount2;
    }
}

// 468660
s32 SceneDatabase_ClassIdToName(SceneDatabase* self, s32 arg1) {
    SceneNameHash sceneNameHash{};
    sceneNameHash.next0c.address = addressOf(&self->field_34);
    exe::SceneNameHash_IteratorBegin(&sceneNameHash);
    auto* child_4 = sceneNameHash.field_4.get();
    if (!child_4) return 0;
    while (*child_4->field_8.get() != arg1) {
        exe::SceneNameHash_IteratorNext(&sceneNameHash);
        child_4 = sceneNameHash.field_4.get();
        if (!child_4) return 0;
    }
    const s32 value_4 = child_4->field_4;
    if (value_4 != 0) return value_4;
    return s32(game::exe::var::data::data_E18560);
}

// 468790
void thunk_BSP_RawList_ClearStorage_004683B0(RawList* self) {
    exe::RawList_ClearStorage(self);
}

// 4690D0
SceneCommandRecord* SceneCommandRecord_Construct(SceneCommandRecord* self, s32 arg1, s32 arg2, s32 arg3) {
    auto* string = &self->field_4;
    string->length = 0;
    string->characters.address = 0;
    auto* string2 = &self->field_C;
    string2->length = 0;
    string2->characters.address = 0;
    self->owner = arg1;
    s32 value{};
    if (arg2 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(arg2))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(arg2), u32(string->length));
    s32 value2{};
    if (arg3 == 0) {
        value2 = 0;
    }
    else {
        value2 = s32(std::strlen(as<char>(pointer<void>(arg3))));
    }
    exe::NativeString_Resize(string2, value2, 0);
    auto* characters2 = string2->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(arg3), u32(string2->length));
    return self;
}

// 4691B0
s32 SceneDatabase_FindHiddenEntityRecord(SceneDatabase* self, s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    auto* object = &self->field_18;
    Object_19 local{};
    exe::STL_MapNativeStringPtr_Find(object, &local, &string);
    string.destroy();
    auto* child_4 = object->field_4.get();
    const u32 owner = part<u32>(local, 0);
    ::game::checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        ::game::checked::checkIteratorNode(owner, addressOf(child_42));
        return child_42->field_14;
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneTokenizer_MatchAndConsumeKeyword), "auto_scene", "SceneTokenizer_MatchAndConsumeKeyword", GAME_MEMBER(SceneTokenizer_MatchAndConsumeKeyword)},
    {EXE_ROW(fn::other::BSP_NativeDword_MoveRange_00467D90), "auto_scene", "NativeDword_MoveRange", GAME_CDECL(NativeDword_MoveRange)},
    {EXE_ROW(fn::scene::SceneFile_ReadGroupsBlock), "auto_scene", "SceneFile_ReadGroupsBlock", GAME_STDCALL(SceneFile_ReadGroupsBlock)},
    {EXE_ROW(fn::scene::SceneNameHash_FindByValue), "auto_scene", "SceneNameHash_FindByValue", GAME_MEMBER(SceneNameHash_FindByValue)},
    {EXE_ROW(fn::other::BSP_SceneNodeList_ChildAt), "auto_scene", "SceneNodeList_ChildAt", GAME_MEMBER(SceneNodeList_ChildAt)},
    {EXE_ROW(fn::scene::SceneCommandList_PushBack), "auto_scene", "SceneCommandList_PushBack", GAME_MEMBER(SceneCommandList_PushBack)},
    {EXE_ROW(fn::other::BSP_RawList_ClearStorage_004683B0), "auto_scene", "RawList_ClearStorage", GAME_MEMBER(RawList_ClearStorage)},
    {EXE_ROW(fn::scene::SceneProperty_CollectArrayElements), "auto_scene", "SceneProperty_CollectArrayElements", GAME_REGISTERS(SceneProperty_CollectArrayElements)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_ClassIdToName), "auto_scene", "SceneDatabase_ClassIdToName", GAME_MEMBER(SceneDatabase_ClassIdToName)},
    {EXE_ROW(fn::scene::thunk_BSP_RawList_ClearStorage_004683B0), "auto_scene", "thunk_BSP_RawList_ClearStorage_004683B0", GAME_MEMBER(thunk_BSP_RawList_ClearStorage_004683B0)},
    {EXE_ROW(fn::scene::SceneCommandRecord_Construct), "auto_scene", "SceneCommandRecord_Construct", GAME_MEMBER(SceneCommandRecord_Construct)},
    {EXE_ROW(fn::sceneDatabase::findHiddenEntityRecord), "auto_scene", "SceneDatabase_FindHiddenEntityRecord", GAME_MEMBER(SceneDatabase_FindHiddenEntityRecord)},
};
extern "C" const x32::Fn k3a_00467CC0 = GAME_MEMBER(SceneTokenizer_MatchAndConsumeKeyword); extern "C" void k3_00467CC0(x32::Cpu& c) { k3a_00467CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467D90 = GAME_CDECL(NativeDword_MoveRange); extern "C" void k3_00467D90(x32::Cpu& c) { k3a_00467D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004683B0 = GAME_MEMBER(RawList_ClearStorage); extern "C" void k3_004683B0(x32::Cpu& c) { k3a_004683B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00468660 = GAME_MEMBER(SceneDatabase_ClassIdToName); extern "C" void k3_00468660(x32::Cpu& c) { k3a_00468660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00467F30 = GAME_MEMBER(SceneNodeList_ChildAt); extern "C" void k3_00467F30(x32::Cpu& c) { k3a_00467F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
