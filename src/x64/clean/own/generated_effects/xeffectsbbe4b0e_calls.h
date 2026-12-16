// xeffectsbbe4b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbbe4b0e_types.h"

namespace game::xeffectsbbe4b0e {
constexpr u32 kTable_CloudInstance = 0xD64528;   // table of functions
constexpr u32 kText_CloudInstance = 0xD64598;   // "CloudInstance"
inline float& g_1090904 = global<float>(0x1090904);
inline float& g_1090908 = global<float>(0x1090908);
inline s32& g_1090970 = global<s32>(0x1090970);
inline s32& g_1090974 = global<s32>(0x1090974);
inline s32& g_1090978 = global<s32>(0x1090978);
inline s32& g_109097C = global<s32>(0x109097C);
inline s32& g_1090980 = global<s32>(0x1090980);
inline s32& g_1090984 = global<s32>(0x1090984);
inline s32& g_1090988 = global<s32>(0x1090988);
inline s32& g_109098C = global<s32>(0x109098C);
inline s32& g_1090990 = global<s32>(0x1090990);
inline s32& g_1090994 = global<s32>(0x1090994);
inline s32& g_1090998 = global<s32>(0x1090998);
inline s32& g_109099C = global<s32>(0x109099C);
inline s32& g_10909A0 = global<s32>(0x10909A0);
inline s32& g_10909A4 = global<s32>(0x10909A4);
inline s32& g_10909A8 = global<s32>(0x10909A8);
inline s32& g_10909AC = global<s32>(0x10909AC);
namespace exe {
inline s32 NativeModelPool_ReturnCanonicalSlot(Word self) { return call<s32>(0xB748C0, self); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline float Atmosphere_GetTimeOfDay(Word self) { return callFloatVia(k3_00BBDD30, 0xBBDD30, self); }
inline float Atmosphere_GetSkyBlend(Word self) { return callFloat(0xBBDD40, self); }
inline s32 CloudInstance_EnsureLighting(Word self) { return callVia<s32>(k3_00BBE640, 0xBBE640, self); }
inline s32 Rgba_Lerp(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBF280, 0xBBF280, self, edx_, {a1, a2}); }
inline s32 SkyGradient_Sample(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBF440, 0xBBF440, self, edx_, {a1, a2}); }
inline CloudRenderModel* CloudRenderModelPool_AllocateThunk() { return callVia<CloudRenderModel*>(k3_00BC54E0, 0xBC54E0, 0); }
inline s32 CloudRenderModel_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BC54F0, 0xBC54F0, self, {a1, a2}); }
inline s32 Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return call<s32>(0x4FB850, self, {a1}); }
}
}
