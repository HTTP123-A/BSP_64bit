#pragma once
#include <algorithm>
#include <cstring>
#include <span>
#include <string_view>

namespace game {
struct StringBytes {
    std::span<char> storage;
    std::string_view bytes;

    StringBytes(char* data, int length)
        : storage(data, data && length > 0 ? size_t(length) : 0),
          bytes(storage.data() ? storage.data() : "", storage.size()) {}

    bool hasAt(const char* part, unsigned at) const {
        if (!storage.data() || at > bytes.size()) return false;
        const char* here = bytes.data() + at;
        while (*part && *part == *here) ++here, ++part;
        return !*part;
    }
    int findLast(std::string_view part, unsigned from) const {
        if (!storage.data() || !part.data()) return -1;
        // The game skips position zero and stops comparing at embedded zeros.
        for (int i = int(std::min<size_t>(from, bytes.size())) - int(part.size()); i > 0; --i)
            if (!std::strncmp(bytes.data() + i, part.data(), part.size())) return i;
        return -1;
    }
    int findLastOf(const char* set, int from) const {
        if (!set || from < 0) return -1;
        return int(bytes.find_last_of(set, size_t(from)));
    }
    int findFirstOf(const char* set, int from) const {
        const size_t start = size_t(std::max(0, from));
        if (!set || start >= bytes.size()) return -1;
        const size_t at = start + std::strcspn(bytes.data() + start, set);
        return at == bytes.size() ? -1 : int(at);
    }
    void replace(char old, char now, int from) {
        for (size_t i = size_t(std::max(0, from)); i < bytes.size(); ++i)
            if (bytes[i] == old) storage[i] = now;
    }
    void lowercase() {
        for (char& c : storage)
            if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    }
};
}
