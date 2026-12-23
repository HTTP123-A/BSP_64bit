// Link the import units without loading an image or running guest code.
#include "../imp.h"
#include <algorithm>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>
#include <thread>
#ifdef __linux__
#include <sys/mman.h>
#else
#include "../../runtime/quit.h"
#endif

namespace x32 {
static Imp* head;
Imp::Imp(const char* d, const char* n, Fn f) : dll(d), name(n), fn(f), next(head) { head = this; }
static u32 base, used, error;
static std::map<u32,u32> sizes;
static std::map<u32,std::pair<std::string,void*>> objects;
static u32 token = 0xe0000000;
u32 obj_new(const char* type, void* p) { objects[++token] = {type,p}; return token; }
void* obj_get(u32 t, const char* type) {
    auto i = objects.find(t);
    return i != objects.end() && i->second.first == type ? i->second.second : nullptr;
}
void obj_del(u32 t) { objects.erase(t); }
u32 ga(const void* p) { if (uintptr_t(p) > UINT32_MAX) std::exit(2); return h32(p); }
u32 gmalloc(u32 n, bool zero) {
    if (n > 65536 - used) std::exit(2);
    u32 p = base + used;
    used += (n + 15) & ~15u;
    sizes[p] = n;
    if (zero) memset(gp(p), 0, n);
    return p;
}
void gfree(u32 p) { sizes.erase(p); }
u32 gsize(u32 p) { return sizes.at(p); }
u32 grealloc(u32 p,u32 n,bool z) {
    auto q = gmalloc(n,z);
    memcpy(gp(q),gp(p),std::min(gsize(p),n));
    gfree(p);
    return q;
}
u32 gstr(const char* s) { auto p = gmalloc(u32(strlen(s)+1)); memcpy(gp(p),s,gsize(p)); return p; }
void set_err(u32 e) { error = e; }
u32 get_err() { return error; }
void glog(const char*,...) {}
[[noreturn]] void gstop(Cpu*,const char*,...) { std::exit(2); }
[[noreturn]] void quit_all(u32,const char*) { std::exit(2); }
[[noreturn]] void quit_park() { std::exit(2); }
volatile LONG g_quit;
#ifdef __linux__
thread_local bool t_low;
#else
__declspec(thread) bool t_low;
#endif
u32 gpages(u32,u32,bool,u32) { std::exit(2); }
bool gpages_free(u32) { std::exit(2); }
int gpages_at(u32,u32&,u32&) { std::exit(2); }
u32 gcall(Cpu&,u32,std::initializer_list<u32>,u32,u32) { std::exit(2); }
Cpu* cur() { std::exit(2); }
u32 import_address(const char*,const char*) { std::exit(2); }
const std::wstring& game_dir() { static std::wstring d = L"C:\\game"; return d; }
const std::wstring& overlay_dir() { static std::wstring d = L"imp_k32_profile"; return d; }
std::wstring path_map(const std::wstring& p,bool) { return overlay_dir() + L"/" + p; }
int live(const char*,int d) { return d; }
namespace input { void hold(bool) { std::exit(2); } }
}
using namespace x32;
static Imp& lookup(const char* dll,const char* name) {
    for (auto p = head; p; p = p->next)
        if (!strcmp(p->dll,dll) && !strcmp(p->name,name)) return *p;
    fprintf(stderr,"missing %s %s\n",dll,name);
    std::exit(2);
}
static std::string calls() {
    std::ostringstream answers;
    u32 sp = gmalloc(128,true);
    auto call = [&](const char* dll,const char* name,std::initializer_list<u32> args,bool handle=false) {
        Cpu c{};
        c.esp = sp;
        std::copy(args.begin(),args.end(),gp<u32>(sp+4));
        lookup(dll,name).fn(c);
        if (c.esp != sp+4+args.size()*4 || (handle && !c.eax)) std::exit(2);
        answers << dll << "." << name << " " << (handle ? 1u : c.eax) << "\n";
        return c.eax;
    };
    auto k = [&](const char* name,std::initializer_list<u32> args) { return call("kernel32",name,args); };
    k("GetCurrentProcess",{}); k("GetCurrentThread",{}); k("IsDebuggerPresent",{});
    k("SetLastError",{123}); k("GetLastError",{});
    k("GetModuleHandleA",{0});
    auto mod = call("kernel32","LoadLibraryA",{gstr("Kernel32.dll")},true);
    auto buf = gmalloc(256,true);
    k("GetModuleFileNameA",{mod,buf,256}); answers << gp<char>(buf) << "\n";
    k("FreeLibrary",{mod});
    k("LoadLibraryA",{gstr("absent.dll")}); k("GetLastError",{});
    auto heap = call("kernel32","GetProcessHeap",{},true);
    auto mem = call("kernel32","HeapAlloc",{heap,8,32},true);
    k("HeapSize",{heap,0,mem}); k("InterlockedIncrement",{mem});
    k("InterlockedExchangeAdd",{mem,9}); k("InterlockedDecrement",{mem});
    k("InterlockedExchange",{mem,42}); k("HeapFree",{heap,0,mem});
    k("InitializeCriticalSection",{buf}); k("EnterCriticalSection",{buf});
    k("TryEnterCriticalSection",{buf}); answers << m32(buf+8) << "\n";
    k("LeaveCriticalSection",{buf}); k("LeaveCriticalSection",{buf}); k("DeleteCriticalSection",{buf});
    k("MultiByteToWideChar",{65001,0,gstr("A\xc3\xa9"),~0u,buf,8});
    answers << m16(buf) << " " << m16(buf+2) << " " << m16(buf+4) << "\n";
    k("WideCharToMultiByte",{65001,0,buf,~0u,buf+32,16,0,0});
    answers << gp<char>(buf+32) << "\n";
    k("IsValidCodePage",{65001}); k("IsValidCodePage",{99999});
    k("MultiByteToWideChar",{65001,8,gstr("\xff"),1,buf,8}); k("GetLastError",{});
    k("MultiByteToWideChar",{1252,0,gstr("\x80"),~0u,buf,2});
    answers << m16(buf) << " " << m16(buf+2) << "\n";
    k("CompareStringA",{0x409,1,gstr("Abc"),3,gstr("abc"),3});
    k("LCMapStringA",{0x409,0x200,gstr("test"),~0u,buf,16});
    answers << gp<char>(buf) << "\n";
    k("GetStdHandle",{~9u}); k("GetStdHandle",{1}); k("GetLastError",{});
    k("GetVersionExA",{buf}); k("GetLastError",{});
    auto key = gstr("Software\\BSP_L2_Import_Test");
    call("advapi32","RegCreateKeyExA",{0x80000001,key,0,0,0,3,0,buf,0});
    u32 h = m32(buf), name = gstr("Test");
    m32(buf+4) = 123456;
    call("advapi32","RegSetValueExA",{h,name,0,4,buf+4,4});
    m32(buf+8)=1;
    for(int i=0;i<2;i++) call("advapi32","RegQueryValueExA",{h,gstr("test"),0,buf+12,buf+16,buf+8});
    answers << m32(buf+8) << " " << m32(buf+12) << " " << m32(buf+16) << "\n";
    call("advapi32","RegCloseKey",{h}); call("advapi32","RegDeleteKeyA",{0x80000001,key});
    memset(gp(buf),0,64);
    gp<u8>(buf)[5]=5;
    call("advapi32","AllocateAndInitializeSid",{buf,2,32,545,0,0,0,0,0,0,buf+8});
    auto sid=m32(buf+8);
    call("advapi32","GetLengthSid",{sid});
    call("advapi32","CopySid",{16,buf+16,sid});
    answers << m32(buf+16) << " " << m32(buf+20) << " " << m32(buf+24) << " " << m32(buf+28) << "\n";
    call("advapi32","FreeSid",{sid});
    call("advapi32","InitializeSecurityDescriptor",{buf,1});
    call("advapi32","SetSecurityDescriptorDacl",{buf,1,0,0});
    answers << m32(buf) << "\n";
    call("ole32","CoInitializeEx",{0,0}); call("ole32","CoUninitialize",{});
    call("powrprof","GetActivePwrScheme",{buf});
    call("ws2_32","#9",{0x1234});
    auto ev = call("ws2_32","WSACreateEvent",{},true);
    answers << WaitForSingleObject(h64(ev),0) << "\n";
    SetEvent(h64(ev));
    answers << WaitForSingleObject(h64(ev),0) << " " << WaitForSingleObject(h64(ev),0) << "\n";
    call("ws2_32","WSACloseEvent",{ev});
    auto sem=CreateSemaphoreA(nullptr,0,2,nullptr);
    if (!sem) std::exit(2);
    LONG prev=-1;
    answers << WaitForSingleObject(sem,0) << " " << ReleaseSemaphore(sem,2,&prev) << " " << prev << "\n";
    answers << ReleaseSemaphore(sem,1,nullptr) << " " << GetLastError() << "\n";
    for (int i=0;i<3;++i) answers << WaitForSingleObject(sem,0) << "\n";
    answers << CloseHandle(sem) << "\n";
    auto signal=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    if (!signal) std::exit(2);
    std::thread wake([signal] {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        if (!SetEvent(signal)) std::exit(2);
    });
    auto waited=WaitForSingleObject(signal,3000);
    wake.join();
    if (waited!=0 || WaitForSingleObject(signal,0)!=258) std::exit(2);
    answers << "auto-reset wake " << waited << " " << CloseHandle(signal) << "\n";
    call("xlive","#3",{2,1,6}); call("xlive","#27",{});
    call("xlive","#5262",{1});
    auto listener=call("xlive","#5270",{1,0},true);
    call("xlive","#651",{listener,0,buf,buf+4});
    call("xlive","#5251",{listener});
    call("xlive","#26",{gstr("127.0.0.1")}); call("xlive","#38",{0x1234});
    call("xlive","#40",{0x3412}); call("xlive","#75",{});
    return answers.str();
}
int main(int argc,char** argv) {
#ifndef __linux__
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    for (uintptr_t a=0x10000000; !base && a<0x70000000; a+=65536)
        base = h32(VirtualAlloc((void*)a,65536,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
#else
    base = ga(mmap(nullptr,65536,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT,-1,0));
#endif
    if (!base || argc!=2) return 2;
    auto actual = calls();
#ifndef __linux__
    if (!std::ifstream(argv[1],std::ios::binary)) {
        std::ofstream out(argv[1],std::ios::binary);
        out << actual;
        out.close();
        if (!out) return 2;
    }
#endif
    std::ifstream in(argv[1],std::ios::binary);
    std::string gold((std::istreambuf_iterator<char>(in)),{});
    if (gold.empty() || gold!=actual) { fprintf(stderr,"mismatch\n%s",actual.c_str()); return 1; }
    lookup("kernel32","GetCurrentThread").fn = [](Cpu& c) { c.eax=0; c.esp+=4; };
    auto bad = calls();
    auto pos = gold.find("GetCurrentThread 4294967294");
    if (bad==gold || pos==gold.npos) return 1;
    auto expected=gold;
    expected.replace(pos,strlen("GetCurrentThread 4294967294"),"GetCurrentThread 0");
    if (bad!=expected) return 1;
    printf("%zu answers PASS, GetCurrentThread plant CAUGHT\n",std::count(actual.begin(),actual.end(),'\n'));
}
