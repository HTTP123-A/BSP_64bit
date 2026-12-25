#ifdef __linux__
#include "../imp.h"
#include "../../clean/linux/boot/kobj.h"
#include <algorithm>
#include <cctype>
#include <climits>
#include <cwctype>
#include <fstream>
#include <iconv.h>
#include <linux/futex.h>
#include <map>
#include <memory>
#include <sstream>
#include <sys/mman.h>
#include <sys/random.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/sysinfo.h>
#include <vector>
using namespace x32;
using Clock = std::chrono::steady_clock;

void WaitOnAddress(volatile LONG* p,LONG* expected,DWORD,DWORD ms) {
    timespec t{ms/1000,static_cast<decltype(timespec::tv_nsec)>(ms%1000)*1000000};
    syscall(SYS_futex,p,FUTEX_WAIT_PRIVATE,*expected,ms==INFINITE?nullptr:&t);
}
void WakeByAddressSingle(void* p) { syscall(SYS_futex,p,FUTEX_WAKE_PRIVATE,1); }

// ---- kernel objects on L1's kobj table (clean/linux/boot/kobj.h): one handle space for threads (L1), events, semaphores, mutexes,
// process and token objects (here) and files (L3, imp_kernel32_file.cpp). Waits look at every object under its own lock and sleep on
// kobj's change counter (kobj::changed, bumped by every signal), in slices of 200 ms so that a guest thread can park when the run ends.
namespace {
struct Sem : kobj::Object { LONG count, limit; Sem(LONG c, LONG l) : Object("semaphore"), count(c), limit(l) { manual = false; signaled = c > 0; } };
struct Mutex : kobj::Object { DWORD owner = 0; LONG rec = 0; Mutex() : Object("mutex") { manual = false; } };
struct Named { std::mutex m; std::map<std::u16string, kobj::Object*> by_name; } g_named;   // named events / semaphores / mutexes (one process: a name joins objects)
void name_drop(kobj::Object* o) { std::lock_guard l(g_named.m); for (auto i = g_named.by_name.begin(); i != g_named.by_name.end(); ++i) if (i->second == o) { g_named.by_name.erase(i); return; } }
// the object of a name, + one reference; null = none yet (then the caller makes it and names it)
kobj::Object* by_name(const std::u16string& n, const char* type, bool& wrong) {
    wrong = false; if (n.empty()) return nullptr;
    std::lock_guard l(g_named.m); auto i = g_named.by_name.find(n); if (i == g_named.by_name.end()) return nullptr;
    if (strcmp(i->second->type, type)) { wrong = true; return nullptr; }
    ++i->second->refs; return i->second;
}
HANDLE make(kobj::Object* o, const std::u16string& name, const char* type) {
    bool wrong; if (kobj::Object* old = by_name(name, type, wrong)) { delete o; const u32 h = kobj::handle_new(old); if (!h) { kobj::release(old); SetLastError(ERROR_NOT_ENOUGH_MEMORY); return nullptr; } SetLastError(183); return h64(h); }   // ERROR_ALREADY_EXISTS
    if (wrong) { delete o; SetLastError(ERROR_INVALID_HANDLE); return nullptr; }
    const u32 h = kobj::handle_new(o); if (!h) { delete o; SetLastError(ERROR_NOT_ENOUGH_MEMORY); return nullptr; }
    if (!name.empty()) { std::lock_guard l(g_named.m); g_named.by_name[name] = o; ++o->refs; o->named = true; }   // the name holds a reference while any handle is open (dropped at the last close)
    SetLastError(0); return h64(h);
}
// can this thread take o now (o->m held)?
bool ready(kobj::Object* o, DWORD me) {
    if (auto* m = dynamic_cast<Mutex*>(o)) return !m->owner || m->owner == me;
    if (auto* s = dynamic_cast<Sem*>(o)) return s->count > 0;
    return o->signaled;
}
void take(kobj::Object* o, DWORD me) {
    if (auto* m = dynamic_cast<Mutex*>(o)) { m->owner = me; ++m->rec; m->signaled = false; return; }
    if (auto* s = dynamic_cast<Sem*>(o)) { s->signaled = --s->count > 0; return; }
    if (!o->manual) o->signaled = false;
}
bool waitable(kobj::Object* o) { return strcmp(o->type, "token") && strcmp(o->type, "file"); }
// WaitForSingleObject / WaitForMultipleObjects: WAIT_OBJECT_0 + i, WAIT_TIMEOUT (0x102), WAIT_FAILED (-1)
DWORD wait_many(DWORD n, const u32* ids, bool all, DWORD ms) {
    if (!n || n > 64 || !ids) { SetLastError(ERROR_INVALID_PARAMETER); return INFINITE; }
    kobj::Object* o[64]; DWORD k = 0;
    auto drop = [&] { for (DWORD i = 0; i < k; ++i) kobj::release(o[i]); };
    for (; k < n; ++k) {
        u32 h = ids[k]; if (h == 0xFFFFFFFEu) { ONCE_LOG("wait on GetCurrentThread(): never signaled"); }
        o[k] = kobj::handle_get(h); if (!o[k] || !waitable(o[k])) { if (o[k]) ++k; drop(); SetLastError(ERROR_INVALID_HANDLE); return INFINITE; }
        if (all) for (DWORD j = 0; j < k; ++j) if (o[j] == o[k]) { ++k; drop(); SetLastError(ERROR_INVALID_PARAMETER); return INFINITE; }
    }
    const DWORD me = GetCurrentThreadId(); const auto end = Clock::now() + std::chrono::milliseconds(ms == INFINITE ? 0 : ms);
    kobj::Object* order[64]; std::copy(o, o + n, order); std::sort(order, order + n);   // locks taken in one order (address) for wait-all
    for (;;) {
        const uint32_t gen = kobj::generation(); DWORD r = INFINITE;
        if (all) {
            for (DWORD i = 0; i < n; ++i) order[i]->m.lock();
            bool ok = true; for (DWORD i = 0; i < n && ok; ++i) ok = ready(o[i], me);
            if (ok) { for (DWORD i = 0; i < n; ++i) take(o[i], me); r = 0; }
            for (DWORD i = n; i--;) order[i]->m.unlock();
        } else for (DWORD i = 0; i < n && r == INFINITE; ++i) { std::lock_guard l(o[i]->m); if (ready(o[i], me)) { take(o[i], me); r = i; } }
        if (r != INFINITE) { drop(); return r; }
        DWORD slice = 200;
        if (ms != INFINITE) { const auto left = std::chrono::ceil<std::chrono::milliseconds>(end - Clock::now()).count(); if (left <= 0) { drop(); return 0x102; } slice = std::min<DWORD>(slice, DWORD(left)); }
        kobj::wait_change(gen, slice);
        if (t_low && g_quit) { drop(); quit_park(); }
    }
}
std::u16string name16(const char* p) {
    if (!p || !*p) return {};
    int n = MultiByteToWideChar(0, 0, p, -1, nullptr, 0); std::u16string s(n > 0 ? n : 1, 0);
    if (n > 0) MultiByteToWideChar(0, 0, p, -1, s.data(), n);
    s.resize(std::char_traits<char16_t>::length(s.c_str())); return s;
}
std::u16string name16(const GuestWide* p) { return p ? std::u16string(p) : std::u16string(); }
template <class T> T* get(HANDLE h, const char* type) { return static_cast<T*>(kobj::handle_get(h32(h), type)); }
}
namespace x32 {
DWORD quit_wait(u32 n, const HANDLE* h, bool all, DWORD ms) { u32 ids[64]; for (u32 i = 0; i < n && i < 64; ++i) ids[i] = h32(h[i]); return wait_many(n, ids, all, ms); }
}
HANDLE CreateEventW(SECURITY_ATTRIBUTES*, BOOL manual, BOOL initial, const GuestWide* name) {
    auto* o = new kobj::Object("event"); o->manual = manual != 0; o->signaled = initial != 0; return make(o, name16(name), "event");
}
BOOL SetEvent(HANDLE h) { auto* o = get<kobj::Object>(h, "event"); if (!o) return failure(ERROR_INVALID_HANDLE); kobj::signal(o); kobj::release(o); return 1; }
BOOL ResetEvent(HANDLE h) { auto* o = get<kobj::Object>(h, "event"); if (!o) return failure(ERROR_INVALID_HANDLE); kobj::reset(o); kobj::release(o); return 1; }
BOOL CloseHandle(HANDLE h) {
    kobj::Object* o = kobj::handle_get(h32(h)); if (!o) return failure(ERROR_INVALID_HANDLE);
    const bool last_handle = o->refs.load() == 2 + (o->named ? 1 : 0);   // ours + the table's (+ the name's)
    if (last_handle && o->named) { name_drop(o); kobj::release(o); }
    kobj::release(o); return kobj::handle_close(h32(h)) ? 1 : failure(ERROR_INVALID_HANDLE);
}
DWORD WaitForSingleObject(HANDLE h, DWORD ms) { const u32 id = h32(h); return wait_many(1, &id, false, ms); }
HANDLE CreateSemaphoreA(SECURITY_ATTRIBUTES*, LONG count, LONG limit, const char* name) {
    if (count < 0 || count > limit || limit <= 0) { SetLastError(ERROR_INVALID_PARAMETER); return nullptr; }
    return make(new Sem(count, limit), name16(name), "semaphore");
}
BOOL ReleaseSemaphore(HANDLE h, LONG count, LONG* previous) {
    auto* s = get<Sem>(h, "semaphore"); if (!s) return failure(ERROR_INVALID_HANDLE);
    BOOL r = 1;
    { std::lock_guard l(s->m);
      if (count <= 0) r = failure(ERROR_INVALID_PARAMETER); else if (count > s->limit - s->count) r = failure(298);   // ERROR_TOO_MANY_POSTS
      else { if (previous) *previous = s->count; s->count += count; s->signaled = true; } }
    if (r) kobj::signal(s); kobj::release(s); return r;
}
static HANDLE create_mutex(BOOL owned, const std::u16string& name) {
    auto* m = new Mutex; if (owned) { m->owner = GetCurrentThreadId(); m->rec = 1; } else m->signaled = true;
    const HANDLE h = make(m, name, "mutex");
    if (h && owned && GetLastError() == 183) { Mutex* o = get<Mutex>(h, "mutex"); if (o) { std::lock_guard l(o->m); if (!o->owner) { o->owner = GetCurrentThreadId(); o->rec = 1; o->signaled = false; } } kobj::release(o); SetLastError(183); }
    return h;
}
static BOOL release_mutex(HANDLE h) {
    auto* m = get<Mutex>(h, "mutex"); if (!m) return failure(ERROR_INVALID_HANDLE);
    bool ok, freed = false; { std::lock_guard l(m->m); ok = m->owner == GetCurrentThreadId(); if (ok && !--m->rec) { m->owner = 0; m->signaled = freed = true; } }
    if (freed) kobj::signal(m); kobj::release(m); return ok ? 1 : failure(288);   // ERROR_NOT_OWNER
}
IMP(kernel32, CreateEventA, 4) { RETW(h32(CreateEventW(nullptr, A(1), A(2), A(3) ? name16(AP(char, 3)).c_str() : nullptr))); }
IMP(kernel32, CreateEventW, 4) { RETW(h32(CreateEventW(nullptr, A(1), A(2), AP(GuestWide, 3)))); }
IMP(kernel32, SetEvent, 1) { RETW(SetEvent(h64(A(0)))); }
IMP(kernel32, ResetEvent, 1) { RETW(ResetEvent(h64(A(0)))); }
IMP(kernel32, CreateSemaphoreA, 4) { RETW(h32(CreateSemaphoreA(nullptr, (LONG)A(1), (LONG)A(2), AP(char, 3)))); }
IMP(kernel32, ReleaseSemaphore, 3) { RETW(ReleaseSemaphore(h64(A(0)), (LONG)A(1), AP(LONG, 2))); }
IMP(kernel32, CreateMutexA, 3) { RETW(h32(create_mutex((BOOL)A(1), name16(AP(char, 2))))); }
IMP(kernel32, ReleaseMutex, 1) { RETW(release_mutex(h64(A(0)))); }
IMP(kernel32, WaitForSingleObject, 2) { quit_point(); RETW(WaitForSingleObject(h64(A(0)), A(1))); }
IMP(kernel32, WaitForMultipleObjects, 4) { quit_point(); RETW(wait_many(A(0), AP(u32, 1), A(2) != 0, A(3))); }
IMP(kernel32, Sleep, 1) { quit_sleep(A(0)); }
IMP(kernel32, SwitchToThread, 0) { quit_point(); RET32(sched_yield() == 0); }
IMP(kernel32, GetTickCount, 0) { quit_point(); RET32(GetTickCount()); }
IMP(kernel32, QueryPerformanceCounter, 1) { quit_point(); LARGE_INTEGER n; QueryPerformanceCounter(&n); memcpy(gp(A(0)), &n, 8); RET32(1); }
IMP(kernel32, QueryPerformanceFrequency, 1) { LARGE_INTEGER n; QueryPerformanceFrequency(&n); memcpy(gp(A(0)), &n, 8); RET32(1); }

