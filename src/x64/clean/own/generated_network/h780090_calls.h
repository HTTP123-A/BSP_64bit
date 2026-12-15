#pragma once
#include "h780090_types.h"

namespace game::h780090 {

namespace exe {
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return call<bool>(0x77FE80, self, {a1, a2}); }
}
}
