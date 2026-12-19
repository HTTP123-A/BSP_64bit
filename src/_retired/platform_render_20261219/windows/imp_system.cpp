// imp_system.cpp - advapi32 (registry, security, random), shell32, ole32, winmm, ws2_32, powrprof.
// Registry: reads see the real 32-bit view with our own writes on top; writes stay in this process.
#include "imp.h"
#include "live.h"
#include <aclapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <mmsystem.h>
#include <map>
#include <mutex>
#include <vector>
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "winmm.lib")
using namespace x32;
namespace {
std::mutex g_mx; struct Val { DWORD type; std::vector<u8> data; };
std::map<std::string, std::map<std::string, Val>> g_reg;    // our writes: lower-case key path -> value name -> data
struct Key { HKEY real; std::string path; };                // real = null: exists only in g_reg
std::string low(std::string s) { for (char& ch : s) ch = (char)tolower((u8)ch); while (!s.empty() && s.back() == '\\') s.pop_back(); return s; }
bool parent(u32 h, HKEY& real, std::string& path) {
    if (h >= 0x80000000u && h <= 0x80000006u) { real = h64<HKEY>(h); char b[12]; snprintf(b, sizeof b, "%08x", h); path = b; return true; }
    if (auto* k = (Key*)obj_get(h, "regkey")) { real = k->real; path = k->path; return true; } return false;
}
u32 open_key(u32 h, u32 sub, u32* out, bool create, u32* disp) {
    HKEY r; std::string p; if (!parent(h, r, p)) return ERROR_INVALID_HANDLE; const char* s = sub ? gp<char>(sub) : ""; if (*s) p += "\\" + low(s);
    HKEY k = nullptr; const LSTATUS e = r ? RegOpenKeyExA(r, s, 0, KEY_READ | KEY_WOW64_32KEY, &k) : ERROR_FILE_NOT_FOUND;
    std::lock_guard l(g_mx); bool mine = g_reg.count(p) != 0; if (e && !mine && !create) return e;
    if (disp) *disp = e && !mine ? REG_CREATED_NEW_KEY : REG_OPENED_EXISTING_KEY;
    if (e && !mine) { g_reg[p]; glog("registry: key %s kept in memory", p.c_str()); }
    *out = obj_new("regkey", new Key{e ? nullptr : k, p}); return 0;
}
struct G_SIDATTR { u32 sid, attr; }; struct G_TRUSTEE { u32 multi, op, form, type, name; }; struct G_ACCESS { u32 perm, mode, inherit; G_TRUSTEE t; };
struct G_SD { u8 rev, sbz; u16 control; u32 owner, group, sacl, dacl; };                      // absolute SECURITY_DESCRIPTOR of a 32-bit program
static_assert(sizeof(G_ACCESS) == 32 && sizeof(G_SD) == 20);
}
// ---- registry (the function result is the error, the last error stays)
IMP(advapi32, RegOpenKeyExA, 5) { u32 t = 0; const u32 e = open_key(A(0), A(1), &t, false, nullptr); *AP(u32, 4) = e ? 0 : t; RET32(e); }
IMP(advapi32, RegCreateKeyExA, 9) { u32 t = 0; const u32 e = open_key(A(0), A(1), &t, true, AP(u32, 8)); if (!e) *AP(u32, 7) = t; RET32(e); }
IMP(advapi32, RegCloseKey, 1) { auto* k = (Key*)obj_get(A(0), "regkey"); if (!k) RET32(A(0) >> 31 && A(0) <= 0x80000006u ? 0 : ERROR_INVALID_HANDLE); if (k->real) RegCloseKey(k->real); delete k; obj_del(A(0)); RET32(0); }
IMP(advapi32, RegQueryValueExA, 6) {
    HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); const std::string n = low(A(1) ? AP(char, 1) : "");
    { std::lock_guard l(g_mx); if (auto i = g_reg.find(p); i != g_reg.end()) if (auto j = i->second.find(n); j != i->second.end()) {
        const Val& v = j->second; const u32 sz = (u32)v.data.size(); if (A(3)) *AP(DWORD, 3) = v.type; u32* cb = AP(u32, 5); if (A(4)) { if (!cb) RET32(ERROR_INVALID_PARAMETER); if (*cb < sz) { *cb = sz; RET32(ERROR_MORE_DATA); } memcpy(AP(void, 4), v.data.data(), sz); } if (cb) *cb = sz; RET32(0); } }
    RET32(r ? (u32)RegQueryValueExA(r, AP(char, 1), nullptr, AP(DWORD, 3), AP(BYTE, 4), AP(DWORD, 5)) : (u32)ERROR_FILE_NOT_FOUND);
}
IMP(advapi32, RegSetValueExA, 6) { HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); const u8* d = AP(u8, 4); std::lock_guard l(g_mx); g_reg[p][low(A(1) ? AP(char, 1) : "")] = {A(3), std::vector<u8>(d, d + A(5))}; RET32(0); }
IMP(advapi32, RegDeleteKeyA, 2) { HKEY r; std::string p; if (!parent(A(0), r, p)) RET32(ERROR_INVALID_HANDLE); p += "\\" + low(AP(char, 1)); std::lock_guard l(g_mx); if (g_reg.erase(p)) RET32(0); HKEY k; if (r && !RegOpenKeyExA(r, AP(char, 1), 0, KEY_READ | KEY_WOW64_32KEY, &k)) { RegCloseKey(k); glog("registry: delete of %s ignored", p.c_str()); RET32(0); } RET32(ERROR_FILE_NOT_FOUND); }
// ---- SIDs hold no pointers: same bytes in both worlds, copies live in the guest heap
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
IMP(advapi32, InitializeSecurityDescriptor, 2) { if (A(1) != 1) FAIL(ERROR_UNKNOWN_REVISION, 0); *AP(G_SD, 0) = {1, 0, 0, 0, 0, 0, 0}; RET32(1); }
IMP(advapi32, SetSecurityDescriptorDacl, 4) { G_SD& s = *AP(G_SD, 0); if (s.rev != 1) FAIL(ERROR_UNKNOWN_REVISION, 0); if (!A(1)) { s.control &= ~SE_DACL_PRESENT; RET32(1); } s.control = (u16)((s.control & ~SE_DACL_DEFAULTED) | SE_DACL_PRESENT | (A(3) ? SE_DACL_DEFAULTED : 0)); s.dacl = A(2); RET32(1); }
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
// ---- shell32
// A folder name with letters the ANSI code page lacks comes out of the ANSI call with '?', no save folder can then exist and the title screen never ends (BSP_Source src/dll/features/docs_path.cpp).
// Such a folder is given by its 8.3 short path, or, on a volume without short names, as <game>\user_folders\csidl_<n> (made in the overlay). Files below either one: reads real, writes overlay.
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
IMP(shell32, ShellExecuteExA, 1) { const u32* g = AP(u32, 0); glog("ShellExecuteEx refused: %s %s", g[4] ? gp<char>(g[4]) : "", g[5] ? gp<char>(g[5]) : ""); m32(A(0) + 32) = SE_ERR_FNF; FAIL(ERROR_FILE_NOT_FOUND, 0); }
// ---- ole32: the exe asks only for the Games Explorer (parental control). "Class not registered" = it goes on without
IMP(ole32, CoInitializeEx, 2) { RET32(0); }
IMP(ole32, CoUninitialize, 0) {}
IMP(ole32, CoInitializeSecurity, 9) { RET32(0); }
IMP(ole32, CoCreateInstance, 5) { const GUID& g = *AP(GUID, 0); glog("CoCreateInstance {%08lX-%04X-%04X-...}: not registered", g.Data1, g.Data2, g.Data3); if (!A(4)) RET32(E_POINTER); *AP(u32, 4) = 0; RET32(REGDB_E_CLASSNOTREG); }
// ---- winmm, ws2_32, powrprof
IMP(winmm, timeBeginPeriod, 1) { RET32(timeBeginPeriod(A(0))); }
IMPO(ws2_32, 9, 1) { RET32((u16)_byteswap_ushort((u16)A(0))); }          // htons
IMP(ws2_32, WSACreateEvent, 0) { RETW(h32(CreateEventW(nullptr, TRUE, FALSE, nullptr))); }
IMP(ws2_32, WSACloseEvent, 1) { RETW(CloseHandle(h64(A(0)))); }
IMP(powrprof, GetActivePwrScheme, 1) { RET32(0); }                        // "no": the exe then leaves the owner's power plan alone
IMP(powrprof, ReadPwrScheme, 2) { RET32(0); }
IMP(powrprof, SetActivePwrScheme, 3) { RET32(0); }
