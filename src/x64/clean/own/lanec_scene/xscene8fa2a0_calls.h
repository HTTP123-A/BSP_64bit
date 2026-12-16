// xscene8fa2a0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8fa2a0_types.h"

namespace game::xscene8fa2a0 {
constexpr u32 kFunction_BCCDA0 = 0xBCCDA0;
constexpr u32 kFunction_BCCDC0 = 0xBCCDC0;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_xlive_20 = 0xCE269C;   // import
constexpr u32 kImport_xlive_24 = 0xCE26A4;   // import
constexpr u32 kImport_xlive_27 = 0xCE25F4;   // import
constexpr u32 kImport_xlive_40 = 0xCE2598;   // import
constexpr u32 kImport_xlive_5356 = 0xCE2618;   // import
constexpr u32 kText__1_2_1 = 0xD643F8;   // "1.2.1"
constexpr u32 kText_buffer_error = 0xD65600;   // "buffer error"
constexpr u32 kText_insufficient_memory = 0xD65610;   // "insufficient memory"
constexpr u32 kText_stream_error = 0xD65630;   // "stream error"
namespace exe {
inline s32* STL_NativeStringRange_Mismatch(Word a1, Word a2, Word a3, Word a4) { return call<s32*>(0xB6C480, 0, {a1, a2, a3, a4}); }
inline s32 function_B6C600(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB6C600, self, edx_, {a1, a2, a3, a4}); }
inline bool STL_NativeStringRange_EqualChecked(Word a1, Word a2, Word a3, Word a4) { return call<bool>(0xB6C7B0, 0, {a1, a2, a3, a4}); }
inline s32 function_BC9570(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xBC9570, self, edx_, {a1, a2, a3}); }
inline s32 putShortMSB(Word self, Word eax_) { return callWith<s32>(0xBCB1F0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_20* function_BCB220(Word eax_) { return callWith<Object_20*>(0xBCB220, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_BCB270(Word self, Word edx_) { return callRegisters<s32>(0xBCB270, self, edx_); }
inline s32 function_BCB690(Word self) { return call<s32>(0xBCB690, self); }
inline s32 function_BCC720(Word self) { return call<s32>(0xBCC720, self); }
inline s32 function_BCCB20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegisters<s32>(0xBCCB20, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_BCCD40(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBCCD40, self, edx_, {a1, a2}); }
inline s32 adler32(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBCD720, self, edx_, {a1}); }
inline s32 function_BCDDF0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBCDDF0, self, edx_, {a1}); }
inline s32 function_BCF490(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBCF490, self, edx_, {a1, a2}); }
inline s32 tr_align(Word self) { return call<s32>(0xBCF530, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline u32 function_4B8FA0(Word self) { return call<u32>(0x4B8FA0, self); }
inline u32 function_4B9000(Word self) { return call<u32>(0x4B9000, self); }
inline u32 function_4B9060(Word self) { return call<u32>(0x4B9060, self); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE5C0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE600(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE600, self, edx_, {a1, a2}); }
inline s32 function_4D0490() { return callVia<s32>(k3_004D0490, 0x4D0490, 0); }
inline s32 function_4D0500() { return callVia<s32>(k3_004D0500, 0x4D0500, 0); }
inline s32 function_4D0570() { return callVia<s32>(k3_004D0570, 0x4D0570, 0); }
inline s32 STL_RefPtrRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x8F9300, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Fill_8F9360(Word a1, Word a2, Word a3) { return call<s32>(0x8F9360, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Fill_8F93C0(Word a1, Word a2, Word a3) { return call<s32>(0x8F93C0, 0, {a1, a2, a3}); }
inline s32 function_8F99D0(Word a1, Word a2, Word a3) { return call<s32>(0x8F99D0, 0, {a1, a2, a3}); }
inline s32 function_8F9A20(Word a1, Word a2, Word a3) { return call<s32>(0x8F9A20, 0, {a1, a2, a3}); }
inline u32 function_8F9AC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9AC0, 0x8F9AC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_8F9B30(Word a1, Word a2, Word a3) { return call<s32>(0x8F9B30, 0, {a1, a2, a3}); }
inline u32 function_8F9C20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9C20, 0x8F9C20, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_8F9C90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_008F9C90, 0x8F9C90, self, edx_, {a1, a2, a3, a4}); }
inline u32 function_8F9EA0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8F9EA0, self, {a1, a2, a3}); }
inline u32 function_8FA050(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8FA050, self, {a1, a2, a3}); }
inline u32 function_8FA090(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8FA090, self, {a1, a2, a3}); }
inline u32 function_8FA0D0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8FA0D0, self, {a1, a2, a3}); }
inline u32 function_8FA560(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8FA560, self, {a1, a2, a3}); }
inline u32 function_8FA590(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x8FA590, self, {a1, a2, a3}); }
}
}
