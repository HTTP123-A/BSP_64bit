// xscene8fa2a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8fa2a0_types.h"

namespace game::xscene8fa2a0 {
constexpr u32 kFunction_BCCDA0 = game::exe::fn::shared::fn_BCCDA0;
constexpr u32 kFunction_BCCDC0 = game::exe::fn::shared::fn_BCCDC0;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_xlive_20 = game::exe::var::import::xlive_ordinal_20;   // import
constexpr u32 kImport_xlive_24 = game::exe::var::import::xlive_ordinal_24;   // import
constexpr u32 kImport_xlive_27 = game::exe::var::import::xlive_ordinal_27;   // import
constexpr u32 kImport_xlive_40 = game::exe::var::import::xlive_ordinal_40;   // import
constexpr u32 kImport_xlive_5356 = game::exe::var::import::xlive_ordinal_5356;   // import
constexpr u32 kText__1_2_1 = game::exe::var::rdata::rdata_D643F8;   // "1.2.1"
constexpr u32 kText_buffer_error = game::exe::var::text::buffer_error;   // "buffer error"
constexpr u32 kText_insufficient_memory = game::exe::var::text::insufficient_memory;   // "insufficient memory"
constexpr u32 kText_stream_error = game::exe::var::text::stream_error;   // "stream error"
namespace exe {
inline s32* STL_NativeStringRange_Mismatch(Word a1, Word a2, Word a3, Word a4) { return callVia<s32*>(k3_00B6C480, game::exe::fn::other::STL_NativeStringRange_Mismatch_00b6c480, 0, {a1, a2, a3, a4}); }
inline s32 function_B6C600(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B6C600, game::exe::fn::script::fn_B6C600, self, edx_, {a1, a2, a3, a4}); }
inline bool STL_NativeStringRange_EqualChecked(Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00B6C7B0, game::exe::fn::other::STL_NativeStringRange_EqualChecked_00b6c7b0, 0, {a1, a2, a3, a4}); }
inline s32 function_BC9570(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00BC9570, game::exe::fn::script::fn_BC9570, self, edx_, {a1, a2, a3}); }
inline s32 putShortMSB(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::putShortMSB, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_20* function_BCB220(Word eax_) { return callWith<Object_20*>(game::exe::fn::script::fn_BCB220, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_BCB270(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BCB270, game::exe::fn::script::fn_BCB270, self, edx_); }
inline s32 function_BCB690(Word self) { return callVia<s32>(k3_00BCB690, game::exe::fn::script::fn_BCB690, self); }
inline s32 function_BCC720(Word self) { return callVia<s32>(k3_00BCC720, game::exe::fn::shared::fn_BCC720, self); }
inline s32 function_BCCB20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_00BCCB20, game::exe::fn::script::fn_BCCB20, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_BCCD40(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BCCD40, game::exe::fn::script::fn_BCCD40, self, edx_, {a1, a2}); }
inline s32 adler32(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BCD720, game::exe::fn::scene::adler32, self, edx_, {a1}); }
inline s32 function_BCDDF0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BCDDF0, game::exe::fn::scene::fn_BCDDF0, self, edx_, {a1}); }
inline s32 function_BCF490(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BCF490, game::exe::fn::script::fn_BCF490, self, edx_, {a1, a2}); }
inline s32 tr_align(Word self) { return callVia<s32>(k3_00BCF530, game::exe::fn::script::tr_align, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline u32 function_4B8FA0(Word self) { return callVia<u32>(k3_004B8FA0, game::exe::fn::other::fn_4B8FA0, self); }
inline u32 function_4B9000(Word self) { return callVia<u32>(k3_004B9000, game::exe::fn::other::fn_4B9000, self); }
inline u32 function_4B9060(Word self) { return callVia<u32>(k3_004B9060, game::exe::fn::other::fn_4B9060, self); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE580, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE5C0, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce5c0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE600(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE600, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce600, self, edx_, {a1, a2}); }
inline s32 function_4D0490() { return callVia<s32>(k3_004D0490, game::exe::fn::scene::fn_4D0490, 0); }
inline s32 function_4D0500() { return callVia<s32>(k3_004D0500, game::exe::fn::scene::fn_4D0500, 0); }
inline s32 function_4D0570() { return callVia<s32>(k3_004D0570, game::exe::fn::scene::fn_4D0570, 0); }
inline s32 STL_RefPtrRange_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9300, game::exe::fn::other::STL_RefPtrRange_Fill_008F9300, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Fill_8F9360(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9360, game::exe::fn::other::STL_RefPtrRange_Fill_008F9360, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Fill_8F93C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F93C0, game::exe::fn::other::STL_RefPtrRange_Fill_008F93C0, 0, {a1, a2, a3}); }
inline s32 function_8F99D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F99D0, game::exe::fn::scene::fn_8F99D0, 0, {a1, a2, a3}); }
inline s32 function_8F9A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9A20, game::exe::fn::scene::fn_8F9A20, 0, {a1, a2, a3}); }
inline u32 function_8F9AC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9AC0, game::exe::fn::scene::fn_8F9AC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8F9B30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9B30, game::exe::fn::scene::fn_8F9B30, 0, {a1, a2, a3}); }
inline u32 function_8F9C20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9C20, game::exe::fn::scene::fn_8F9C20, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_8F9C90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9C90, game::exe::fn::scene::fn_8F9C90, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_8F9EA0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008F9EA0, game::exe::fn::other::fn_8F9EA0, self, {a1, a2, a3}); }
inline u32 function_8FA050(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008FA050, game::exe::fn::other::fn_8FA050, self, {a1, a2, a3}); }
inline u32 function_8FA090(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008FA090, game::exe::fn::other::fn_8FA090, self, {a1, a2, a3}); }
inline u32 function_8FA0D0(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008FA0D0, game::exe::fn::other::fn_8FA0D0, self, {a1, a2, a3}); }
inline u32 function_8FA560(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008FA560, game::exe::fn::other::fn_8FA560, self, {a1, a2, a3}); }
inline u32 function_8FA590(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_008FA590, game::exe::fn::other::fn_8FA590, self, {a1, a2, a3}); }
}
}
