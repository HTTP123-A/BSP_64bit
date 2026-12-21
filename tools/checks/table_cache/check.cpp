#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#undef small
#include "vm.inc"

using std::string;
namespace fs=std::filesystem;
using Clock=std::chrono::steady_clock;
double ms(Clock::time_point t){return std::chrono::duration<double,std::milli>(Clock::now()-t).count();}
void check(bool ok){if(!ok)throw std::runtime_error("invalid data or mismatch");}
fs::path root;
int mode=-1;
bool cached=false;
string readfile(fs::path p){
 std::ifstream in(p,std::ios::binary|std::ios::ate);check(bool(in));
 auto n=in.tellg();check(n>=0 && n<100000000);
 string s((size_t)n,0);in.seekg(0);check(bool(in.read(s.data(),n)));return s;
}
int load(lua_State*L,const string&s,const char*name){
 check(s.empty()||s[0]!=27);
 return (cached ? luaL_loadbuffer : loadSource)(L,s.data(),s.size(),name);
}
int includeFile(lua_State*L){
 string p=luaL_checkstring(L,1);
 for(char&c:p){if(c=='\\')c='/';c=(char)tolower((unsigned char)c);}
 if(p!="gamemode.lua"&&p!="unlocks.lua"&&
   (p.find("scripts/datatables/")!=0||p.find("..")!=string::npos||p.find(':')!=string::npos))
   return luaL_error(L,"unsupported include");
 if(load(L,readfile(root/p),p.c_str())||lua_pcall(L,0,0,0))return lua_error(L);
 if(p=="gamemode.lua"&&mode>=0){lua_pushinteger(L,mode);lua_setglobal(L,"GameMode");}
 return 0;
}
int missing(lua_State*L){return luaL_error(L,"missing global %s",lua_tostring(L,2));}
void run(lua_State*L,const string&s){
 if(load(L,s,"setup")||lua_pcall(L,0,0,0))throw std::runtime_error(lua_tostring(L,-1));
}
struct State{
 lua_State*L=lua_newstate(1,nullptr);
 State(){
  lua_register(L,"DoFile",(unsigned)includeFile);
  lua_register(L,"next",(unsigned)luaB_next);
  lua_register(L,"type",(unsigned)luaB_type);
  lua_register(L,"tonumber",(unsigned)luaB_tonumber);
  lua_register(L,"tostring",(unsigned)luaB_tostring);
  lua_register(L,"setmetatable",(unsigned)luaB_setmetatable);
  lua_register(L,"missing",(unsigned)missing);
  lua_pushcfunction(L,(unsigned)luaB_next);lua_pushcclosure(L,(unsigned)luaB_pairs,1);lua_setglobal(L,"pairs");
  lua_pushcfunction(L,(unsigned)ipairsaux);lua_pushcclosure(L,(unsigned)luaB_ipairs,1);lua_setglobal(L,"ipairs");
  lua_pushvalue(L,LUA_GLOBALSINDEX);lua_setglobal(L,"_G");
  run(L,"PC=true XENON=false X360COMP=false math={pi=3.141592653589793} table={}");
  lua_getglobal(L,"math");
#define ADDM(x) lua_pushcfunction(L,(unsigned)math_##x);lua_setfield(L,-2,#x)
  ADDM(cos);ADDM(rad);ADDM(sqrt);ADDM(pow);ADDM(sin);ADDM(abs);ADDM(floor);
#undef ADDM
  lua_pop(L,1);
  lua_getglobal(L,"table");lua_pushcfunction(L,(unsigned)getn);lua_setfield(L,-2,"getn");
  lua_pushcfunction(L,(unsigned)tinsert);lua_setfield(L,-2,"insert");lua_pop(L,1);
  run(L,readfile(root/"scripts/fundamentals.lua"));
  run(L,readfile(root/"scripts/global/luamw_init.lua"));
  lua_gc(L,LUA_GCCOLLECT,0);
 }
 ~State(){lua_close(L);}
};
struct Snapshot {
 string bytes;
 template<class T> void put(T v) { bytes.append((char*)&v,sizeof v); }
 void value(lua_State* L,int index) {
  int type=lua_type(L,index);
  put(type);
  switch(type) {
   case LUA_TNUMBER: put(lua_tonumber(L,index)); break;
   case LUA_TBOOLEAN: put(lua_toboolean(L,index)); break;
   case LUA_TSTRING: {
    size_t n;
    const char* s=lua_tolstring(L,index,&n);
    put(n); bytes.append(s,n); break;
   }
   case LUA_TTABLE: {
    check(lua_checkstack(L,4));
    int top=lua_gettop(L);
    lua_pushnil(L);
    while(lua_next(L,top)) {
     value(L,-2);
     value(L,-1);
     lua_pop(L,1);
    }
    put(LUA_TNONE);
    break;
   }
   default: check(false);
  }
 }
};

