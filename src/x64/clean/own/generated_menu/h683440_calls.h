#pragma once
#include "h683440_types.h"

namespace game::h683440 {

namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
}
}
