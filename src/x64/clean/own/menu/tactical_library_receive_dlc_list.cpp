// by hand: fix_menu, 15.12.2026; the judge: proven
#include "tactical_library_receive_dlc_list_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_tactical_library_receive_dlc_list {
namespace {
// 50A820
void TacticalLibrary_ReceiveDlcList(TacticalLibrary* self, s32 arg1) {
    auto* names = &self->field_47C;
    u32 erased[2]{};
    exe::STL_CheckedNativeStringVector_EraseRange(names, erased, names, names->field_4, names, names->field_8);
    const auto* dlc = pointer<DlcNumber>(arg1 + 24);
    char text[32]{};
    for (s32 i = 0; i < 255; ++i, ++dlc) {
        if (dlc->number == 0) continue;
        exe::sprintf_s(text, 30, game::exe::var::text::DLC_2d, dlc->number);
        OwnedString name(text);
        exe::STL_CheckedNativeStringVector_Append(names, &name);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibrary_ReceiveDlcList), "menu_tactical_library_receive_dlc_list", "TacticalLibrary_ReceiveDlcList", GAME_MEMBER(TacticalLibrary_ReceiveDlcList)},
};
extern "C" const x32::Fn k3a_0050A820 = GAME_MEMBER(TacticalLibrary_ReceiveDlcList); extern "C" void k3_0050A820(x32::Cpu& c) { k3a_0050A820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
