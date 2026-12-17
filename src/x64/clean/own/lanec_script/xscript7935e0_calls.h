// xscript7935e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7935e0_types.h"

namespace game::xscript7935e0 {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kTable_MovieCameraTrack = game::exe::var::rdata::rdata_D04714;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 VehicleCameraArray_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_VehicleCameraArray_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, game::exe::fn::weapons::BSP_BombProjectile_Destruct, self); }
inline s32 function_78E9C0(Word self) { return callVia<s32>(k3_0078E9C0, game::exe::fn::other::fn_78E9C0, self); }
inline s32 function_78F540(Word self) { return callVia<s32>(k3_0078F540, game::exe::fn::script::fn_78F540, self); }
inline s32 Camera_DebugDrawOrbitSector(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_007906E0, game::exe::fn::render::BSP_Camera_DebugDrawOrbitSector, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_7967E0() { return callVia<s32>(k3_007967E0, game::exe::fn::other::fn_7967E0, 0); }
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, game::exe::fn::other::BSP_EntityObserver_CopyConstructBase, self, {a1}); }
inline s32 STL_EntityObserverRange_Destroy(Word a1, Word a2) { return callVia<s32>(k3_0079BD30, game::exe::fn::other::STL_EntityObserverRange_Destroy_0079bd30, 0, {a1, a2}); }
inline s32 STL_EntityObserverRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079BE50, game::exe::fn::other::STL_EntityObserverRange_Fill_0079be50, 0, {a1, a2, a3}); }
inline s32 STL_EntityObserverRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079BF00, game::exe::fn::other::STL_EntityObserverRange_CopyBackward_0079bf00, 0, {a1, a2, a3}); }
inline s32 STL_EntityObserverRange_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0079BF60, game::exe::fn::app::STL_EntityObserverRange_UninitCopy_0079bf60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_79DD10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079DD10, game::exe::fn::script::fn_79DD10, self, {a1, a2, a3}); }
inline s32 function_79DF50() { return callVia<s32>(k3_0079DF50, game::exe::fn::script::fn_79DF50, 0); }
inline s32 function_79E290(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079E290, game::exe::fn::other::fn_79E290, 0, {a1, a2, a3}); }
inline s32 function_79EA30(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0079EA30, game::exe::fn::other::fn_79EA30, self, {a1, a2, a3}); }
inline s32 function_79EE20(Word self, Word a1) { return callVia<s32>(k3_0079EE20, game::exe::fn::menu::copyLineCall, self, {a1}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return callVia<s32>(k3_007A0A30, game::exe::fn::other::BSP_ModifierCurve_PushBack, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
}
}
