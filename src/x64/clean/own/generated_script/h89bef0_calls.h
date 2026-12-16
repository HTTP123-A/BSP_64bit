#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h89bef0_types.h"

namespace game::h89bef0 {
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
constexpr u32 kText_luaMW_ReplaceDeviceWithEntity_failed = 0xD12448;   // "luaMW_ReplaceDeviceWithEntity failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F87D68 = global<s32>(0xF87D68);
inline u8& g_F87D6C = global<u8>(0xF87D6C);
namespace exe {
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline Entity* LuaObject_ToUserdata(Word self) { return call<Entity*>(0xB662D0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Entity_SetWorldPoseMatrix(Word self, Word a1) { return call<s32>(0x741E90, self, {a1}); }
inline Object_5* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_5*>(k3_00888AA0, 0x888AA0, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
