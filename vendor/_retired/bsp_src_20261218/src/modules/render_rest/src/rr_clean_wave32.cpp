// 32-bit adapters for the wave_scene_water batch.
#include "rr_clean_scene.h"
#include "rr_clean_water.h"
#include "rr_clean_wave.h"
#include "rr_clean_terrain.h"
namespace rr_clean {
static __declspec(naked) float __cdecl game_sqrt(float) {
    __asm fld dword ptr [esp+4]
    __asm mov eax, 0xbf7030
    __asm call eax
    __asm ret
}
template<int PC> static float game_vector_length(Vec3 v) {
    return game_sqrt(length_squared<PC>(v));
}
}
namespace {
using namespace rr_clean;
using U=std::uint32_t;
static_assert(sizeof(void*)==4);
template<int PC> struct GameHost {
    unsigned char tile_result = 0;
    friend float water_floor(GameHost&,float x) {
        return static_cast<float>(reinterpret_cast<double(__cdecl*)(double)>(0xbf85b0)(x));
    }
    template<class T> static T& at(U a){return *reinterpret_cast<T*>(a);}
    template<class R,class... Args> static R method(U address,U self,Args... args){
        return reinterpret_cast<R(__thiscall*)(void*,Args...)>(address)(reinterpret_cast<void*>(self),args...);
    }
    auto& node(U a){return at<SceneNode>(a);}
    auto& node(U a,int i){return at<TerrainNode>(a+20*i);}
    auto& group(U a){return at<Group>(a);}
    auto& context(U a){return at<RenderContext>(a);}
    auto& world(U a){return at<WaterWorld>(a);}
    auto& field(U a){return at<WaveField>(a);}
    auto& grid(U a){return at<HeightGrid>(a);}
    auto& cell(U a,U i){return at<HeightCell>(a+8*i);}
    auto& region(U a,U i){return at<Region>(a+48*i);}
    U pixel(U a){return at<unsigned char>(a);}
    void invalid_grid_index(){reinterpret_cast<void(__cdecl*)()>(0xbf6713)();}
    float scale_floor(){return at<float>(0xd7a218);}
    float depth_floor(){return at<float>(0xd7a238);}
    float cutoff_limit(){return at<float>(0xd7a24c);}
    float view_scale(U a){return at<float>(a+0x4c);}
    U camera_mask(U a){return at<U>(a+0x19c);}
    U bounds(U obj){return method<U>(at<U>(at<U>(obj)+0x48),obj);}
    U classify(U camera,U bounds){return method<U>(0xb71530,camera,bounds);}
    U view_projection(U view){return method<U>(0xb70490,view);}
    void transform(U bounds,Sphere& out,U matrix){method<void>(0x7c1180,bounds,&out,matrix);}
    void render(U obj,U context,float first,float second,U flags){
        const U target=at<U>(at<U>(obj)+0x20);
        if(target==0xb6d990) node_render_children<PC>(*this,obj,context,first,second,flags);
        else if(target==0xb8ef10) group_render<PC>(*this,obj,context,first,second,flags);
        else method<void>(target,obj,context,first,second,flags);
    }
    auto& job(U a){return at<WaveJob>(a);}
    auto& owner(U a){return at<WaveOwner>(a);}
    auto& spectrum(U a){return at<Spectrum>(a);}
    void virtual_step(U a,U offset,float x){method<void>(at<U>(at<U>(a)+offset),a,x);}
    void virtual_action(U a,U offset){method<void>(at<U>(at<U>(a)+offset),a);}
    void update_owner(U a){method<void>(0x414db0,a);}
    void copy_fields(U a,U b){reinterpret_cast<void(__fastcall*)(U,U)>(0xb63d50)(a,b);}
    void step_8759b0(U a,float x){method<void>(0x8759b0,a,x);}
    void step_b95d30(U a,float x){method<void>(0xb95d30,a,x);}
    auto& tiles(U a){return at<TileTable>(a);}
    U tile(U a,U i){return at<U>(a+4*i);}
    bool intersect_tile(U tile,const Vec3& start,const Vec3& end,Vec3& hit){
        tile_result=method<unsigned char>(0xadf1b0,tile,&start,&end,&hit);
        return tile_result!=0;
    }
};

volatile long calls[14];
#define ENTER_STUB(offsetBytes) __asm push ebp \
    __asm mov ebp, esp \
    __asm push eax \
    __asm sub esp, 8 \
    __asm fnstcw word ptr [ebp-8] \
    __asm stmxcsr [ebp-12] \
    __asm mov eax, [ebp-12] \
    __asm and eax, 0ffc0h \
    __asm cmp eax, 01f80h \
    __asm jne fallback \
    __asm movzx eax, word ptr [ebp-8] \
    __asm and eax, 01f3fh \
    __asm cmp eax, 003fh \
    __asm je ready \
    __asm cmp eax, 023fh \
    __asm jne fallback \
    __asm ready: \
    __asm inc dword ptr [calls+offsetBytes]
#define EXIT_STUB(popBytes,lifted) __asm mov esp, ebp \
    __asm pop ebp \
    __asm ret popBytes \
    __asm fallback: \
    __asm mov eax, [ebp-4] \
    __asm mov esp, ebp \
    __asm pop ebp \
    __asm jmp lifted
#define SAVE_XMM __asm sub esp, 128 \
    __asm movups [esp+0], xmm0 \
    __asm movups [esp+16], xmm1 \
    __asm movups [esp+32], xmm2 \
    __asm movups [esp+48], xmm3 \
    __asm movups [esp+64], xmm4 \
    __asm movups [esp+80], xmm5 \
    __asm movups [esp+96], xmm6 \
    __asm movups [esp+112], xmm7
#define RESTORE_XMM __asm movups xmm0, [esp+0] \
    __asm movups xmm1, [esp+16] \
    __asm movups xmm2, [esp+32] \
    __asm movups xmm3, [esp+48] \
    __asm movups xmm4, [esp+64] \
    __asm movups xmm5, [esp+80] \
    __asm movups xmm6, [esp+96] \
    __asm movups xmm7, [esp+112] \
    __asm add esp, 128

// 0x8750A0
extern "C" void __stdcall rr32_l_8750a0(U);
template<int PC> void __fastcall Wave1Body(U self,U,U job) {
    GameHost<PC> h;
    step_job_wave1(h,job,h.template at<float>(0xd0de84));
}
static void __fastcall Wave1PC24(U self,U unused,U job) { return Wave1Body<0>(self,unused,job); }
static void __fastcall Wave1PC53(U self,U unused,U job) { return Wave1Body<1>(self,unused,job); }
static __declspec(naked) void Wave1Stub() {
    ENTER_STUB(0)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call Wave1PC24
        jmp done
        precision53:
        call Wave1PC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(4,rr32_l_8750a0)
}

// 0x874FE0
extern "C" void __stdcall rr32_l_874fe0(U);
template<int PC> void __fastcall Wave3Body(U self,U,U job) {
    GameHost<PC> h;
    step_job_wave3(h,job,h.template at<float>(0xd0de84));
}
static void __fastcall Wave3PC24(U self,U unused,U job) { return Wave3Body<0>(self,unused,job); }
static void __fastcall Wave3PC53(U self,U unused,U job) { return Wave3Body<1>(self,unused,job); }
static __declspec(naked) void Wave3Stub() {
    ENTER_STUB(4)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call Wave3PC24
        jmp done
        precision53:
        call Wave3PC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(4,rr32_l_874fe0)
}

// 0x875B90
extern "C" void __stdcall rr32_l_875b90(U);
template<int PC> void __fastcall Wave2Body(U self,U,U job) {
    GameHost<PC> h;
    step_job_wave2(h,job,h.template at<float>(0xd0de84));
}
static void __fastcall Wave2PC24(U self,U unused,U job) { return Wave2Body<0>(self,unused,job); }
static void __fastcall Wave2PC53(U self,U unused,U job) { return Wave2Body<1>(self,unused,job); }
static __declspec(naked) void Wave2Stub() {
    ENTER_STUB(8)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call Wave2PC24
        jmp done
        precision53:
        call Wave2PC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(4,rr32_l_875b90)
}

// 0xB8EF10
extern "C" void __stdcall rr32_l_b8ef10(U,U,U,U);
template<int PC> void __fastcall GroupRenderBody(U self,U,U context,float first,float second,U flags) {
    GameHost<PC> h;
    group_render<PC>(h,self,context,first,second,flags);
}
static void __fastcall GroupRenderPC24(U self,U unused,U context,float first,float second,U flags) { return GroupRenderBody<0>(self,unused,context,first,second,flags); }
static void __fastcall GroupRenderPC53(U self,U unused,U context,float first,float second,U flags) { return GroupRenderBody<1>(self,unused,context,first,second,flags); }
static __declspec(naked) void GroupRenderStub() {
    ENTER_STUB(12)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+20]
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call GroupRenderPC24
        jmp done
        precision53:
        call GroupRenderPC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(16,rr32_l_b8ef10)
}

