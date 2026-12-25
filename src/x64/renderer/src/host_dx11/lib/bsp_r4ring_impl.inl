// bsp_r4ring_impl.inl - included at the end of bsp_r4host.cpp when it is built with BSP_R4_RINGLIB. API: bsp_r4ring.h
#include "bsp_r4ring.h"
namespace bsp_r4ring {
int Run(const Args& a) {
    std::vector<std::string> v{"bsp_r4host", "--pid", std::to_string(a.gamePid)};
    if (a.analysis && *a.analysis) { v.push_back("--analysis"); v.push_back(fs::path(a.analysis).string()); }
    bool quoted = false, open = false;   // split like the C runtime does (the DLL writes plain quotes only, no escapes)
    for (const char* p = a.extra ? a.extra : ""; *p; ++p) {
        if (*p == ' ' && !quoted) { open = false; continue; }
        if (!open) { v.emplace_back(); open = true; }
        if (*p == '"') quoted = !quoted; else v.back() += *p;
    }
    g_ownTop = a.window;
    std::vector<char*> p; for (auto& s : v) p.push_back(s.data());
    const int rc = hostMain(static_cast<int>(p.size()), p.data());
    if (g_logf) { x32::alog::close_file(g_logTo); g_logTo = 0; fclose(g_logf); g_logf = nullptr; }
    return rc;
}
void Stop() { g_quit = true; }
}
