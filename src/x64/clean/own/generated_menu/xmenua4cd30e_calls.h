// xmenua4cd30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua4cd30e_types.h"

namespace game::xmenua4cd30e {
constexpr u32 kImport_BinkClose_4 = 0xCE23CC;   // import
constexpr u32 kImport_BinkCopyToBuffer_28 = 0xCE23A8;   // import
constexpr u32 kImport_BinkDoFrame_4 = 0xCE23A4;   // import
constexpr u32 kImport_BinkNextFrame_4 = 0xCE23AC;   // import
constexpr u32 kTable_MovieDecoder = 0xD24E78;   // table of functions
constexpr u32 kTable_MovieTextureBase = 0xD24ED8;   // table of functions
constexpr u32 kText_Closing_movie_s = 0xD24E50;   // "Closing movie %s"
inline u8& g_E12F34 = global<u8>(0xE12F34);
inline u8& g_F8BC01 = global<u8>(0xF8BC01);
inline Ref<Object_17>& g_F8D394 = global<Ref<Object_17>>(0xF8D394);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(0x109CF04);
namespace exe {
inline MovieDecoder* MovieDecoder_ConstructState(Word self) { return callVia<MovieDecoder*>(k3_00A4CEE0, 0xA4CEE0, self); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline u8 KeyCharMap_Translate(Word self, Word a1) { return callVia<u8>(k3_00A96450, 0xA96450, self, {a1}); }
inline s32 Platform_EnableAndClearTextInput(Word self, Word a1) { return callVia<s32>(k3_00A965A0, 0xA965A0, self, {a1}); }
inline bool TextContext_AcceptsInputChar(Word self, Word a1) { return call<bool>(0xAB6D30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, 0x531030, self, {a1}); }
}
}
