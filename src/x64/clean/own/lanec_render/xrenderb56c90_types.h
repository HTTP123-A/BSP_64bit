// xrenderb56c90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb56c90 {
#pragma pack(push, 1)
struct MshdLayerPointers;
struct MshdRenderMode;
struct Object_4;
struct MshdLodPhasePointers;
struct MshdShader;
struct Object_7;
struct RendererCapabilities;
struct MshdRenderModePointers;
struct MshdVersion;
struct Object_11;

struct MshdLayerPointers {
    Ref<Ref<Object_4>> field_0;
};
static_assert(sizeof(MshdLayerPointers) == 0x4);
struct MshdRenderMode {
    s32 field_0;
    String name;
    u8 unknown_C[0x4];
    MshdLayerPointers layers;
    u32 field_14;
};
static_assert(sizeof(MshdRenderMode) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct MshdLodPhasePointers {
    Ref<Ref<Object_7>> field_0;
};
static_assert(sizeof(MshdLodPhasePointers) == 0x4);
struct MshdShader {
    s32 field_0;
    u8 unknown_4[0x4];
    String name;
    MshdLodPhasePointers lodPhases;
    u32 field_14;
};
static_assert(sizeof(MshdShader) == 0x18);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct RendererCapabilities {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RendererCapabilities) == 0x4);
struct MshdRenderModePointers {
    Ref<Ref<Object_11>> field_0;
};
static_assert(sizeof(MshdRenderModePointers) == 0x4);
struct MshdVersion {
    s32 field_0;
    String name;
    RendererCapabilities caps;
    u8 unknown_10[0x58];
    MshdRenderModePointers renderModes;
    u32 field_6C;
};
static_assert(sizeof(MshdVersion) == 0x70);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
