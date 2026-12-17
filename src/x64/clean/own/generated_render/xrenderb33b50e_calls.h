// xrenderb33b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb33b50e_types.h"

namespace game::xrenderb33b50e {
constexpr u32 kFunction_RendererControlWorker_Thread = game::exe::fn::render::BSP_RendererControlWorker_Thread;
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kImport_CreateThread = game::exe::var::import::kernel32_CreateThread;   // import
constexpr u32 kImport_ExitThread = game::exe::var::import::kernel32_ExitThread;   // import
constexpr u32 kImport_ResumeThread = game::exe::var::shared::resumeThread;   // import
constexpr u32 kImport_SetThreadPriority = game::exe::var::import::kernel32_SetThreadPriority;   // import
constexpr u32 kImport_WaitForSingleObject = game::exe::var::import::kernel32_WaitForSingleObject;   // import
constexpr u32 kTable_RendererControlWorker = game::exe::var::rdata::rdata_D5F1F0;   // table of functions
constexpr u32 kTable_RendererPrimaryBase = game::exe::var::rdata::rdata_D5F1EC;   // table of functions
inline s32& g_CE2144 = global<s32>(game::exe::var::import::kernel32_SwitchToThread);
inline s32& g_CE2230 = global<s32>(game::exe::var::import::kernel32_Sleep);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline float& g_108D6E4 = global<float>(game::exe::var::data::data_108D6E4);
inline u8& g_108D6F1 = global<u8>(game::exe::var::data::data_108D6F1);
inline Ref<Object_21>& g_1090AB0 = global<Ref<Object_21>>(game::exe::var::timer);
namespace exe {
inline bool D3D9Renderer_IsDeviceLifecycleBusy(Word self) { return callVia<bool>(k3_00B20220, game::exe::fn::render::BSP_D3D9Renderer_IsDeviceLifecycleBusy, self); }
inline s32 LogicalTextureBase_DestroyNamed(Word self) { return callVia<s32>(k3_00B33F50, game::exe::fn::render::BSP_LogicalTextureBase_DestroyNamed, self); }
inline Object_2* Event_Create(Word self) { return callVia<Object_2*>(k3_00BD1970, game::exe::fn::other::BSP_Event_Create, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
