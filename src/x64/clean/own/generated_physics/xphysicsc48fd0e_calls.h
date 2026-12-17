// xphysicsc48fd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc48fd0e_types.h"

namespace game::xphysicsc48fd0e {
constexpr u32 kImport_InitializeCriticalSectionAndSpinCount = game::exe::var::imports::initializeCriticalSectionAndSpinCount;   // import
constexpr u32 kTable_GeneralConvexIntersect_Dyn = game::exe::var::rdata::rdata_D7A1A8;   // table of functions
constexpr u32 kText_Root = game::exe::var::text::Root;   // "Root"
inline Ref<Object_27>& g_109E9F8 = global<Ref<Object_27>>(game::exe::var::data::data_109E9F8);
inline s32& g_109EA48 = global<s32>(game::exe::var::physics::convexTest);
inline double& g_109EA50 = global<double>(game::exe::var::motion::directions);
inline double& g_109EA58 = global<double>(game::exe::var::data::data_109EA58);
inline double& g_109EA60 = global<double>(game::exe::var::data::data_109EA60);
inline double& g_109EA68 = global<double>(game::exe::var::data::data_109EA68);
inline double& g_109EA70 = global<double>(game::exe::var::data::data_109EA70);
inline double& g_109EA78 = global<double>(game::exe::var::data::data_109EA78);
inline double& g_109EA80 = global<double>(game::exe::var::data::data_109EA80);
inline double& g_109EA88 = global<double>(game::exe::var::data::data_109EA88);
inline double& g_109EA90 = global<double>(game::exe::var::data::data_109EA90);
inline double& g_109EA98 = global<double>(game::exe::var::data::data_109EA98);
inline double& g_109EAA0 = global<double>(game::exe::var::data::data_109EAA0);
inline double& g_109EAA8 = global<double>(game::exe::var::data::data_109EAA8);
inline double& g_109EAB0 = global<double>(game::exe::var::data::data_109EAB0);
inline double& g_109EAB8 = global<double>(game::exe::var::data::data_109EAB8);
inline double& g_109EAC0 = global<double>(game::exe::var::data::data_109EAC0);
inline double& g_109EAC8 = global<double>(game::exe::var::data::data_109EAC8);
inline double& g_109EAD0 = global<double>(game::exe::var::data::data_109EAD0);
inline double& g_109EAD8 = global<double>(game::exe::var::data::data_109EAD8);
inline double& g_109EAE0 = global<double>(game::exe::var::data::data_109EAE0);
inline double& g_109EAE8 = global<double>(game::exe::var::data::data_109EAE8);
inline double& g_109EAF0 = global<double>(game::exe::var::data::data_109EAF0);
inline double& g_109EAF8 = global<double>(game::exe::var::data::data_109EAF8);
inline double& g_109EB00 = global<double>(game::exe::var::data::data_109EB00);
inline double& g_109EB08 = global<double>(game::exe::var::data::data_109EB08);
inline double& g_109EB10 = global<double>(game::exe::var::data::data_109EB10);
inline double& g_109EB18 = global<double>(game::exe::var::data::data_109EB18);
inline double& g_109EB20 = global<double>(game::exe::var::data::data_109EB20);
inline double& g_109EB28 = global<double>(game::exe::var::data::data_109EB28);
inline double& g_109EB30 = global<double>(game::exe::var::data::data_109EB30);
inline double& g_109EB38 = global<double>(game::exe::var::data::data_109EB38);
inline double& g_109EB40 = global<double>(game::exe::var::data::data_109EB40);
inline double& g_109EB48 = global<double>(game::exe::var::data::data_109EB48);
inline double& g_109EB50 = global<double>(game::exe::var::data::data_109EB50);
inline double& g_109EB58 = global<double>(game::exe::var::data::data_109EB58);
inline double& g_109EB60 = global<double>(game::exe::var::data::data_109EB60);
inline double& g_109EB68 = global<double>(game::exe::var::data::data_109EB68);
inline double& g_109EB70 = global<double>(game::exe::var::data::data_109EB70);
inline double& g_109EB78 = global<double>(game::exe::var::data::data_109EB78);
inline double& g_109EB80 = global<double>(game::exe::var::data::data_109EB80);
inline double& g_109EB88 = global<double>(game::exe::var::data::data_109EB88);
inline double& g_109EB90 = global<double>(game::exe::var::data::data_109EB90);
inline double& g_109EB98 = global<double>(game::exe::var::data::data_109EB98);
inline double& g_109EBA0 = global<double>(game::exe::var::data::data_109EBA0);
inline double& g_109EBA8 = global<double>(game::exe::var::data::data_109EBA8);
inline double& g_109EBB0 = global<double>(game::exe::var::data::data_109EBB0);
inline double& g_109EBB8 = global<double>(game::exe::var::data::data_109EBB8);
inline double& g_109EBC0 = global<double>(game::exe::var::data::data_109EBC0);
inline double& g_109EBC8 = global<double>(game::exe::var::data::data_109EBC8);
inline double& g_109EBD0 = global<double>(game::exe::var::data::data_109EBD0);
inline double& g_109EBD8 = global<double>(game::exe::var::data::data_109EBD8);
inline double& g_109EBE0 = global<double>(game::exe::var::data::data_109EBE0);
inline double& g_109EBE8 = global<double>(game::exe::var::data::data_109EBE8);
inline double& g_109EBF0 = global<double>(game::exe::var::data::data_109EBF0);
inline double& g_109EBF8 = global<double>(game::exe::var::data::data_109EBF8);
inline double& g_109EC00 = global<double>(game::exe::var::data::data_109EC00);
inline double& g_109EC08 = global<double>(game::exe::var::data::data_109EC08);
inline double& g_109EC10 = global<double>(game::exe::var::data::data_109EC10);
inline double& g_109EC18 = global<double>(game::exe::var::data::data_109EC18);
inline double& g_109EC20 = global<double>(game::exe::var::data::data_109EC20);
inline double& g_109EC28 = global<double>(game::exe::var::data::data_109EC28);
inline double& g_109EC30 = global<double>(game::exe::var::data::data_109EC30);
inline double& g_109EC38 = global<double>(game::exe::var::data::data_109EC38);
inline double& g_109EC40 = global<double>(game::exe::var::data::data_109EC40);
inline double& g_109EC48 = global<double>(game::exe::var::data::data_109EC48);
inline double& g_109EC50 = global<double>(game::exe::var::data::data_109EC50);
inline double& g_109EC58 = global<double>(game::exe::var::data::data_109EC58);
inline double& g_109EC60 = global<double>(game::exe::var::data::data_109EC60);
inline double& g_109EC68 = global<double>(game::exe::var::data::data_109EC68);
inline double& g_109EC70 = global<double>(game::exe::var::data::data_109EC70);
inline double& g_109EC78 = global<double>(game::exe::var::data::data_109EC78);
inline double& g_109EC80 = global<double>(game::exe::var::data::data_109EC80);
inline double& g_109EC88 = global<double>(game::exe::var::data::data_109EC88);
inline double& g_109EC90 = global<double>(game::exe::var::data::data_109EC90);
inline double& g_109EC98 = global<double>(game::exe::var::data::data_109EC98);
inline double& g_109ECA0 = global<double>(game::exe::var::data::data_109ECA0);
inline double& g_109ECA8 = global<double>(game::exe::var::data::data_109ECA8);
inline double& g_109ECB0 = global<double>(game::exe::var::data::data_109ECB0);
inline double& g_109ECB8 = global<double>(game::exe::var::data::data_109ECB8);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Dyn_LCPSolver_SizeConstraintRowBlock(Word esi_, Word edi_) { return callWith<s32>(game::exe::fn::other::Dyn_LCPSolver_SizeConstraintRowBlock, {{&Cpu::esi, esi_}, {&Cpu::edi, edi_}}, {}); }
inline s32 DYN_BoxBox_ClipQuadToRectangle(Word self, Word edx_, Word edi_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::DYN_BoxBox_ClipQuadToRectangle_00C34BA0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::edi, edi_}}, {a1, a2, a3}); }
inline s32 DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C36C30, game::exe::fn::other::DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints, self, {a1, a2}); }
inline s32 DYN_SAPBroadPhaseManager2_InsertAxisEndpoints(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::other::DYN_SAPBroadPhaseManager2_InsertAxisEndpoints_00, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline Object_17* DYN_SAPProxy_FindPair(Word eax_, Word a1) { return callWith<Object_17*>(game::exe::fn::other::DYN_SAPProxy_FindPair_00C37300, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 DYN_SAPBroadPhaseManager2_CreatePair(Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0, {{&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 DYN_SAPProxy_RemovePairReferenceAt(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::DYN_SAPProxy_RemovePairReferenceAt_00C40D80, {{&Cpu::esi, esi_}}, {a1}); }
inline s32 Dyn_LCPSolver_ApplyWarmStart(Word eax_) { return callWith<s32>(game::exe::fn::other::Dyn_LCPSolver_ApplyWarmStart, {{&Cpu::eax, eax_}}, {}); }
inline s32 Dyn_ProfileNode_Construct(Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00C44000, game::exe::fn::other::Dyn_ProfileNode_Construct, 0, edx_, {a1, a2}); }
inline s32 DYN_SAPBroadPhaseManager2_ErasePair(Word eax_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::DYN_SAPBroadPhaseManager2_ErasePair_00C4BCD0, {{&Cpu::eax, eax_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 DYN_SAPBroadPhaseManager2_ApplyPairDecision(Word self, Word edx_, Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::DYN_SAPBroadPhaseManager2_ApplyPairDecision_00C4, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 DYN_SAPBroadPhaseManager2_MoveAxisEndpoints(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00C4BE10, game::exe::fn::other::DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4, 0, {a1, a2, a3}); }
inline s32 Dyn_LCPSolver_BuildConstraintRows(Word esi_, Word a1) { return callWith<s32>(game::exe::fn::other::Dyn_LCPSolver_BuildConstraintRows, {{&Cpu::esi, esi_}}, {a1}); }
inline float Math_AbsFloat(Word a1) { return callFloatVia(k3_00401170, game::exe::fn::other::BSP_Math_AbsFloat, 0, {a1}); }
}
}
