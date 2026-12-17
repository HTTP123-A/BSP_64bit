// xrenderb57680e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb57680e_types.h"

namespace game::xrenderb57680e {
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kTable_ShaderSampler = game::exe::var::rdata::rdata_D621F4;   // table of functions
constexpr u32 kTable_ShaderStateDefinitions = game::exe::var::rdata::rdata_D62260;   // table of functions
constexpr u32 kText_Index = game::exe::var::text::Index;   // "Index"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_SamplerStates = game::exe::var::text::SamplerStates;   // "SamplerStates"
constexpr u32 kText_TextureSource = game::exe::var::text::TextureSource;   // "TextureSource"
constexpr u32 kText_TextureSourceName = game::exe::var::text::TextureSourceName;   // "TextureSourceName"
constexpr u32 kText_TextureStageStates = game::exe::var::text::TextureStageStates;   // "TextureStageStates"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VertexSampler = game::exe::var::text::VertexSampler;   // "VertexSampler"
inline s32& g_CE2218 = global<s32>(game::exe::var::imports::enterCriticalSection);
namespace exe {
inline s32 ShaderStateDefinitionsBase_Destroy(Word self) { return callVia<s32>(k3_00B566B0, game::exe::fn::render::BSP_ShaderStateDefinitionsBase_Destroy, self); }
inline s32 ShaderStatePairs_AppendUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B567B0, game::exe::fn::render::BSP_ShaderStatePairs_AppendUnique, self, {a1, a2}); }
inline s32 ShaderStateDefinition_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B57630, game::exe::fn::render::BSP_ShaderStateDefinition_CopyConstruct, self, {a1}); }
inline ShaderConstantRow* ShaderConstantRow_Copy(Word self, Word a1) { return callVia<ShaderConstantRow*>(k3_00B57680, game::exe::fn::render::BSP_ShaderConstantRow_Copy, self, {a1}); }
inline s32 ShaderStateDefinitionArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B57800, game::exe::fn::render::BSP_ShaderStateDefinitionArray_Reserve, self, {a1}); }
inline s32 ShaderStateDefinitionArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00B57930, game::exe::fn::render::BSP_ShaderStateDefinitionArray_Resize, self, {a1}); }
inline LuaObject* ShaderDescriptor_ReadRenderStates(Word a1, Word a2, Word a3) { return callVia<LuaObject*>(k3_00B579B0, game::exe::fn::render::BSP_ShaderDescriptor_ReadRenderStates, 0, {a1, a2, a3}); }
inline s32 ShaderStateDefinitionArray_Append(Word self, Word a1) { return callVia<s32>(k3_00B58050, game::exe::fn::render::BSP_ShaderStateDefinitionArray_Append, self, {a1}); }
inline ShaderStatePairs* ShaderStateListPool_AllocateGlobalSlot() { return callVia<ShaderStatePairs*>(k3_00B62760, game::exe::fn::render::BSP_ShaderStateListPool_AllocateGlobalSlot, 0); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_5* operator_new(Word a1) { return call<Object_5*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline LuaObject* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
