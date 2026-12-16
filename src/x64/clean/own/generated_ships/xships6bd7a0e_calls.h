// xships6bd7a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6bd7a0e_types.h"

namespace game::xships6bd7a0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_MotherShipSite = 0xCF8A58;   // table of functions
constexpr u32 kTable_MotherShipSite_ = 0xCF89B4;   // table of functions
constexpr u32 kTable_MotherShipSite__ = 0xCF8928;   // table of functions
constexpr u32 kText_Sound = 0xCEA3FC;   // "Sound"
constexpr u32 kText_elevator = 0xCF8AB0;   // "elevator"
constexpr u32 kText_justLiftedUpID = 0xCF8ABC;   // "justLiftedUpID"
constexpr u32 kText_loadDelay = 0xCF8ACC;   // "loadDelay"
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_2>& g_F89AA8 = global<Ref<Object_2>>(0xF89AA8);
namespace exe {
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD4FE0, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline Object_14* GameSettings_GetSingleton(Word self) { return call<Object_14*>(0x424C40, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 FollowObserverMember_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006CE8A0, 0x6CE8A0, self, {a1}); }
inline s32 SaveWriter_WriteObserverRef(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_006CEAD0, 0x6CEAD0, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, 0x6CF0A0, self, edx_, {a1, a2}); }
inline s32 AirOpsSite_Construct(Word self) { return callVia<s32>(k3_006CF100, 0x6CF100, self); }
inline s32 AirOpsSite_ReadState(Word self, Word a1) { return callVia<s32>(k3_006CF1C0, 0x6CF1C0, self, {a1}); }
inline s32 AirOpsSite_WriteState(Word self, Word a1) { return callVia<s32>(k3_006CF2A0, 0x6CF2A0, self, {a1}); }
inline s32 OwnedPtrWithDefault_Assign(Word self, Word a1) { return callVia<s32>(k3_006FBC20, 0x6FBC20, self, {a1}); }
inline s32 ElevatorPlatform_ReadState(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006FBF00, 0x6FBF00, self, {a1, a2, a3}); }
inline s32 ElevatorPlatform_WriteState(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6FBFD0, self, {a1, a2, a3}); }
inline s32 ElevatorPlatform_Construct(Word self) { return callVia<s32>(k3_006FC2A0, 0x6FC2A0, self); }
inline s32 ElevatorPlatform_Setup(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006FC380, 0x6FC380, self, {a1, a2, a3, a4}); }
inline s32 MotherShip_StepElevatorFrame(Word self, Word a1) { return callVia<s32>(k3_007586D0, 0x7586D0, self, {a1}); }
inline s32 PointEffect_FindOrCreateNamedChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00866CD0, 0x866CD0, self, {a1, a2}); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<PointEffect>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
