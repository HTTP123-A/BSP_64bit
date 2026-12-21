#include "own/shared/owners.h"
#include "display_name_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout733b10e {
namespace {
// 737D60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_737D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_XLiveApplication_ApplyProfileName;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 12);
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 20, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 35);  // XenonSystemManager_GetSelectedUsername
    word18 = eax;
    ecx = entry - 20;
    enter(c, entry - 24, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 45);  // NativeString_Assign
    ecx = owners::game<u32>();
    eax = entry - 20;
    word18 = eax;
    ecx += 1616u;
    word4 = 0;
    enter(c, entry - 24, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 74);  // PlayerProfile_SetDisplayName
    ecx = entry - 20;
    word18 = ecx;
    ecx = owners::game<u32>();
    ecx += 1616u;
    enter(c, entry - 24, game::exe::fn::files::BSP_PlayerProfile_SetName, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 95);  // PlayerProfile_SetName
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at737DE5;
    ecx = word14;
    word18 = 1;
    ecx += 1;
    word1C = ecx;
    word20 = eax;
    enter(c, entry - 32, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 126);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 32, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_XLiveApplication_ApplyProfileName + 133);  // SizedStoragePool_ReturnBlock
at737DE5:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveApplication_ApplyProfileName), "auto_network", "XLiveApplication_ApplyProfileName", enter_737D60},
};
const bool installed = install(rows);
}  // namespace
}
