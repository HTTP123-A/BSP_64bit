// gui_call.cpp - how the x64 branch of gui_abi.h reaches the translated game: result 0 = edx:eax, 1 = float bits of st0, 2 = double bits of st0.
// A Lua error or an exception of the game leaves our functions as a C++ exception (x32::Resume): subst_gui.py takes extern "C" away from the declaration,
// because /EHsc believes that extern "C" functions never throw and then leaves the destructors of our callers out.
#include <exception>
namespace gui {
static uint64_t run(uint32_t target, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t count, uint32_t result) {
    x32::u32 a = 0, d = 0; double f = 0; x32::s32 left = 0; uint64_t back = 0;
    x32::asm_call(target, ecx, edx, x32::Regs{target}, args, (int)count, result ? 2 : 1, a, d, f, left);
    if (result == 1) { const float g = (float)f; memcpy(&back, &g, 4); } else if (result == 2) memcpy(&back, &f, 8); else back = (uint64_t)d << 32 | a;
    return back;
}
uint64_t gui_game_call(uint32_t target, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t count, uint32_t result) {
    if (!std::uncaught_exceptions()) [[likely]] return run(target, ecx, edx, args, count, result);
    const x32::Cpu landing = *x32::cur();                                     // a destructor on the way out: the registers already belong to the place the game goes on at
    const uint64_t back = run(target, ecx, edx, args, count, result); *x32::cur() = landing; return back;
}
}
extern "C" int x64_keep_gui_call() { return 1; }
