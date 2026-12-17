// xscript8566b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8566b0e_types.h"

namespace game::xscript8566b0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_AnimEndFrame = game::exe::var::text::AnimEndFrame;   // "AnimEndFrame"
constexpr u32 kText_AnimLoop = game::exe::var::text::AnimLoop;   // "AnimLoop"
constexpr u32 kText_AnimOnOff = game::exe::var::text::AnimOnOff;   // "AnimOnOff"
constexpr u32 kText_AnimPlaySpeed = game::exe::var::text::AnimPlaySpeed;   // "AnimPlaySpeed"
constexpr u32 kText_AnimStartFrame = game::exe::var::text::AnimStartFrame;   // "AnimStartFrame"
constexpr u32 kText_Autostart = game::exe::var::text::Autostart;   // "Autostart"
constexpr u32 kText_BulletFadeBegin = game::exe::var::text::BulletFadeBegin;   // "BulletFadeBegin"
constexpr u32 kText_BulletHeadTexture = game::exe::var::text::BulletHeadTexture;   // "BulletHeadTexture"
constexpr u32 kText_BulletLifeTime = game::exe::var::text::BulletLifeTime;   // "BulletLifeTime"
constexpr u32 kText_BulletTailTexture = game::exe::var::text::BulletTailTexture;   // "BulletTailTexture"
constexpr u32 kText_Delay = game::exe::var::text::Delay;   // "Delay"
constexpr u32 kText_DiveSpeed = game::exe::var::text::DiveSpeed;   // "DiveSpeed"
constexpr u32 kText_FloatingDepth = game::exe::var::text::FloatingDepth;   // "FloatingDepth"
constexpr u32 kText_HeadColor = game::exe::var::text::HeadColor;   // "HeadColor"
constexpr u32 kText_HeadRadius = game::exe::var::text::HeadRadius;   // "HeadRadius"
constexpr u32 kText_HeadingTurn = game::exe::var::text::HeadingTurn;   // "HeadingTurn"
constexpr u32 kText_HomingHorzTurnSpeed = game::exe::var::text::HomingHorzTurnSpeed;   // "HomingHorzTurnSpeed"
constexpr u32 kText_HomingVertTurnSpeed = game::exe::var::text::HomingVertTurnSpeed;   // "HomingVertTurnSpeed"
constexpr u32 kText_MaxFall = game::exe::var::text::MaxFall;   // "MaxFall"
constexpr u32 kText_MaxSegmentNum = game::exe::var::text::MaxSegmentNum;   // "MaxSegmentNum"
constexpr u32 kText_MaxWaterHitVel = game::exe::var::text::MaxWaterHitVel;   // "MaxWaterHitVel"
constexpr u32 kText_MinSegmentLength = game::exe::var::text::MinSegmentLength;   // "MinSegmentLength"
constexpr u32 kText_NoFilterDist = game::exe::var::text::NoFilterDist;   // "NoFilterDist"
constexpr u32 kText_OuterColor = game::exe::var::text::OuterColor;   // "OuterColor"
constexpr u32 kText_Persistent = game::exe::var::text::Persistent;   // "Persistent"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_SegmentLifeTime = game::exe::var::text::SegmentLifeTime;   // "SegmentLifeTime"
constexpr u32 kText_ShowBullet = game::exe::var::text::ShowBullet;   // "ShowBullet"
constexpr u32 kText_Strength = game::exe::var::text::Strength;   // "Strength"
constexpr u32 kText_TailColor = game::exe::var::text::TailColor;   // "TailColor"
constexpr u32 kText_TailLength = game::exe::var::text::TailLength;   // "TailLength"
constexpr u32 kText_TextureName = game::exe::var::text::TextureName;   // "TextureName"
constexpr u32 kText_TriggerRadius = game::exe::var::text::TriggerRadius;   // "TriggerRadius"
constexpr u32 kText_UVTileLength = game::exe::var::text::UVTileLength;   // "UVTileLength"
constexpr u32 kText_V0RandomFactor = game::exe::var::text::V0RandomFactor;   // "V0RandomFactor"
constexpr u32 kText_WaterSplashEfx = game::exe::var::text::WaterSplashEfx;   // "WaterSplashEfx"
constexpr u32 kText_WaterTravelSpeed = game::exe::var::text::WaterTravelSpeed;   // "WaterTravelSpeed"
constexpr u32 kText_Width = game::exe::var::text::Width;   // "Width"
constexpr u32 kText_WidthSpeed = game::exe::var::text::WidthSpeed;   // "WidthSpeed"
constexpr u32 kText_WidthSpeedEnd = game::exe::var::text::WidthSpeedEnd;   // "WidthSpeedEnd"
constexpr u32 kText_cloud_snake_dds = game::exe::var::text::cloud_snake_dds;   // "cloud_snake.dds"
constexpr u32 kText_pf43uf43ccuf44uf41_mvfm = game::exe::var::text::pf43uf43ccuf44uf41_mvfm;   // "pf43uf43ccuf44uf41.mvfm"
constexpr u32 kText_tr_bullet_dds = game::exe::var::text::tr_bullet_dds;   // "tr_bullet.dds"
constexpr u32 kText_tr_glow_add_dds = game::exe::var::text::tr_glow_add_dds;   // "tr_glow_add.dds"
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_15>& g_F8D394 = global<Ref<Object_15>>(game::exe::var::mission::renderer);
namespace exe {
inline LuaObject* TextureAtlas_FindItem(Word self, Word a1) { return callVia<LuaObject*>(k3_00AEFB20, game::exe::fn::effects::findPicture, self, {a1}); }
inline s32 ParticleTexture_CountFrames(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_ParticleTexture_CountFrames, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ParticleTexture_ConstructFrameName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00AF3B50, game::exe::fn::render::BSP_ParticleTexture_ConstructFrameName, self, edx_, {a1}); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline ParticleTexture* LuaObject_GetString(Word self) { return callVia<ParticleTexture*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline LuaObject* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<LuaObject*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaObject_ReadPackedBgra(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67F10, game::exe::fn::script::BSP_LuaObject_ReadPackedBgra, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Ref<LuaObject>* operator_new(Word a1) { return call<Ref<LuaObject>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline LuaObject* NativeString_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, self, {a1}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline Ref<Object_4>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_4>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
}
}
