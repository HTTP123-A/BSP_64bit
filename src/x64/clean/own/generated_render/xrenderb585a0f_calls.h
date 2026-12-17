// xrenderb585a0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb585a0f_types.h"

namespace game::xrenderb585a0f {
constexpr u32 kTable_ShaderStateDefinitions = game::exe::var::rdata::rdata_D62260;   // table of functions
constexpr u32 kText_ADDRU = game::exe::var::text::ADDRU;   // "ADDRU"
constexpr u32 kText_ADDRV = game::exe::var::text::ADDRV;   // "ADDRV"
constexpr u32 kText_ADDRW = game::exe::var::text::ADDRW;   // "ADDRW"
constexpr u32 kText_ALPHAARG1 = game::exe::var::text::ALPHAARG1;   // "ALPHAARG1"
constexpr u32 kText_ALPHAARG2 = game::exe::var::text::ALPHAARG2;   // "ALPHAARG2"
constexpr u32 kText_ALPHABLEND = game::exe::var::text::ALPHABLEND;   // "ALPHABLEND"
constexpr u32 kText_ALPHAFUNC = game::exe::var::text::ALPHAFUNC;   // "ALPHAFUNC"
constexpr u32 kText_ALPHAOP = game::exe::var::text::ALPHAOP;   // "ALPHAOP"
constexpr u32 kText_ALPHAREF = game::exe::var::text::ALPHAREF;   // "ALPHAREF"
constexpr u32 kText_ALPHATEST = game::exe::var::text::ALPHATEST;   // "ALPHATEST"
constexpr u32 kText_BLENDOP = game::exe::var::text::BLENDOP;   // "BLENDOP"
constexpr u32 kText_BLENDOPALPHA = game::exe::var::text::BLENDOPALPHA;   // "BLENDOPALPHA"
constexpr u32 kText_BORDERCOLOR = game::exe::var::text::BORDERCOLOR;   // "BORDERCOLOR"
constexpr u32 kText_BUMPENVLOFFSET = game::exe::var::text::BUMPENVLOFFSET;   // "BUMPENVLOFFSET"
constexpr u32 kText_BUMPENVLSCALE = game::exe::var::text::BUMPENVLSCALE;   // "BUMPENVLSCALE"
constexpr u32 kText_BUMPENVMAT00 = game::exe::var::text::BUMPENVMAT00;   // "BUMPENVMAT00"
constexpr u32 kText_BUMPENVMAT01 = game::exe::var::text::BUMPENVMAT01;   // "BUMPENVMAT01"
constexpr u32 kText_BUMPENVMAT10 = game::exe::var::text::BUMPENVMAT10;   // "BUMPENVMAT10"
constexpr u32 kText_BUMPENVMAT11 = game::exe::var::text::BUMPENVMAT11;   // "BUMPENVMAT11"
constexpr u32 kText_COLORARG1 = game::exe::var::text::COLORARG1;   // "COLORARG1"
constexpr u32 kText_COLORARG2 = game::exe::var::text::COLORARG2;   // "COLORARG2"
constexpr u32 kText_COLOROP = game::exe::var::text::COLOROP;   // "COLOROP"
constexpr u32 kText_COLORWRITEENABLE = game::exe::var::text::COLORWRITEENABLE;   // "COLORWRITEENABLE"
constexpr u32 kText_COLORWRITEENABLE1 = game::exe::var::text::COLORWRITEENABLE1;   // "COLORWRITEENABLE1"
constexpr u32 kText_COLORWRITEENABLE2 = game::exe::var::text::COLORWRITEENABLE2;   // "COLORWRITEENABLE2"
constexpr u32 kText_COLORWRITEENABLE3 = game::exe::var::text::COLORWRITEENABLE3;   // "COLORWRITEENABLE3"
constexpr u32 kText_CULLMODE = game::exe::var::text::CULLMODE;   // "CULLMODE"
constexpr u32 kText_D3DTSS_ALPHAARG0 = game::exe::var::text::D3DTSS_ALPHAARG0;   // "D3DTSS_ALPHAARG0"
constexpr u32 kText_D3DTSS_COLORARG0 = game::exe::var::text::D3DTSS_COLORARG0;   // "D3DTSS_COLORARG0"
constexpr u32 kText_D3DTSS_CONSTANT = game::exe::var::text::D3DTSS_CONSTANT;   // "D3DTSS_CONSTANT"
constexpr u32 kText_D3DTSS_RESULTARG = game::exe::var::text::D3DTSS_RESULTARG;   // "D3DTSS_RESULTARG"
constexpr u32 kText_DEPTHBIAS = game::exe::var::text::DEPTHBIAS;   // "DEPTHBIAS"
constexpr u32 kText_DESTBLEND = game::exe::var::text::DESTBLEND;   // "DESTBLEND"
constexpr u32 kText_DESTBLENDALPHA = game::exe::var::text::DESTBLENDALPHA;   // "DESTBLENDALPHA"
constexpr u32 kText_DMAPOFFSET = game::exe::var::text::DMAPOFFSET;   // "DMAPOFFSET"
constexpr u32 kText_ELEMENTINDEX = game::exe::var::text::ELEMENTINDEX;   // "ELEMENTINDEX"
constexpr u32 kText_FILLMODE = game::exe::var::text::FILLMODE;   // "FILLMODE"
constexpr u32 kText_MAGFILTER = game::exe::var::text::MAGFILTER;   // "MAGFILTER"
constexpr u32 kText_MAXANISOTROPY = game::exe::var::text::MAXANISOTROPY;   // "MAXANISOTROPY"
constexpr u32 kText_MAXMIPMAPLEVEL = game::exe::var::text::MAXMIPMAPLEVEL;   // "MAXMIPMAPLEVEL"
constexpr u32 kText_MINFILTER = game::exe::var::text::MINFILTER;   // "MINFILTER"
constexpr u32 kText_MIPFILTER = game::exe::var::text::MIPFILTER;   // "MIPFILTER"
constexpr u32 kText_MIPMAPLODBIAS = game::exe::var::text::MIPMAPLODBIAS;   // "MIPMAPLODBIAS"
constexpr u32 kText_MULTISAMPLEANTIALIAS = game::exe::var::text::MULTISAMPLEANTIALIAS;   // "MULTISAMPLEANTIALIAS"
constexpr u32 kText_SEPARATEALPHABLENDENABLE = game::exe::var::text::SEPARATEALPHABLENDENABLE;   // "SEPARATEALPHABLENDENABLE"
constexpr u32 kText_SLOPESCALEDEPTHBIAS = game::exe::var::text::SLOPESCALEDEPTHBIAS;   // "SLOPESCALEDEPTHBIAS"
constexpr u32 kText_SRCBLEND = game::exe::var::text::SRCBLEND;   // "SRCBLEND"
constexpr u32 kText_SRCBLENDALPHA = game::exe::var::text::SRCBLENDALPHA;   // "SRCBLENDALPHA"
constexpr u32 kText_SRGBTEXTURE = game::exe::var::text::SRGBTEXTURE;   // "SRGBTEXTURE"
constexpr u32 kText_STENCILENABLE = game::exe::var::text::STENCILENABLE;   // "STENCILENABLE"
constexpr u32 kText_STENCILFAIL = game::exe::var::text::STENCILFAIL;   // "STENCILFAIL"
constexpr u32 kText_STENCILFUNC = game::exe::var::text::STENCILFUNC;   // "STENCILFUNC"
constexpr u32 kText_STENCILMASK = game::exe::var::text::STENCILMASK;   // "STENCILMASK"
constexpr u32 kText_STENCILPASS = game::exe::var::text::STENCILPASS;   // "STENCILPASS"
constexpr u32 kText_STENCILREF = game::exe::var::text::STENCILREF;   // "STENCILREF"
constexpr u32 kText_STENCILWRITEMASK = game::exe::var::text::STENCILWRITEMASK;   // "STENCILWRITEMASK"
constexpr u32 kText_STENCILZFAIL = game::exe::var::text::STENCILZFAIL;   // "STENCILZFAIL"
constexpr u32 kText_TEXCOORDINDEX = game::exe::var::text::TEXCOORDINDEX;   // "TEXCOORDINDEX"
constexpr u32 kText_TEXTURETRANSFORMFLAGS = game::exe::var::text::TEXTURETRANSFORMFLAGS;   // "TEXTURETRANSFORMFLAGS"
constexpr u32 kText_ZFUNC = game::exe::var::text::ZFUNC;   // "ZFUNC"
constexpr u32 kText_ZTEST = game::exe::var::text::ZTEST;   // "ZTEST"
constexpr u32 kText_ZWRITE = game::exe::var::text::ZWRITE;   // "ZWRITE"
namespace exe {
inline s32 ShaderStateDefinitionsBase_Construct(Word self) { return callVia<s32>(k3_00B56610, game::exe::fn::render::BSP_ShaderStateDefinitionsBase_Construct, self); }
inline s32 ShaderStateDefinitions_Register(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B58200, game::exe::fn::render::BSP_ShaderStateDefinitions_Register, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
