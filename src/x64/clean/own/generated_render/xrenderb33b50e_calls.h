// xrenderb33b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb33b50e_types.h"

namespace game::xrenderb33b50e {
constexpr u32 kFunction_RendererControlWorker_Thread = 0xB33C20;
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
constexpr u32 kImport_CreateThread = 0xCE2238;   // import
constexpr u32 kImport_ExitThread = 0xCE22C8;   // import
constexpr u32 kImport_ResumeThread = 0xCE22CC;   // import
constexpr u32 kImport_SetThreadPriority = 0xCE22A0;   // import
constexpr u32 kImport_WaitForSingleObject = 0xCE22B0;   // import
constexpr u32 kTable_RendererControlWorker = 0xD5F1F0;   // table of functions
constexpr u32 kTable_RendererPrimaryBase = 0xD5F1EC;   // table of functions
inline s32& g_CE2144 = global<s32>(0xCE2144);
inline s32& g_CE2230 = global<s32>(0xCE2230);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline float& g_108D6E4 = global<float>(0x108D6E4);
inline u8& g_108D6F1 = global<u8>(0x108D6F1);
inline Ref<Object_21>& g_1090AB0 = global<Ref<Object_21>>(0x1090AB0);
namespace exe {
inline bool D3D9Renderer_IsDeviceLifecycleBusy(Word self) { return callVia<bool>(k3_00B20220, 0xB20220, self); }
inline s32 LogicalTextureBase_DestroyNamed(Word self) { return call<s32>(0xB33F50, self); }
inline Object_2* Event_Create(Word self) { return callVia<Object_2*>(k3_00BD1970, 0xBD1970, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
}
}
