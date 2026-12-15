#pragma once
#include "h991610_types.h"

namespace game::h991610 {

namespace exe {
inline s32 function_98DD80(Word self, Word a1) { return call<s32>(0x98DD80, self, {a1}); }
inline Facet* std_use_facet(Word a1) { return call<Facet*>(0x9911F0, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(0xBF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(0xBF59B4, self); }
}
}
