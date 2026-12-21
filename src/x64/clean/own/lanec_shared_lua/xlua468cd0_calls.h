#pragma once
#include "../lanec_shared_layouts/xlayout468cd0_calls.h"

namespace game::xlayout468cd0::exe {
inline s32 markroot(Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::markroot, {{&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 singlestep(Word eax_) { return callWith<s32>(game::exe::fn::other::singlestep, {{&Cpu::eax, eax_}}, {}); }
}
