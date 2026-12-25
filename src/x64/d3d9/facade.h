// facade.h - what the translated exe sees of Direct3D 9: guest objects with guest vtables, backed by our own data and the record ring to the Direct3D 11
// renderer (ring.h). No d3d9.dll, no d3dx9, no dxvk: <d3d9.h> is used for its numbers and structs only. Guest block (16 bytes below 4 GB): +0 vtable, +4 host
// object (64 bit), +12 mark. Host objects live anywhere; only memory handed out by Lock lies below 4 GB.
#pragma once
#include "../runtime/guest.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d9.h>
#include <type_traits>
#include <vector>
namespace x32::gfx {
enum Kind : u32 { K_D3D, K_DEV, K_SC, K_TEX, K_CUBE, K_VOL3, K_SURF, K_VOL, K_VB, K_IB, K_DECL, K_VS, K_PS, K_QUERY, K_CTAB, K_BLOB, K_COUNT };
struct Dev;
struct Obj {                                       // pub = the count the game sees, priv = bindings of the device (a bound object stays alive)
    u32 g = 0; Kind kind; volatile LONG pub = 1, priv = 0; Dev* dev; Obj* owner = nullptr; bool devRef = false; u32 id = 0, at = 0, waits = 0; DWORD priority = 0;   // id = number in the ring, waits = place in the list of quiet resources + 1
    Obj(Kind k, Dev* d); virtual ~Obj();
};
struct Level {                                     // one mip level / cube face / volume level. mem = guest copy (while it may be locked), hi = the same bytes above 4 GB after a while
    u32 w = 0, h = 0, d = 1, pitch = 0, rows = 0, slice = 0, bytes = 0, mem = 0; u8* hi = nullptr; bool locked = false, readOnly = false; D3DBOX box{}; Obj* surf = nullptr;
    void layout(D3DFORMAT f, u32 w_, u32 h_, u32 d_); u8* hot(); void drop();   // hot: bytes in guest memory (made on first use, zeroed)
};
struct Surf : Obj { Level* lv; Level own; D3DSURFACE_DESC desc{}; u32 level = 0, face = 0; Surf(Dev* d) : Obj(K_SURF, d), lv(&own) {} ~Surf() override; };
struct Vol : Obj { Level* lv; D3DVOLUME_DESC desc{}; u32 level = 0; Vol(Dev* d) : Obj(K_VOL, d) {} };
struct Tex : Obj {
    u32 w, h, d, levels, faces; DWORD usage, lod = 0; D3DFORMAT fmt; D3DPOOL pool; std::vector<Level> lv; u32 lastLock = 0;   // lv[face * levels + level]
    Tex(Dev* dv, Kind k, u32 w_, u32 h_, u32 d_, u32 n, DWORD us, D3DFORMAT f, D3DPOOL p); ~Tex() override;
    Level* at(u32 face, u32 level) { return face < faces && level < levels ? &lv[face * levels + level] : nullptr; }
};
struct Buf : Obj {
    u32 bytes; DWORD usage, fvf = 0; D3DFORMAT fmt; D3DPOOL pool; u32 mem = 0, lastLock = 0; u8* hi = nullptr; struct Open { u32 tid, depth; std::vector<std::pair<u32, u32>> r; }; std::vector<Open> open;   // ranges locked for writing, per thread
    bool sent = false;   // the renderer has bytes of this buffer
    std::vector<std::pair<u32, u32>> spareRanges;   // Keep one empty range list between locks.
    Buf(Dev* d, Kind k, u32 n, DWORD u, D3DFORMAT f, D3DPOOL p); ~Buf() override;
};
struct Decl : Obj { std::vector<D3DVERTEXELEMENT9> el; Decl(Dev* d) : Obj(K_DECL, d) {} };
struct Shader : Obj { std::vector<u32> code; Shader(Dev* d, Kind k) : Obj(k, d) {} };
struct Query : Obj { D3DQUERYTYPE type; Query(Dev* d, D3DQUERYTYPE t) : Obj(K_QUERY, d), type(t) {} };
struct Direct3D : Obj { Direct3D() : Obj(K_D3D, nullptr) {} };
struct Chain : Obj { Chain(Dev* d) : Obj(K_SC, d) {} };
struct GPresent { u32 w, h, fmt, count, ms, msq, swap, wnd, windowed, autods, dsfmt, flags, hz, interval; };
struct GRect { s32 pitch; u32 bits; }; struct GBox { s32 pitch, slice; u32 bits; };
struct Dev : Obj {
    Direct3D* d3d; GPresent pp{}; u32 adapter = 0, focus = 0, flags = 0; Chain* sc = nullptr; Surf *bb = nullptr, *autoDS = nullptr, *rt[4]{}, *ds = nullptr;
    Obj* tex[21]{}; Buf *vb[16]{}, *ib = nullptr; Decl* decl = nullptr; Shader *vs = nullptr, *ps = nullptr; bool cursor = false; D3DGAMMARAMP gamma{};
    u32 rs[256]{}, rsKnown[8]{}, ss[21][16]{}; u16 ssKnown[21]{};   // the filter of unchanged states in front of the ring
    Dev(Direct3D* d) : Obj(K_DEV, nullptr), d3d(d) { dev = this; } ~Dev() override;
};
// ---- objects (objects.cpp)
u32 handle(Obj* o);                                // guest address (0 -> 0)
Obj* object(u32 g, u32 kinds);                     // 0 -> null; stops the program when g is no object of one of these kinds (bit mask of 1 << Kind)
u32 add_ref(Obj* o); u32 release(Obj* o); void bind(Obj* o); void unbind(Obj* o); void hold_dev(Obj* o);
template <class T> void set_bound(T*& slot, T* v) { if (slot == v) return; bind(v); T* old = slot; slot = v; unbind(old); }
Tex* new_texture(Dev* d, Kind k, u32 w, u32 h, u32 dp, u32 levels, DWORD usage, D3DFORMAT f, D3DPOOL p);
HRESULT lock_level(Level* l, D3DFORMAT f, const D3DBOX* b, DWORD flags, u32& bits); void fill_level(Tex* t, u32 face, u32 level, const u8* packed);   // a loaded picture: bytes go above 4 GB and to the renderer, no guest memory
void unlock_level(Obj* tex_or_surf, u32 face, u32 level, Level* l);
void format_size(D3DFORMAT f, u32& bytes, u32& block);             // bytes per pixel or per 4x4 block; block = 1 or 4
void copy(Surf* from, const RECT* r, Surf* to, s32 x, s32 y);   // our own bytes, same format
u32 surf_id(Surf* s); void objects_frame(); void recreate(); extern u32 g_frame; extern volatile LONG64 g_low, g_high;   // bytes of resources below / above 4 GB
// ---- one lock for everything: loader threads create and fill resources while the render thread draws
struct Lock { Lock(); ~Lock(); };
// ---- vtables (facade.cpp). Every slot exists with the right number of stack words; what the exe never calls logs once and fails
u32 vtable(Kind k); int cfg(const char* key, int def);             // boot\d3d9.ini [d3d9]
template <class T> struct Kinds { static constexpr u32 m = 0; };
#define KIND(T, v) template <> struct Kinds<T> { static constexpr u32 m = v; };
KIND(Obj, (1u << K_TEX) | (1u << K_CUBE) | (1u << K_VOL3)) KIND(Surf, 1u << K_SURF) KIND(Vol, 1u << K_VOL) KIND(Tex, (1u << K_TEX) | (1u << K_CUBE) | (1u << K_VOL3)) KIND(Buf, (1u << K_VB) | (1u << K_IB)) KIND(Decl, 1u << K_DECL)
KIND(Shader, (1u << K_VS) | (1u << K_PS)) KIND(Query, 1u << K_QUERY) KIND(Direct3D, 1u << K_D3D) KIND(Chain, 1u << K_SC) KIND(Dev, 1u << K_DEV)
template <class T> inline T arg(u32 w) {
    if constexpr (std::is_pointer_v<T>) { using P = std::remove_cv_t<std::remove_pointer_t<T>>; if constexpr (std::is_base_of_v<Obj, P>) return static_cast<T>(object(w, Kinds<P>::m)); else return gp<std::remove_pointer_t<T>>(w); }
    else { static_assert(sizeof(T) == 4); T v; memcpy(&v, &w, 4); return v; }
}
template <auto F, bool LOCK = true> struct Glue;
template <class R, class... A, R (*F)(A...), bool LOCK> struct Glue<F, LOCK> {
    static constexpr u32 words = sizeof...(A); static volatile LONG calls;
    template <size_t... K> static R run(u32 sp, std::index_sequence<K...>) { return F(arg<A>(m32(sp + 4 + 4 * (u32)K))...); }
    static void fn(Cpu& c) {
        const u32 sp = c.esp; _InterlockedIncrement(&calls); c.esp = sp + 4 + 4 * words;
        auto go = [&] { if constexpr (std::is_void_v<R>) run(sp, std::index_sequence_for<A...>{}); else { const R r = run(sp, std::index_sequence_for<A...>{}); memcpy(&c.eax, &r, 4); } };
        if constexpr (LOCK) { Lock l; go(); } else go();
    }
};
template <class R, class... A, R (*F)(A...), bool LOCK> volatile LONG Glue<F, LOCK>::calls;
void set_slot(Kind k, const char* method, u32 words, void (*fn)(Cpu&), volatile LONG* calls);
#define SLOT(kind, method, ...) set_slot(kind, #method, Glue<__VA_ARGS__>::words, Glue<__VA_ARGS__>::fn, &Glue<__VA_ARGS__>::calls);
void device_slots(); void resource_slots(); HRESULT create_device(Direct3D* d3d, u32 adapter, u32 type, u32 wnd, u32 flags, GPresent* pp, u32* out);
void report();                                     // calls per method and memory -> log
void packet_start(); bool cascade_start(); void packet_report(); void less_start(); void less_report(); void less_frame(u32 draws);         // packet.cpp: the frame packet
}
