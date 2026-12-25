#pragma once
#include <map>

namespace x32 {
static std::map<u32, Rep*>& rows() { static std::map<u32, Rep*> m; return m; }
}
