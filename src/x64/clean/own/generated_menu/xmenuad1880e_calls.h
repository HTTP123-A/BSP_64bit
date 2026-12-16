// xmenuad1880e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuad1880e_types.h"

namespace game::xmenuad1880e {
constexpr u32 kText_FPS = 0xD5D1F8;   // "FPS"
constexpr u32 kText_Forward = 0xD5D1E0;   // "Forward"
constexpr u32 kText_Loop = 0xD5B1A4;   // "Loop"
constexpr u32 kText_PlaybyDefault = 0xD5D1E8;   // "PlaybyDefault"
inline Ref<Object_25>& g_1090AB0 = global<Ref<Object_25>>(0x1090AB0);
namespace exe {
inline s32 STL_GuiIconStateVector_Size(Word self) { return call<s32>(0xAA1D00, self); }
inline Object_14* GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<Object_14*>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 GuiWidget_VisitChildPaths(Word self, Word a1) { return callVia<s32>(k3_00AAA0F0, 0xAAA0F0, self, {a1}); }
inline s32 GuiIcon_Update(Word self, Word a1) { return call<s32>(0xAB1150, self, {a1}); }
inline s32 GuiIcon_CreateGeometryAndResetPosition_Provisional(Word self) { return call<s32>(0xAB2540, self); }
inline s32 GuiIcon_DescribeProperties(Word self, Word a1) { return call<s32>(0xAB2B70, self, {a1}); }
inline s32 GuiIcon_ReadProperties(Word self, Word a1) { return callVia<s32>(k3_00AB3310, 0xAB3310, self, {a1}); }
inline Object_15* GuiFrameBox_TextureNativeSize(Word self, Word edx_) { return callRegisters<Object_15*>(0xACEB70, self, edx_); }
inline s32 function_ACEBE0(Word self) { return call<s32>(0xACEBE0, self); }
inline GuiRecord2C* STL_allocator_allocate(Word self) { return call<GuiRecord2C*>(0xACEF10, self); }
inline s32 GuiTextureRef_Release(Word self) { return call<s32>(0xAD0860, self); }
inline s32 GuiRecord2C_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AD0C60, 0xAD0C60, self, {a1}); }
inline s32 GuiRecord2C_Assign(Word self, Word a1) { return callVia<s32>(k3_00AD0D00, 0xAD0D00, self, {a1}); }
inline s32 STL_xlen_throw() { return call<s32>(0xAD1810, 0); }
inline s32 function_AD1880(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AD1880, 0xAD1880, 0, {a1, a2, a3}); }
inline GuiRecord2C* function_AD19F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<GuiRecord2C*>(0xAD19F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AD1F00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAD1F00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AD20B0(Word a1, Word a2, Word a3) { return call<s32>(0xAD20B0, 0, {a1, a2, a3}); }
inline GuiRecord2C* function_AD2110(Word self, Word a1, Word a2, Word a3) { return callVia<GuiRecord2C*>(k3_00AD2110, 0xAD2110, self, {a1, a2, a3}); }
inline s32 function_AD2150(Word a1, Word a2) { return callVia<s32>(k3_00AD2150, 0xAD2150, 0, {a1, a2}); }
inline GuiRecord2C* function_AD2200(Word self, Word a1, Word a2, Word a3) { return call<GuiRecord2C*>(0xAD2200, self, {a1, a2, a3}); }
inline s32 function_AD2330(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AD2330, 0xAD2330, self, {a1, a2, a3, a4}); }
inline s32 function_AD29D0(Word self, Word a1) { return call<s32>(0xAD29D0, self, {a1}); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return call<String*>(0xB33E40, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
}
}
