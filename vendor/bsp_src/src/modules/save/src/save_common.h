// save_common.h - small helpers shared by the .cpp files of this folder.
#pragma once
#include <string>

namespace save {

// Sets the reason and returns false. Never throws: a reason that does not fit in memory stays empty.
inline bool Fail(std::string& err, const char* why) noexcept {
    try {
        err = why;
    } catch (...) {
        err.clear();
    }
    return false;
}

}  // namespace save
