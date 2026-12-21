// Included only in the private test build. Keep the original queue in charge.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <windows.h>

namespace game::session_record {
inline FILE* openTrace() {
    if (!GetModuleHandleW(L"bsp_test.dll")) return nullptr;
    const char* path = std::getenv("BSP_SESSION_TRACE");
    if (!path || !*path) return nullptr;
    FILE* file = _fsopen(path, "wx", 0x40);
    if (file) std::fputs("seq\tthread\tevent\trole\tstate\tstep\tmessage\ttag\ttick\tproducer\trecipient\tmask\toutcome\tcaller_rvas\n", file);
    else x32::glog("session trace: cannot create output file");
    return file;
}

// Take the tag and tick before a handler can take ownership.
struct Message {
    u32 id;
    int tag, tick;
    explicit Message(u32 p) : id(p), tag(p ? global<u8>(p + 16) : -1),
        tick(p ? global<s32>(p + 12) : -1) {}

    void log(const char* event, u32 producer = 0, u32 recipient = 0,
             u32 mask = 0, int outcome = -1, bool caller = false) const {
        static FILE* file = openTrace();
        if (!file) return;
        static std::mutex lock;
        static unsigned long long seq;
        std::lock_guard guard(lock);
        const auto game = global<u32>(exe::var::theGame);
        const auto role = game ? global<s32>(game + 0x1FE4) : -1;
        const auto state = game ? global<s32>(game + 0x5D4) : -1;
        std::fprintf(file, "%llu\t%lu\t%s\t%d\t%d\t%d\t%u\t%d\t%d\t%u\t%u\t%u\t%d\t",
                     ++seq, GetCurrentThreadId(), event, role, state, global<s32>(exe::var::stepNumber),
                     id, tag, tick, producer, recipient, mask, outcome);
        // Direct calls use a synthetic guest return word. Keep the native frames.
        if (caller) {
            void* frames[16];
            const auto n = CaptureStackBackTrace(1, 16, frames, nullptr);
            const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
            for (unsigned i = 0; i < n; ++i) {
                auto rva = reinterpret_cast<uintptr_t>(frames[i]) - base;
                if (rva <= UINT32_MAX) std::fprintf(file, "%llx,", static_cast<unsigned long long>(rva));
            }
        }
        std::fputc('\n', file);
        std::fflush(file);
    }
};
}
