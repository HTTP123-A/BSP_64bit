// save_disk_files.cpp - the second unit of save_disk_test.cpp: the file calls of Linux as the game has them, in the header world of the boot.
#include <cerrno>
#include <map>
#include <unistd.h>
int syncError; int testSync(int file) { if (!syncError) return fsync(file); errno = syncError; return -1; }
#define fsync testSync
#include "../../../imports/linux/file_posix.cpp"
#include "../../../runtime/paths.cpp"
#include "../../../imports/imp_kernel32_file.cpp"
#include "../../../imports/picker.cpp"
namespace x32 {
static std::map<std::string, void (*)(Cpu&)>& imports() { static std::map<std::string, void (*)(Cpu&)> m; return m; }
Imp::Imp(const char*, const char* n, void (*f)(Cpu&)) { imports()[n] = f; }
volatile xlong32 g_saves_off; static u32 lastError; void set_err(u32 e) { lastError = e; } u32 get_err() { return lastError; }
static std::map<u32, std::pair<std::string, void*>> objects; static u32 lastToken = 0xE0000000u;
u32 obj_new(const char* type, void* p) { objects[++lastToken] = {type, p}; return lastToken; }
void* obj_get(u32 t, const char* type) { const auto i = objects.find(t); return i != objects.end() && i->second.first == type ? i->second.second : nullptr; }
void obj_del(u32 t) { objects.erase(t); }
bool event_set(u32) { return false; } bool handle_close(u32) { return false; }
}
static std::wstring bytes(const char* s) { std::wstring w; for (; *s; ++s) w += static_cast<wchar_t>(static_cast<unsigned char>(*s)); return w; }
void diskStart(const char* game, const char* user) { x32::paths_init(bytes(game).c_str(), bytes(user).c_str()); }
bool storeProfiles(const char* path) { picker::Store s; s.load(bytes(path), {}); s.add("Nimitz"); return s.save(); }   // the list of the profile screen
void diskCall(const char* function, x32::Cpu& c) { x32::imports().at(function)(c); }
