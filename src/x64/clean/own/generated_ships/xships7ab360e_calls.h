// xships7ab360e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships7ab360e_types.h"

namespace game::xships7ab360e {
constexpr u32 kTable_MParatrooper = 0xD05060;   // table of functions
constexpr u32 kTable_MParatrooper_ = 0xD05044;   // table of functions
constexpr u32 kTable_MParatrooper__ = 0xD0503C;   // table of functions
constexpr u32 kTable_MParatrooper___ = 0xD05038;   // table of functions
constexpr u32 kTable_MParatrooper____ = 0xD05030;   // table of functions
constexpr u32 kTable_MParatrooper_____ = 0xD04FF0;   // table of functions
constexpr u32 kTable_MParatrooper______ = 0xD04FD4;   // table of functions
constexpr u32 kTable_ReconTableScope = 0xD08E5C;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD037E0;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCF9324;   // table of functions
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline s32 lua_checkstack(Word self, Word edx_) { return callRegisters<s32>(0xA672F0, self, edx_); }
inline s32 function_A673E0(Word self, Word edx_, Word eax_) { return callWith<s32>(0xA673E0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_A675A0(Word self, Word edx_) { return callRegisters<s32>(0xA675A0, self, edx_); }
inline s32 function_A67CD0(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67CD0, self, edx_, {a1}); }
inline s32 function_A67D10(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67D10, self, edx_, {a1}); }
inline s32 function_A67F00(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA67F00, self, edx_, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline Object_13* SoldierGlobals_GetSingleton(Word self) { return call<Object_13*>(0x485520, self); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, 0x6E0D20, self, {a1, a2, a3}); }
inline s32 Projectile_ExtrapolatePosition(Word self, Word a1) { return callVia<s32>(k3_006E2220, 0x6E2220, self, {a1}); }
inline s32 BombProjectile_Construct(Word self, Word a1) { return call<s32>(0x6E2670, self, {a1}); }
inline s32 CommandBuilding_FindNearestLandingSite(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6F2C30, self, edx_, {a1, a2}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 MParatrooper_SetLandingPos(Word self, Word a1) { return callVia<s32>(k3_007AB230, 0x7AB230, self, {a1}); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803510, 0x803510, self, edx_); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 FixedStepCallback_Register(Word self, Word a1) { return callVia<s32>(k3_00875A80, 0x875A80, self, {a1}); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
inline bool World_GroundNormalAt(Word self, Word a1, Word a2) { return call<bool>(0x9038F0, self, {a1, a2}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
