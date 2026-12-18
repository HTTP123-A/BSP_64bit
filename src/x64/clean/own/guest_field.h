// guest_field.h - the address of a field of a game object, formed in 32 bits like the exe does (tools/checks/guest_field_addr.py finds the 64-bit way).
// addressOf(&ref->field) adds the offset to a 64-bit pointer; when the pointer field holds garbage (0xFFFFFFxx) the sum passes 4 GB and the
// judge's BSP_CHECK_ADDRESSES aborts (found in 9CBB30, &parent->world). guestField(ref, offsetof(T, field)) wraps like the exe's  lea  does.
#pragma once
#include "hot.h"

namespace hot {
template <class T> inline u32 guestField(Ref<T> base, size_t offset) { return base.address + static_cast<u32>(offset); }
inline u32 guestField(u32 base, size_t offset) { return base + static_cast<u32>(offset); }
}