// ---- joins with L3 (imp_kernel32_file.cpp): an OVERLAPPED's event, a CloseHandle of a handle that is no file; DuplicateHandle
namespace x32 {
kobj::Object* current_thread_obj();                                     // clean/linux/boot/threads_linux.cpp
bool event_set(u32 h) { return SetEvent(h64(h)) != 0; }
bool handle_close(u32 h) { return CloseHandle(h64(h)) != 0; }
}
IMP(kernel32, DuplicateHandle, 7) {   // same process only; the guest duplicates GetCurrentThread() and its own objects
    if (A(0) != 0xFFFFFFFFu || A(2) != 0xFFFFFFFFu) FAIL(ERROR_ACCESS_DENIED, 0);
    u32 d = 0;
    if (A(1) == 0xFFFFFFFEu) { kobj::Object* o = current_thread_obj(); if (o) { d = kobj::handle_new(o); if (!d) kobj::release(o); } }
    else if (A(1) == 0xFFFFFFFFu) { kobj::Object* o = new kobj::Object("process"); d = kobj::handle_new(o); if (!d) delete o; }
    else d = kobj::handle_dup(A(1));
    if (!d) FAIL(ERROR_INVALID_HANDLE, 0);
    if (A(6) & 1) CloseHandle(h64(A(1)));   // DUPLICATE_CLOSE_SOURCE
    if (A(3)) m32(A(3)) = d; RET32(1);
}
HANDLE process_token() { return make(new kobj::Object("token"), {}, "token"); }
bool valid_token(HANDLE h) { kobj::Object* o = kobj::handle_get(h32(h), "token"); kobj::release(o); return o != nullptr; }
HANDLE OpenProcess(DWORD, BOOL, DWORD id) {
    if (id != GetCurrentProcessId()) { SetLastError(ERROR_ACCESS_DENIED); return nullptr; }
    return make(new kobj::Object("process"), {}, "process");   // never signaled: this process runs
}
DWORD GetProcessId(HANDLE h) {
    if (h == INVALID_HANDLE_VALUE) return GetCurrentProcessId();
    kobj::Object* o = kobj::handle_get(h32(h), "process"); kobj::release(o); return o ? GetCurrentProcessId() : failure(ERROR_INVALID_HANDLE);
}
BOOL GetExitCodeProcess(HANDLE h,DWORD* out) {
    if (!GetProcessId(h)) return 0;
    *out=259;
    return 1;
}
static FILETIME ft(uint64_t n) { return {DWORD(n),DWORD(n>>32)}; }
static uint64_t ticks(timeval t) { return uint64_t(t.tv_sec)*10000000+t.tv_usec*10; }
static uint64_t now_ticks() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count()/100+116444736000000000ull;
}
static const auto started=now_ticks();
BOOL GetProcessTimes(HANDLE h,FILETIME* start,FILETIME* end,FILETIME* kernel,FILETIME* user) {
    if (!GetProcessId(h)) return 0;
    rusage r{};
    getrusage(RUSAGE_SELF,&r);
    *start=ft(started); *end={}; *kernel=ft(ticks(r.ru_stime)); *user=ft(ticks(r.ru_utime));
    return 1;
}
static SYSTEMTIME utc(uint64_t t) {
    time_t seconds=time_t(t/10000000)-11644473600LL;
    tm v{};
    gmtime_r(&seconds,&v);
    return {WORD(v.tm_year+1900),WORD(v.tm_mon+1),WORD(v.tm_wday),WORD(v.tm_mday),
        WORD(v.tm_hour),WORD(v.tm_min),WORD(v.tm_sec),WORD(t/10000%1000)};
}
IMP(kernel32, GetSystemTimeAsFileTime, 1) { *AP(FILETIME,0)=ft(now_ticks()); }
IMP(kernel32, GetSystemTime, 1) { *AP(SYSTEMTIME,0)=utc(now_ticks()); }
IMP(kernel32, GetTimeZoneInformation, 1) {
    auto t=time(nullptr); tm v{}; localtime_r(&t,&v);
    memset(gp(A(0)),0,172);
    m32(A(0))=DWORD(-v.tm_gmtoff/60);
    RET32(0);
}
void GlobalMemoryStatusEx(MEMORYSTATUSEX* m) {
    struct sysinfo s{};
    sysinfo(&s);
    m->ullTotalPhys=s.totalram*s.mem_unit; m->ullAvailPhys=(s.freeram+s.bufferram)*s.mem_unit;
    m->ullTotalPageFile=m->ullTotalPhys+s.totalswap*s.mem_unit;
    m->ullAvailPageFile=m->ullAvailPhys+s.freeswap*s.mem_unit;
    m->ullAvailVirtual=0x7ffe0000;
    m->dwMemoryLoad=m->ullTotalPhys?100-100*m->ullAvailPhys/m->ullTotalPhys:0;
}
BOOL IsProcessorFeaturePresent(DWORD f) {
    switch (f) {
        case 2:case 3:case 6:case 8:case 10:case 12:case 23:return 1;
        case 13:return !!__builtin_cpu_supports("sse3");
        case 36:return !!__builtin_cpu_supports("ssse3");
        case 37:return !!__builtin_cpu_supports("sse4.1");
        case 38:return !!__builtin_cpu_supports("sse4.2");
        case 39:return !!__builtin_cpu_supports("avx");
        case 40:return !!__builtin_cpu_supports("avx2");
        default:return 0;
    }
}
BOOL GetVersionExA(OSVERSIONINFOA* v) {
    DWORD n=v->size;
    memset(v,0,n); *v={n,6,2,9200,2,{}};
    if (n==156) reinterpret_cast<BYTE*>(v)[154]=1;
    return 1;
}

