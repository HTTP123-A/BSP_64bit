// xphysicsc34ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc34ba0e_types.h"

namespace game::xphysicsc34ba0e {
constexpr u32 kFunction_DYN_TaskManager_WorkerEntry = game::exe::fn::ai::DYN_TaskManager_WorkerEntry_00C37680;
constexpr u32 kImport_CreateEventA = game::exe::var::import::kernel32_CreateEventA;   // import
constexpr u32 kImport_CreateSemaphoreA = game::exe::var::import::kernel32_CreateSemaphoreA;   // import
constexpr u32 kImport_InitializeCriticalSectionAndSpinCount = game::exe::var::imports::initializeCriticalSectionAndSpinCount;   // import
constexpr u32 kImport_ResetEvent = game::exe::var::import::kernel32_ResetEvent;   // import
constexpr u32 kImport_SetEvent = game::exe::var::import::kernel32_SetEvent;   // import
constexpr u32 kImport_SetThreadPriority = game::exe::var::import::kernel32_SetThreadPriority;   // import
constexpr u32 kImport_WaitForMultipleObjects = game::exe::var::import::kernel32_WaitForMultipleObjects;   // import
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_3* malloc(Word a1) { return call<Object_3*>(game::exe::fn::shared::malloc, 0, {a1}); }
inline s32 function_C03BC4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_C03BC4, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 DYN_ClipPolygon_UpperPlane_C33710(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_UpperPlane_00C33710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_LowerPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_LowerPlane_00C33CA0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_UpperPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::DYN_ClipPolygon_UpperPlane_00C34240, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipQuad_LowerPlane(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::DYN_ClipQuad_LowerPlane_00C347D0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 DYN_ProfileNode_DeleteTree(Word self) { return callVia<s32>(k3_00C35400, game::exe::fn::other::DYN_ProfileNode_DeleteTree_00C35400, self); }
inline s32 DYN_TaskManager_WorkerLoop() { return callVia<s32>(k3_00C375F0, game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0, 0); }
inline s32 DYN_TaskManager_SetWorkerCount(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::ai::DYN_TaskManager_SetWorkerCount_00C37690, {{&Cpu::esi, esi_}}, {a1}); }
}
}