// 0xB6D990
extern "C" void __stdcall rr32_l_b6d990(U,U,U,U);
template<int PC> void __fastcall ChildrenBody(U self,U,U context,float first,float second,U flags) {
    GameHost<PC> h;
    node_render_children<PC>(h,self,context,first,second,flags);
}
static void __fastcall ChildrenPC24(U self,U unused,U context,float first,float second,U flags) { return ChildrenBody<0>(self,unused,context,first,second,flags); }
static void __fastcall ChildrenPC53(U self,U unused,U context,float first,float second,U flags) { return ChildrenBody<1>(self,unused,context,first,second,flags); }
static __declspec(naked) void ChildrenStub() {
    ENTER_STUB(16)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+20]
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call ChildrenPC24
        jmp done
        precision53:
        call ChildrenPC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(16,rr32_l_b6d990)
}

// 0xB7C6D0
extern "C" void __stdcall rr32_l_b7c6d0(U);
template<int PC> U __fastcall TypeBody(U self,U,U type) {
    GameHost<PC> h;
    return 0x1090100u + static_cast<U>(directional_light_is_type(h.template at<TypeTable>(0x109019c),type));
}
static U __fastcall TypePC24(U self,U unused,U type) { return TypeBody<0>(self,unused,type); }
static U __fastcall TypePC53(U self,U unused,U type) { return TypeBody<1>(self,unused,type); }
static __declspec(naked) void TypeStub() {
    ENTER_STUB(20)
    SAVE_XMM
    __asm {
        push edx
    }
    __asm {
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call TypePC24
        jmp done
        precision53:
        call TypePC53
        done:
        pop edx
        mov ecx, [ebp+8]
    }
    RESTORE_XMM
    EXIT_STUB(4,rr32_l_b7c6d0)
}

