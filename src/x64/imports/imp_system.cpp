// imp_system.cpp - advapi32 (registry, security, random), shell32, ole32, winmm, ws2_32, powrprof.
// Registry: reads see the real 32-bit view with our own writes on top; writes stay in this process.
#include "imp.h"
#ifndef __linux__
#include "live.h"
#include <aclapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <mmsystem.h>
#endif
#include <map>
#ifdef __linux__
#include <fstream>
#include <unistd.h>
#include "linux/file_posix.h"
#endif
#include <mutex>
#include <vector>
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "winmm.lib")
using namespace x32;
namespace {
std::mutex g_mx; struct Val { DWORD type; std::vector<u8> data; };
std::map<std::string, std::map<std::string, Val>> g_reg;    // our writes: lower-case key path -> value name -> data
#ifdef __linux__
static std::filesystem::path registry_file() {
    return std::filesystem::path(fposix::utf8(overlay_dir())) / "registry.ini";   // a path made from wide text throws at the first accent (the "C" locale)
}
static std::string hex_data(const u8* data, size_t n) {
    static constexpr char digit[] = "0123456789abcdef";
    std::string s;
    for (size_t i=0; i<n; ++i) { s += digit[data[i] >> 4]; s += digit[data[i] & 15]; }
    return s;
}
static std::string hex_text(const std::string& s) { return hex_data((const u8*)s.data(),s.size()); }
static std::string decode(const std::string& s) {
    std::string out;
    for (size_t i=0; i+1<s.size(); i+=2) out += char(strtoul(s.substr(i,2).c_str(),nullptr,16));
    return out;
}
// Called under g_mx. Hex preserves arbitrary value names and binary data.
static void load_registry() {
    static bool loaded;
    if (loaded) return;
    loaded = true;
    std::ifstream in(registry_file());
    std::string line,path;
    while (std::getline(in,line)) {
        if (line.starts_with('[') && line.ends_with(']')) {
            path = decode(line.substr(1,line.size()-2));
            g_reg[path];
        } else if (!path.empty()) {
            auto eq=line.find('='), colon=line.find(':');
            if (eq==line.npos || colon==line.npos || eq>=colon) continue;
            auto bytes=decode(line.substr(colon+1));
            g_reg[path][decode(line.substr(0,eq))] = {
                DWORD(strtoul(line.c_str()+eq+1,nullptr,10)), std::vector<u8>(bytes.begin(),bytes.end())};
        }
    }
}
static DWORD save_registry() {
    auto path=registry_file();
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(),ec);
    if (ec) return ERROR_ACCESS_DENIED;
    auto tmp=path.string()+".tmp";
    std::ofstream out(tmp);
    for (auto& [key,values]:g_reg) {
        out << '[' << hex_text(key) << "]\n";
        for (auto& [name,v]:values)
            out << hex_text(name) << '=' << v.type << ':' << hex_data(v.data.data(),v.data.size()) << '\n';
    }
    out.close();
    if (!out || rename(tmp.c_str(),path.c_str())) return ERROR_ACCESS_DENIED;
    return 0;
}
#else
static void load_registry() {}
static DWORD save_registry() { return 0; }
#endif
struct Key { HKEY real; std::string path; };                // real = null: exists only in g_reg
std::string low(std::string s) { for (char& ch : s) ch = (char)tolower((u8)ch); while (!s.empty() && s.back() == '\\') s.pop_back(); return s; }
bool parent(u32 h, HKEY& real, std::string& path) {
    if (h >= 0x80000000u && h <= 0x80000006u) { real = h64<HKEY>(h); char b[12]; snprintf(b, sizeof b, "%08x", h); path = b; return true; }
    if (auto* k = (Key*)obj_get(h, "regkey")) { real = k->real; path = k->path; return true; } return false;
}
u32 open_key(u32 h, u32 sub, u32* out, bool create, u32* disp) {
    HKEY r; std::string p; if (!parent(h, r, p)) return ERROR_INVALID_HANDLE; const char* s = sub ? gp<char>(sub) : ""; if (*s) p += "\\" + low(s);
    HKEY k = nullptr;
#ifdef __linux__
    const LSTATUS e = ERROR_FILE_NOT_FOUND;
#else
    const LSTATUS e = r ? RegOpenKeyExA(r, s, 0, KEY_READ | KEY_WOW64_32KEY, &k) : ERROR_FILE_NOT_FOUND;
#endif
    std::lock_guard l(g_mx); load_registry(); bool mine = g_reg.count(p) != 0; if (e && !mine && !create) return e;
    if (disp) *disp = e && !mine ? REG_CREATED_NEW_KEY : REG_OPENED_EXISTING_KEY;
    if (e && !mine) { g_reg[p]; if (auto err=save_registry()) { g_reg.erase(p); return err; } }
    *out = obj_new("regkey", new Key{e ? nullptr : k, p}); return 0;
}
struct G_SIDATTR { u32 sid, attr; }; struct G_TRUSTEE { u32 multi, op, form, type, name; }; struct G_ACCESS { u32 perm, mode, inherit; G_TRUSTEE t; };
struct G_SD { u8 rev, sbz; u16 control; u32 owner, group, sacl, dacl; };                      // absolute SECURITY_DESCRIPTOR of a 32-bit program
static_assert(sizeof(G_ACCESS) == 32 && sizeof(G_SD) == 20);
}
// ---- registry (the function result is the error, the last error stays)
IMP(advapi32, RegOpenKeyExA, 5) { u32 t = 0; const u32 e = open_key(A(0), A(1), &t, false, nullptr); *AP(u32, 4) = e ? 0 : t; RET32(e); }
IMP(advapi32, RegCreateKeyExA, 9) { u32 t = 0; const u32 e = open_key(A(0), A(1), &t, true, AP(u32, 8)); if (!e) *AP(u32, 7) = t; RET32(e); }
IMP(advapi32, RegCloseKey, 1) { auto* k = (Key*)obj_get(A(0), "regkey"); if (!k) RET32(A(0) >> 31 && A(0) <= 0x80000006u ? 0 : ERROR_INVALID_HANDLE);
#ifndef __linux__
    if (k->real) RegCloseKey(k->real);
#endif
    delete k; obj_del(A(0)); RET32(0); }
