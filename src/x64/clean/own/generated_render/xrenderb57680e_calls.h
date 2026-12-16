// xrenderb57680e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb57680e_types.h"

namespace game::xrenderb57680e {
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
constexpr u32 kTable_ShaderSampler = 0xD621F4;   // table of functions
constexpr u32 kTable_ShaderStateDefinitions = 0xD62260;   // table of functions
constexpr u32 kText_Index = 0xCE55B4;   // "Index"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_SamplerStates = 0xD6221C;   // "SamplerStates"
constexpr u32 kText_TextureSource = 0xD62250;   // "TextureSource"
constexpr u32 kText_TextureSourceName = 0xD6223C;   // "TextureSourceName"
constexpr u32 kText_TextureStageStates = 0xD62208;   // "TextureStageStates"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VertexSampler = 0xD6222C;   // "VertexSampler"
inline s32& g_CE2218 = global<s32>(0xCE2218);
namespace exe {
inline s32 ShaderStateDefinitionsBase_Destroy(Word self) { return call<s32>(0xB566B0, self); }
inline s32 ShaderStatePairs_AppendUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B567B0, 0xB567B0, self, {a1, a2}); }
inline s32 ShaderStateDefinition_CopyConstruct(Word self, Word a1) { return call<s32>(0xB57630, self, {a1}); }
inline ShaderConstantRow* ShaderConstantRow_Copy(Word self, Word a1) { return callVia<ShaderConstantRow*>(k3_00B57680, 0xB57680, self, {a1}); }
inline s32 ShaderStateDefinitionArray_Reserve(Word self, Word a1) { return call<s32>(0xB57800, self, {a1}); }
inline s32 ShaderStateDefinitionArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00B57930, 0xB57930, self, {a1}); }
inline LuaObject* ShaderDescriptor_ReadRenderStates(Word a1, Word a2, Word a3) { return callVia<LuaObject*>(k3_00B579B0, 0xB579B0, 0, {a1, a2, a3}); }
inline s32 ShaderStateDefinitionArray_Append(Word self, Word a1) { return callVia<s32>(k3_00B58050, 0xB58050, self, {a1}); }
inline ShaderStatePairs* ShaderStateListPool_AllocateGlobalSlot() { return call<ShaderStatePairs*>(0xB62760, 0); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB68100, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline LuaObject* NativeString_Resize(Word self, Word a1, Word a2) { return call<LuaObject*>(0x41DD40, self, {a1, a2}); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