// 0x78CF20
extern "C" void __stdcall rr32_l_78cf20(U,U);
template<int PC> float __fastcall WorldHeightBody(U self,U,float x,float z) {
    GameHost<PC> h;
    return world_water_height<PC>(h,self,x,z);
}
static float __fastcall WorldHeightPC24(U self,U unused,float x,float z) { return WorldHeightBody<0>(self,unused,x,z); }
static float __fastcall WorldHeightPC53(U self,U unused,float x,float z) { return WorldHeightBody<1>(self,unused,x,z); }
static __declspec(naked) void WorldHeightStub() {
    ENTER_STUB(24)
    __asm {
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call WorldHeightPC24
        jmp done
        precision53:
        call WorldHeightPC53
        done:
    }
    __asm fstp dword ptr [ebp-8]
    __asm fld dword ptr [ebp-8]
    EXIT_STUB(8,rr32_l_78cf20)
}

// 0x78C890
extern "C" void __stdcall rr32_l_78c890(U,U);
template<int PC> float __fastcall HeightBody(U self,U,float x,float z) {
    GameHost<PC> h;
    return sample_height<PC>(h,self,x,z);
}
static float __fastcall HeightPC24(U self,U unused,float x,float z) { return HeightBody<0>(self,unused,x,z); }
static float __fastcall HeightPC53(U self,U unused,float x,float z) { return HeightBody<1>(self,unused,x,z); }
static __declspec(naked) void HeightStub() {
    ENTER_STUB(28)
    __asm {
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call HeightPC24
        jmp done
        precision53:
        call HeightPC53
        done:
    }
    __asm fstp dword ptr [ebp-8]
    __asm fld dword ptr [ebp-8]
    EXIT_STUB(8,rr32_l_78c890)
}

