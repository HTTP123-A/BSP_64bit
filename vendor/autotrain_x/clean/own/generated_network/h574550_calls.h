#pragma once
#include "h574550_types.h"

namespace game::h574550 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_566310(Word self) { return call<s32>(0x566310, self); }
inline SessionRecord* function_567BA0(Word self) { return call<SessionRecord*>(0x567BA0, self); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x570A30, self, {a1}); }
inline s32 function_570B10() { return call<s32>(0x570B10, 0); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x571AF0, self, edx_, {a1, a2}); }
inline s32 function_572640(Word a1, Word a2, Word a3) { return call<s32>(0x572640, 0, {a1, a2, a3}); }
inline SessionRecord* function_572910(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<SessionRecord*>(0x572910, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_573640(Word a1, Word a2, Word a3) { return call<s32>(0x573640, 0, {a1, a2, a3}); }
inline SessionRecord* function_573DC0(Word self, Word a1, Word a2, Word a3) { return call<SessionRecord*>(0x573DC0, self, {a1, a2, a3}); }
inline SessionRecord* function_574430(Word self, Word a1, Word a2, Word a3) { return call<SessionRecord*>(0x574430, self, {a1, a2, a3}); }
}
}
