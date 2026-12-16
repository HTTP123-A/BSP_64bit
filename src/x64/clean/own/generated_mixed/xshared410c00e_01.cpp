// xshared410c00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared410c00e_calls.h"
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
    exe::destroyArray(0xF8AB08u, 12, 7, kFunction_A31920);
}

// CE0510
void function_CE0510() {
    const s32 global_F8AB5C = g_F8AB5C;
    if (global_F8AB5C != 0) exe::free(global_F8AB5C);
}

// CE0900
void function_CE0900() {
    exe::destroyArray(0xF8ACF8u, 16, 32, kFunction_PooledString_ReleaseStorage);
}

// CE0A00
s32 function_CE0A00() {
    return exe::GuiWidgetD5BBF8Pool_Destroy(0xF8BC10u);
}

// CE0A20
s32 function_CE0A20() {
    return exe::GuiWidgetPool_Destroy(0xF8BC94u);
}

// CE0A30
s32 function_CE0A30() {
    return exe::GuiButtonPool_Destroy(0xF8BD00u);
}

// CE0A50
s32 function_CE0A50() {
    return exe::GuiMoviePool_Destroy(0xF8BD4Cu);
}

// CE0A70
s32 function_CE0A70() {
    return exe::GuiIconPool_Destroy(0xF8BDA0u);
}

// CE0B80
s32 function_CE0B80() {
    return exe::ParticleSystem_DestroyLock();
}

// CE0FA0
void function_CE0FA0() {
    exe::PooledStringList_ClearStorage(0x10904E4u);
    exe::free_BF65AC(g_10904E8);
    g_10904E8 = 0;
}

x32::Rep rows[] = {
    {0x410C00, "auto_mixed", "BotStatePairs_CopyForward", GAME_REGISTERS(BotStatePairs_CopyForward)},
    {0x410D80, "auto_mixed", "TimeFreqPair_Read", GAME_MEMBER(TimeFreqPair_Read)},
    {0xCE04F0, "auto_mixed", "function_CE04F0", GAME_STDCALL(function_CE04F0)},
    {0xCE0510, "auto_mixed", "function_CE0510", GAME_STDCALL(function_CE0510)},
    {0xCE0900, "auto_mixed", "function_CE0900", GAME_STDCALL(function_CE0900)},
    {0xCE0A00, "auto_mixed", "function_CE0A00", GAME_STDCALL(function_CE0A00)},
    {0xCE0A20, "auto_mixed", "function_CE0A20", GAME_STDCALL(function_CE0A20)},
    {0xCE0A30, "auto_mixed", "function_CE0A30", GAME_STDCALL(function_CE0A30)},
    {0xCE0A50, "auto_mixed", "function_CE0A50", GAME_STDCALL(function_CE0A50)},
    {0xCE0A70, "auto_mixed", "function_CE0A70", GAME_STDCALL(function_CE0A70)},
    {0xCE0B80, "auto_mixed", "function_CE0B80", GAME_STDCALL(function_CE0B80)},
    {0xCE0FA0, "auto_mixed", "function_CE0FA0", GAME_STDCALL(function_CE0FA0)},
};
extern "C" const x32::Fn k3a_00410D80 = GAME_MEMBER(TimeFreqPair_Read); extern "C" void k3_00410D80(x32::Cpu& c) { k3a_00410D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00410C00 = GAME_REGISTERS(BotStatePairs_CopyForward); extern "C" void k3_00410C00(x32::Cpu& c) { k3a_00410C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
