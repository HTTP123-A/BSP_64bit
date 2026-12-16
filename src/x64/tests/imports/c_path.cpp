// file shims with the overlay: the base folder must stay byte for byte as it was. Only the 64-bit side does something; it prints deviations.
#include "t.h"
#include <string>
#if defined(_WIN64)
namespace x32 { std::string ansi_folder(const std::wstring&, int); }
#endif
#define K "kernel32.dll"
#if defined(_WIN64)
#define CK(c) do { if (!(c)) OUT("line %d: %s (err %u)", __LINE__, #c, lasterr()); } while (0)
static void put(const char* f, const char* t) { FILE* h = fopen(f, "wb"); fputs(t, h); fclose(h); }
static std::string get(const std::string& f) { std::string s; if (FILE* h = fopen(f.c_str(), "rb")) { char b[100]; const size_t n = fread(b, 1, 100, h); s.assign(b, n); fclose(h); } else s = "<none>"; return s; }
static W open_(const char* f, W acc, W disp) { return call(K, "CreateFileA", {str(f), acc, 1, 0, disp, 0x80, 0}); }
static void write_(const char* f, W disp, const char* t) { const W h = open_(f, 0x40000000, disp), n = mem(4); CK(h != 0xFFFFFFFF); call(K, "WriteFile", {h, str(t), (W)strlen(t), n, 0}); call(K, "CloseHandle", {h}); }
static std::string list(const char* p) { const W d = mem(320), h = call(K, "FindFirstFileA", {str(p), d}); std::string s; if (h == 0xFFFFFFFF) return "<none " + std::to_string(lasterr()) + ">"; do { s += P<char>(d + 44); s += ' '; } while (call(K, "FindNextFileA", {h, d})); if (lasterr() != 18) s += "end?"; call(K, "FindClose", {h}); return s; }
static std::string attr(const char* p) { const W a = call(K, "GetFileAttributesA", {str(p)}); return a == 0xFFFFFFFF ? "no" : a & 16 ? "dir" : "file"; }
#endif
void cases() {
#if defined(_WIN64)
    char c[300]; GetCurrentDirectoryA(300, c); const std::string here = c, B = here + "\\base\\", O = here + "\\over\\"; CreateDirectoryA("base", nullptr); CreateDirectoryA("base\\sub", nullptr); put("base\\a.txt", "AAA"); put("base\\c.txt", "CCC"); put("base\\sub\\s.txt", "SSS");
    x32::paths_init(L"base", L"over");
    { const W h = open_("a.txt", 0x80000000, 3), b = mem(8), n = mem(4); CK(h != 0xFFFFFFFF); call(K, "ReadFile", {h, b, 3, n, 0}); CK(!strcmp(P<char>(b), "AAA")); call(K, "CloseHandle", {h}); }
    write_("a.txt", 3, "X"); CK(get(B + "a.txt") == "AAA"); CK(get(O + "a.txt") == "XAA");          // changed in place: copied first
    write_("b.txt", 2, "new"); CK(get(B + "b.txt") == "<none>"); CK(get(O + "b.txt") == "new"); write_("sub\\t.txt", 2, "t"); CK(get(O + "sub\\t.txt") == "t"); CK(get(B + "sub\\t.txt") == "<none>");
    write_((B + "c.txt").c_str(), 5, "c2"); CK(get(B + "c.txt") == "CCC"); CK(get(O + "c.txt") == "c2");   // full path, truncate
    CK(list("*.txt") == "a.txt b.txt c.txt "); CK(list("sub\\*") == ". .. s.txt t.txt "); CK(list("*.zzz") == "<none 2>"); CK(list("nodir\\*") == "<none 3>"); { const W d = mem(320); const W h = call(K, "FindFirstFileA", {str("c.txt"), d}); CK(P<W>(d)[8] == 2); call(K, "FindClose", {h}); }
    CK(open_("nodir\\x.txt", 0x40000000, 2) == 0xFFFFFFFF && lasterr() == 3); CK(attr("nodir") == "no"); CK(open_("q.txt", 0x40000000, 3) == 0xFFFFFFFF && lasterr() == 2); CK(open_("a.txt", 0x40000000, 1) == 0xFFFFFFFF && lasterr() == 80);
    CK(call(K, "CreateDirectoryA", {str("save"), 0}) == 1 && attr("save") == "dir"); CK(call(K, "CreateDirectoryA", {str("sub"), 0}) == 0 && lasterr() == 183); write_("save\\1.sav", 2, "S"); CK(attr("save\\1.sav") == "file"); CK(call(K, "MoveFileA", {str("save\\1.sav"), str("save\\2.sav")}) == 1 && attr("save\\1.sav") == "no" && get(O + "save\\2.sav") == "S");
    CK(call(K, "DeleteFileA", {str("save\\2.sav")}) == 1 && attr("save\\2.sav") == "no"); CK(call(K, "DeleteFileA", {str("save\\2.sav")}) == 0 && lasterr() == 2); CK(call(K, "RemoveDirectoryA", {str("save")}) == 1 && attr("save") == "no"); CK(call(K, "DeleteFileA", {str("sub\\s.txt")}) == 1); CK(get(B + "sub\\s.txt") == "SSS");
    // deleted: gone for the guest in every call, the original untouched
    CK(attr("sub\\s.txt") == "no"); CK(list("sub\\*") == ". .. t.txt "); CK(open_("sub\\s.txt", 0x80000000, 3) == 0xFFFFFFFF && lasterr() == 2); CK(open_("sub\\s.txt", 0x40000000, 3) == 0xFFFFFFFF && lasterr() == 2); CK(call(K, "DeleteFileA", {str("sub\\s.txt")}) == 0 && lasterr() == 2);
    write_("sub\\s.txt", 4, "n"); CK(get(O + "sub\\s.txt") == "n" && list("sub\\*") == ". .. s.txt t.txt "); CK(call(K, "RemoveDirectoryA", {str("sub")}) == 0 && lasterr() == 145); CK(call(K, "DeleteFileA", {str("sub\\s.txt")}) == 1 && attr("sub\\s.txt") == "no");
    CK(call(K, "DeleteFileA", {str("sub")}) == 0 && lasterr() == 5); CK(call(K, "DeleteFileA", {str("sub\\t.txt")}) == 1); CK(list("sub\\*.txt") == "<none 2>"); CK(call(K, "RemoveDirectoryA", {str("sub")}) == 1 && attr("sub") == "no"); CK(list("sub\\*") == "<none 3>"); CK(call(K, "RemoveDirectoryA", {str("sub")}) == 0 && lasterr() == 2);
    CK(open_("sub\\z.txt", 0x40000000, 2) == 0xFFFFFFFF && lasterr() == 3); CK(attr("sub") == "no"); CK(call(K, "CreateDirectoryA", {str("sub"), 0}) == 1 && list("sub\\*") == ". .. "); CK(attr("sub\\s.txt") == "no"); CK(get(B + "sub\\s.txt") == "SSS");
    CK(call(K, "MoveFileA", {str("c.txt"), str("sub\\c3.txt")}) == 1 && attr("c.txt") == "no" && get(O + "sub\\c3.txt") == "c2"); CK(list("*") == ". .. a.txt b.txt sub "); CK(call(K, "MoveFileA", {str("c.txt"), str("d.txt")}) == 0 && lasterr() == 2);
    CK(call(K, "MoveFileA", {str("a.txt"), str("b.txt")}) == 0 && lasterr() == 183); write_((here + "\\else.txt").c_str(), 2, "E"); CK(get(here + "\\else.txt") == "<none>");     // outside the game folder: overlay\_out
    { const W b = mem(300); const W l = call(K, "GetModuleFileNameA", {0, b, 300}); CK(std::string(P<char>(b), l) == B + "battlestationspacific.exe"); }
    {   // a documents folder with Vietnamese letters: every path the guest gets can be used, writes stay in the overlay
        std::wstring v(here.begin(), here.end()); v += L"\\T\x00e0i li\x1ec7u"; CreateDirectoryW(v.c_str(), nullptr); CreateDirectoryW((v + L"\\old").c_str(), nullptr); const std::string q = x32::ansi_folder(v, 5); OUT("[ t documents: %s]", q.c_str()); CK(q.find('?') == q.npos && !q.empty());
        CK(attr(q.c_str()) == "dir"); const std::string g = q + "\\Battlestations-Pacific", s = g + "\\save"; CK(call(K, "CreateDirectoryA", {str(g.c_str()), 0}) == 1); CK(call(K, "CreateDirectoryA", {str(s.c_str()), 0}) == 1); write_((s + "\\p.dat").c_str(), 2, "P"); CK(attr((s + "\\p.dat").c_str()) == "file"); CK(list((s + "\\*").c_str()) == ". .. p.dat ");
        CK(GetFileAttributesW((v + L"\\Battlestations-Pacific").c_str()) == INVALID_FILE_ATTRIBUTES); CK(x32::ansi_folder(std::wstring(L"C:\\Windows"), 5) == "C:\\Windows"); const std::string f = x32::ansi_folder(L"C:\\nicht da \x1ec7", 5); CK(f == B + "user_folders\\csidl_5" && attr(f.c_str()) == "dir"); CK(GetFileAttributesA((B + "user_folders").c_str()) == INVALID_FILE_ATTRIBUTES);
        // fresh install (16.12): the save folder the game makes below <game>\user_folders\csidl_5 lives only in the overlay; its free space must still be found
        { const std::string sv = f + "\\Battlestations-Pacific\\save\\"; CK(call(K, "CreateDirectoryA", {str((f + "\\Battlestations-Pacific").c_str()), 0}) == 1); CK(call(K, "CreateDirectoryA", {str(sv.c_str()), 0}) == 1); CK(call(K, "CreateDirectoryA", {str(sv.c_str()), 0}) == 0 && lasterr() == 183);   // trailing backslash: made, then "exists"
          CK(GetFileAttributesA(sv.c_str()) == INVALID_FILE_ATTRIBUTES); const W fr = mem(8), to = mem(8), al = mem(8); CK(call(K, "GetDiskFreeSpaceExA", {str(sv.c_str()), fr, to, al}) == 1 && (P<W>(fr)[1] || P<W>(fr)[0] >= 0x100000));
          CK(call(K, "GetDiskFreeSpaceExA", {str((s + "\\").c_str()), fr, to, al}) == 1); CK(call(K, "GetDiskFreeSpaceExA", {str((f + "\\nowhere\\").c_str()), fr, to, al}) == 0 && lasterr() == 3); }
    }
    CK(get(B + "a.txt") == "AAA" && get(B + "c.txt") == "CCC"); CK(GetFileAttributesA((B + "save").c_str()) == INVALID_FILE_ATTRIBUTES); SetCurrentDirectoryA("C:\\");
#endif
}
