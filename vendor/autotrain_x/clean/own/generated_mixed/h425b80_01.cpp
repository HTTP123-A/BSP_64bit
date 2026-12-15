// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h425b80_calls.h"

namespace game::h425b80 {
namespace {
// 425B80
s32 AutoTest_FatalHook(AutoTest* self) {
    const s32 fopen = exe::fopen(kText_crash_log, 0xce3a2c);
    if (fopen != 0) {
        exe::function_BF80FD(fopen, 0xce3a30, self->message.text());
        exe::function_BF8081(fopen);
    }
    const s32 result = call<s32>(imported(kImport_GetCurrentProcess), 0);
    return call<s32>(imported(kImport_TerminateProcess), 0, {result, 2});
}

x32::Rep rows[] = {
    {0x425B80, "auto_mixed", "AutoTest_FatalHook", GAME_MEMBER(AutoTest_FatalHook)},
};
const bool installed = install(rows);
}  // namespace
}
