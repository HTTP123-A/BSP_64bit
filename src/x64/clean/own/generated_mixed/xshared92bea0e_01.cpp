// xshared92bea0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared92bea0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared92bea0e {
namespace {
// 92BEA0
s32 function_92BEA0(Object_1* self) {
    return self->field_370;
}

// 9318D0
Object_2* two_vectors_clear(Object_2* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    return self;
}

// 939F70
float function_939F70(Object_3* self) {
    return self->field_38;
}

// 939F80
float function_939F80(Object_4* self) {
    return self->field_34;
}

// 946970
float SpawnManager_SumRequestValue(SpawnManager* self, s32 arg1) {
    auto* child_0 = self->field_4->field_0.get();
    float x = 0.0f;
    for (;;) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return x;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        x = exe::members_resource_usage_for_player(child_0->field_8, arg1) + x;
        checked::checkIterator(child_0 != self->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// 94CB00
IIterator_VZString_iostdnet* function_94CB00(IIterator_VZString_iostdnet* self, u32 arg1) {
    self->field_0 = kTable___IIterator_VZString_iostdnet;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 94CB20
IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* function_94CB20(IIterator_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    self->field_0 = kTable___IIterator_V__TOrderedMapElement_PBDVZString_iostdnet;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 94CB50
TOrderedMapElement_PBDVZString_iostdnet* function_94CB50(TOrderedMapElement_PBDVZString_iostdnet* self, s32* to, s32 arg2) {
    self->field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    self->field_4 = *to;
    exe::function_A529D0(&self->field_8, arg2);
    return self;
}

// 94CC50
s32 function_94CC50(ZMemoryPooledObject_iostdnet* self) {
    self->field_0 = kTable___TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    const s32 result = callVirtual<s32>(g_F8AF18.get(), 3, {self->field_4});
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    return result;
}

// 94CCD0
TOrderedMapElement_PBDVZString_iostdnet* function_94CCD0(TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    self->field_0 = kTable___TOrderedMapElement_PBDVZString_iostdnet;
    exe::function_A53210(&self->field_8);
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 94CD40
TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94CD40(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, u32 arg1) {
    exe::function_94CC50(self);
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 94CE00
TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* function_94CE00(TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet* self, s32 arg1) {
    self->field_0 = kTable___TStack_PAVZElement___TRedBlackTree_V__TOrderedMapElement_PBDVZString_iostdnet;
    const s32 result = callVirtual<s32>(g_F8AF18.get(), 1, {arg1 * 4});
    self->field_8 = arg1;
    self->field_4 = result;
    self->field_C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitLife::hasBreakPointsA), "auto_mixed", "function_92BEA0", GAME_MEMBER(function_92BEA0)},
    {EXE_ROW(fn::other::two_vectors_clear_009318d0), "auto_mixed", "two_vectors_clear", GAME_MEMBER(two_vectors_clear)},
    {EXE_ROW(fn::shared::fn_939F70), "auto_mixed", "function_939F70", GAME_MEMBER(function_939F70)},
    {EXE_ROW(fn::shared::fn_939F80), "auto_mixed", "function_939F80", GAME_MEMBER(function_939F80)},
    {EXE_ROW(fn::spawnManager::sumRequestValue), "auto_mixed", "SpawnManager_SumRequestValue", GAME_MEMBER(SpawnManager_SumRequestValue)},
    {EXE_ROW(fn::mixed::function_94CB00), "auto_mixed", "function_94CB00", GAME_MEMBER(function_94CB00)},
    {EXE_ROW(fn::mixed::function_94CB20), "auto_mixed", "function_94CB20", GAME_MEMBER(function_94CB20)},
    {EXE_ROW(fn::shared::fn_94CB50), "auto_mixed", "function_94CB50", GAME_MEMBER(function_94CB50)},
    {EXE_ROW(fn::shared::fn_94CC50), "auto_mixed", "function_94CC50", GAME_MEMBER(function_94CC50)},
    {EXE_ROW(fn::mixed::function_94CCD0), "auto_mixed", "function_94CCD0", GAME_MEMBER(function_94CCD0)},
    {EXE_ROW(fn::mixed::function_94CD40), "auto_mixed", "function_94CD40", GAME_MEMBER(function_94CD40)},
    {EXE_ROW(fn::shared::fn_94CE00), "auto_mixed", "function_94CE00", GAME_MEMBER(function_94CE00)},
};
extern "C" const x32::Fn k3a_00946970 = GAME_MEMBER(SpawnManager_SumRequestValue); extern "C" void k3_00946970(x32::Cpu& c) { k3a_00946970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094CB50 = GAME_MEMBER(function_94CB50); extern "C" void k3_0094CB50(x32::Cpu& c) { k3a_0094CB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094CC50 = GAME_MEMBER(function_94CC50); extern "C" void k3_0094CC50(x32::Cpu& c) { k3a_0094CC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0094CE00 = GAME_MEMBER(function_94CE00); extern "C" void k3_0094CE00(x32::Cpu& c) { k3a_0094CE00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939F70 = GAME_MEMBER(function_939F70); extern "C" void k3_00939F70(x32::Cpu& c) { k3a_00939F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939F80 = GAME_MEMBER(function_939F80); extern "C" void k3_00939F80(x32::Cpu& c) { k3a_00939F80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