// 0xB960C0
extern "C" void __stdcall rr32_l_b960c0(U,U);
template<int PC> float __fastcall GridBody(U self,U,float x,float z) {
    GameHost<PC> h;
    return sample_grid<PC>(h,self,x,z);
}
static float __fastcall GridPC24(U self,U unused,float x,float z) { return GridBody<0>(self,unused,x,z); }
static float __fastcall GridPC53(U self,U unused,float x,float z) { return GridBody<1>(self,unused,x,z); }
static __declspec(naked) void GridStub() {
    ENTER_STUB(32)
    __asm {
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call GridPC24
        jmp done
        precision53:
        call GridPC53
        done:
    }
    __asm fstp dword ptr [ebp-8]
    __asm fld dword ptr [ebp-8]
    EXIT_STUB(8,rr32_l_b960c0)
}

// 0xB9CF50
extern "C" void __stdcall rr32_l_b9cf50(U,U);
template<int PC> float __fastcall CoverageBody(U self,U,float x,float z) {
    GameHost<PC> h;
    return coverage_mask<PC>(h,self,x,z);
}
static float __fastcall CoveragePC24(U self,U unused,float x,float z) { return CoverageBody<0>(self,unused,x,z); }
static float __fastcall CoveragePC53(U self,U unused,float x,float z) { return CoverageBody<1>(self,unused,x,z); }
static __declspec(naked) void CoverageStub() {
    ENTER_STUB(36)
    __asm {
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call CoveragePC24
        jmp done
        precision53:
        call CoveragePC53
        done:
    }
    __asm fstp dword ptr [ebp-8]
    __asm fld dword ptr [ebp-8]
    EXIT_STUB(8,rr32_l_b9cf50)
}

// 0xB9A990
extern "C" void __stdcall rr32_l_b9a990(U,U,U,U,U);
template<int PC> void __fastcall QuadBody(U self,U,U a,U b,U c,U d,float t) {
    GameHost<PC> h;
    average_quad<PC>(h.template at<OceanVertex>(self),h.template at<OceanVertex>(a),h.template at<OceanVertex>(b),h.template at<OceanVertex>(c),h.template at<OceanVertex>(d),t,game_vector_length<PC>);
}
static void __fastcall QuadPC24(U self,U unused,U a,U b,U c,U d,float t) { return QuadBody<0>(self,unused,a,b,c,d,t); }
static void __fastcall QuadPC53(U self,U unused,U a,U b,U c,U d,float t) { return QuadBody<1>(self,unused,a,b,c,d,t); }
static __declspec(naked) void QuadStub() {
    ENTER_STUB(40)
    __asm {
        push dword ptr [ebp+24]
        push dword ptr [ebp+20]
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call QuadPC24
        jmp done
        precision53:
        call QuadPC53
        done:
    }
    EXIT_STUB(20,rr32_l_b9a990)
}

// 0xB96C80
extern "C" void __stdcall rr32_l_b96c80(U);
template<int PC> void __fastcall StepBody(U self,U,float t) {
    GameHost<PC> h;
    spectrum_step_slot(h,self,t);
}
static void __fastcall StepPC24(U self,U unused,float t) { return StepBody<0>(self,unused,t); }
static void __fastcall StepPC53(U self,U unused,float t) { return StepBody<1>(self,unused,t); }
static __declspec(naked) void StepStub() {
    ENTER_STUB(44)
    SAVE_XMM
    __asm {
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call StepPC24
        jmp done
        precision53:
        call StepPC53
        done:
    }
    RESTORE_XMM
    EXIT_STUB(4,rr32_l_b96c80)
}

