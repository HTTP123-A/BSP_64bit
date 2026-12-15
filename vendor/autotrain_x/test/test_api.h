// test_api.h - what boot.exe hands to the test module test\bsp_test.dll (boot/test_host.cpp). Same compiler and flags on both sides.
#pragma once
#include "../runtime/guest.h"
#include <initializer_list>
namespace x32 {
enum { TEST_API_VERSION = 1 };
struct TestApi {
    u32 version;
    bool (*set_fn)(u32, void (*)(Cpu&), const char*);
    Fn (*core_fn)(u32);
    u32 (*gcall)(Cpu&, u32, std::initializer_list<u32>, u32, u32);
    void (*glog)(const char*, ...);
    void (*quit_all)(u32, const char*);
    void (*boot_report)(const char*);
    const char* paths;   // the paths file boot.exe read (mission=, play=, end=, dump=, fixed=, speed= for the test module)
    const char* dir;     // ...\test\ (test.ini may set the same keys; they win)
    volatile u64* vtime; // g_vtime of boot.exe (fixed=1)
};
volatile u64& test_vtime();
}
