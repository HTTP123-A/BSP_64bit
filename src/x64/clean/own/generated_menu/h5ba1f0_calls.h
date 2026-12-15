#pragma once
#include "h5ba1f0_types.h"

namespace game::h5ba1f0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4484F0(Word self) { return call<s32>(0x4484F0, self); }
inline s32 function_5B63C0(Word self) { return call<s32>(0x5B63C0, self); }
inline s32 function_5B7140(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5B7140, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5B79B0(Word a1, Word a2, Word a3) { return call<s32>(0x5B79B0, 0, {a1, a2, a3}); }
inline s32 function_5B7EA0(Word a1, Word a2, Word a3) { return call<s32>(0x5B7EA0, 0, {a1, a2, a3}); }
inline s32 function_5B8220(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5B8220, self, {a1, a2, a3}); }
inline s32 function_5B9020(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5B9020, self, {a1, a2, a3}); }
inline s32 function_5B9CD0() { return call<s32>(0x5B9CD0, 0); }
}
}
