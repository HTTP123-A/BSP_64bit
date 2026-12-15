// fake_host.cpp - stands in for the renderer: reads the record ring like bsp_r4host.exe, checks every record's size and ids, writes fake_host.txt. No window, no Direct3D.
#define NOMINMAX
#include <windows.h>
#include "../../d3d9/r4_ipc.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
using namespace r4; static int bad; static FILE* out;
#define CK(c) do { if (!(c) && bad++ < 20) fprintf(out, "BAD line %d op %u size %u: %s\n", __LINE__, r->op, r->size, #c); } while (0)
int main(int argc, char** argv) {
    const unsigned pid = argc > 2 ? atoi(argv[2]) : 0; char n[64]; out = fopen("fake_host.txt", "w"); sprintf_s(n, "Local\\bsp_r4_ring_%u", pid); HANDLE m = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, n); if (!m) return 1;
    auto* base = (uint8_t*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, 0); auto* H = (R4Header*)base; const uint8_t* data = base + H->headerBytes; if (H->magic != kMagic || H->version != kVersion) return 2; const uint32_t mask = H->dataBytes - 1;
    sprintf_s(n, "Local\\bsp_r4_data_%u", pid); HANDLE ev = OpenEventA(SYNCHRONIZE, FALSE, n); sprintf_s(n, "Local\\bsp_r4_space_%u", pid); HANDLE sp = OpenEventA(EVENT_MODIFY_STATE, FALSE, n); HANDLE game = OpenProcess(SYNCHRONIZE, FALSE, pid);
    H->hostPid = GetCurrentProcessId(); H->hostReady = 1; uint32_t pos = 0, frames = 0, wraps = 0, up = 0, engine = 0, count[OP_COUNT]{}; unsigned long long bytes = 0; std::set<uint32_t> ids{0, kIdBackBuffer, kIdAutoDepth}, bufs;
    for (;;) {
        if (pos == H->writePos) { if (WaitForSingleObject(game, 0) == WAIT_OBJECT_0) break; WaitForSingleObject(ev, 10); continue; }
        const Rec* r = (const Rec*)(data + (pos & mask)); const uint32_t* p = (const uint32_t*)(r + 1); const uint32_t b = r->size - 8; auto is = [&](uint32_t x) { return b == AlignUp(x); }; auto id = [&](uint32_t i) { return ids.count(i) != 0; };
        CK(r->size >= 8 && !(r->size & 7) && r->op && (r->op < OP_COUNT || (r->op >= 0x100 && r->op < 0x400)) && (pos & mask) + r->size <= mask + 1); if (bad) break; if (r->op < OP_COUNT) ++count[r->op]; else ++engine; bytes += r->size;
        switch (r->op) {
            case OP_WRAP: ++wraps; CK(((pos + r->size) & mask) == 0); break; case OP_FRAME_END: CK(is(8) && p[0] == frames); H->framesConsumed = ++frames; break; case OP_RESET: CK(is(sizeof(ResetRec)) && p[0] && p[1]); break;
            case OP_CREATE_TEX: CK(is(sizeof(TexRec)) && !id(p[0])); ids.insert(p[0]); break; case OP_SURFACE: CK(is(16) && id(p[1]) && !id(p[0])); ids.insert(p[0]); break; case OP_DESTROY: CK(is(4) && id(p[0])); ids.erase(p[0]); bufs.erase(p[0]); break;
            case OP_UPLOAD_TEX: { auto* u = (const UploadTexRec*)p; CK(is(sizeof *u + u->rowBytes * u->rowCount) && id(u->res) && u->rowCount && u->right > u->left); break; }
            case OP_CREATE_BUF: CK(is(sizeof(BufRec)) && !id(p[0])); ids.insert(p[0]); bufs.insert(p[0]); break; case OP_UPLOAD_BUF: { auto* u = (const UploadBufRec*)p; CK(is(sizeof *u + u->bytes) && bufs.count(u->id)); if (u->bytes > 1000000 && u->offset == 0 && p[4] >> 16 == 0xC0DE) CK(p[4] == 0xC0DE0000 + up++); break; }
            case OP_CREATE_SHADER: CK(is(16 + p[2]) && p[4] >> 16 >= 0xFFFE && p[3 + p[2] / 4] == 0xFFFF); ids.insert(p[0]); break; case OP_CREATE_DECL: CK(is(8 + p[1] * 8)); ids.insert(p[0]); break;
            case OP_SET_TEX: CK(is(8) && id(p[1])); break; case OP_SET_RT: CK(is(8) && id(p[1])); break; case OP_SET_STREAM: CK(is(16) && id(p[1])); break; case OP_SET_INDICES: case OP_SET_DS: case OP_SET_VS: case OP_SET_DECL: CK(is(4) && id(p[0])); break;
            case OP_SET_VSC: CK(is(8 + p[1] * 16)); break; case OP_DRAW_UP: CK(is(16 + p[3])); break; case OP_DRAW_IDX_UP: CK(is(32 + AlignUp(p[6]) + p[7])); break; case OP_CLEAR: CK(is(24 + p[0] * 16)); break; case OP_DRAW_IDX: CK(is(24)); break;
        }
        pos += r->size; H->readPos = pos; SetEvent(sp);
    }
    fprintf(out, "frames %u, %llu KB, wraps %u, big uploads in order %u, produced %u dropped %u, unread %u, bad %d\n", frames, bytes >> 10, wraps, up, H->framesProduced, H->framesDropped, H->writePos - pos, bad); for (int i = 0; i < OP_COUNT; ++i) if (count[i]) fprintf(out, " op %d: %u\n", i, count[i]); fprintf(out, " engine records: %u\n", engine); fclose(out); return bad;
}
