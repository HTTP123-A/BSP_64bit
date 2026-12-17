// native_camera_item.cpp - a camera item of a scene file: the field of view (stored as 1 / tan of half the angle), a second
// number, and the parts behind them; only the part "TargetName" is read, the name of what the camera looks at.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_native_item {
namespace {
using namespace ::game;

struct CameraItem { u8 unknown00[8]; float fieldOfView; float second; String targetName; };
static_assert(offsetof(CameraItem, fieldOfView) == 0x8 && offsetof(CameraItem, second) == 0xC && offsetof(CameraItem, targetName) == 0x10);
struct FileNode { u8 unknown00[0x14]; Ref<char> name; };
static_assert(offsetof(FileNode, name) == 0x14);

// atan of the CRT on the x87 stack (_CIatan): the argument in st(0), the result in st(0)
float crtAtan(float x) {
    Cpu& c = cpu();
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = x;
    return callFloat(::game::exe::fn::libcrt::atan, 0);
}

constexpr u32 kFrameBytes = 36, kLoopSaves = 8;    // sub esp,10h + EH record 12 + ebp, edi; in the loop also ebx, esi

// B8B0B0
void read(CameraItem* self, void* file) {
    const u32 entry = cpu().esp;
    // the part being read lives in the exe's argument slot (the file pointer is no longer needed there), the text 24 bytes
    // below the return address: the same guest words here
    Ref<FileNode>& part = *x32::gp<Ref<FileNode>>(entry + 4);
    String& text = *x32::gp<String>(entry - 24);
    ExeFrame frame(kFrameBytes);
    const float scale = callFloat(::game::exe::fn::scene::fileReadFloat, file);
    const float second = callFloat(::game::exe::fn::scene::fileReadFloat, file);
    const float halfAngle = crtAtan(1.0f / scale);
    self->fieldOfView = halfAngle + halfAngle;
    self->second = second;
    *x32::gp<float>(entry + 4) = halfAngle;                                 // the exe works in its argument slot, too
    ExeFrame loop(kLoopSaves);
    while (call<bool>(::game::exe::fn::scene::fileHasMore, file)) {
        call(::game::exe::fn::scene::fileOpenPart, file, {&part});
        const Ref<char> name = part.get()->name;
        if (name && call<s32>(::game::exe::fn::other::stricmp, 0, {name, ::game::exe::var::text::TargetName}) == 0) {
            const String* read = call<const String*>(::game::exe::fn::scene::fileReadText, &part, {&text});
            String& to = self->targetName;
            if (&to != read) {
                call(::game::exe::fn::other::BSP_NativeString_Resize, &to, {read->length, 1});
                if (read->length != 0) call(::game::exe::fn::other::memcpy, 0, {to.characters, read->characters, to.length});
            }
            if (text.characters) {
                const u32 pool = call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
                call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {text.characters, text.length + 1, 1});
            }
        } else {
            call(::game::exe::fn::scene::fileSkip, &part);
        }
        call(::game::exe::fn::scene::fileClosePart, &part);
    }
}

x32::Rep rows[] = {
    {0xB8B0B0, "camera_native_item", "read", GAME_MEMBER(read)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B8B0B0 = GAME_MEMBER(read); extern "C" void k3_00B8B0B0(x32::Cpu& c) { k3a_00B8B0B0(c); }   // K3 direct target
}  // namespace
}  // namespace camera_native_item