static std::string encoding(UINT cp) {
    switch (cp) {
        case 0: case 3: return "CP1252";
        case 1: return "CP437";
        case 65001: return "UTF-8";
        case 20127: return "ASCII";
        case 28591: return "ISO-8859-1";
        default: return "CP"+std::to_string(cp);
    }
}
BOOL IsValidCodePage(UINT cp) {
    if (cp<4) return 0;
    auto cd=iconv_open("UTF-16LE",encoding(cp).c_str());
    if (cd==(iconv_t)-1) return 0;
    iconv_close(cd);
    return 1;
}
BOOL GetCPInfo(UINT cp,CPINFO* info) {
    if (!info || (cp>3 && !IsValidCodePage(cp))) return failure(87);
    *info={1,{'?',0},{}};
    if (cp==65001) info->MaxCharSize=4;
    if (cp==932 || cp==936 || cp==949 || cp==950) {
        info->MaxCharSize=2;
        info->LeadByte[0]=0x81; info->LeadByte[1]=0xfe;
        if (cp==932) { info->LeadByte[1]=0x9f; info->LeadByte[2]=0xe0; info->LeadByte[3]=0xfc; }
    }
    return 1;
}
template<class T,class U>
static int convert(const char* from,const char* to,const T* src,int n,U* dst,int cap,
                   bool strict,const char* replacement,BOOL* lost) {
    if (!src || n==0 || n< -1 || cap<0 || (cap && !dst)) return failure(87);
    auto cd=iconv_open(to,from);
    if (cd==(iconv_t)-1) return failure(87);
    if (lost) *lost=0;
    size_t bytes=(n<0?std::char_traits<T>::length(src)+1:size_t(n))*sizeof(T);
    char* in=(char*)src;
    std::vector<char> buf(bytes*4+8);
    char* out=buf.data();
    size_t room=buf.size();
    while (bytes) {
        if (iconv(cd,&in,&bytes,&out,&room)!=size_t(-1)) break;
        if (strict || errno==E2BIG) { iconv_close(cd); return failure(1113); }
        if (lost) *lost=1;
        U v=sizeof(U)==2?U(0xfffd):U(replacement?*replacement:'?');
        memcpy(out,&v,sizeof v); out+=sizeof v; room-=sizeof v;
        in+=sizeof(T); bytes-=sizeof(T);
    }
    iconv_close(cd);
    size_t size=out-buf.data();
    if (cap && size>size_t(cap)*sizeof(U)) return failure(122);
    if (cap) memcpy(dst,buf.data(),size);
    return int(size/sizeof(U));
}
int MultiByteToWideChar(UINT cp,DWORD flags,const char* s,int n,GuestWide* d,int cap) {
    return convert(encoding(cp).c_str(),"UTF-16LE",s,n,d,cap,flags&8,nullptr,nullptr);
}
int WideCharToMultiByte(UINT cp,DWORD flags,const GuestWide* s,int n,char* d,int cap,const char* def,BOOL* lost) {
    return convert("UTF-16LE",encoding(cp).c_str(),s,n,d,cap,flags&128,def,lost);
}
int WideCharToMultiByte(UINT cp,DWORD flags,const wchar_t* s,int n,char* d,int cap,const char* def,BOOL* lost) {
    return convert("WCHAR_T",encoding(cp).c_str(),s,n,d,cap,flags&128,def,lost);
}
void lstrcpynW(GuestWide* d,const GuestWide* s,int n) {
    if (n<=0) return;
    while (--n && *s) *d++=*s++;
    *d=0;
}
static std::mutex env_lock;
char* GetEnvironmentStringsA() {
    std::lock_guard guard(env_lock);
    std::string block;
    for (char** p=environ;*p;++p) { block+=*p; block+='\0'; }
    if (block.empty()) block+='\0';
    auto b=new char[block.size()+1];
    memcpy(b,block.c_str(),block.size()+1);
    return b;
}
GuestWide* GetEnvironmentStringsW() {
    std::unique_ptr<char[]> b(GetEnvironmentStringsA());
    auto end=b.get();
    while (*end) end+=strlen(end)+1;
    int n=std::max<int>(2,int(end-b.get()+1));
    auto w=new GuestWide[n]();
    MultiByteToWideChar(65001,0,b.get(),n,w,n);
    return w;
}
BOOL SetEnvironmentVariableA(const char* name,const char* value) {
    if (!name || !*name || strchr(name,'=')) return failure(87);
    std::lock_guard guard(env_lock);
    if (!value && !getenv(name)) return failure(203);
    return (value?setenv(name,value,1):unsetenv(name))?failure(87):1;
}
DWORD GetCurrentDirectoryW(DWORD n,wchar_t* out) {
    auto s=std::filesystem::current_path().wstring();
    if (s.size()>=n) return DWORD(s.size()+1);
    std::copy_n(s.c_str(),s.size()+1,out);
    return DWORD(s.size());
}
BOOL GetUserNameA(char* out,DWORD* n) {
    auto len=GetEnvironmentVariableA("USER",out,*n);
    if (!len || len>=*n) return failure(122);
    *n=len+1; return 1;
}
// DWORD as Win32 (characters copied): the rows' settings (gen_src/dll/settings.cpp) are compiled against clean/linux/native/inc/windows.h, whose inline
// GetPrivateProfileIntA tests this count; the boot links this one in its place (same mangled name). With the old void return IniInt read garbage and fell
// back to the default, so every [section] switch of bsp_ultra.ini was off in bsp_boot_rows (lift_lab, physics_port, last46, ... not installed; linux_rows 22.12).
// Same reading as that header's win_ini::walk: '\\' paths, ';' comment lines, a value in matching quotes, cut (not refused) when longer than the buffer.
DWORD GetPrivateProfileStringA(const char* section,const char* key,const char* def,char* out,DWORD cap,const char* file) {
    auto trim=[](std::string s) {
        s.erase(0,s.find_first_not_of(" \t\r\n"));
        s.erase(s.find_last_not_of(" \t\r\n")+1);
        return s;
    };
    auto put=[&](const std::string& v) -> DWORD { if (!out || !cap) return 0; const size_t k=std::min<size_t>(v.size(),cap-1); memcpy(out,v.data(),k); out[k]=0; return DWORD(k); };
    std::string path=file?file:""; for (char& c:path) if (c=='\\') c='/';
    std::ifstream in(path);
    bool active=false;
    std::string line;
    if (section && key) while (std::getline(in,line)) {
        line=trim(line);
        if (line.empty() || line[0]==';') continue;
        if (line[0]=='[') { const auto e=line.find(']'); active=!strcasecmp(trim(line.substr(1,e==line.npos?line.npos:e-1)).c_str(),section); continue; }
        auto eq=line.find('=');
        if (active && eq!=line.npos && !strcasecmp(trim(line.substr(0,eq)).c_str(),key)) {
            std::string v=trim(line.substr(eq+1)); if (v.size()>=2 && (v[0]=='"' || v[0]=='\'') && v.back()==v[0]) v=v.substr(1,v.size()-2);
            return put(v);
        }
    }
    return put(trim(def?def:""));
}
int GetPrivateProfileIntA(const char* section,const char* key,int def,const char* file) {   // as Win32 (RtlCharToInteger: 0x 0o 0b, else decimal; "010" = 10)
    char b[64];
    if (!GetPrivateProfileStringA(section,key,"",b,sizeof b,file) || !*b) return def;
    const char* p=b; bool minus=false; if (*p=='-' || *p=='+') minus=*p++=='-';
    unsigned base=10; if (p[0]=='0' && (p[1]=='x' || p[1]=='X')) { base=16; p+=2; } else if (p[0]=='0' && (p[1]=='o' || p[1]=='O')) { base=8; p+=2; } else if (p[0]=='0' && (p[1]=='b' || p[1]=='B')) { base=2; p+=2; }
    unsigned v=0;
    for (;;++p) { const int c=tolower((unsigned char)*p); const unsigned d=c>='0' && c<='9'?unsigned(c-'0'):c>='a' && c<='f'?unsigned(c-'a'+10):99u; if (d>=base) break; v=v*base+d; }
    return int(minus?0u-v:v);
}
int BCryptGenRandom(void*,BYTE* out,DWORD n,DWORD) {
    while (n) {
        auto got=getrandom(out,n,0);
        if (got<0 && errno==EINTR) continue;
        if (got<=0) return -1;
        out+=got; n-=DWORD(got);
    }
    return 0;
}

