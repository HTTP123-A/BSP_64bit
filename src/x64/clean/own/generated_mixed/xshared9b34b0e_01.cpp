// xshared9b34b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared9b34b0e_calls.h"
#include "own/ai/squadron_orders.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared9b34b0e {
namespace {
// 9B34B0
BotTaskLand* function_9B34B0(BotTaskLand* self, u32 arg1) {
    auto* botTaskLand = advance(self, -1200);
    exe::BotTaskLand_DestructBody(botTaskLand);
    if (arg1 & 1) exe::free(botTaskLand);
    return botTaskLand;
}

// 9B34C0
BotTaskLand* function_9B34C0(BotTaskLand* self, u32 arg1) {
    auto* botTaskLand = advance(self, -1016);
    exe::BotTaskLand_DestructBody(botTaskLand);
    if (arg1 & 1) exe::free(botTaskLand);
    return botTaskLand;
}

// 9BE2E0
BotApproachMoveTo* function_9BE2E0(BotApproachMoveTo* self, u32 arg1) {
    self->field_0 = kTable_BotApproachMoveTo;
    exe::TargetObserver_Destruct(&self->field_30);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F7620
SquadronAutoTarget* function_9F7620(SquadronAutoTarget* self, u32 arg1) {
    game::ai::OrderLinks::owners().drop(game::ai::OrderLinks::key(self));
    game::ai::OrderFlags::owners().drop(game::ai::OrderFlags::key(self));
    self->selector2c = kTable_CG;
    self->filterCVtable1c = kTable_CG;
    self->field_C = kTable_CG;
    self->vtable00 = kTable_AutoTargetBase;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A31800
void GameSingleton_00f8aafc_ResetSingleton(GameSingleton* self) {
    g_F8AAFC = 0;
    self->field_0 = kText_A;
}

// A4D0B0
void RefPtrPair_Clear(RefPtrPair* self) {
    self->field_0 = 0;
    self->field_4 = 0;
}

// AA85B0
void function_AA85B0(Object_8* self, s32 arg1) {
    callVirtual(self, 20, {arg1});
    auto* child_68 = self->field_68.get();
    auto* child_0 = child_68->field_0.get();
    for (;;) {
        checked::checkIterator(addressOf(self) + 0x64u == addressOf(self) + 0x64u);
        if (child_0 == child_68) return;
        checked::checkIterator(child_0 != self->field_68.get());
        exe::function_AA85B0(child_0->field_8, arg1);
        checked::checkIterator(child_0 != self->field_68.get());
        child_0 = child_0->field_0.get();
    }
}

// AC6F30
s32 function_AC6F30() {
    return g_F8BFD8;
}

// AC6F40
s32 function_AC6F40() {
    return g_F8BFE4;
}

// AF0840
Object_11* function_AF0840(GraphicsSingleton* self, u32 arg1) {
    auto* object = as<Object_11>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_F8C278 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(object);
    return object;
}

// AFF210
void NamedPointerListArray_Resize(NamedPointerListArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::NamedPointerListArray_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 20;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_13* object = pointer<Object_13>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
            }
            value += 20;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::NamedPointerList_Destroy(self->field_0 + self->field_4 * 20);
    }
    self->field_4 = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_9B34B0), "auto_mixed", "function_9B34B0", GAME_MEMBER(function_9B34B0)},
    {EXE_ROW(fn::mixed::function_9B34C0), "auto_mixed", "function_9B34C0", GAME_MEMBER(function_9B34C0)},
    {EXE_ROW(fn::mixed::function_9BE2E0), "auto_mixed", "function_9BE2E0", GAME_MEMBER(function_9BE2E0)},
    {EXE_ROW(fn::mixed::function_9F7620), "auto_mixed", "function_9F7620", GAME_MEMBER(function_9F7620)},
    {EXE_ROW(fn::mixed::GameSingleton_00f8aafc_ResetSingleton), "auto_mixed", "GameSingleton_00f8aafc_ResetSingleton", GAME_MEMBER(GameSingleton_00f8aafc_ResetSingleton)},
    {EXE_ROW(fn::mixed::RefPtrPair_Clear), "auto_mixed", "RefPtrPair_Clear", GAME_MEMBER(RefPtrPair_Clear)},
    {EXE_ROW(fn::shared::fn_AA85B0), "auto_mixed", "function_AA85B0", GAME_MEMBER(function_AA85B0)},
    {EXE_ROW(fn::mixed::function_AC6F30), "auto_mixed", "function_AC6F30", GAME_STDCALL(function_AC6F30)},
    {EXE_ROW(fn::mixed::function_AC6F40), "auto_mixed", "function_AC6F40", GAME_STDCALL(function_AC6F40)},
    {EXE_ROW(fn::mixed::function_AF0840), "auto_mixed", "function_AF0840", GAME_MEMBER(function_AF0840)},
    {EXE_ROW(fn::other::BSP_NamedPointerListArray_Resize), "auto_mixed", "NamedPointerListArray_Resize", GAME_MEMBER(NamedPointerListArray_Resize)},
};
extern "C" const x32::Fn k3a_00AA85B0 = GAME_MEMBER(function_AA85B0); extern "C" void k3_00AA85B0(x32::Cpu& c) { k3a_00AA85B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF210 = GAME_MEMBER(NamedPointerListArray_Resize); extern "C" void k3_00AFF210(x32::Cpu& c) { k3a_00AFF210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
