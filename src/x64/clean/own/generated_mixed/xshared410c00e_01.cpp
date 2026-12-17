// xshared410c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared410c00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared410c00e {
namespace {
// 410C00
Object_2* BotStatePairs_CopyForward(BotStatePairs* self, BotStatePairs* botStatePairs, Object_2* object, u32, u32, u32) {
    for (; self != botStatePairs; self = advance(self, 8)) {
        if (object) {
            object->field_0 = self->field_0;
            object->field_4 = self->field_4;
        }
        object = advance(object, 8);
    }
    return object;
}

// 410D80
void TimeFreqPair_Read(TimeFreqPair* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_freq, 2, self});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_time, 2, &self->field_4});
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// CE04F0
void function_CE04F0() {
    exe::destroyArray(game::exe::var::data::data_F8AB08, 12, 7, kFunction_A31920);
}

// CE0510
void function_CE0510() {
    const s32 global_F8AB5C = g_F8AB5C;
    if (global_F8AB5C != 0) exe::free(global_F8AB5C);
}

// CE0900
void function_CE0900() {
    exe::destroyArray(game::exe::var::data::data_F8ACF8, 16, 32, kFunction_PooledString_ReleaseStorage);
}

// CE0A00
s32 function_CE0A00() {
    return exe::GuiWidgetD5BBF8Pool_Destroy(game::exe::var::data::data_F8BC10);
}

// CE0A20
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_CE0A20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::guiWidgetPool;
    { leaveTo(c, entry, game::exe::fn::hud::BSP_GuiWidgetPool_Destroy); return; }  // GuiWidgetPool_Destroy
}

// CE0A30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_CE0A30(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::allocateButton;
    { leaveTo(c, entry, game::exe::fn::hud::BSP_GuiButtonPool_Destroy); return; }  // GuiButtonPool_Destroy
}

// CE0A50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_CE0A50(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::data_F8BD4C;
    { leaveTo(c, entry, game::exe::fn::hud::BSP_GuiMoviePool_Destroy); return; }  // GuiMoviePool_Destroy
}

// CE0A70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_CE0A70(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::guiIconPool;
    { leaveTo(c, entry, game::exe::fn::hud::BSP_GuiIconPool_Destroy); return; }  // GuiIconPool_Destroy
}

// CE0B80
s32 function_CE0B80() {
    return exe::ParticleSystem_DestroyLock();
}

// CE0FA0
void function_CE0FA0() {
    exe::PooledStringList_ClearStorage(game::exe::var::data::data_10904E4);
    exe::free_BF65AC(g_10904E8);
    g_10904E8 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStatePairs_CopyForward), "auto_mixed", "BotStatePairs_CopyForward", GAME_REGISTERS(BotStatePairs_CopyForward)},
    {EXE_ROW(fn::other::BSP_TimeFreqPair_Read), "auto_mixed", "TimeFreqPair_Read", GAME_MEMBER(TimeFreqPair_Read)},
    {EXE_ROW(fn::shared::fn_CE04F0), "auto_mixed", "function_CE04F0", GAME_STDCALL(function_CE04F0)},
    {EXE_ROW(fn::shared::fn_CE0510), "auto_mixed", "function_CE0510", GAME_STDCALL(function_CE0510)},
    {EXE_ROW(fn::shared::fn_CE0900), "auto_mixed", "function_CE0900", GAME_STDCALL(function_CE0900)},
    {EXE_ROW(fn::shared::fn_CE0A00), "auto_mixed", "function_CE0A00", GAME_STDCALL(function_CE0A00)},
    {EXE_ROW(fn::shared::fn_CE0A20), "auto_mixed", "function_CE0A20", enter_CE0A20},
    {EXE_ROW(fn::shared::fn_CE0A30), "auto_mixed", "function_CE0A30", enter_CE0A30},
    {EXE_ROW(fn::shared::fn_CE0A50), "auto_mixed", "function_CE0A50", enter_CE0A50},
    {EXE_ROW(fn::shared::fn_CE0A70), "auto_mixed", "function_CE0A70", enter_CE0A70},
    {EXE_ROW(fn::shared::fn_CE0B80), "auto_mixed", "function_CE0B80", GAME_STDCALL(function_CE0B80)},
    {EXE_ROW(fn::shared::fn_CE0FA0), "auto_mixed", "function_CE0FA0", GAME_STDCALL(function_CE0FA0)},
};
extern "C" const x32::Fn k3a_00410D80 = GAME_MEMBER(TimeFreqPair_Read); extern "C" void k3_00410D80(x32::Cpu& c) { k3a_00410D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00410C00 = GAME_REGISTERS(BotStatePairs_CopyForward); extern "C" void k3_00410C00(x32::Cpu& c) { k3a_00410C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