IMP(advapi32, RegQueryValueExA, 6) {
    HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); const std::string n = low(A(1) ? AP(char, 1) : "");
    { std::lock_guard l(g_mx); load_registry(); if (auto i = g_reg.find(p); i != g_reg.end()) if (auto j = i->second.find(n); j != i->second.end()) {
        const Val& v = j->second; const u32 sz = (u32)v.data.size(); if (A(3)) *AP(DWORD, 3) = v.type; u32* cb = AP(u32, 5); if (A(4)) { if (!cb) RET32(ERROR_INVALID_PARAMETER); if (*cb < sz) { *cb = sz; RET32(ERROR_MORE_DATA); } memcpy(AP(void, 4), v.data.data(), sz); } if (cb) *cb = sz; RET32(0); } }
#ifdef __linux__
    RET32(ERROR_FILE_NOT_FOUND);
#else
    RET32(r ? (u32)RegQueryValueExA(r, AP(char, 1), nullptr, AP(DWORD, 3), AP(BYTE, 4), AP(DWORD, 5)) : (u32)ERROR_FILE_NOT_FOUND);
#endif
}
IMP(advapi32, RegSetValueExA, 6) { HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); const u8* d = AP(u8, 4); std::lock_guard l(g_mx); load_registry(); g_reg[p][low(A(1) ? AP(char, 1) : "")] = {A(3), std::vector<u8>(d, d + A(5))}; RET32(save_registry()); }
IMP(advapi32, RegDeleteKeyA, 2) { HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); p += "\\" + low(AP(char, 1)); std::lock_guard l(g_mx); load_registry(); if (g_reg.erase(p)) RET32(save_registry());
#ifndef __linux__
    HKEY k; if (r && !RegOpenKeyExA(r, AP(char, 1), 0, KEY_READ | KEY_WOW64_32KEY, &k)) { RegCloseKey(k); glog("registry: delete of %s ignored", p.c_str()); RET32(0); }
#endif
    RET32(ERROR_FILE_NOT_FOUND); }
