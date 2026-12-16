#pragma once
#include "hbe1330_types.h"

namespace game::hbe1330 {

namespace exe {
inline Object_5* VfsMountTree_LinkAndRebalance(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(game::exe::fn::files::BSP_VfsMountTree_LinkAndRebalance, self, {a1, a2, a3, a4}); }
}
}
