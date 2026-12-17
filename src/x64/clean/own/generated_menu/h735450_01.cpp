// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h735450_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h735450 {
namespace {
// 735450
// int (char* to, const char* format, ...), room in edx: what stands for the dots is only known to the format, so it is read from the caller's stack
void LocalizedMessage_Format(Cpu& c) {
    const u32 arguments = c.esp + 4, room = c.edx;
    c.eax = exe::vsnprintf_l(x32::m32(arguments), room, x32::m32(arguments + 4), 0, arguments + 8);
    c.esp += 4;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_LocalizedMessage_Format), "auto_menu", "LocalizedMessage_Format", LocalizedMessage_Format},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00735450 = &::game::h735450::LocalizedMessage_Format; extern "C" void k3_00735450(x32::Cpu& c) { k3a_00735450(c); }   // K3 direct target (batch 6: adapter of this module)