template<class T> static int copy_text(const std::basic_string<T>& s,T* d,int cap) {
    if (cap<0 || (cap && !d)) return failure(87);
    if (!cap) return int(s.size());
    if (size_t(cap)<s.size()) return failure(122);
    std::copy(s.begin(),s.end(),d);
    return int(s.size());
}
template<class T> static wint_t letter(T c) { return sizeof(T)==1?(unsigned char)c:wint_t(c); }
template<class T> int map_string(DWORD,DWORD flags,const T* s,int n,T* d,int cap) {
    if (!s || !n || !(flags&0x300) || (flags&0x300)==0x300) return failure(87);
    std::basic_string<T> r(s,n<0?std::char_traits<T>::length(s)+1:n);
    for (auto& c:r) c=T(flags&0x200?towupper(letter(c)):towlower(letter(c)));
    return copy_text(r,d,cap);
}
template<class T> int compare_string(DWORD,DWORD flags,const T* a,int n,const T* b,int m) {
    if (!a || !b) return failure(87);
    if (n<0) n=int(std::char_traits<T>::length(a));
    if (m<0) m=int(std::char_traits<T>::length(b));
    for (int i=0;i<std::min(n,m);i++) {
        auto x=letter(a[i]),y=letter(b[i]);
        if (flags&1) { x=towlower(x); y=towlower(y); }
        if (x!=y) return x<y?1:3;
    }
    return 2+(n>m)-(n<m);
}
static std::string locale_value(DWORD id) {
    switch (id) {
        case 1:return "0409"; case 2:return "English (United States)";
        case 3:return "ENU"; case 4:case 0x1001:return "English";
        case 5:case 0xb:case 0x11:case 0x18:case 0x19:return "1";
        case 6:case 8:case 0x1002:return "United States";
        case 7:return "USA"; case 9:return "0409"; case 0xa:return "1";
        case 0xc:return "437"; case 0xd:return ";"; case 0xe:return "1";
        case 0xf:case 0x16:return "."; case 0x10:case 0x17:return ",";
        case 0x12:return "3;0"; case 0x13:return "2"; case 0x14:return "$";
        case 0x15:return "USD"; case 0x1d:return "/"; case 0x1e:return ":";
        case 0x1f:return "M/d/yyyy"; case 0x20:return "dddd, MMMM d, yyyy";
        case 0x21:case 0x22:case 0x23:case 0x25:return "0";
        case 0x28:return "AM"; case 0x29:return "PM"; case 0x51:return "en-US";
        case 0x59:return "en"; case 0x5a:return "US"; case 0x1003:return "h:mm:ss tt";
        case 0x1004:return "1252"; default:return {};
    }
}
template<class T> int locale_info(DWORD,DWORD flags,T* d,int cap) {
    auto id=flags&0xffff;
    auto value=locale_value(id);
    if (value.empty()) return failure(1004);
    if (flags&0x20000000) {
        DWORD v=strtoul(value.c_str(),nullptr,id==1 || id==9?16:10);
        if (cap && cap<int(4/sizeof(T))) return failure(122);
        if (cap) memcpy(d,&v,4);
        return 4/sizeof(T);
    }
    return copy_text(std::basic_string<T>(value.begin(),value.end())+T(0),d,cap);
}
#define INSTANTIATE(T) \
template int map_string<T>(DWORD,DWORD,const T*,int,T*,int); \
template int compare_string<T>(DWORD,DWORD,const T*,int,const T*,int); \
template int locale_info<T>(DWORD,DWORD,T*,int);
INSTANTIATE(char)
INSTANTIATE(GuestWide)
#undef INSTANTIATE
BOOL GetStringTypeW(DWORD type,const GuestWide* s,int n,WORD* out) {
    if (!s || !out || !n || (type!=1 && type!=2 && type!=4)) return failure(87);
    if (n<0) n=int(std::char_traits<GuestWide>::length(s)+1);
    for (int i=0;i<n;i++) {
        auto c=s[i];
        if (type==1) out[i]=(iswupper(c)?1:0)|(iswlower(c)?2:0)|(iswdigit(c)?4:0)|
            (iswspace(c)?8:0)|(iswpunct(c)?16:0)|(iswcntrl(c)?32:0)|(iswblank(c)?64:0)|
            (iswxdigit(c)?128:0)|(iswalpha(c)?256:0)|512;
        else if (type==2) out[i]=iswalpha(c)?1:iswdigit(c)?3:iswspace(c)?10:11;
        else out[i]=iswalpha(c)?0x8000:0;
    }
    return 1;
}
BOOL GetStringTypeA(DWORD,DWORD type,const char* s,int n,WORD* out) {
    int count=MultiByteToWideChar(0,0,s,n,nullptr,0);
    if (!count) return 0;
    std::u16string w(count,0);
    MultiByteToWideChar(0,0,s,n,w.data(),count);
    return GetStringTypeW(type,w.data(),count,out);
}
BOOL IsValidLocale(DWORD id,DWORD) { return id==0x409 || id==0x400 || id==0x800; }
// The player's country, as the exe asks for it (439100: United States and Canada = "USA", Japan = "JAP", every other = "EU": the start-up films, Lua's
// Region()). Linux keeps it in the language setting, "vi_VN.UTF-8" = VN. No country there (C, POSIX): the United States, as every Linux start until 24.12.
static std::string country() {
    for (const char* name : {"LC_ALL", "LC_MESSAGES", "LANG"}) if (const char* v = getenv(name); v && *v) {
        const char* u = strchr(v, '_'); return u && isupper((unsigned char)u[1]) && isupper((unsigned char)u[2]) && !isalnum((unsigned char)u[3]) ? std::string(u + 1, 2) : "US";
    }
    return "US";
}
static constexpr struct { GEOID id; const char *two, *three, *name; } kCountries[] = {{244, "US", "USA", "United States"}, {39, "CA", "CAN", "Canada"}, {122, "JP", "JPN", "Japan"}, {1, "", "", ""}};   // the last: any other
GEOID GetUserGeoID(GEOCLASS c) {
    if (c != 16) return -1;
    const std::string here = country(); for (auto& k : kCountries) if (here == k.two || !*k.two) return k.id;
    return -1;
}
int GetGeoInfoA(GEOID id,DWORD type,char* out,int cap,LANGID) {
    for (auto& k : kCountries) if (k.id == id) {
        const std::string two = *k.two ? k.two : country(); const std::string s = type==4 ? two : type==5 ? (*k.three ? k.three : two) : type==8 ? (*k.name ? k.name : two) : "";   // a country without a row: its two letters
        return s.empty()?failure(1004):copy_text(s+'\0',out,cap);
    }
    return failure(87);
}
BOOL EnumSystemLocalesA(BOOL(*cb)(char*),DWORD) { char id[]="00000409"; cb(id); return 1; }
static int format_time(SYSTEMTIME* input,const char* fmt,char* out,int cap) {
    auto v=input?*input:utc(now_ticks());
    tm t{};
    t.tm_year=v.year-1900; t.tm_mon=v.month-1; t.tm_mday=v.day;
    t.tm_hour=v.hour; t.tm_min=v.minute; t.tm_sec=v.second;
    timegm(&t);
    std::string result;
    bool quoted=false;
    while (*fmt) {
        char c=*fmt++;
        if (c=='\'') { quoted=!quoted; continue; }
        if (quoted) { result+=c; continue; }
        int n=1;
        while (*fmt==c) { ++n; ++fmt; }
        const char* spec=nullptr;
        switch(c) {
            case 'y':spec=n<=2?"%y":"%Y"; break;
            case 'M':spec=n==1?"%-m":n==2?"%m":n==3?"%b":"%B"; break;
            case 'd':spec=n==1?"%-d":n==2?"%d":n==3?"%a":"%A"; break;
            case 'H':spec=n==1?"%-H":"%H"; break;
            case 'h':spec=n==1?"%-I":"%I"; break;
            case 'm':spec=n==1?"%-M":"%M"; break;
            case 's':spec=n==1?"%-S":"%S"; break;
            case 't':spec="%p"; break;
        }
        if (!spec) result.append(n,c);
        else { char b[80]{}; strftime(b,sizeof b,spec,&t); result+=b; }
    }
    return copy_text(result+'\0',out,cap);
}
int GetDateFormatA(DWORD,DWORD flags,SYSTEMTIME* v,const char* fmt,char* out,int cap) {
    return format_time(v,fmt?fmt:flags&2?"dddd, MMMM d, yyyy":"M/d/yyyy",out,cap);
}
int GetTimeFormatA(DWORD,DWORD flags,SYSTEMTIME* v,const char* fmt,char* out,int cap) {
    return format_time(v,fmt?fmt:flags&8?"HH:mm:ss":"h:mm:ss tt",out,cap);
}
DWORD FormatMessageA(DWORD flags,const void* src,DWORD id,DWORD,char* dst,DWORD cap,va_list* args) {
    std::string msg;
    if (flags&FORMAT_MESSAGE_FROM_STRING) {
        if (!src) return failure(87);
        msg=static_cast<const char*>(src);
    } else {
        switch (id) {
            case 0:msg="The operation completed successfully.";break;
            case 2:msg="The system cannot find the file specified.";break;
            case 3:msg="The system cannot find the path specified.";break;
            case 5:msg="Access is denied.";break;
            case 6:msg="The handle is invalid.";break;
            case 87:msg="The parameter is incorrect.";break;
            case 126:msg="The specified module could not be found.";break;
            default:return failure(317);
        }
        msg+="\r\n";
    }
    if (!(flags&FORMAT_MESSAGE_IGNORE_INSERTS)) {
        std::string text;
        for (size_t i=0;i<msg.size();++i) {
            if (msg[i]!='%' || i+1==msg.size()) { text+=msg[i]; continue; }
            char c=msg[++i];
            if (c=='0') break;
            if (c=='n') { text+="\r\n"; continue; }
            if (c<'1' || c>'9') { text+=c; continue; }
            unsigned index=c-'0';
            if (isdigit((unsigned char)msg[i+1])) index=index*10+msg[++i]-'0';
            if (!args || index>32) return failure(87);
            auto value=reinterpret_cast<DWORD_PTR*>(args)[index-1];
            std::string spec="s";
            if (msg[i+1]=='!') {
                auto end=msg.find('!',i+2);
                if (end==msg.npos) return failure(87);
                spec=msg.substr(i+2,end-i-2); i=end;
            }
            if (spec=="s" && value) text+=reinterpret_cast<const char*>(value);
            else if (spec=="d") text+=std::to_string(LONG(value));
            else if (spec=="u") text+=std::to_string(DWORD(value));
            else return failure(87);
        }
        msg.swap(text);
    }
    if (flags&FORMAT_MESSAGE_ALLOCATE_BUFFER) {
        auto b=static_cast<char*>(calloc(std::max<size_t>(cap,msg.size()+1),1));
        if (!b) return failure(8);
        *reinterpret_cast<char**>(dst)=b;
        dst=b;
    } else if (cap<=msg.size()) return failure(122);
    memcpy(dst,msg.c_str(),msg.size()+1);
    return DWORD(msg.size());
}
#endif
