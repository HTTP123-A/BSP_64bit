// own/render_core.cpp - the two per-draw functions of [render_core]: Bind 00B44750 and Apply 00B43410. The other two stay translated: the job pool
// (00BE3020, thread handles in the list header) and the frame loop (00737A50, a place of the boot code).
#include "entry.h"
#include "rc_mem.h"
#include "bind_geometry_runtime.h"
#include "exe/addresses.h"
namespace {
using render_core::Word;
struct PcScope { unsigned short saved = x32::asm_cw(); ~PcScope() { x32::asm_setcw(saved); } };
Word Invoke(Word target, Word receiver, const Word* args, Word count) {
    PcScope precision; x32::u32 eax = 0, edx = 0; double st = 0; x32::s32 left = 0;
    x32::asm_call(target, receiver, 0, x32::Regs{target}, args, (int)count, 1, eax, edx, st, left);
    return eax;
}
const render_core::LinearRuntime kLinear{0, Invoke};
void __fastcall Bind(Word pass, x32::u32, Word packet, Word arg) {
    PcScope precision; Word plane[4];
    render_core::BindGeometryAndDrawLinear(&kLinear, pass, packet, arg, (Word)(uintptr_t)plane);
}
void __fastcall Apply(Word pass, x32::u32, Word packet, Word arg1, Word indexed, Word arg3, Word indexOffset, Word vertexOffset) {
    PcScope precision; const Word args[]{packet, arg1, indexed, arg3, indexOffset, vertexOffset};
    render_core::ApplyStateAndDrawLinear(&kLinear, pass, args);
}
const x32::Abi kAbi[] = {X64_ABI(CC_FASTCALL, Bind), X64_ABI(CC_FASTCALL, Apply)};
const bool reg = [] {
    x32::abi_add(kAbi, 2);
    x32::reg_site("render_core", ::game::exe::fn::materialPass::bindGeometryAndDraw, (const void*)Bind, 8, "BindGeometryAndDraw"); x32::reg_site("render_core", ::game::exe::fn::materialPass::applyStateAndDraw, (const void*)Apply, 24, "ApplyStateAndDraw");
    return true;
}();
}
extern "C" int x64_keep_render_core() { return reg; }
