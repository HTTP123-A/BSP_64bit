#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <cmath>
#include <cassert>
#include <cstdint>
#include <cstdarg>
#include <cfloat>
#include <clocale>
#include <cctype>
#include <cstring>
#include <climits>
#include <emmintrin.h>
#define P32P(T) T*
#define P32
namespace vm {
struct lua_State; struct lua_Debug;
using u32=unsigned;
static int lua64_callC(lua_State* L,u32 f){return ((int(*)(lua_State*))f)(L);}
static void lua64_callhook(lua_State*,u32,lua_Debug*){abort();}
static unsigned live,peak;
static void* lua64_alloc(u32,void*,void*p,unsigned a,unsigned b){
 void*q=b?malloc(b):nullptr;
 if(b&&!q)abort();
 if(a&&b)memcpy(q,p,std::min(a,b));
 free(p);live+=b-a;peak=std::max(peak,live);return q;
}
[[noreturn]] static void lua64_stop(const char*){abort();}
static void lua64_unprotected(lua_State*,int){}
static const char* lua64_unprotected_text="Lua error outside of a protected call";
[[noreturn]] static void lua64_throw(lua_State*,int code){throw code;}
#define crt2008_pow(a,b,c) pow(a,b)
#define LUA_CORE
#define LUA_LIB
#define CRT2008_NO 1
#include "lua64/vm64_num.c"
#include "lua64/lapi.c"
#include "lua64/lcode.c"
#include "lua64/ldebug.c"
#include "lua64/ldo.c"
#include "lua64/ldump.c"
#include "lua64/lfunc.c"
#include "lua64/lgc.c"
#include "lua64/llex.c"
#include "lua64/lmem.c"
#include "lua64/lobject.c"
#include "lua64/lopcodes.c"
#include "lua64/lparser.c"
#include "lua64/lstate.c"
#include "lua64/lstring.c"
#include "lua64/ltable.c"
#include "lua64/ltm.c"
#include "lua64/lundump.c"
#include "lua64/lvm.c"
#include "lua64/lzio.c"
#include "lua64/lauxlib.c"
#include "lua64/lbaselib.c"
#include "lua64/lstrlib.c"
#include "lua64/ltablib.c"
#include "lua64/lmathlib.c"
struct lua_longjmp {};
static int luaD_rawrunprotected(lua_State*L,Pfunc f,void*ud){
 lua_longjmp j;auto old=L->errorJmp; L->errorJmp=&j;int rc=0;
 try{f(L,ud);}catch(int e){rc=e;} L->errorJmp=old;return rc;
}
static_assert(sizeof(TValue)==16 && sizeof(Node)==32 && sizeof(Table)==32 && sizeof(lua_State)==120);
}
using namespace vm;