// 0xAE9D80
extern "C" void __stdcall rr32_l_ae9d80(U,U,U,U,U,U);
template<int PC> int __fastcall WalkBody(U self,U,int index,float x0,float z0,float x1,float z1,U ray) {
    GameHost<PC> h;
    return walk_node<PC>(h,h.template at<TerrainTree>(self),index,x0,z0,x1,z1,h.template at<TerrainRay>(ray));
}
static int __fastcall WalkPC24(U self,U unused,int index,float x0,float z0,float x1,float z1,U ray) { return WalkBody<0>(self,unused,index,x0,z0,x1,z1,ray); }
static int __fastcall WalkPC53(U self,U unused,int index,float x0,float z0,float x1,float z1,U ray) { return WalkBody<1>(self,unused,index,x0,z0,x1,z1,ray); }
static __declspec(naked) void WalkStub() {
    ENTER_STUB(48)
    __asm {
        push dword ptr [ebp+28]
        push dword ptr [ebp+24]
        push dword ptr [ebp+20]
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call WalkPC24
        jmp done
        precision53:
        call WalkPC53
        done:
    }
    EXIT_STUB(24,rr32_l_ae9d80)
}

// 0xAE9BD0
extern "C" void __stdcall rr32_l_ae9bd0(U,U,U,U,U);
template<int PC> U __fastcall LeafBody(U self,U,int x,int z,U a,U b,U hit) {
    GameHost<PC> h;
    walk_leaf<PC>(h,h.template at<TerrainTree>(self),x,z,h.template at<Vec3>(a),h.template at<Vec3>(b),h.template at<Vec3>(hit)); return h.tile_result;
}
static U __fastcall LeafPC24(U self,U unused,int x,int z,U a,U b,U hit) { return LeafBody<0>(self,unused,x,z,a,b,hit); }
static U __fastcall LeafPC53(U self,U unused,int x,int z,U a,U b,U hit) { return LeafBody<1>(self,unused,x,z,a,b,hit); }
static __declspec(naked) void LeafStub() {
    ENTER_STUB(52)
    __asm {
        push dword ptr [ebp+24]
        push dword ptr [ebp+20]
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        test eax, 0200h
        jnz precision53
        call LeafPC24
        jmp done
        precision53:
        call LeafPC53
        done:
    }
    EXIT_STUB(20,rr32_l_ae9bd0)
}
}
extern "C" void* rr_clean_wave_entry(unsigned va,volatile long** counter) {
    switch(va) {
    case 0x8750a0: *counter=&calls[0]; return reinterpret_cast<void*>(&Wave1Stub);
    case 0x874fe0: *counter=&calls[1]; return reinterpret_cast<void*>(&Wave3Stub);
    case 0x875b90: *counter=&calls[2]; return reinterpret_cast<void*>(&Wave2Stub);
    case 0xb8ef10: *counter=&calls[3]; return reinterpret_cast<void*>(&GroupRenderStub);
    case 0xb6d990: *counter=&calls[4]; return reinterpret_cast<void*>(&ChildrenStub);
    case 0xb7c6d0: *counter=&calls[5]; return reinterpret_cast<void*>(&TypeStub);
    case 0x78cf20: *counter=&calls[6]; return reinterpret_cast<void*>(&WorldHeightStub);
    case 0x78c890: *counter=&calls[7]; return reinterpret_cast<void*>(&HeightStub);
    case 0xb960c0: *counter=&calls[8]; return reinterpret_cast<void*>(&GridStub);
    case 0xb9cf50: *counter=&calls[9]; return reinterpret_cast<void*>(&CoverageStub);
    case 0xb9a990: *counter=&calls[10]; return reinterpret_cast<void*>(&QuadStub);
    case 0xb96c80: *counter=&calls[11]; return reinterpret_cast<void*>(&StepStub);
    case 0xae9d80: *counter=&calls[12]; return reinterpret_cast<void*>(&WalkStub);
    case 0xae9bd0: *counter=&calls[13]; return reinterpret_cast<void*>(&LeafStub);
    default: return nullptr;
    }
}
