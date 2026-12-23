// the 32-bit game asked a 64-bit helper process for these calculations. Here everything is 64-bit: no helper, the callers compute at home.
#pragma once
#include <cstdint>
namespace lg {
struct LgRec { uint16_t op, flags; uint32_t size, tick, count; };
template <class T> const T* Payload(const LgRec* r) { return reinterpret_cast<const T*>(r + 1); }
struct Client {
    const char* module = ""; void* h = nullptr;
    int64_t launches = 0, timeouts = 0, busy = 0, ringFull = 0, badTicks = 0, waits = 0; double sumWaitUs = 0, maxWaitUs = 0;
    bool Create(uint32_t, uint32_t, const char*, unsigned) { return false; }
    bool Healthy() const { return false; } void Recover() {} void Stop() {} unsigned WorkerPid() const { return 0; }
    template <class F> void Drain(F&&) {} template <class... A> bool BeginTick(A&&...) { return false; } template <class... A> bool Post(A&&...) { return false; }
    bool EndTick() { return false; } bool WaitDone(...) { return false; } bool TickOk(...) const { return false; }
};
}
