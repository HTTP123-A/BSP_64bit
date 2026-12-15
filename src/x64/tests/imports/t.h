// t.h - one test source, two programs. 32 bits: the real DLL. 64 bits: our shim on guest memory. Both print; run.py compares the text.
// CALL also prints how many stack words the callee popped: that is the calling convention check.
#pragma once
#define NOMINMAX
#if defined(_WIN64)
#include "../../runtime/guest.h"
#include <windows.h>
typedef x32::u32 W;
namespace x32 { void load_image(const char*); void bind_imports(); }
#else
#include <windows.h>
typedef unsigned W;
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <initializer_list>
template <class T = void> static T* P(W a) { return (T*)(uintptr_t)a; }
#define OUT(...) do { printf(__VA_ARGS__); printf("\n"); fflush(stdout); } while (0)
extern W g_pop;                                                        // words popped by the last call
W raw(W fn, std::initializer_list<W> a);                               // call any function pointer
W addr(const char* dll, const char* name);                             // "#12" = ordinal; 0 = none
W mem(W n);                                                            // zeroed memory both sides can address
W str(const char* s); W wstr(const wchar_t* s);
W callback(W (*f)(W*), int words);                                     // stdcall function pointer for the callee; f gets the arguments
W lasterr(); void seterr(W e);
W call(const char* dll, const char* name, std::initializer_list<W> a); // prints nothing; sets g_pop
// K = kernel32 etc.: value printed; H = only "zero / -1 / other" printed
#define SHOW(dll, name, ...) do { seterr(77); W r_ = call(dll, name, {__VA_ARGS__}); W e_ = lasterr(); OUT("%s = %08X err %u pop %u", name, r_, e_, g_pop); } while (0)
#define SHOWH(dll, name, ...) (([&] { seterr(77); W r_ = call(dll, name, {__VA_ARGS__}); W e_ = lasterr(); OUT("%s = %s err %u pop %u", name, r_ == 0 ? "0" : r_ == 0xFFFFFFFFu ? "-1" : "handle", e_, g_pop); return r_; })())
#define SHOWV(dll, name, ...) do { seterr(77); call(dll, name, {__VA_ARGS__}); W e_ = lasterr(); OUT("%s err %u pop %u", name, e_, g_pop); } while (0)   // void function
static void dump(const char* what, W p, W n) { printf("  %s:", what); for (W i = 0; i < n; ++i) printf(" %02X", P<unsigned char>(p)[i]); printf("\n"); }
void cases();
