// xai9a2fb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a2fb0_types.h"

namespace game::xai9a2fb0 {
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F8A380 = global<float>(0xF8A380);
inline float& g_F8A384 = global<float>(0xF8A384);
inline float& g_F8A388 = global<float>(0xF8A388);
inline float& g_F8A38C = global<float>(0xF8A38C);
inline u32& g_F8A390 = global<u32>(0xF8A390);
inline float& g_F8A394 = global<float>(0xF8A394);
inline float& g_F8A398 = global<float>(0xF8A398);
inline float& g_F8A39C = global<float>(0xF8A39C);
inline float& g_F8A3A0 = global<float>(0xF8A3A0);
inline u8& g_F8A3A4 = global<u8>(0xF8A3A4);
inline float& g_F8A3A8 = global<float>(0xF8A3A8);
inline float& g_F8A3AC = global<float>(0xF8A3AC);
inline float& g_F8A3B0 = global<float>(0xF8A3B0);
inline float& g_F8A3B4 = global<float>(0xF8A3B4);
inline u8& g_F8A3B8 = global<u8>(0xF8A3B8);
inline float& g_F8A3BC = global<float>(0xF8A3BC);
inline float& g_F8A3C0 = global<float>(0xF8A3C0);
inline float& g_F8A3C4 = global<float>(0xF8A3C4);
inline float& g_F8A3C8 = global<float>(0xF8A3C8);
inline u32& g_F8A3CC = global<u32>(0xF8A3CC);
inline float& g_F8A3D0 = global<float>(0xF8A3D0);
inline float& g_F8A3D4 = global<float>(0xF8A3D4);
inline float& g_F8A3D8 = global<float>(0xF8A3D8);
inline float& g_F8A3DC = global<float>(0xF8A3DC);
inline u32& g_F8A3E0 = global<u32>(0xF8A3E0);
inline float& g_F8A3F8 = global<float>(0xF8A3F8);
inline float& g_F8A3FC = global<float>(0xF8A3FC);
inline float& g_F8A400 = global<float>(0xF8A400);
inline float& g_F8A404 = global<float>(0xF8A404);
inline u8& g_F8A408 = global<u8>(0xF8A408);
inline float& g_F8A40C = global<float>(0xF8A40C);
inline float& g_F8A410 = global<float>(0xF8A410);
inline float& g_F8A414 = global<float>(0xF8A414);
inline float& g_F8A418 = global<float>(0xF8A418);
inline u8& g_F8A41C = global<u8>(0xF8A41C);
namespace exe {
inline s32 function_99B6E0() { return call<s32>(0x99B6E0, 0); }
inline s32 BotTaskCloseToShip_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A2E50, 0x9A2E50, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_16* DebugFeatureOwner_GetSingleton(Word self) { return call<Object_16*>(0x51F460, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, 0x7BBBA0, self); }
inline Object_11* DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<Object_11*>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_11* DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<Object_11*>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
