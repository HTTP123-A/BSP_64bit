#pragma once
#include "h53e460_types.h"

namespace game::h53e460 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {

}
}
