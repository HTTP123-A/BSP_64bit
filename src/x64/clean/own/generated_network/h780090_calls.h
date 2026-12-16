#pragma once
#include "h780090_types.h"

namespace game::h780090 {

namespace exe {
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return call<bool>(game::exe::fn::network::BSP_Session_DispatchEntityKindMessage, self, {a1, a2}); }
}
}
