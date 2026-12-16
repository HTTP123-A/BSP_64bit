// xscript8566b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8566b0e_types.h"

namespace game::xscript8566b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_AnimEndFrame = 0xD0CAAC;   // "AnimEndFrame"
constexpr u32 kText_AnimLoop = 0xD0CACC;   // "AnimLoop"
constexpr u32 kText_AnimOnOff = 0xD0CAD8;   // "AnimOnOff"
constexpr u32 kText_AnimPlaySpeed = 0xD0CA9C;   // "AnimPlaySpeed"
constexpr u32 kText_AnimStartFrame = 0xD0CABC;   // "AnimStartFrame"
constexpr u32 kText_Autostart = 0xD0D40C;   // "Autostart"
constexpr u32 kText_BulletFadeBegin = 0xD0CA00;   // "BulletFadeBegin"
constexpr u32 kText_BulletHeadTexture = 0xD0CA48;   // "BulletHeadTexture"
constexpr u32 kText_BulletLifeTime = 0xD0CA10;   // "BulletLifeTime"
constexpr u32 kText_BulletTailTexture = 0xD0CA6C;   // "BulletTailTexture"
constexpr u32 kText_Delay = 0xD0D404;   // "Delay"
constexpr u32 kText_DiveSpeed = 0xCFBCA8;   // "DiveSpeed"
constexpr u32 kText_FloatingDepth = 0xD0D2E8;   // "FloatingDepth"
constexpr u32 kText_HeadColor = 0xD0C9E8;   // "HeadColor"
constexpr u32 kText_HeadRadius = 0xD0CA20;   // "HeadRadius"
constexpr u32 kText_HeadingTurn = 0xD0C5B8;   // "HeadingTurn"
constexpr u32 kText_HomingHorzTurnSpeed = 0xD0C5A4;   // "HomingHorzTurnSpeed"
constexpr u32 kText_HomingVertTurnSpeed = 0xD0C590;   // "HomingVertTurnSpeed"
constexpr u32 kText_MaxFall = 0xCFBCC4;   // "MaxFall"
constexpr u32 kText_MaxSegmentNum = 0xD0CB14;   // "MaxSegmentNum"
constexpr u32 kText_MaxWaterHitVel = 0xCFBCCC;   // "MaxWaterHitVel"
constexpr u32 kText_MinSegmentLength = 0xD0CB00;   // "MinSegmentLength"
constexpr u32 kText_NoFilterDist = 0xD0D3F4;   // "NoFilterDist"
constexpr u32 kText_OuterColor = 0xD0CAE4;   // "OuterColor"
constexpr u32 kText_Persistent = 0xD0D42C;   // "Persistent"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_SegmentLifeTime = 0xD0CAF0;   // "SegmentLifeTime"
constexpr u32 kText_ShowBullet = 0xD0CA80;   // "ShowBullet"
constexpr u32 kText_Strength = 0xD0D420;   // "Strength"
constexpr u32 kText_TailColor = 0xD0C9F4;   // "TailColor"
constexpr u32 kText_TailLength = 0xD0CA2C;   // "TailLength"
constexpr u32 kText_TextureName = 0xCE8F24;   // "TextureName"
constexpr u32 kText_TriggerRadius = 0xD0D2D8;   // "TriggerRadius"
constexpr u32 kText_UVTileLength = 0xD0C9D8;   // "UVTileLength"
constexpr u32 kText_V0RandomFactor = 0xCFBCB4;   // "V0RandomFactor"
constexpr u32 kText_WaterSplashEfx = 0xCE6BF0;   // "WaterSplashEfx"
constexpr u32 kText_WaterTravelSpeed = 0xD0C5C4;   // "WaterTravelSpeed"
constexpr u32 kText_Width = 0xD0CB40;   // "Width"
constexpr u32 kText_WidthSpeed = 0xD0CB34;   // "WidthSpeed"
constexpr u32 kText_WidthSpeedEnd = 0xD0CB24;   // "WidthSpeedEnd"
constexpr u32 kText_cloud_snake_dds = 0xD0CA8C;   // "cloud_snake.dds"
constexpr u32 kText_pf43uf43ccuf44uf41_mvfm = 0xD0C9C0;   // "pf43uf43ccuf44uf41.mvfm"
constexpr u32 kText_tr_bullet_dds = 0xD0CA5C;   // "tr_bullet.dds"
constexpr u32 kText_tr_glow_add_dds = 0xD0CA38;   // "tr_glow_add.dds"
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_15>& g_F8D394 = global<Ref<Object_15>>(0xF8D394);
namespace exe {
inline LuaObject* TextureAtlas_FindItem(Word self, Word a1) { return call<LuaObject*>(0xAEFB20, self, {a1}); }
inline s32 ParticleTexture_CountFrames(Word self, Word ebx_) { return callWith<s32>(0xAF3A20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ParticleTexture_ConstructFrameName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AF3B50, 0xAF3B50, self, edx_, {a1}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline ParticleTexture* LuaObject_GetString(Word self) { return call<ParticleTexture*>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline LuaObject* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<LuaObject*>(k3_00B66380, 0xB66380, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaObject_ReadPackedBgra(Word self, Word a1) { return call<LuaObject*>(0xB67F10, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Ref<LuaObject>* operator_new(Word a1) { return call<Ref<LuaObject>*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline Ref<Object_4>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_4>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
}
}
