// localized_message_format.cpp - a message text of the game filled in from its format (printf style) into a buffer of known room.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu_localized_message_format {
namespace {
using namespace ::game;

// the formatting itself: the game's vsnprintf with locale 0; arguments = the guest address of the first value behind the format
s32 formatInto(char* to, u32 room, const char* format, u32 arguments) {
    return call<s32>(::game::exe::fn::other::fn_BFAB3D, 0, {to, room, format, 0, arguments});
}

// 735450
// int format(char* to, const char* format, ...) with the room in edx, the caller pops (cdecl). The only register-level part:
// the room comes in edx, and the values for the dots stay on the caller's stack, so their guest address is handed on.
void enter(Cpu& c) {
    const u32 stackArguments = c.esp + 4;
    char* const to = x32::gp<char>(x32::m32(stackArguments));
    const char* const format = x32::gp<const char>(x32::m32(stackArguments + 4));
    c.eax = static_cast<u32>(formatInto(to, c.edx, format, stackArguments + 8));
    c.esp += 4;
}

x32::Rep rows[] = {
    {0x735450, "menu_localized_message_format", "format", enter},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00735450 = enter; extern "C" void k3_00735450(x32::Cpu& c) { k3a_00735450(c); }   // K3 direct target
}  // namespace
}  // namespace menu_localized_message_format
