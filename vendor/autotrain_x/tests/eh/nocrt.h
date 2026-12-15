// nocrt.h - what a test module linked against the CRT of the exe needs of its own. Include once, at the end
extern "C" {       // static TLS without the CRT: section and directory made by hand
ULONG _tls_index;
#pragma data_seg(".tls")
char _tls_start = 0;
#pragma data_seg(".tls$ZZZ")
char _tls_end = 0;
#pragma data_seg()
#pragma const_seg(".rdata$T")
extern const IMAGE_TLS_DIRECTORY32 _tls_used = {(DWORD)&_tls_start, (DWORD)&_tls_end, (DWORD)&_tls_index, 0, 0, 0};
#pragma const_seg()
#pragma function(memset, memcpy)
void* __cdecl memset(void* d, int v, size_t n) { for (volatile char* p = (char*)d; n--;) *p++ = (char)v; return d; }
void* __cdecl memcpy(void* d, const void* s, size_t n) { volatile char* p = (char*)d; for (const char* q = (const char*)s; n--;) *p++ = *q++; return d; }
}
