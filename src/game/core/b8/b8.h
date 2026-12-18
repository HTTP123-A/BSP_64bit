// b8.h (big8 13/12): small helpers for the last functions of the exe that run as our own C++. One entry per function, exe calling convention:
//   ret N with ECX = this  -> __fastcall f(u32 self, u32 edx, stack words...)   (callee cleans N bytes)
//   ret 0 without arguments -> __cdecl f() ; cdecl with arguments -> __cdecl f(args...)
// Switches: [lift_lab] b8_<group>=1 (lift_lab_b8.inc), single function: skip=0xADDR. CHUA THU in game.
#pragma once
#include <cstdint>
#include <cstring>
#include "../../shared/ipc/lift_counter.h"
#include "../../shared/low32.h"
namespace b8 {
using u8 = uint8_t; using u16 = uint16_t; using u32 = uint32_t; using i32 = int32_t; using i16 = int16_t; using i64 = int64_t; using u64 = uint64_t;
template <class T = u32> inline T& M(u32 a) { return *reinterpret_cast<T*>(a); }          // exe / heap memory at address a
inline float& F(u32 a) { return M<float>(a); }
inline u8& B(u32 a) { return M<u8>(a); }
inline u32 A(const void* p) { return x32::low32(p); }                                    // address of a local (stack: below 4 GB), to hand it to the exe
// calls into the exe. Argument count and types must be the exe's (ret N / add esp)
template <class R = u32, class... X> inline R This(u32 va, u32 self, X... x) { return reinterpret_cast<R(__thiscall*)(u32, X...)>(va)(self, x...); }
template <class R = u32, class... X> inline R Cdecl(u32 va, X... x) { return reinterpret_cast<R(__cdecl*)(X...)>(va)(x...); }
template <class R = u32, class... X> inline R Std(u32 va, X... x) { return reinterpret_cast<R(__stdcall*)(X...)>(va)(x...); }
template <class R = u32, class... X> inline R Fast(u32 va, u32 ecx, u32 edx, X... x) { return reinterpret_cast<R(__fastcall*)(u32, u32, X...)>(va)(ecx, edx, x...); }
template <class R = u32, class... X> inline R Virt(u32 self, u32 slotOffset, X... x) { return This<R>(M(M(self) + slotOffset), self, x...); }
// pooled block back to the engine: 419CC0 GetSingleton (its 3 pushed words belong to BD1510) + BD1510 ReturnBlock(p, size, 1)
inline void PoolReturn(u32 p, u32 size) { This<void>(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, Cdecl<u32>(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton), p, size, 1u); }
// the exe's string {length, char*}
struct Str {
    u32 len = 0, p = 0;
    Str() = default;
    explicit Str(u32 cstr) { Assign(cstr, static_cast<u32>(strlen(reinterpret_cast<const char*>(cstr)))); }
    Str(const Str&) = delete; Str& operator=(const Str&) = delete;
    void Assign(u32 cstr, u32 n) { This<void>(::game::exe::fn::other::BSP_NativeString_Resize, A(this), n, 1u); if (p) memcpy(reinterpret_cast<void*>(p), reinterpret_cast<const void*>(cstr), n + 1); }   // 41DD40 Resize(n, keep)
    ~Str() { if (p) PoolReturn(p, len + 1); }
};
// one row = one hooked function. keepEdx = false only if the function returns something in EDX
// the hooked entry: a plain function pointer type (a function pointer is no object pointer; B8_ENTRY casts between function types only)
using Entry = void (*)();
struct Row { u32 va; u8 n; u8 bytes[12]; Entry entry; volatile long* calls; const char* name; };
struct Table { const Row* rows; int n; };
extern const Table kEntryRows, kPortedRows, kPatchedRows, kFixedRows, kEntryRows2, kJobRows;
}
#define B8_ENTRY(f) reinterpret_cast<::b8::Entry>(&f)
#define B8_FN(name) static volatile long n_##name = 0                // call counter of one function
#define B8_IN(name) ::lift_bridge::Count(&n_##name)
