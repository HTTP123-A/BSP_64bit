// texture_files.cpp - the exe keeps the whole file of every 2D texture (300-800 MB in a mission) only to make the texture again after a lost device. Our device is never lost, so the file goes after loading;
// should the exe ask for the texture again, the file is read once more by its name. The loading itself stays the exe's. Switch: texture_files=0/1 in clean/replace.ini.
// Texture object (vtable D61948): +8 file name {length, text}, +4C the file as a memory stream (count at +4, vtable slot 0 = destructor). Loading 2D, cube and volume textures ends in B2C2D0; only 2D ones keep the file.
#include "clean.h"
using namespace x32;
static const u32 TEXTURE_2D = 0x00D61948, VFS = 0x0109CEEC; static volatile long g_files; static volatile long long g_bytes;
static u32 method(Cpu& c, u32 obj, u32 slot, std::initializer_list<u32> a = {}) { return gcall(c, m32(m32(obj) + slot), a, obj); }
static void release(Cpu& c, u32 obj) { if (obj && !_InterlockedDecrement(gp<volatile long>(obj + 4))) method(c, obj, 0); }
static void forget(Cpu& c, u32 tex) { const u32 f = m32(tex + 0x4C); if (!f) return; m32(tex + 0x4C) = 0; release(c, f); }
REPLACE(0x00B2C2D0, texture_files, LoadFromFile) {                 // thiscall(manager; name, flag), answer = texture object or 0
    static const Fn exe = core_fn(0x00B2C2D0); exe(c); const u32 tex = c.eax; if (!tex || m32(tex) != TEXTURE_2D || !m32(tex + 0x4C)) return;
    const u32 n = method(c, m32(tex + 0x4C), 0x30); forget(c, tex); const long long all = _InterlockedExchangeAdd64(&g_bytes, n) + n; const long k = _InterlockedIncrement(&g_files); if (k % 500 == 0) glog("textures: %ld files not kept, %lld MB", k, all >> 20); c.eax = tex;
}
REPLACE(0x00B3E190, texture_files, CreateFromRetainedMemory) {     // thiscall(texture)
    static const Fn exe = core_fn(0x00B3E190); const u32 tex = c.ecx; if (m32(tex + 0x4C)) { exe(c); return; }
    const u32 file = method(c, m32(VFS), 4, {tex + 8, 2}); const u32 mem = file && (u8)method(c, file, 0x18) ? gcall(c, 0x00BEF750, {}, file) : 0;   // open, "is it there", whole file into memory
    if (!mem) { glog("textures: %s cannot be read again", m32(tex + 0xC) ? gp<char>(m32(tex + 0xC)) : "?"); if (file) method(c, file, 4, {1}); c.esp += 4; return; }
    release(c, file); m32(tex + 0x4C) = mem; c.ecx = tex; exe(c); const u32 r = c.eax; forget(c, tex); c.eax = r;
}
