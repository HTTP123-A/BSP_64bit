// xscript7935e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7935e0_types.h"

namespace game::xscript7935e0 {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_MovieCameraTrack = 0xD04714;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0x5CD640, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, 0x6E2A20, self); }
inline s32 function_78E9C0(Word self) { return call<s32>(0x78E9C0, self); }
inline s32 function_78F540(Word self) { return call<s32>(0x78F540, self); }
inline s32 Camera_DebugDrawOrbitSector(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegisters<s32>(0x7906E0, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_7967E0() { return call<s32>(0x7967E0, 0); }
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, 0x796BD0, self, {a1}); }
inline s32 STL_EntityObserverRange_Destroy(Word a1, Word a2) { return call<s32>(0x79BD30, 0, {a1, a2}); }
inline s32 STL_EntityObserverRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x79BE50, 0, {a1, a2, a3}); }
inline s32 STL_EntityObserverRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x79BF00, 0, {a1, a2, a3}); }
inline s32 STL_EntityObserverRange_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x79BF60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_79DD10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079DD10, 0x79DD10, self, {a1, a2, a3}); }
inline s32 function_79DF50() { return callVia<s32>(k3_0079DF50, 0x79DF50, 0); }
inline s32 function_79E290(Word a1, Word a2, Word a3) { return call<s32>(0x79E290, 0, {a1, a2, a3}); }
inline s32 function_79EA30(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x79EA30, self, {a1, a2, a3}); }
inline s32 function_79EE20(Word self, Word a1) { return callVia<s32>(k3_0079EE20, 0x79EE20, self, {a1}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return call<s32>(0x7A0A30, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, 0x9277E0, self); }
}
}
