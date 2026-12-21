#pragma once
#include "../auto/auto_support.h"

namespace game::net_storage_operation_update_2 {
#pragma pack(push, 1)
struct StorageOperation;

struct StorageOperation {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StorageOperation) == 0x4);
#pragma pack(pop)
}
