#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "resource_reader_buffer_resize_types.h"

namespace game::scene_resource_reader_buffer_resize {

namespace exe {
inline s32 ResourceReaderBuffer_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BF05D0, game::exe::fn::files::BSP_ResourceReaderBuffer_Reserve, self, {a1}); }
}
}