// ---- SIDs hold no pointers: same bytes in both worlds, copies live in the guest heap
#ifdef __linux__
static DWORD sid_size(const u8* s) { return s && s[0]==1 && s[1]<=15 ? 8+4*s[1] : 0; }
IMP(advapi32, AllocateAndInitializeSid, 11) {
    if (!A(0) || !A(10) || A(1)>8) FAIL(ERROR_INVALID_PARAMETER,0);
    u32 p=gmalloc(8+4*A(1));
    if (!p) FAIL(ERROR_NOT_ENOUGH_MEMORY,0);
    m16(p)=u16(1+256*A(1));
    memcpy(gp(p+2),AP(void,0),6);
    for (u32 i=0;i<A(1);++i) m32(p+8+4*i)=A(2+i);
    *AP(u32,10)=p;
    RET32(1);
}
IMP(advapi32, FreeSid, 1) { gfree(A(0)); RET32(0); }
IMP(advapi32, GetLengthSid, 1) { RET32(sid_size(AP(u8,0))); }
IMP(advapi32, CopySid, 3) {
    auto n=sid_size(AP(u8,2));
    if (!n) FAIL(1337,0);
    if (A(0)<n) FAIL(ERROR_INSUFFICIENT_BUFFER,0);
    memcpy(AP(void,1),AP(void,2),n);
    RET32(1);
}
IMP(advapi32, CheckTokenMembership, 3) {
    if (!sid_size(AP(u8,1)) || !A(2)) FAIL(ERROR_INVALID_PARAMETER,0);
    // The offline account belongs to Everyone and Users, never Administrators.
    auto s=AP(u8,1);
    *AP(BOOL,2)=(s[7]==1 && s[1]==1 && m32(A(1)+8)==0) ||
        (s[7]==5 && s[1]==2 && m32(A(1)+8)==32 && m32(A(1)+12)==545);
    RET32(1);
}
IMP(advapi32, OpenProcessToken, 3) {
    if (!GetProcessId(h64(A(0))) || !A(2)) FAIL(ERROR_INVALID_HANDLE,0);
    *AP(u32,2)=h32(process_token());
    RET32(*AP(u32,2)!=0);
}
IMP(advapi32, GetTokenInformation, 5) {
    if (!valid_token(h64(A(0)))) FAIL(ERROR_INVALID_HANDLE,0);
    if (!A(4)) FAIL(ERROR_INVALID_PARAMETER,0);
    if (A(1)==20) {
        *AP(u32,4)=4;
        if (!A(2) || A(3)<4) FAIL(ERROR_INSUFFICIENT_BUFFER,0);
        *AP(u32,2)=0;
        RET32(1);
    }
    if (A(1)!=1 && A(1)!=2) FAIL(ERROR_INVALID_PARAMETER,0);
    bool groups=A(1)==2;
    u32 need=groups?28:24;
    *AP(u32,4)=need;
    if (!A(2) || A(3)<need) FAIL(ERROR_INSUFFICIENT_BUFFER,0);
    u32 p=A(2);
    if (groups) { m32(p)=1; p+=4; }
    m32(p)=p+8; m32(p+4)=groups?7:0;
    m32(p+8)=0x201; m32(p+12)=0x05000000;
    m32(p+16)=groups?32:21; m32(p+20)=groups?545:getuid();
    RET32(1);
}
#else
IMP(advapi32, AllocateAndInitializeSid, 11) { PSID s = nullptr; const BOOL r = w32([&] { return AllocateAndInitializeSid(AP(SID_IDENTIFIER_AUTHORITY, 0), (BYTE)A(1), A(2), A(3), A(4), A(5), A(6), A(7), A(8), A(9), &s); }); if (r) { const u32 n = GetLengthSid(s), g = gmalloc(n); memcpy(gp(g), s, n); *AP(u32, 10) = g; FreeSid(s); } RET32(r); }
IMP(advapi32, FreeSid, 1) { gfree(A(0)); RET32(0); }
IMP(advapi32, GetLengthSid, 1) { RETW(GetLengthSid(AP(void, 0))); }
IMP(advapi32, CopySid, 3) { RETW(CopySid(A(0), AP(void, 1), AP(void, 2))); }
IMP(advapi32, CheckTokenMembership, 3) { RETW(CheckTokenMembership(h64(A(0)), AP(void, 1), AP(BOOL, 2))); }
IMP(advapi32, OpenProcessToken, 3) { HANDLE t = nullptr; const BOOL r = w32([&] { return OpenProcessToken(h64(A(0)), A(1), &t); }); if (r) *AP(u32, 2) = h32(t); RET32(r); }
IMP(advapi32, GetTokenInformation, 5) {   // {token, class, buffer, size, needed}; TokenUser and TokenGroups hold SID pointers: rebuilt for 32 bits
    const auto cl = (TOKEN_INFORMATION_CLASS)A(1); DWORD n = 0; GetTokenInformation(h64(A(0)), cl, nullptr, 0, &n); if (!n) RETW(GetTokenInformation(h64(A(0)), cl, AP(void, 2), A(3), AP(DWORD, 4)));
    if (cl != TokenUser && cl != TokenGroups) { if (cl == TokenOwner || cl == TokenPrimaryGroup || cl == TokenDefaultDacl || cl == TokenRestrictedSids) gstop(&c, "GetTokenInformation class %u: pointers not translated", cl); RETW(GetTokenInformation(h64(A(0)), cl, AP(void, 2), A(3), AP(DWORD, 4))); }
    std::vector<u64> b(n / 8 + 1); if (!w32([&] { return GetTokenInformation(h64(A(0)), cl, b.data(), n, &n); })) RET32(0);
    const SID_AND_ATTRIBUTES* a; u32 k; if (cl == TokenUser) { a = &((TOKEN_USER*)b.data())->User; k = 1; } else { a = ((TOKEN_GROUPS*)b.data())->Groups; k = ((TOKEN_GROUPS*)b.data())->GroupCount; }
    const u32 hd = cl == TokenGroups ? 4 : 0; u32 need = hd + 8 * k; for (u32 i = 0; i < k; ++i) need += (GetLengthSid(a[i].Sid) + 3) & ~3u;
    if (A(4)) *AP(u32, 4) = need; if (A(3) < need || !A(2)) FAIL(ERROR_INSUFFICIENT_BUFFER, 0);
    if (hd) *AP(u32, 2) = k; u32 at = A(2) + hd + 8 * k; for (u32 i = 0; i < k; ++i) { const u32 z = GetLengthSid(a[i].Sid); memcpy(gp(at), a[i].Sid, z); gp<G_SIDATTR>(A(2) + hd)[i] = {at, a[i].Attributes}; at += (z + 3) & ~3u; }
    RET32(1);
}
#endif
IMP(advapi32, InitializeSecurityDescriptor, 2) { if (A(1) != 1) FAIL(ERROR_UNKNOWN_REVISION, 0); *AP(G_SD, 0) = {1, 0, 0, 0, 0, 0, 0}; RET32(1); }
IMP(advapi32, SetSecurityDescriptorDacl, 4) { G_SD& s = *AP(G_SD, 0); if (s.rev != 1) FAIL(ERROR_UNKNOWN_REVISION, 0); if (!A(1)) { s.control &= ~SE_DACL_PRESENT; RET32(1); } s.control = (u16)((s.control & ~SE_DACL_DEFAULTED) | SE_DACL_PRESENT | (A(3) ? SE_DACL_DEFAULTED : 0)); s.dacl = A(2); RET32(1); }
#ifdef __linux__
IMP(advapi32, SetEntriesInAclW, 4) {
    auto entries=AP(G_ACCESS,1);
    if (!A(3) || A(2) || A(0)>4095) RET32(ERROR_INVALID_PARAMETER);
    u32 size=8;
    for (u32 i=0;i<A(0);++i) {
        auto& e=entries[i];
        auto n=sid_size(gp<u8>(e.t.name));
        if (!n || e.t.form || e.mode<1 || e.mode>3 || size+8+n>65535) RET32(ERROR_INVALID_PARAMETER);
        size+=8+n;
    }
    auto acl=gmalloc(size,true);
    if (!acl) RET32(ERROR_NOT_ENOUGH_MEMORY);
    m16(acl)=2; m16(acl+2)=u16(size); m16(acl+4)=u16(A(0));
    auto at=acl+8;
    for (u32 i=0;i<A(0);++i) {
        auto& e=entries[i];
        auto n=sid_size(gp<u8>(e.t.name));
        m16(at)=u16((e.inherit<<8)+(e.mode==3));
        m16(at+2)=u16(n+8); m32(at+4)=e.perm;
        memcpy(gp(at+8),gp(e.t.name),n);
        at+=8+n;
    }
    *AP(u32,3)=acl;
    RET32(0);
}
static int provider;
IMP(advapi32, CryptAcquireContextW, 5) { *AP(u32,0)=obj_new("crypt",&provider); RET32(1); }
IMP(advapi32, CryptGenRandom, 3) {
    if (!obj_get(A(0),"crypt")) FAIL(ERROR_INVALID_PARAMETER,0);
    RET32(!BCryptGenRandom(nullptr,AP(BYTE,2),A(1),2));
}
IMP(advapi32, CryptReleaseContext, 2) {
    if (!obj_get(A(0),"crypt")) FAIL(ERROR_INVALID_PARAMETER,0);
    obj_del(A(0)); RET32(1);
}
IMP(advapi32, SystemFunction036, 2) { RET32(!BCryptGenRandom(nullptr,AP(BYTE,0),A(1),2)); }
#else
IMP(advapi32, SetEntriesInAclW, 4) {   // returns the error; the new ACL is released with LocalFree
    const u32 n = A(0); const auto* g = AP(G_ACCESS, 1); std::vector<EXPLICIT_ACCESS_W> e(n);
    for (u32 i = 0; i < n; ++i) { e[i].grfAccessPermissions = g[i].perm; e[i].grfAccessMode = (ACCESS_MODE)g[i].mode; e[i].grfInheritance = g[i].inherit; e[i].Trustee = {nullptr, (MULTIPLE_TRUSTEE_OPERATION)g[i].t.op, (TRUSTEE_FORM)g[i].t.form, (TRUSTEE_TYPE)g[i].t.type, gp<wchar_t>(g[i].t.name)}; }
    ACL* a = nullptr; const DWORD r = SetEntriesInAclW(n, e.data(), AP(ACL, 2), &a); *AP(u32, 3) = 0; if (!r && a) { const u32 p = gmalloc(a->AclSize); memcpy(gp(p), a, a->AclSize); *AP(u32, 3) = p; ::LocalFree(a); } RET32(r);
}
// ---- random numbers: HCRYPTPROV is a pointer in 64 bits
IMP(advapi32, CryptAcquireContextW, 5) { HCRYPTPROV h = 0; const BOOL r = w32([&] { return CryptAcquireContextW(&h, AP(wchar_t, 1), AP(wchar_t, 2), A(3), A(4)); }); *AP(u32, 0) = r ? obj_new("crypt", (void*)h) : 0; RET32(r); }
IMP(advapi32, CryptGenRandom, 3) { const auto h = (HCRYPTPROV)obj_get(A(0), "crypt"); if (!h) FAIL(ERROR_INVALID_PARAMETER, 0); RETW(CryptGenRandom(h, A(1), AP(BYTE, 2))); }
IMP(advapi32, CryptReleaseContext, 2) { const auto h = (HCRYPTPROV)obj_get(A(0), "crypt"); if (!h) FAIL(ERROR_INVALID_PARAMETER, 0); obj_del(A(0)); RETW(CryptReleaseContext(h, A(1))); }
IMP(advapi32, SystemFunction036, 2) { HCRYPTPROV p; if (!CryptAcquireContextW(&p, nullptr, nullptr, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) RET32(0); const BOOL r = CryptGenRandom(p, A(1), AP(BYTE, 0)); CryptReleaseContext(p, 0); RET32(r != 0); }   // RtlGenRandom, CRT rand_s
#endif
// ---- shell32
// A folder name with letters the ANSI code page lacks comes out of the ANSI call with '?', no save folder can then exist and the title screen never ends (BSP_Source src/dll/features/docs_path.cpp).
// Such a folder is given by its 8.3 short path, or, on a volume without short names, as <game>\user_folders\csidl_<n> (made in the overlay). Files below either one: reads real, writes overlay.
#ifndef __linux__
std::string x32::ansi_folder(const std::wstring& w, int csidl) {
    const auto lossless = [](const wchar_t* s, char* o) { BOOL lost = FALSE; const UINT cp = GetACP(); return cp == CP_UTF8 ? WideCharToMultiByte(cp, 0, s, -1, o, MAX_PATH, nullptr, nullptr) > 0 : WideCharToMultiByte(CP_ACP, WC_NO_BEST_FIT_CHARS, s, -1, o, MAX_PATH, nullptr, &lost) > 0 && !lost; };
    char a[MAX_PATH]; const bool own = live("own_folders", 0) != 0;   // own_folders=1 (package): Documents and the like lie in the overlay, never in the folders of the Windows user
    if (!own && lossless(w.c_str(), a)) return a;
    wchar_t s[MAX_PATH]; const DWORD n = GetShortPathNameW(w.c_str(), s, MAX_PATH); const bool shrt = !own && n && n < MAX_PATH && lossless(s, a); if (shrt) { glog("folder %d: 8.3 short path %s", csidl, a); return a; }
    std::wstring g = game_dir() + L"\\user_folders"; CreateDirectoryW(path_map(g, true).c_str(), nullptr); g += L"\\csidl_" + std::to_wstring(csidl & 0xFF); CreateDirectoryW(path_map(g, true).c_str(), nullptr);
    glog(own ? "folder %d: own, %ls" : "folder %d: no name the game can read, %ls instead", csidl, g.c_str()); return lossless(g.c_str(), a) ? a : "";
}
IMP(shell32, SHGetSpecialFolderPathA, 4) {   // never creates the folder
    wchar_t w[MAX_PATH] = L""; if (!AP(char, 1) || !w32([&] { return SHGetSpecialFolderPathW(nullptr, w, (int)A(2), FALSE); })) RET32(0);
    const std::string a = ansi_folder(w, (int)A(2)); if (a.empty()) RET32(0); cpy(AP(char, 1), MAX_PATH, a); RET32(1);
}
#else
namespace x32 { void paths_rescan(); }   // runtime/paths.cpp
std::string x32::ansi_folder(const std::wstring&, int id) {
    auto guest = game_dir() + L"\\user_folders\\csidl_" + std::to_wstring(id & 255);
    std::error_code ec;
    std::filesystem::create_directories(fposix::utf8(path_map(guest, true)), ec);
    paths_rescan();   // made behind the overlay's folder lists: without this a fresh save folder is "not found" until the next start
    return ec ? "" : std::filesystem::path(guest).string();
}
IMP(shell32, SHGetSpecialFolderPathA, 4) {
    auto path = ansi_folder({}, A(2));
    if (!A(1) || path.empty() || path.size() >= MAX_PATH) RET32(0);
    cpy(AP(char, 1), MAX_PATH, path);
    RET32(1);
}
#endif
IMP(shell32, ShellExecuteExA, 1) { const u32* g = AP(u32, 0); glog("ShellExecuteEx refused: %s %s", g[4] ? gp<char>(g[4]) : "", g[5] ? gp<char>(g[5]) : ""); m32(A(0) + 32) = SE_ERR_FNF; FAIL(ERROR_FILE_NOT_FOUND, 0); }
// ---- ole32: the exe asks only for the Games Explorer (parental control). "Class not registered" = it goes on without
IMP(ole32, CoInitializeEx, 2) { RET32(0); }
IMP(ole32, CoUninitialize, 0) {}
IMP(ole32, CoInitializeSecurity, 9) { RET32(0); }
IMP(ole32, CoCreateInstance, 5) { const GUID& g = *AP(GUID, 0); glog("CoCreateInstance {%08X-%04X-%04X-...}: not registered", (unsigned)g.Data1, g.Data2, g.Data3); if (!A(4)) RET32(E_POINTER); *AP(u32, 4) = 0; RET32(REGDB_E_CLASSNOTREG); }
// ---- winmm, ws2_32, powrprof
IMP(winmm, timeBeginPeriod, 1) { RET32(timeBeginPeriod(A(0))); }
IMPO(ws2_32, 9, 1) { RET32((u16)_byteswap_ushort((u16)A(0))); }          // htons
IMP(ws2_32, WSACreateEvent, 0) { RETW(h32(CreateEventW(nullptr, TRUE, FALSE, nullptr))); }
IMP(ws2_32, WSACloseEvent, 1) { RETW(CloseHandle(h64(A(0)))); }
IMP(powrprof, GetActivePwrScheme, 1) { RET32(0); }                        // "no": the exe then leaves the owner's power plan alone
IMP(powrprof, ReadPwrScheme, 2) { RET32(0); }
IMP(powrprof, SetActivePwrScheme, 3) { RET32(0); }
