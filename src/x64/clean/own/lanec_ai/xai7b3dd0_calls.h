// xai7b3dd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai7b3dd0_types.h"

namespace game::xai7b3dd0 {
constexpr u32 kTable_BotCondition = 0xD05870;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline float& g_F871F4 = global<float>(0xF871F4);
inline float& g_F871F8 = global<float>(0xF871F8);
inline float& g_F871FC = global<float>(0xF871FC);
inline float& g_F87200 = global<float>(0xF87200);
inline u32& g_F87204 = global<u32>(0xF87204);
inline float& g_F87208 = global<float>(0xF87208);
inline float& g_F8720C = global<float>(0xF8720C);
inline float& g_F87210 = global<float>(0xF87210);
inline float& g_F87214 = global<float>(0xF87214);
inline u8& g_F87218 = global<u8>(0xF87218);
inline float& g_F8721C = global<float>(0xF8721C);
inline float& g_F87220 = global<float>(0xF87220);
inline float& g_F87224 = global<float>(0xF87224);
inline float& g_F87228 = global<float>(0xF87228);
inline u8& g_F8722C = global<u8>(0xF8722C);
inline float& g_F87230 = global<float>(0xF87230);
inline float& g_F87234 = global<float>(0xF87234);
inline float& g_F87238 = global<float>(0xF87238);
inline float& g_F8723C = global<float>(0xF8723C);
inline u32& g_F87240 = global<u32>(0xF87240);
inline float& g_F87244 = global<float>(0xF87244);
inline float& g_F87248 = global<float>(0xF87248);
inline float& g_F8724C = global<float>(0xF8724C);
inline float& g_F87250 = global<float>(0xF87250);
inline u32& g_F87254 = global<u32>(0xF87254);
inline s32& g_F87294 = global<s32>(0xF87294);
inline u32& g_F876B0 = global<u32>(0xF876B0);
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, 0x99B630, self); }
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, 0x9BC030, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, 0x9BC0A0, self, edx_); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return call<s32>(0x9F9ED0, self, {a1, a2}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, 0x9FBA50, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
inline s32 BotStateRocketGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_007B59D0, 0x7B59D0, self); }
inline s32 BotStateRocketGoAway_ReplanBank(Word self) { return callVia<s32>(k3_007B5AF0, 0x7B5AF0, self); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, 0x7B5BE0, self); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, 0x7B5C70, self, {a1}); }
inline BotCondition* BotCondition_PointOffNose_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<BotCondition*>(k3_007B5D30, 0x7B5D30, self, {a1, a2, a3, a4}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, 0x7B5E20, self, {a1, a2, a3}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x7F0280, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_8* DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<Object_8*>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_8* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<Object_8*>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
