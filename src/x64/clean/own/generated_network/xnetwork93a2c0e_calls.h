#pragma once
#include "../generated_shared_layouts/xlayout93a2c0e_calls.h"

namespace game::xlayout93a2c0e::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 WarningManager_ReportHitFeedback(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_WarningManager_ReportHitFeedback, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 WarningManager_ReportFirstString(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00976CB0, game::exe::fn::warningManager::reportFirstString, self, {a1, a2, a3}); }
}
