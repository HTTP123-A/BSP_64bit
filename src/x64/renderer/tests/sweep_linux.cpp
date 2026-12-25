// sweep_linux.cpp (lxcache 23.12) - the shader check of bsp_native (G64_SHADER_CHECK, clean/linux/boot/main_linux.cpp) as a program of its own: the
// renderer's objects and no game, no device, no window. sweep_linux <analysis> <log>; env BSP_SHADER_CACHE_DIR, BSP_SHADER_NEED. Exit 0 = every shader is
// in the cache. Without arguments: G64_SHADER_CHECK / G64_SHADER_CHECK_LOG as bsp_native takes them (the packing step's test). Built by tools/shader_cache/linux_sweep.sh (a machine with g++ and the DXVK-native headers).
#include <cstdio>
#include <cstdlib>
#include <string>
extern "C" int r4_shader_dump(const wchar_t* analysis, const wchar_t* log);
int main(int c, char** v) {
    const char *ea = std::getenv("G64_SHADER_CHECK"), *el = std::getenv("G64_SHADER_CHECK_LOG");
    if (c < 3 && !(ea && el)) { printf("sweep_linux <analysis> <log>\n"); return 2; }
    const std::string a = c < 3 ? ea : v[1], l = c < 3 ? el : v[2]; return r4_shader_dump(std::wstring(a.begin(), a.end()).c_str(), std::wstring(l.begin(), l.end()).c_str()) ? 1 : 0;
}
