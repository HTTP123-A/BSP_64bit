#pragma once
#include <algorithm>
#include <string>
#include <string_view>

namespace game::string_value {
inline std::string join(std::string_view left, std::string_view right) {
    std::string result(left);
    result.append(right);
    return result;
}

inline std::string substring(std::string_view text, int at, int count) {
    if (count <= 0) return {};
    if (at < 0) {
        count += at;
        at = 0;
    }
    if (count <= 0 || size_t(at) >= text.size()) return {};
    std::string part(text.substr(at, count));
    // The original copy pads the range after the first zero.
    const auto zero = part.find('\0');
    if (zero != part.npos) std::fill(part.begin() + zero, part.end(), '\0');
    return part;
}

inline std::string replace(std::string_view text, std::string_view old, std::string_view now, int most) {
    std::string result(text);
    if (old.empty()) return result;
    const auto needle = old.substr(0, old.find('\0'));
    for (size_t at = 0; at < result.size();) {
        const auto start = std::string_view(result.c_str() + at).find(needle);
        if (start == result.npos) break;
        at += start;
        const auto end = at + old.size();
        auto head = substring(result, 0, int(at));
        head.append(now);
        if (end < result.size()) head += substring(result, int(end), int(result.size() - end));
        result.swap(head);
        at += now.size();
        if (most > 0 && --most == 0) break;
    }
    return result;
}
}
