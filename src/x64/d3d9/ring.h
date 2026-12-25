// ring.h - the records to the Direct3D 11 renderer, through shared memory (renderer=1: bsp_r4host.exe) or by a plain call (renderer=2: renderer\bsp_r4.dll in this process) (r4_ipc.h = the contract, the same records as bsp_ultra.dll writes today). All calls under gfx::Lock.
#pragma once
#include "../runtime/guest.h"
#include "r4_ipc.h"
#include <atomic>
#include <initializer_list>
#include <string>
namespace x32::ring {
std::string out_path(const std::string& name);     // absolute path beside the exe
float mission_clock();                             // game seconds since the mission began, -1 = no mission
extern std::atomic<bool> on; extern bool drop;     // on = a renderer reads the ring (off from any thread); drop = it is behind: the draws of this frame are left out
bool start(u32 window, int mode);                  // [d3d9] renderer=1 or 2, called by the thread that owns the window; false = no picture, the game runs on
u8* begin(u16 op, u32 bytes, u16 flags = 0);       // room for one record, null when off
template <class T> T* rec(u16 op, u32 extra = 0) { return (T*)begin(op, sizeof(T) + extra); }
inline void put(u16 op, std::initializer_list<u32> v) { if (!on) return; if (u8* p = begin(op, (u32)v.size() * 4)) memcpy(p, v.begin(), v.size() * 4); }
u32 new_id();
void upload_tex(u32 res, u32 face, u32 level, u32 slice, u32 l, u32 t, u32 r, u32 b, u32 block, u32 bpb, const u8* src, u32 pitch);
void upload_buf(u32 id, u32 off, const u8* src, u32 n);
void reset_info(u32 window, u32 interval);         // window the renderer presents into, sync interval
void resync();                                     // the sync word again (video_pace.cpp after a change of [video] vsync / fps_cap)
extern u32 (*sync_hook)(u32 window, u32 game_interval);
extern void (*game_vsync_hook)(u32 game_interval);   // video_pace.cpp: the game's own Vsync checkbox changed the present interval (a Reset after the first)   // video_pace.cpp: sync word for the renderer, ~0u = not set (then [d3d9] sync)
u32 frame(); volatile u32* host_caps(); u32 host_word(u32 index);   // host_word: R4Header::reserved[index] of the running renderer, 0 before it runs (22.12: Options menu reads the RT word 35)
            // number of the frame being recorded; capability bits of the renderer in this process (a zero word before it runs)
struct Bound { u32 vb[2], vbOff[2], vbStride[2], freq[2], ib, decl, vs, ps, tex[8], rt0, ds, vp[4]; }; extern Bound bound;   // ids bound last (device.cpp), for the frame packet
struct Hooks { volatile const u32* pending; void (*record)(); void (*end)(); void (*start)(); void (*reset)(); void (*retired)(u32 id); void (*dynamic)(u32 id); }; extern Hooks hooks;   // packet.cpp; all null without it
void destroyed(u32 id);                            // OP_DESTROY + packet
void frame_end(u32 draws); void pace();            // frame_end under the lock, pace outside: waits while the renderer is more than max_lead frames behind
// the graphics device was lost (driver reset, card gone): nothing is recorded until restart() has started a new renderer, which knows no object yet
bool gone(); bool restart(u32 window);
// the way out, once before ExitProcess: no more records, the renderer ends its batch, the graphics card finishes, swap chain and window go. From any thread, the game's own one too; not from DllMain
// and not while the caller holds the loader lock. true = closed; false = not within ms (then the process should end anyway, but say so in the log)
bool close(u32 ms = 8000);
void stop_renderer();                              // close(1900): what ring.cpp gives to quit_add
bool screenshot();                                 // the screenshot key: the renderer saves the next finished frame as a PNG (folder and name: renderer shot_file.h); false = no renderer
bool ui(const void* frame, size_t bytes);          // the 2D layer over every present (shared/ui_layer.h), any thread; false = this renderer has none (host process, old DLL)
#ifndef _WIN32
extern void* (*window_of)(u32 guest_hwnd);          // Linux: guest HWND -> SDL_Window* (set by the window side); null = the renderer runs off screen
#endif
}
