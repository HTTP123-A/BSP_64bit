// xscene71d2a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71d2a0e_types.h"

namespace game::xscene71d2a0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_DirectorPathObject = 0xCFDB24;   // table of functions
constexpr u32 kTable_DirectorPathObject_ = 0xCFDB10;   // table of functions
constexpr u32 kTable_RefHolderDB04 = 0xCFDB04;   // table of functions
constexpr u32 kTable_SessionMessage95 = 0xCFDA14;   // table of functions
constexpr u32 kText_followMode = 0xCFDACC;   // "followMode"
constexpr u32 kText_startMode = 0xCFDAC0;   // "startMode"
inline u16& g_E19B98 = global<u16>(0xE19B98);
inline u16& g_E19B9A = global<u16>(0xE19B9A);
inline s32& g_E19B9C = global<s32>(0xE19B9C);
inline float& g_E19BA0 = global<float>(0xE19BA0);
inline float& g_E19BA4 = global<float>(0xE19BA4);
inline float& g_E19BA8 = global<float>(0xE19BA8);
inline float& g_E19BAC = global<float>(0xE19BAC);
inline u8& g_E19BB0 = global<u8>(0xE19BB0);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_CheckedVector12_Size(Word self) { return call<s32>(0x415290, self); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return call<s32>(0x419330, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_MoveForwardDispatch(Word a1, Word a2, Word a3) { return call<s32>(0x41C4D0, 0, {a1, a2, a3}); }
inline bool STL_Vector12_Buy(Word self, Word a1) { return call<bool>(0x420540, self, {a1}); }
inline s32 function_585E70(Word self) { return callVia<s32>(k3_00585E70, 0x585E70, self); }
inline s32 function_71F0B0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x71F0B0, self, {a1, a2, a3}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
}
}
