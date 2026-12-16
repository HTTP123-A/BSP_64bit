#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h574550_types.h"

namespace game::h574550 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_566310(Word self) { return call<s32>(0x566310, self); }
inline SessionRecord* function_567BA0(Word self) { return callVia<SessionRecord*>(k3_00567BA0, 0x567BA0, self); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x570A30, self, {a1}); }
inline s32 function_570B10() { return callVia<s32>(k3_00570B10, 0x570B10, 0); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, 0x571AF0, self, edx_, {a1, a2}); }
inline s32 function_572640(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00572640, 0x572640, 0, {a1, a2, a3}); }
inline SessionRecord* function_572910(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<SessionRecord*>(0x572910, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_573640(Word a1, Word a2, Word a3) { return call<s32>(0x573640, 0, {a1, a2, a3}); }
inline SessionRecord* function_573DC0(Word self, Word a1, Word a2, Word a3) { return callVia<SessionRecord*>(k3_00573DC0, 0x573DC0, self, {a1, a2, a3}); }
inline SessionRecord* function_574430(Word self, Word a1, Word a2, Word a3) { return call<SessionRecord*>(0x574430, self, {a1, a2, a3}); }
}
}
