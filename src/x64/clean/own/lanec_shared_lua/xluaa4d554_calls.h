#pragma once
#include "../lanec_shared_layouts/xlayouta4d554_calls.h"

namespace game::xlayouta4d554::exe {
inline s32 match_class(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::match_class, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline s32 matchbracketclass(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::matchbracketclass, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 match(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A627F0, game::exe::fn::other::match, self, edx_, {a1}); }
inline s32 function_A67570(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67570, game::exe::fn::other::fn_A67570, self, edx_); }
inline s32 function_A679D0(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A679D0, game::exe::fn::other::fn_A679D0, self, {a1, a2}); }
inline s32 function_A67C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67C40, game::exe::fn::other::fn_A67C40, self, edx_, {a1}); }
inline s32 function_A67E40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67E40, game::exe::fn::other::fn_A67E40, self, edx_, {a1}); }
inline s32 function_A698B0(Word a1, Word a2) { return callVia<s32>(k3_00A698B0, game::exe::fn::other::fn_A698B0, 0, {a1, a2}); }
inline s32 function_A6AA00(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6AA00, game::exe::fn::other::luaLRegister, self, edx_, {a1}); }
inline s32 function_BF9611(Word a1) { return callVia<s32>(k3_00BF9611, game::exe::fn::other::fn_BF9611, 0, {a1}); }
inline s32 function_BFD737(Word a1) { return callVia<s32>(k3_00BFD737, game::exe::fn::other::fn_BFD737, 0, {a1}); }
inline s32 function_BFD7B1(Word a1) { return callVia<s32>(k3_00BFD7B1, game::exe::fn::other::fn_BFD7B1, 0, {a1}); }
inline s32 function_BFD829(Word a1) { return callVia<s32>(k3_00BFD829, game::exe::fn::other::fn_BFD829, 0, {a1}); }
inline s32 function_BFD8A1(Word a1) { return callVia<s32>(k3_00BFD8A1, game::exe::fn::other::fn_BFD8A1, 0, {a1}); }
inline s32 function_BFD91E(Word a1) { return callVia<s32>(k3_00BFD91E, game::exe::fn::other::fn_BFD91E, 0, {a1}); }
inline s32 function_BFD998(Word a1) { return callVia<s32>(k3_00BFD998, game::exe::fn::other::fn_BFD998, 0, {a1}); }
inline s32 function_BFDA10(Word a1) { return callVia<s32>(k3_00BFDA10, game::exe::fn::other::fn_BFDA10, 0, {a1}); }
inline s32 function_BFDA8D(Word a1) { return callVia<s32>(k3_00BFDA8D, game::exe::fn::other::fn_BFDA8D, 0, {a1}); }
inline s32 function_BFDC05(Word a1) { return callVia<s32>(k3_00BFDC05, game::exe::fn::other::fn_BFDC05, 0, {a1}); }
}
