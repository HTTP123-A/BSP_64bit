#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "dialog_channel_records_resize_types.h"

namespace game::scene_dialog_channel_records_resize {

namespace exe {
inline DialogChannelRecord* DialogChannelRecord_Construct(Word self) { return callVia<DialogChannelRecord*>(k3_00A77F80, game::exe::fn::other::BSP_DialogChannelRecord_Construct, self); }
inline void DialogChannelRecords_Reserve(Word self, Word a1) { callVia<u32>(k3_00A78DC0, game::exe::fn::other::BSP_DialogChannelRecords_Reserve, self, {a1}); }
}
}
