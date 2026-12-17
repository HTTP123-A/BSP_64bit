// xnetwork4d9ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4d9ca0e_types.h"

namespace game::xnetwork4d9ca0e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_CEB138;   // table of functions
constexpr u32 kTable_SessionMessage87 = game::exe::var::planes::landedMessage;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(game::exe::var::menus::main);
inline Ref<Object_6>& g_E198B4 = global<Ref<Object_6>>(game::exe::var::menus::network);
inline Ref<Object_7>& g_E198B8 = global<Ref<Object_7>>(game::exe::var::menus::options);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
namespace exe {
inline s32 function_A4C2C0() { return callVia<s32>(k3_00A4C2C0, game::exe::fn::network::fn_A4C2C0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 function_4B5800(Word self) { return callVia<s32>(k3_004B5800, game::exe::fn::other::fn_4B5800, self); }
inline Object_1* function_4B8B00(Word self) { return callVia<Object_1*>(k3_004B8B00, game::exe::fn::network::fn_4B8B00, self); }
inline s32 function_4C1710(Word self) { return callVia<s32>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
inline s32 Game_DrainStateRequests(Word self) { return callVia<s32>(k3_004C88A0, game::exe::fn::other::BSP_Game_DrainStateRequests, self); }
inline s32 LocalisedEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004CC390, game::exe::fn::other::BSP_LocalisedEntry_CopyConstruct, self, {a1}); }
inline s32 function_4CE210(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE210, game::exe::fn::network::fn_4CE210, 0, {a1, a2, a3}); }
inline Object_1* function_4CE860(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_004CE860, game::exe::fn::network::fn_4CE860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4CF790() { return callVia<s32>(k3_004CF790, game::exe::fn::network::fn_4CF790, 0); }
inline s32 function_4D0920(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0920, game::exe::fn::other::fn_4D0920, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, game::exe::fn::network::fn_4D0B80, self, edx_, {a1, a2}); }
inline Object_1* function_4D46E0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004D46E0, game::exe::fn::network::fn_4D46E0, self, {a1, a2, a3}); }
inline Object_1* function_4D7440(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004D7440, game::exe::fn::other::fn_4D7440, self, {a1, a2, a3}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 Game_TeardownSessionState(Word self) { return callVia<s32>(k3_004DA780, game::exe::fn::network::BSP_Game_TeardownSessionState, self); }
inline s32 STL_LocalisedEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return callVia<s32>(k3_004DC2C0, game::exe::fn::other::STL_LocalisedEntryVector_Resize_004dc2c0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_ReceivePlayerUnlockUnit(Word self, Word a1) { return callVia<s32>(k3_0076CB30, game::exe::fn::network::BSP_Session_ReceivePlayerUnlockUnit, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
}
}
