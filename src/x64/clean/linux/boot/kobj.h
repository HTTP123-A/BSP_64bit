// kobj.h - plan L1/L2 interface: kernel objects of the guest on Linux (Windows keeps them inside the kernel; here they are C++ objects behind
// guest handles). L1 (eh/ threads on Linux) makes thread objects; L2 (kernel32 imports on Linux) builds events, mutexes, semaphores and
// WaitForSingleObject / WaitForMultipleObjects / CloseHandle / DuplicateHandle on the same table. Linux only.
// Handles: multiples of 4 from 0x1000 up (below every address the guest owns), as Windows hands them out; 0 and -1 are never handles.
// A waitable is signaled or not; signal() wakes waiters; a non-manual (auto-reset) object goes back to not signaled for the one waiter it wakes.
#pragma once
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
namespace x32::kobj {
struct Object {
    const char* type;                                                    // "thread", "event", ... (L2 adds its own)
    std::atomic<int> refs{1};                                            // one for each handle, one for each user that holds it for a while
    std::mutex m; std::condition_variable cv;
    bool signaled = false, manual = true;
    bool named = false;                                                  // L2: a name (CreateEventA "x") holds one reference
    explicit Object(const char* t) : type(t) {}
    virtual ~Object() = default;
};
uint32_t handle_new(Object* o);                                          // takes the caller's reference; 0 = table full
Object* handle_get(uint32_t h, const char* type = nullptr);              // + one reference (release() it); null = no such handle (or of another type)
bool handle_close(uint32_t h);                                           // false = no such handle (ERROR_INVALID_HANDLE)
uint32_t handle_dup(uint32_t h);                                         // a second handle for the same object; 0 = none
void release(Object* o);
void signal(Object* o);                                                  // set + wake (all waiters if manual, else one)
void reset(Object* o);
// WAIT_OBJECT_0 (0) or WAIT_TIMEOUT (0x102); ms = 0xFFFFFFFF waits for ever. Takes an auto-reset object's signal.
uint32_t wait_one(Object* o, uint32_t ms);
// change counter for waits on several objects (L2 WaitForMultipleObjects): every signal() adds one; wait_change sleeps until it differs from
// gen or ms have passed
uint32_t generation();
void wait_change(uint32_t gen, uint32_t ms);
}
