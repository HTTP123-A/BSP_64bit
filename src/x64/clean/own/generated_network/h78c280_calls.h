#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h78c280_types.h"

namespace game::h78c280 {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kTable_NetworkPacketStatistics = game::exe::var::rdata::rdata_D04388;   // table of functions
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NetworkPacketStatistics_DestructSingletonBase(Word self) { return callVia<s32>(k3_00787C00, game::exe::fn::network::BSP_NetworkPacketStatistics_DestructSingletonBas, self); }
inline s32 function_78BA70(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0078BA70, game::exe::fn::network::fn_78BA70, self, edx_, {a1, a2}); }
inline s32 function_78BDB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0078BDB0, game::exe::fn::other::fn_78BDB0, self, {a1, a2, a3, a4, a5}); }
}
}
