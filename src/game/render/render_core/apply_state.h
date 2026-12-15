#pragma once
#include <cstdint>
namespace render_core {
using Word = std::uint32_t;
// map resolves a guest address to contiguous storage. invoke receives x86
// arguments in declaration order and models ECX separately.
struct Runtime {
    unsigned char* (*map)(Word);
    Word (*invoke)(Word target, Word receiver, const Word* args, Word count);
};
// o_port_entry_cost G2 (12/12): same logic as Runtime with guest memory as one linear range
// (host address = base + guest address; base 0 in the 32-bit game DLL). See rc_mem.h.
struct LinearRuntime {
    std::uintptr_t base;
    Word (*invoke)(Word target, Word receiver, const Word* args, Word count);
};
extern "C" void ApplyStateAndDraw(Runtime*, Word pass, const Word args[6]);
extern "C" void ApplyStateAndDrawLinear(const LinearRuntime*, Word pass, const Word args[6]);
// parallel_frame_1312 frame_packet (13/12, CHUA THU): the WORLD op of Constants::run alone (Constants::world, same code): the node's
// world matrix, computing it and writing the node cache (+F0h, flag 2 at +5Ch) exactly as Constants::run would. out = its 16
// floats as raw 32-bit words (row-major, as the node cache holds them).
extern "C" void ApplyStateOnlyLinear(const LinearRuntime*, Word pass, Word packet, Word stages);   // see ApplyPassStateLinear
extern "C" Word EntryFadeLinear(const LinearRuntime*, Word packet);   // the LOD fade value of Constants::run, as bits
extern "C" Word EntryBlocksLinear(const LinearRuntime*, Word pass, Word packet, Word pairs);   // bones + inverse world of Constants::run, into the VS mirror
extern "C" void NodeWorldLinear(const LinearRuntime*, Word node, Word out[16]);
}
