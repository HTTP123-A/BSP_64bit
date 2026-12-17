// tiny_functions.cpp - the game's functions of one to three instructions: answer a number, read or clear a field, put a class table
// into an object, or jump on to another function (with "this" moved). One body per shape; the functions are listed in tiny_rows.inc.
// The bodies work on the registers as the exe does, so a byte answer leaves the upper bytes of eax as they were.
#include "../hot.h"

namespace tiny {
using namespace hot;

template <u32 VALUE, int POP> void returns(Cpu& c) { leave(c, POP, VALUE); }
template <u32 VALUE, int POP> void returnsByte(Cpu& c) { c.eax = (c.eax & ~0xFFu) | VALUE; leave(c, POP); }
template <int POP> void nothing(Cpu& c) { leave(c, POP); }
template <u32 AT> void field(Cpu& c) { leave(c, 0, x32::m32(c.ecx + AT)); }
template <u32 AT> void fieldByte(Cpu& c) { c.eax = (c.eax & ~0xFFu) | x32::m8(c.ecx + AT); leave(c, 0); }
template <u32 AT> void fieldFloat(Cpu& c) { leaveFloat(c, 0, global<float>(c.ecx + AT)); }
template <u32 AT> void part(Cpu& c) { leave(c, 0, c.ecx + AT); }
template <u32 TABLE> void setTable(Cpu& c) { x32::m32(c.ecx) = TABLE; leave(c, 0); }
void clearFirst(Cpu& c) { x32::m32(c.ecx) = 0; leave(c, 0, c.ecx); }
template <u32 AT> void clearByte(Cpu& c) { x32::m8(c.ecx + AT) = 0; leave(c, 0); }
template <int MOVE, u32 TARGET> void forward(Cpu& c) { c.ecx += static_cast<u32>(MOVE); x32::call(c, TARGET); }   // jmp: the target returns to our caller
template <u32 THIS, u32 TARGET> void forwardWith(Cpu& c) { c.ecx = THIS; x32::call(c, TARGET); }

}  // namespace tiny

namespace {
using namespace tiny;
#define ROW(VA, NAME, BODY) {VA, "tiny_functions", NAME, BODY},
x32::Rep rows[] = {
#include "tiny_rows.inc"
};
const bool registered = [] { for (x32::Rep& r : rows) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_tiny_functions() { return registered; }
#include "tiny_k3.inc"
