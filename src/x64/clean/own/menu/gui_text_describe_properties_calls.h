#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "gui_text_describe_properties_types.h"

namespace game::menu_gui_text_describe_properties {
namespace exe {
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
}
}
