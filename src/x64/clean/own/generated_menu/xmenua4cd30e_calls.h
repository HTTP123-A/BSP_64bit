// xmenua4cd30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua4cd30e_types.h"

namespace game::xmenua4cd30e {
constexpr u32 kImport_BinkClose_4 = game::exe::var::import::binkw32_BinkClose_4;   // import
constexpr u32 kImport_BinkCopyToBuffer_28 = game::exe::var::import::binkw32_BinkCopyToBuffer_28;   // import
constexpr u32 kImport_BinkDoFrame_4 = game::exe::var::import::binkw32_BinkDoFrame_4;   // import
constexpr u32 kImport_BinkNextFrame_4 = game::exe::var::import::binkw32_BinkNextFrame_4;   // import
constexpr u32 kTable_MovieDecoder = game::exe::var::rdata::movieDecoderVtable;   // table of functions
constexpr u32 kTable_MovieTextureBase = game::exe::var::rdata::rdata_D24ED8;   // table of functions
constexpr u32 kText_Closing_movie_s = game::exe::var::text::Closing_movie_s;   // "Closing movie %s"
inline u8& g_E12F34 = global<u8>(game::exe::var::data::textCursorOff);
inline u8& g_F8BC01 = global<u8>(game::exe::var::data::data_F8BC01);
inline Ref<Object_17>& g_F8D394 = global<Ref<Object_17>>(game::exe::var::mission::renderer);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(game::exe::var::application);
namespace exe {
inline MovieDecoder* MovieDecoder_ConstructState(Word self) { return callVia<MovieDecoder*>(k3_00A4CEE0, game::exe::fn::other::BSP_MovieDecoder_ConstructState, self); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline u8 KeyCharMap_Translate(Word self, Word a1) { return callVia<u8>(k3_00A96450, game::exe::fn::other::BSP_KeyCharMap_Translate, self, {a1}); }
inline s32 Platform_EnableAndClearTextInput(Word self, Word a1) { return callVia<s32>(k3_00A965A0, game::exe::fn::camera::BSP_Platform_EnableAndClearTextInput, self, {a1}); }
inline bool TextContext_AcceptsInputChar(Word self, Word a1) { return callVia<bool>(k3_00AB6D30, game::exe::fn::camera::BSP_TextContext_AcceptsInputChar, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
}
}
