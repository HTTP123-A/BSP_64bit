#pragma once
#include "shell_kinds.h"

namespace shell_visuals {
using namespace shell_kinds;
constexpr int kAPEffect = 953;
constexpr int kAPHEEffect = 954;
constexpr int kSAPEffect = 955;
constexpr int kHEEffect = 956;

inline int hitEffect(Kind kind) {
    switch (kind) {
    case kAP: return kAPEffect;
    case kAPHE: return kAPHEEffect;
    case kSAP: return kSAPEffect;
    case kHE: return kHEEffect;
    default: return 0;
    }
}

// The player may have changed loads since this round left the barrel.
inline Kind firedKind(const void* shot) {
    std::lock_guard guard(state().lock);
    for (const auto& entry : state().families) {
        const Family& f = entry.second;
        if (entry.first == shot && f.any()) return f.normal;
        for (Kind k : kCycle) if (f.has(k) && f.classes[k] == shot) return k;
    }
    return kDefault;
}

inline const char* label(Kind kind) {
    return kind == kDefault ? "" : nameOf(kind);
}
}  // namespace shell_visuals
