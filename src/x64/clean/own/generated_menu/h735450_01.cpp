// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h735450_calls.h"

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
