#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "dialog_command_set_panel_write_types.h"

namespace game::menu_dialog_command_set_panel_write {
namespace exe {
inline s32 DialogCommand_WriteBase(Word self, Word a1) { return callVia<s32>(k3_0044C060, game::exe::fn::other::BSP_DialogCommand_WriteBase, self, {a1}); }
}
}
