// sink.cpp - stands in for bsp_r4.dll: keeps the records of the last submit. No Direct3D.
#include <vector>
#include <cstring>
static std::vector<unsigned char> b;
#define API extern "C" __declspec(dllexport)
API int r4_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned) { return 1; }
API size_t r4_submit(const void* p, size_t n) { b.assign((const unsigned char*)p, (const unsigned char*)p + n); return n; }
API void r4_pump() {}
API const std::vector<unsigned char>* sink_last() { return &b; }
