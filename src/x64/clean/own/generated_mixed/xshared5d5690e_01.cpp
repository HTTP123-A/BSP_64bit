// xshared5d5690e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared5d5690e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared5d5690e {
namespace {
// 5D5690
// to polish: 3 places without a name, block left with break
u8 PromptResult_KickPlayer(PromptResult* self, Game* game2) {
    if (self == pointer<PromptResult>(0x1)) {
        s32 value = 0;
        Game* game3{};
        s32 value2{};
        s32 global_E195D0{};
        Game* game4{};
        do {
            do {
                game2 = g_E188A8.get();
                value2 = addressOf(advance(game2, value + 1864));
                if (game2->items_750[value] != 0) {
                    global_E195D0 = g_E195D0;
                    game2 = pointer<Game>(value2 + 88);
                    if (global_E195D0 == 0) {
                        if (game2) {
                            game4 = advance(game2, 1);
                            for (;;) {
                                game3 = advance(game2, 1);
                                if (game2->field_0 == 0) break;
                                game2 = game3;
                            }
                            game2 = pointer<Game>(u8(s32(addressOf(game3) - addressOf(game4))));
                            if (game3 != game4) break;
                        }
                    }
                    else if (!game2) {
                        if (g_E195CC.get() != game2) break;
                    }
                    else {
                        game2 = pointer<Game>(exe::stricmp(global_E195D0, game2) == 0);
                        if (u8(addressOf(game2)) == 0) break;
                    }
                    game2 = exe::Session_KickPlayerPeer(&g_E188A8->session, value2);
                }
            } while (false);
            value += 280;
        } while (value < 2240);
    }
    return u8(addressOf(game2));
}

// 5F6210
void thunk_STL_Vector_TidyDestroy(Object_4* self) {
    auto* optionRow_4 = self->optionRow_4.get();
    if (optionRow_4) {
        auto* optionRow_8 = self->optionRow_8.get();
        for (; optionRow_4 != optionRow_8; optionRow_4 += 4) exe::OptionRow_Destruct(optionRow_4);
        exe::free(self->optionRow_4);
    }
    self->optionRow_4.address = 0;
    self->optionRow_8.address = 0;
    self->field_C = 0;
}

// 5FD420
Object_6* function_5FD420(Object_6* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    return self;
}

// 5FD5B0
void PromptResult_RestartFromStart(PromptResult* self) {
    if (self != pointer<PromptResult>(0x1)) return;
    exe::ProfileManager_GetSingleton(self);
    exe::ProfileManager_ClearCheckpointAndRewrite();
    auto* child_A8 = g_E198C4->field_A8.get();
    if (child_A8->field_4 != 0) callVirtual(child_A8, 7);
    exe::Game_EndScene(g_E188A8, 0);
    exe::Game_RequestState(g_E188A8, 11);
    exe::HudPauseScreen_Resume(g_E198C4->hudPauseScreen_D8);
}

// 625900
void* function_625900(Object_9* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_10 part; u8 rest[4]; } local_{};
    Object_10& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_625420(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 645160
u8 Unit_IsSelectableForCurrentPlayer(Unit* self, s32 flag) {
    return exe::Unit_IsSelectableForControl(self, g_E188A8->localPlayer, flag);
}

// 6529E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6529E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    setLow(eax, memory<u8>(ecx + 4));
    c.esp = entry + 4; return;
}

// 653390
void ObserverMember_Cleanup(ObserverMember* self) {
    self->field_0 = kText__8e;
    auto* observer_14 = self->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
    exe::CallbackOwner_Destroy(self);
}

// 6569A0
void ObserverRef_Destruct(ObserverRef* self) {
    exe::ObserverMember_Cleanup(self);
}

// 668420
ShipyardStockRecord* function_668420(ShipyardStockRecord* self, u32 arg1) {
    auto* object = &self->field_C;
    self->classId = kTable_ShipyardStockRecord;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_StringRange_Destroy_1C(value_4, object->field_8, object, arg1);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 682030
// to polish: 4 places without a name
void Unknown_VtCF7184_Destruct(Unknown* self) {
    self->vtable = kText_h;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_70);
    auto* object = &self->field_40;
    s32 value = 4;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 2, {0});
            auto* child_02 = object->field_0.get();
            if (child_02) {
                letGo(child_02);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        Object_24* object2 = pointer<Object_24>(at<s32>(object, -16));
        if (object2) {
            letGo(object2);
            at<s32>(object, -16) = 0;
        }
        at<s32>(object, -16) = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    exe::destroyArray(&self->field_40, 4, 4, kFunction_RefCountedPointerSlot_Destroy);
    exe::destroyArray(&self->field_30, 4, 4, kFunction_RefCountedPointerSlot_Destroy_);
    exe::FrontEndScreen_Destruct(self);
}

// 685240
void LogoSequence_Destruct(LogoSequence* self) {
    self->entries = kTable_LogoSequence;
    g_E198A4 = 0;
    const s32 value_54 = self->field_54;
    if (value_54 != 0) exe::free(value_54);
    auto* object = &self->field_40;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::FrontEndManager_DestroyBase(self);
}

// ---- functions whose arguments come in registers
void enter_5D5690(Cpu& c) { enterPrivate(c, 0, [&] { return PromptResult_KickPlayer(incoming<PromptResult*>(c.ecx), incoming<Game*>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_PromptResult_KickPlayer), "auto_mixed", "PromptResult_KickPlayer", enter_5D5690},
    {EXE_ROW(fn::mixed::thunk_STL_Vector_TidyDestroy), "auto_mixed", "thunk_STL_Vector_TidyDestroy", GAME_MEMBER(thunk_STL_Vector_TidyDestroy)},
    {EXE_ROW(fn::shared::fn_5FD420), "auto_mixed", "function_5FD420", GAME_MEMBER(function_5FD420)},
    {EXE_ROW(fn::other::BSP_PromptResult_RestartFromStart), "auto_mixed", "PromptResult_RestartFromStart", GAME_MEMBER(PromptResult_RestartFromStart)},
    {EXE_ROW(fn::ai::counterOfCall), "auto_mixed", "function_625900", GAME_MEMBER(function_625900)},
    {EXE_ROW(fn::unit::isSelectableForCurrentPlayer), "auto_mixed", "Unit_IsSelectableForCurrentPlayer", GAME_REGISTERS(Unit_IsSelectableForCurrentPlayer)},
    {EXE_ROW(fn::shared::fn_6529E0), "auto_mixed", "function_6529E0", enter_6529E0},
    {EXE_ROW(fn::other::BSP_ObserverMember_Cleanup), "auto_mixed", "ObserverMember_Cleanup", GAME_MEMBER(ObserverMember_Cleanup)},
    {EXE_ROW(fn::mixed::ObserverRef_Destruct), "auto_mixed", "ObserverRef_Destruct", GAME_MEMBER(ObserverRef_Destruct)},
    {EXE_ROW(fn::mixed::function_668420), "auto_mixed", "function_668420", GAME_MEMBER(function_668420)},
    {EXE_ROW(fn::mixed::Unknown_VtCF7184_Destruct), "auto_mixed", "Unknown_VtCF7184_Destruct", GAME_MEMBER(Unknown_VtCF7184_Destruct)},
    {EXE_ROW(fn::mixed::LogoSequence_Destruct), "auto_mixed", "LogoSequence_Destruct", GAME_MEMBER(LogoSequence_Destruct)},
};
extern "C" const x32::Fn k3a_00625900 = GAME_MEMBER(function_625900); extern "C" void k3_00625900(x32::Cpu& c) { k3a_00625900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00645160 = GAME_REGISTERS(Unit_IsSelectableForCurrentPlayer); extern "C" void k3_00645160(x32::Cpu& c) { k3a_00645160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00653390 = GAME_MEMBER(ObserverMember_Cleanup); extern "C" void k3_00653390(x32::Cpu& c) { k3a_00653390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006529E0 = enter_6529E0; extern "C" void k3_006529E0(x32::Cpu& c) { k3a_006529E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
