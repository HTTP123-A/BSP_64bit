#pragma once
#include "../auto/auto_containers.h"

namespace game::ships_function_848fb0 {
#pragma pack(push, 1)
struct Row { u8 unknown_0[76]; };
struct RowIterator { Ref<Vector<Row>> vector; Ref<Row> row; };
static_assert(sizeof(RowIterator) == 0x8);
#pragma pack(pop)
}
