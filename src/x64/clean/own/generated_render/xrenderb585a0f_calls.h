// xrenderb585a0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb585a0f_types.h"

namespace game::xrenderb585a0f {
constexpr u32 kTable_ShaderStateDefinitions = 0xD62260;   // table of functions
constexpr u32 kText_ADDRU = 0xD62414;   // "ADDRU"
constexpr u32 kText_ADDRV = 0xD6240C;   // "ADDRV"
constexpr u32 kText_ADDRW = 0xD62404;   // "ADDRW"
constexpr u32 kText_ALPHAARG1 = 0xD62348;   // "ALPHAARG1"
constexpr u32 kText_ALPHAARG2 = 0xD6233C;   // "ALPHAARG2"
constexpr u32 kText_ALPHABLEND = 0xD625BC;   // "ALPHABLEND"
constexpr u32 kText_ALPHAFUNC = 0xD625A4;   // "ALPHAFUNC"
constexpr u32 kText_ALPHAOP = 0xD62354;   // "ALPHAOP"
constexpr u32 kText_ALPHAREF = 0xD62598;   // "ALPHAREF"
constexpr u32 kText_ALPHATEST = 0xD625B0;   // "ALPHATEST"
constexpr u32 kText_BLENDOP = 0xD62584;   // "BLENDOP"
constexpr u32 kText_BLENDOPALPHA = 0xD624F4;   // "BLENDOPALPHA"
constexpr u32 kText_BORDERCOLOR = 0xD623F8;   // "BORDERCOLOR"
constexpr u32 kText_BUMPENVLOFFSET = 0xD622CC;   // "BUMPENVLOFFSET"
constexpr u32 kText_BUMPENVLSCALE = 0xD622DC;   // "BUMPENVLSCALE"
constexpr u32 kText_BUMPENVMAT00 = 0xD6232C;   // "BUMPENVMAT00"
constexpr u32 kText_BUMPENVMAT01 = 0xD6231C;   // "BUMPENVMAT01"
constexpr u32 kText_BUMPENVMAT10 = 0xD6230C;   // "BUMPENVMAT10"
constexpr u32 kText_BUMPENVMAT11 = 0xD622FC;   // "BUMPENVMAT11"
constexpr u32 kText_COLORARG1 = 0xD62368;   // "COLORARG1"
constexpr u32 kText_COLORARG2 = 0xD6235C;   // "COLORARG2"
constexpr u32 kText_COLOROP = 0xD62374;   // "COLOROP"
constexpr u32 kText_COLORWRITEENABLE = 0xD62558;   // "COLORWRITEENABLE"
constexpr u32 kText_COLORWRITEENABLE1 = 0xD62544;   // "COLORWRITEENABLE1"
constexpr u32 kText_COLORWRITEENABLE2 = 0xD62530;   // "COLORWRITEENABLE2"
constexpr u32 kText_COLORWRITEENABLE3 = 0xD6251C;   // "COLORWRITEENABLE3"
constexpr u32 kText_CULLMODE = 0xD6258C;   // "CULLMODE"
constexpr u32 kText_D3DTSS_ALPHAARG0 = 0xD6228C;   // "D3DTSS_ALPHAARG0"
constexpr u32 kText_D3DTSS_COLORARG0 = 0xD622A0;   // "D3DTSS_COLORARG0"
constexpr u32 kText_D3DTSS_CONSTANT = 0xD62268;   // "D3DTSS_CONSTANT"
constexpr u32 kText_D3DTSS_RESULTARG = 0xD62278;   // "D3DTSS_RESULTARG"
constexpr u32 kText_DEPTHBIAS = 0xD62430;   // "DEPTHBIAS"
constexpr u32 kText_DESTBLEND = 0xD6256C;   // "DESTBLEND"
constexpr u32 kText_DESTBLENDALPHA = 0xD624B8;   // "DESTBLENDALPHA"
constexpr u32 kText_DMAPOFFSET = 0xD6237C;   // "DMAPOFFSET"
constexpr u32 kText_ELEMENTINDEX = 0xD62388;   // "ELEMENTINDEX"
constexpr u32 kText_FILLMODE = 0xD6243C;   // "FILLMODE"
constexpr u32 kText_MAGFILTER = 0xD623EC;   // "MAGFILTER"
constexpr u32 kText_MAXANISOTROPY = 0xD623A4;   // "MAXANISOTROPY"
constexpr u32 kText_MAXMIPMAPLEVEL = 0xD623B4;   // "MAXMIPMAPLEVEL"
constexpr u32 kText_MINFILTER = 0xD623E0;   // "MINFILTER"
constexpr u32 kText_MIPFILTER = 0xD623D4;   // "MIPFILTER"
constexpr u32 kText_MIPMAPLODBIAS = 0xD623C4;   // "MIPMAPLODBIAS"
constexpr u32 kText_MULTISAMPLEANTIALIAS = 0xD62504;   // "MULTISAMPLEANTIALIAS"
constexpr u32 kText_SEPARATEALPHABLENDENABLE = 0xD624D8;   // "SEPARATEALPHABLENDENABLE"
constexpr u32 kText_SLOPESCALEDEPTHBIAS = 0xD6241C;   // "SLOPESCALEDEPTHBIAS"
constexpr u32 kText_SRCBLEND = 0xD62578;   // "SRCBLEND"
constexpr u32 kText_SRCBLENDALPHA = 0xD624C8;   // "SRCBLENDALPHA"
constexpr u32 kText_SRGBTEXTURE = 0xD62398;   // "SRGBTEXTURE"
constexpr u32 kText_STENCILENABLE = 0xD624A8;   // "STENCILENABLE"
constexpr u32 kText_STENCILFAIL = 0xD62460;   // "STENCILFAIL"
constexpr u32 kText_STENCILFUNC = 0xD62448;   // "STENCILFUNC"
constexpr u32 kText_STENCILMASK = 0xD62490;   // "STENCILMASK"
constexpr u32 kText_STENCILPASS = 0xD62454;   // "STENCILPASS"
constexpr u32 kText_STENCILREF = 0xD6249C;   // "STENCILREF"
constexpr u32 kText_STENCILWRITEMASK = 0xD6247C;   // "STENCILWRITEMASK"
constexpr u32 kText_STENCILZFAIL = 0xD6246C;   // "STENCILZFAIL"
constexpr u32 kText_TEXCOORDINDEX = 0xD622EC;   // "TEXCOORDINDEX"
constexpr u32 kText_TEXTURETRANSFORMFLAGS = 0xD622B4;   // "TEXTURETRANSFORMFLAGS"
constexpr u32 kText_ZFUNC = 0xD625C8;   // "ZFUNC"
constexpr u32 kText_ZTEST = 0xD625D0;   // "ZTEST"
constexpr u32 kText_ZWRITE = 0xD625D8;   // "ZWRITE"
namespace exe {
inline s32 ShaderStateDefinitionsBase_Construct(Word self) { return call<s32>(0xB56610, self); }
inline s32 ShaderStateDefinitions_Register(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B58200, 0xB58200, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