string measure(const char* file,const char* global,bool useCache,double& elapsed) {
 cached=useCache;
 State state;
 auto L=state.L;
 lua_pushinteger(L,mode);
 lua_setglobal(L,"GameMode");
 string name=string("scripts/datatables/autoload/")+file+".lua";
 auto start=Clock::now();
 if(load(L,readfile(root/name),name.c_str()) || lua_pcall(L,0,0,0))
  throw std::runtime_error(lua_tostring(L,-1));
 elapsed=ms(start);
 lua_getglobal(L,global);
 check(lua_istable(L,-1));
 Snapshot result;
 result.value(L,-1);
 return result.bytes;
}

void faults() {
 cached=true;
 State state;
 auto L=state.L;
 const char* name="vehicleclasses.lua";
 auto runFault=[&](int m,int expected) {
  lua_pushinteger(L,m);
  lua_setglobal(L,"GameMode");
  string source="return "+std::to_string(expected);
  check(!load(L,source,name) && !lua_pcall(L,0,1,0));
  check(lua_tointeger(L,-1)==expected);
  lua_pop(L,1);
 };
 runFault(0,7);
 fs::path dir=fs::path(getenv("LOCALAPPDATA"))/"BSP-TableCache";
 auto path=fs::directory_iterator(dir)->path();
 string first=readfile(path);
 runFault(0,8);
 string good=readfile(path);
 check(first!=good);
 for(int fault=0;fault<4;++fault) {
  string bad=good;
  if(fault==0) bad.resize(bad.size()/2);
  if(fault==1) bad[32]++;
  if(fault==2) bad.back()++;
  if(fault==3) {
   runFault(1,8);
   for(auto& entry:fs::directory_iterator(dir))
    if(entry.path()!=path) bad=readfile(entry.path());
   check(bad!=good);
  }
  std::ofstream(path,std::ios::binary).write(bad.data(),bad.size());
  runFault(0,8);
  check(readfile(path)==good);
 }
}

int main(int argc,char** argv) {
 SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
 try {
  check(argc==2);
  root=argv[1];
  faults();
  const char* files[]={"vehicleclasses","effects","deviceclasses","bulletclasses"};
  const char* globals[]={"VehicleClass","Effects","DeviceClass","Bullets"};
  for(mode=0;mode<=1;++mode) for(int i=0;i<4;++i) {
   double a,b;
   auto original=measure(files[i],globals[i],false,a);
   check(original==measure(files[i],globals[i],true,b));
   fs::path dir=fs::path(getenv("LOCALAPPDATA"))/"BSP-TableCache";
   std::map<fs::path,fs::file_time_type> stamps;
   for(auto& e:fs::directory_iterator(dir)) stamps[e.path()]=e.last_write_time();
   const unsigned expectedFiles[] = {1,2,4,6};
   check(stamps.size()==2+6*mode+expectedFiles[i]);
   for(int trial=0;trial<3;++trial) {
    check(original==measure(files[i],globals[i],false,a));
    check(original==measure(files[i],globals[i],true,b));
    for(auto& e:fs::directory_iterator(dir)) check(stamps.at(e.path())==e.last_write_time());
    printf("%d %s %.3f %.3f\n",mode,files[i],a,b);
   }
  }
 } catch(const std::exception& e) {
  fprintf(stderr,"%s\n",e.what());
  return 1;
 }
}
