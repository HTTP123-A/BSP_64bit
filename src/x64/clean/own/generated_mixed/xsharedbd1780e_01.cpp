// xsharedbd1780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbd1780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbd1780e {
namespace {
// BD1780
s32 GameAllocator_Allocate(GameAllocator* self, s32 size) {
    return exe::GameAllocator_AllocateBlock(exe::GameAllocator_GetSingleton(self), size);
}

// BD17A0
void GameAllocator_Release(GameAllocator* gameAllocator, s32 arg2) {
    exe::GameAllocator_ReturnBlock(exe::GameAllocator_GetSingleton(gameAllocator), gameAllocator, arg2);
}

// BD17C0
s32 Event_Wait(Event* self) {
    return call<s32>(imported(kImport_WaitForSingleObject), 0, {self->actualCache, -1});
}

// BD1840
Event* function_BD1840(Event* self, u32 arg1) {
    self->actualBindings = kTable_Event;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD1910
s32 Event_Signal(Event* self) {
    return call<s32>(imported(kImport_SetEvent), 0, {self->actualCache});
}

// BD1920
u8 Event_IsSignaled(Event* self) {
    s32 result = call<s32>(imported(kImport_WaitForSingleObject), 0, {self->actualCache, 0});
    if (u32(result) > 258u) {
        if (result != -1) return u8(result);
        call(imported(kImport_GetLastError), 0);
    }
    else if (result != 258) {
        if (result == 0) return 1;
        if (result != 128) return u8(result);
    }
    result = 0;
    return u8(result);
}

// BD1960
s32 Event_Reset(Event* self) {
    return call<s32>(imported(kImport_ResetEvent), 0, {self->actualCache});
}

// BD19B0
Event* Event_DeletingDestruct(Event* self, u32 arg1) {
    self->actualBindings = kTable_Event_;
    call(imported(kImport_CloseHandle), 0, {self->actualCache});
    self->actualBindings = kTable_Event;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD2E00
void RandomState_ConstructDefault(RandomState* self) {
    self->index = 0;
    self->guardAllowed = 1;
    self->guardEnabled = 0;
    exe::RandomState_Seed(self, 4357);
}

// BD2E20
void RandomThreads_Initialize() {
    g_1090AC0.address = addressOf(exe::CriticalSection_Create());
    g_1090AC4 = 0;
    g_1090AC8 = 0;
    g_1090ACC = 0;
    g_1090AD0 = 0;
    g_1090AD4 = 0;
    g_1090AD8 = 0;
    g_1090ADC = 0;
    g_1090AE0 = 0;
    g_1090AE4 = 0;
    g_1090AE8 = 0;
}

// BD2FC0
s32 RandomThreads_NextU32(RandomThreads* self) {
    return exe::RandomState_NextU32(exe::RandomThreads_GetState(self));
}

// BD3050
void RandomThreads_UnregisterCurrent() {
    auto* object_4 = g_1090AC0.get();
    if (object_4) {
        call(imported(kImport_EnterCriticalSection), 0, {object_4});
        ++object_4->field_18;
    }
    const s32 result = call<s32>(imported(kImport_GetCurrentThreadId), 0);
    s32 value = 0;
    bool leave = false;
    do {
        if (result == table_1090AC4[value]) {
            leave = true;
            break;
        }
        ++value;
    } while (value < 10);
    if (!leave) {
        if (!object_4) return;
    }
    else {
        s32 global_1090AEC = g_1090AEC;
        table_1090AC4[value] = 0;
        if (value == global_1090AEC - 1 && global_1090AEC >= 1) {
            Object_6* object = pointer<Object_6>(global_1090AEC * 4 + game::exe::var::data::data_1090AC0);
            while (object->field_0 == 0) {
                --global_1090AEC;
                --object;
                if (global_1090AEC < 1) break;
            }
            g_1090AEC = global_1090AEC;
            if (!object_4) return;
        }
        else if (!object_4) return;
    }
    --object_4->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object_4});
}

// ---- functions whose arguments come in registers
void enter_BD1780(Cpu& c) { enterPrivate(c, 0, [&] { return GameAllocator_Allocate(incoming<GameAllocator*>(c.ecx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_GameAllocator_Allocate), "auto_mixed", "GameAllocator_Allocate", enter_BD1780},
    {EXE_ROW(fn::other::BSP_GameAllocator_Release), "auto_mixed", "GameAllocator_Release", GAME_CDECL(GameAllocator_Release)},
    {EXE_ROW(fn::mixed::Event_Wait), "auto_mixed", "Event_Wait", GAME_MEMBER(Event_Wait)},
    {EXE_ROW(fn::mixed::function_BD1840), "auto_mixed", "function_BD1840", GAME_MEMBER(function_BD1840)},
    {EXE_ROW(fn::mixed::Event_Signal), "auto_mixed", "Event_Signal", GAME_MEMBER(Event_Signal)},
    {EXE_ROW(fn::mixed::Event_IsSignaled), "auto_mixed", "Event_IsSignaled", GAME_MEMBER(Event_IsSignaled)},
    {EXE_ROW(fn::mixed::Event_Reset), "auto_mixed", "Event_Reset", GAME_MEMBER(Event_Reset)},
    {EXE_ROW(fn::mixed::Event_DeletingDestruct), "auto_mixed", "Event_DeletingDestruct", GAME_MEMBER(Event_DeletingDestruct)},
    {EXE_ROW(fn::other::BSP_RandomState_ConstructDefault), "auto_mixed", "RandomState_ConstructDefault", GAME_MEMBER(RandomState_ConstructDefault)},
    {EXE_ROW(fn::app::BSP_RandomThreads_Initialize), "auto_mixed", "RandomThreads_Initialize", GAME_STDCALL(RandomThreads_Initialize)},
    {EXE_ROW(fn::random::bits), "auto_mixed", "RandomThreads_NextU32", GAME_MEMBER(RandomThreads_NextU32)},
    {EXE_ROW(fn::shared::threadEnds), "auto_mixed", "RandomThreads_UnregisterCurrent", GAME_STDCALL(RandomThreads_UnregisterCurrent)},
};
extern "C" const x32::Fn k3a_00BD17A0 = GAME_CDECL(GameAllocator_Release); extern "C" void k3_00BD17A0(x32::Cpu& c) { k3a_00BD17A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD2FC0 = GAME_MEMBER(RandomThreads_NextU32); extern "C" void k3_00BD2FC0(x32::Cpu& c) { k3a_00BD2FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD3050 = GAME_STDCALL(RandomThreads_UnregisterCurrent); extern "C" void k3_00BD3050(x32::Cpu& c) { k3a_00BD3050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD1780 = &::game::xsharedbd1780e::enter_BD1780; extern "C" void k3_00BD1780(x32::Cpu& c) { k3a_00BD1780(c); }   // K3 direct target (batch 6: adapter of this module)
