// xshared94e780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared94e780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared94e780e {
namespace {
// 94E780
IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* function_94E780(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* self, TOrderedMap_PBDVZString_iostdnet* tOrderedMap_PBDVZString_iostdnet) {
    self->field_4 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->tOrderedMap_PBDVZString_iostdnet_8.address = addressOf(tOrderedMap_PBDVZString_iostdnet);
    self->field_0 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4 = kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_;
    self->field_C = 0;
    self->field_10 = 0;
    exe::function_94E0C0(self);
    return self;
}

// 94E7F0
Object_3* function_94E7F0(TOrderedMap_PBDVZString_iostdnet* self, Object_3* object, s32* to) {
    Object_4 local{};
    local.field_4 = *to;
    local.field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    struct { IHashable_iostdnet part; u8 rest[8]; } iHashable_iostdnet_{};
    IHashable_iostdnet& iHashable_iostdnet = iHashable_iostdnet_.part;
    exe::function_A53170(&iHashable_iostdnet);
    struct { ZMemoryPooledObject_iostdnet part; u8 rest[8]; } zMemoryPooledObject_iostdnet_{};
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet = zMemoryPooledObject_iostdnet_.part;
    const s32 result = exe::function_94DDE0(self, &zMemoryPooledObject_iostdnet, &local);
    object->field_0 = kTable_ZIterator___TOrderedMap_PBDVZString_iostdnet;
    exe::function_94DF30(&object->field_4, result);
    exe::function_94D050(&zMemoryPooledObject_iostdnet);
    local.field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    exe::function_A53210(&iHashable_iostdnet);
    return object;
}

// 94E8B0
Object_7* function_94E8B0(TOrderedMap_PBDVZString_iostdnet* self, Object_7* object) {
    struct { ZMemoryPooledObject_iostdnet part; u8 rest[8]; } zMemoryPooledObject_iostdnet_{};
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet = zMemoryPooledObject_iostdnet_.part;
    const s32 result = exe::function_94DC10(self, &zMemoryPooledObject_iostdnet);
    object->field_0 = kTable_ZIterator___TOrderedMap_PBDVZString_iostdnet;
    exe::function_94DF30(&object->field_4, result);
    exe::function_94D050(&zMemoryPooledObject_iostdnet);
    return object;
}

// 94E920
Object_8* function_94E920(TOrderedMap_PBDVZString_iostdnet* self, Object_8* object) {
    struct { ZMemoryPooledObject_iostdnet part; u8 rest[8]; } zMemoryPooledObject_iostdnet_{};
    ZMemoryPooledObject_iostdnet& zMemoryPooledObject_iostdnet = zMemoryPooledObject_iostdnet_.part;
    const s32 result = exe::function_94DC10(self, &zMemoryPooledObject_iostdnet);
    object->field_0 = kTable_ZIterator___TOrderedMap_PBDVZString_iostdnet;
    exe::function_94DF30(&object->field_4, result);
    exe::function_94D050(&zMemoryPooledObject_iostdnet);
    return object;
}

// 94EA50
bool function_94EA50(ZMemoryPooledObject_iostdnet* self, Object_9* object) {
    Object_10 local{};
    exe::function_94D190(self, &local, object);
    const s32 value_4 = local.field_4;
    if (value_4 == 0) return false;
    const s32 value_8 = local.field_8;
    exe::function_94E510(self, value_8, kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet, kTable_ZIterator___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet_, self, value_4, value_8);
    --self->field_8;
    return true;
}

// 94EB40
u8 function_94EB40(TOrderedMap_PBDVZString_iostdnet* self, s32* to) {
    Object_9 local{};
    local.field_4 = *to;
    local.field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    struct { IHashable_iostdnet part; u8 rest[8]; } iHashable_iostdnet_{};
    IHashable_iostdnet& iHashable_iostdnet = iHashable_iostdnet_.part;
    exe::function_A53170(&iHashable_iostdnet);
    const bool result = exe::function_94EA50(self, &local);
    local.field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    exe::function_A53210(&iHashable_iostdnet);
    return result;
}

// 94EBD0
Object_11* function_94EBD0(TOrderedMap_PBDVZString_iostdnet* self, Object_11* object) {
    object->field_0 = kTable_ZIterator___TOrderedMap_PBDVZString_iostdnet;
    exe::function_94E780(&object->field_4, self);
    return object;
}

// 950190
s32 Win32FileWriter_Write(Win32FileWriter* self, s32 arg1, s32 arg2) {
    s32 local{};
    local = arg2;
    return call<s32>(imported(kImport_WriteFile), 0, {self->field_14, arg1, local, &local, 0});
}

// 950380
SceneTextChunkList* function_950380(SceneTextChunkList* self, u32 arg1) {
    self->field_0 = kTable_SceneTextChunkList;
    auto* child_808 = self->field_808.get();
    if (child_808) {
        callVirtual(child_808, 0, {1});
        self->field_808.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 951F10
s32 function_951F10(Object_15* self) {
    return self->field_128;
}

// 9560F0
void function_9560F0(Object_16* self) {
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 959BF0
s32 function_959BF0(UnitGameObject* self, s32 arg1) {
    return exe::UnitGameObject_ScalarDeletingDtor(advance(self, -16), arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_94E780), "auto_mixed", "function_94E780", GAME_MEMBER(function_94E780)},
    {EXE_ROW(fn::mixed::function_94E7F0), "auto_mixed", "function_94E7F0", GAME_MEMBER(function_94E7F0)},
    {EXE_ROW(fn::mixed::function_94E8B0), "auto_mixed", "function_94E8B0", GAME_MEMBER(function_94E8B0)},
    {EXE_ROW(fn::mixed::function_94E920), "auto_mixed", "function_94E920", GAME_MEMBER(function_94E920)},
    {EXE_ROW(fn::shared::fn_94EA50), "auto_mixed", "function_94EA50", GAME_MEMBER(function_94EA50)},
    {EXE_ROW(fn::mixed::function_94EB40), "auto_mixed", "function_94EB40", GAME_MEMBER(function_94EB40)},
    {EXE_ROW(fn::mixed::function_94EBD0), "auto_mixed", "function_94EBD0", GAME_MEMBER(function_94EBD0)},
    {EXE_ROW(fn::mixed::Win32FileWriter_Write), "auto_mixed", "Win32FileWriter_Write", GAME_MEMBER(Win32FileWriter_Write)},
    {EXE_ROW(fn::mixed::function_950380), "auto_mixed", "function_950380", GAME_MEMBER(function_950380)},
    {EXE_ROW(fn::shared::fn_951F10), "auto_mixed", "function_951F10", GAME_MEMBER(function_951F10)},
    {EXE_ROW(fn::shared::fn_9560F0), "auto_mixed", "function_9560F0", GAME_MEMBER(function_9560F0)},
    {EXE_ROW(fn::mixed::function_959BF0), "auto_mixed", "function_959BF0", GAME_MEMBER(function_959BF0)},
};
extern "C" const x32::Fn k3a_0094E780 = GAME_MEMBER(function_94E780); extern "C" void k3_0094E780(x32::Cpu& c) { k3a_0094E780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094EA50 = GAME_MEMBER(function_94EA50); extern "C" void k3_0094EA50(x32::Cpu& c) { k3a_0094EA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00951F10 = GAME_MEMBER(function_951F10); extern "C" void k3_00951F10(x32::Cpu& c) { k3a_00951F10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
