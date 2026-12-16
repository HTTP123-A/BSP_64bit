// xphysicsc34ba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc34ba0e_types.h"

namespace game::xphysicsc34ba0e {
constexpr u32 kFunction_DYN_TaskManager_WorkerEntry = 0xC37680;
constexpr u32 kImport_CreateEventA = 0xCE22B8;   // import
constexpr u32 kImport_CreateSemaphoreA = 0xCE214C;   // import
constexpr u32 kImport_InitializeCriticalSectionAndSpinCount = 0xCE2154;   // import
constexpr u32 kImport_ResetEvent = 0xCE2158;   // import
constexpr u32 kImport_SetEvent = 0xCE22B4;   // import
constexpr u32 kImport_SetThreadPriority = 0xCE22A0;   // import
constexpr u32 kImport_WaitForMultipleObjects = 0xCE21FC;   // import
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_3* malloc(Word a1) { return call<Object_3*>(0xBF9F1A, 0, {a1}); }
inline s32 function_C03BC4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xC03BC4, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 DYN_ClipPolygon_UpperPlane_C33710(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xC33710, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_LowerPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xC33CA0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipPolygon_UpperPlane(Word self, Word ebx_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xC34240, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline s32 DYN_ClipQuad_LowerPlane(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xC347D0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 DYN_ProfileNode_DeleteTree(Word self) { return callVia<s32>(k3_00C35400, 0xC35400, self); }
inline s32 DYN_TaskManager_WorkerLoop() { return call<s32>(0xC375F0, 0); }
inline s32 DYN_TaskManager_SetWorkerCount(Word esi_, Word a1) { return callWith<s32>(0xC37690, {{&Cpu::esi, esi_}}, {a1}); }
}
}
