// xeffects53f250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects53f250e_types.h"

namespace game::xeffects53f250e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_Planewindsmoke = game::exe::var::text::Planewindsmoke;   // "Planewindsmoke"
constexpr u32 kText_Turbo_Effect = game::exe::var::text::Turbo_Effect;   // "Turbo_Effect"
constexpr u32 kText_b = game::exe::var::rdata::rdata_CF43AC;   // " b`"
constexpr u32 kText_b_ = game::exe::var::rdata::rdata_CF4394;   // "@b`"
constexpr u32 kText_warning_heartbeat_only = game::exe::var::text::warning_heartbeat_only;   // "warning heartbeat only"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_E19810 = global<float>(game::exe::var::data::data_E19810);
inline float& g_E19814 = global<float>(game::exe::var::data::data_E19814);
inline float& g_E19818 = global<float>(game::exe::var::data::data_E19818);
inline float& g_E1981C = global<float>(game::exe::var::data::data_E1981C);
inline float& g_E19820 = global<float>(game::exe::var::data::data_E19820);
inline u8& g_E19830 = global<u8>(game::exe::var::data::data_E19830);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 RenderService_SetLensEffect(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D020, game::exe::fn::render::BSP_RenderService_SetLensEffect, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 RenderService_SetTransition(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D6A0, game::exe::fn::render::BSP_RenderService_SetTransition, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_10* Effect_GetName(Word self) { return callVia<Object_10*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_8*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline Object_33* GameSettings_GetSingleton(Word self) { return callVia<Object_33*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline Object_22* GameTuning_GetSingleton(Word self) { return callVia<Object_22*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 LensFlare_PowResponse(Word self, Word a1) { return callVia<s32>(k3_00452B00, game::exe::fn::other::BSP_LensFlare_PowResponse, self, {a1}); }
inline s32 LensFlare_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00452B80, game::exe::fn::sky::sunFlares, self, {a1}); }
inline s32 LensFlare_UpdateFromCamera(Word self, Word a1, Word a2) { return callVia<s32>(k3_00452BD0, game::exe::fn::camera::BSP_LensFlare_UpdateFromCamera, self, {a1, a2}); }
inline u8 function_48F230(Word self) { return callVia<u8>(k3_0048F230, game::exe::fn::other::fn_48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, game::exe::fn::planes::BSP_Game_SetCameraNearPlane, self, {a1}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, game::exe::fn::session::setUnitView, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 HudBinoculars_TurnMover(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0051F050, game::exe::fn::hud::BSP_HudBinoculars_TurnMover, self, edx_, {a1, a2}); }
inline s32 function_53DA70() { return callVia<s32>(k3_0053DA70, game::exe::fn::other::fn_53DA70, 0); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return callVia<s32>(k3_0053DF40, game::exe::fn::camera::BSP_FreeCameraEffectRecord_Destroy, self); }
inline s32 TMPL_List_Clear(Word self) { return callVia<s32>(k3_0053E850, game::exe::fn::other::TMPL_List_Clear_0053e850, self); }
inline s32 function_53F250(Word self) { return callVia<s32>(k3_0053F250, game::exe::fn::effects::fn_53F250, self); }
inline s32 PlaneHudScreen_ReleasePlaneView(Word self) { return callVia<s32>(k3_00604DF0, game::exe::fn::planes::BSP_PlaneHudScreen_ReleasePlaneView, self); }
inline float ResponseCurve_Evaluate(Word self, Word a1) { return callFloatVia(k3_006057E0, game::exe::fn::script::BSP_ResponseCurve_Evaluate, self, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_18>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_18>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline Ref<Object_19>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_19>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
}
}
