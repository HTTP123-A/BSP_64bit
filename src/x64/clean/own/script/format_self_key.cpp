// by hand: fix_ai, 15.12.2026; the judge: proven
#include "format_self_key_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::script_format_self_key {
namespace {
// 884240
void FormatSelfKey(u32 to, u32 format) {
    u32& values = argumentObject<u32>(3);                                 // the caller has put any number of values behind the format
    exe::vsnprintf(to, 8, format, &values);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLua_FormatSelfKey), "script_format_self_key", "FormatSelfKey", GAME_CDECL(FormatSelfKey)},
};
extern "C" const x32::Fn k3a_00884240 = GAME_CDECL(FormatSelfKey); extern "C" void k3_00884240(x32::Cpu& c) { k3a_00884240(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
