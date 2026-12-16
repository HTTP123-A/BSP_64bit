// xrenderb29d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb29d40e_types.h"

namespace game::xrenderb29d40e {
constexpr u32 kFunction_NativeVertexFormat_DestroyTypeTokens = 0xCE0C10;
constexpr u32 kFunction_NativeVertexFormat_DestroyUsageTokens = 0xCE0C30;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_GetCurrentThreadId = 0xCE223C;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_timeBeginPeriod = 0xCE237C;   // import
constexpr u32 kText_DebugLines = 0xD5E770;   // "DebugLines"
constexpr u32 kText_FoliageNoInst_mvfm = 0xD5EB44;   // "FoliageNoInst.mvfm"
constexpr u32 kText_FullscreenQuad_mvfm = 0xD5EAF0;   // "FullscreenQuad.mvfm"
constexpr u32 kText_airfield_mvfm = 0xD5EA68;   // "airfield.mvfm"
constexpr u32 kText_airplane_mvfm = 0xD5ED64;   // "airplane.mvfm"
constexpr u32 kText_airplaneindexed_mvfm = 0xD5ED30;   // "airplaneindexed.mvfm"
constexpr u32 kText_beam_mvfm = 0xD5EC40;   // "beam.mvfm"
constexpr u32 kText_bterrain2_mvfm = 0xD5E9B0;   // "bterrain2.mvfm"
constexpr u32 kText_bterrain3_mvfm = 0xD5E9A0;   // "bterrain3.mvfm"
constexpr u32 kText_bterrain4_mvfm = 0xD5E974;   // "bterrain4.mvfm"
constexpr u32 kText_cc_mvfm = 0xD5EC14;   // "cc.mvfm"
constexpr u32 kText_choppy_mvfm = 0xD5EBF4;   // "choppy.mvfm"
constexpr u32 kText_cloud_mvfm = 0xD5EBD8;   // "cloud.mvfm"
constexpr u32 kText_coast_mvfm = 0xD5EC4C;   // "coast.mvfm"
constexpr u32 kText_color_mvfm = 0xD5EF70;   // "color.mvfm"
constexpr u32 kText_debugshader_mshd = 0xD5E788;   // "debugshader.mshd"
constexpr u32 kText_decal_mvfm = 0xCFF224;   // "decal.mvfm"
constexpr u32 kText_f22 = 0xD5E824;   // "f22"
constexpr u32 kText_f24 = 0xD5E820;   // "f24"
constexpr u32 kText_f41 = 0xD5E874;   // "f41"
constexpr u32 kText_f42 = 0xD5E870;   // "f42"
constexpr u32 kText_f43 = 0xD5E86C;   // "f43"
constexpr u32 kText_f44 = 0xD5E868;   // "f44"
constexpr u32 kText_foliagesprite_mvfm = 0xD5EA9C;   // "foliagesprite.mvfm"
constexpr u32 kText_foliagevc_mvfm = 0xD5E8A4;   // "foliagevc.mvfm"
constexpr u32 kText_gun_mvfm = 0xD5EE40;   // "gun.mvfm"
constexpr u32 kText_gunvc_mvfm = 0xCFD4E4;   // "gunvc.mvfm"
constexpr u32 kText_gunvcindexed_mvfm = 0xD5EE18;   // "gunvcindexed.mvfm"
constexpr u32 kText_impostor_mvfm = 0xD5EBB4;   // "impostor.mvfm"
constexpr u32 kText_lightning_mvfm = 0xD5EAC4;   // "lightning.mvfm"
constexpr u32 kText_mvfm = 0xD5E818;   // ".mvfm"
constexpr u32 kText_nf24_mvfm = 0xD5EEE0;   // "nf24.mvfm"
constexpr u32 kText_ocean_mvfm = 0xD5EDF4;   // "ocean.mvfm"
constexpr u32 kText_oceanheightmap_mvfm = 0xD5EEEC;   // "oceanheightmap.mvfm"
constexpr u32 kText_oceanheightmapgen_mvfm = 0xD5EF48;   // "oceanheightmapgen.mvfm"
constexpr u32 kText_oceannormalmapgen_mvfm = 0xD5EF20;   // "oceannormalmapgen.mvfm"
constexpr u32 kText_particleaxial_mvfm = 0xD5ECB8;   // "particleaxial.mvfm"
constexpr u32 kText_particleaxialsprite_mvfm = 0xD5D8E8;   // "particleaxialsprite.mvfm"
constexpr u32 kText_particlefloating_mvfm = 0xD5EC88;   // "particlefloating.mvfm"
constexpr u32 kText_particlesprite_mvfm = 0xD5ECE8;   // "particlesprite.mvfm"
constexpr u32 kText_pcpc_mvfm = 0xD5ED84;   // "pcpc.mvfm"
constexpr u32 kText_pf42_mvfm = 0xD5EDC4;   // "pf42.mvfm"
constexpr u32 kText_pf42nc_mvfm = 0xD5EDA4;   // "pf42nc.mvfm"
constexpr u32 kText_pf43_mvfm = 0xCED5A0;   // "pf43.mvfm"
constexpr u32 kText_pf43cc_mvfm = 0xD5E77C;   // "pf43cc.mvfm"
constexpr u32 kText_pf43ccuf41uf41uf42uf42_mvfm = 0xD5ECCC;   // "pf43ccuf41uf41uf42uf42.mvfm"
constexpr u32 kText_pf43ccuf42_mvfm = 0xD5EED0;   // "pf43ccuf42.mvfm"
constexpr u32 kText_pf43ccuf42uf42_mvfm = 0xD5EBC4;   // "pf43ccuf42uf42.mvfm"
constexpr u32 kText_pf43ccuf43uf42uf42_mvfm = 0xD5ECA0;   // "pf43ccuf43uf42uf42.mvfm"
constexpr u32 kText_pf43nf43cc_mvfm = 0xD5EBE4;   // "pf43nf43cc.mvfm"
constexpr u32 kText_pf43nf43tf43bf43uf42cc_mvfm = 0xD5E8B4;   // "pf43nf43tf43bf43uf42cc.mvfm"
constexpr u32 kText_pf43nf43tf43bf43uf42wf44if44_mvfm = 0xD5EB58;   // "pf43nf43tf43bf43uf42wf44if44.mvfm"
constexpr u32 kText_pf43nf43uf42_mvfm = 0xD5EFA8;   // "pf43nf43uf42.mvfm"
constexpr u32 kText_pf43nf43uf42cc_mvfm = 0xD5EE2C;   // "pf43nf43uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42ccif41_mvfm = 0xD5EE00;   // "pf43nf43uf42ccif41.mvfm"
constexpr u32 kText_pf43nf43uf42if41_mvfm = 0xD5EF7C;   // "pf43nf43uf42if41.mvfm"
constexpr u32 kText_pf43nf43uf42tf43bf43_mvfm = 0xD5ED48;   // "pf43nf43uf42tf43bf43.mvfm"
constexpr u32 kText_pf43nf43uf42tf43bf43if41_mvfm = 0xD5ED10;   // "pf43nf43uf42tf43bf43if41.mvfm"
constexpr u32 kText_pf43nf43uf42uf41_mvfm = 0xD5EB04;   // "pf43nf43uf42uf41.mvfm"
constexpr u32 kText_pf43nf43uf42uf41cf43_mvfm = 0xD5EB28;   // "pf43nf43uf42uf41cf43.mvfm"
constexpr u32 kText_pf43nf43uf42uf42_mvfm = 0xD5EA50;   // "pf43nf43uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42tf43bf43_mvfm = 0xD5EE78;   // "pf43nf43uf42uf42tf43bf43.mvfm"
constexpr u32 kText_pf43nf43uf42uf42tf43bf43cc_mvfm = 0xD5EE4C;   // "pf43nf43uf42uf42tf43bf43cc.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42_mvfm = 0xD5E984;   // "pf43nf43uf42uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42cc_mvfm = 0xD5E928;   // "pf43nf43uf42uf42uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42uf42_mvfm = 0xD5E954;   // "pf43nf43uf42uf42uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42uf42cc_mvfm = 0xD5E8F8;   // "pf43nf43uf42uf42uf42uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42wf44if44_mvfm = 0xD5EB8C;   // "pf43nf43uf42wf44if44.mvfm"
constexpr u32 kText_pf43nf43uf43_mvfm = 0xD5EDE0;   // "pf43nf43uf43.mvfm"
constexpr u32 kText_pf43nf43uf44uf42_mvfm = 0xD5E88C;   // "pf43nf43uf44uf42.mvfm"
constexpr u32 kText_pf43uf41uf42_mvfm = 0xD5EAB0;   // "pf43uf41uf42.mvfm"
constexpr u32 kText_pf43uf42_mvfm = 0xD1982C;   // "pf43uf42.mvfm"
constexpr u32 kText_pf43uf42cc_mvfm = 0xD5E8DC;   // "pf43uf42cc.mvfm"
constexpr u32 kText_pf43uf42ccuf43_mvfm = 0xD5EA88;   // "pf43uf42ccuf43.mvfm"
constexpr u32 kText_pf43uf42uf44uf43_mvfm = 0xD5E9C0;   // "pf43uf42uf44uf43.mvfm"
constexpr u32 kText_pf43uf43cc_mvfm = 0xD5EC30;   // "pf43uf43cc.mvfm"
constexpr u32 kText_pf43uf43ccuf44uf41_mvfm = 0xD0C9C0;   // "pf43uf43ccuf44uf41.mvfm"
constexpr u32 kText_pf44ccccuf42uf42_mvfm = 0xD5EEA4;   // "pf44ccccuf42uf42.mvfm"
constexpr u32 kText_pf44ccuf24uf42_mvfm = 0xD5EC74;   // "pf44ccuf24uf42.mvfm"
constexpr u32 kText_pf44ccuf44uf24uf42uf22_mvfm = 0xD5EC58;   // "pf44ccuf44uf24uf42uf22.mvfm"
constexpr u32 kText_pf44if43wf43uf44uf42_mvfm = 0xD5EA1C;   // "pf44if43wf43uf44uf42.mvfm"
constexpr u32 kText_pf44uf42_mvfm = 0xD5EF38;   // "pf44uf42.mvfm"
constexpr u32 kText_pf44uf42uf42_mvfm = 0xD5E9E8;   // "pf44uf42uf42.mvfm"
constexpr u32 kText_pf44uf42uf42uf42uf42_mvfm = 0xD5EAD4;   // "pf44uf42uf42uf42uf42.mvfm"
constexpr u32 kText_pf44uf42uf42uf42uf42uf42_mvfm = 0xD5EF00;   // "pf44uf42uf42uf42uf42uf42.mvfm"
constexpr u32 kText_position_mvfm = 0xD5EF60;   // "position.mvfm"
constexpr u32 kText_projocean_mvfm = 0xD5EDD0;   // "projocean.mvfm"
constexpr u32 kText_projoceanfull_mvfm = 0xD5EDB0;   // "projoceanfull.mvfm"
constexpr u32 kText_river_mvfm = 0xD5E8D0;   // "river.mvfm"
constexpr u32 kText_rope_mvfm = 0xD5EB1C;   // "rope.mvfm"
constexpr u32 kText_sdn3 = 0xD5E828;   // "sdn3"
constexpr u32 kText_shadowmap_mvfm = 0xD5ED74;   // "shadowmap.mvfm"
constexpr u32 kText_ship_mvfm = 0xD5EE98;   // "ship.mvfm"
constexpr u32 kText_shipvc_mvfm = 0xD5EE6C;   // "shipvc.mvfm"
constexpr u32 kText_shore_mvfm = 0xD5E8EC;   // "shore.mvfm"
constexpr u32 kText_simple_mvfm = 0xD5EFBC;   // "simple.mvfm"
constexpr u32 kText_simplecolor2_mvfm = 0xD5EEBC;   // "simplecolor2.mvfm"
constexpr u32 kText_simplecolor_mvfm = 0xCFADA4;   // "simplecolor.mvfm"
constexpr u32 kText_simpleindexed_mvfm = 0xD5EF94;   // "simpleindexed.mvfm"
constexpr u32 kText_skinedUW_mvfm = 0xD5EB7C;   // "skinedUW.mvfm"
constexpr u32 kText_skined_mvfm = 0xD5EBA8;   // "skined.mvfm"
constexpr u32 kText_ss2 = 0xD5E860;   // "ss2"
constexpr u32 kText_ss4 = 0xD5E85C;   // "ss4"
constexpr u32 kText_ssn2 = 0xD5E84C;   // "ssn2"
constexpr u32 kText_ssn4 = 0xD5E844;   // "ssn4"
constexpr u32 kText_terraindx9ati_mvfm = 0xD5ED90;   // "terraindx9ati.mvfm"
constexpr u32 kText_traceline_mvfm = 0xD5EA78;   // "traceline.mvfm"
constexpr u32 kText_transformpps_mvfm = 0xD5ECFC;   // "transformpps.mvfm"
constexpr u32 kText_ub4 = 0xD5E864;   // "ub4"
constexpr u32 kText_ubn4 = 0xD5E854;   // "ubn4"
constexpr u32 kText_ud3 = 0xD5E830;   // "ud3"
constexpr u32 kText_usn2 = 0xD5E83C;   // "usn2"
constexpr u32 kText_usn4 = 0xD5E834;   // "usn4"
constexpr u32 kText_uterrain3_mvfm = 0xD5E944;   // "uterrain3.mvfm"
constexpr u32 kText_uterrain4_mvfm = 0xD5E918;   // "uterrain4.mvfm"
constexpr u32 kText_waterparticle_mvfm = 0xD5EC1C;   // "waterparticle.mvfm"
constexpr u32 kText_waterspray_mvfm = 0xD5E9D8;   // "waterspray.mvfm"
constexpr u32 kText_watertracer_mvfm = 0xD5EC00;   // "watertracer.mvfm"
constexpr u32 kText_watertracerskined_mvfm = 0xD5EA38;   // "watertracerskined.mvfm"
constexpr u32 kText_watertracerskinedstatic_mvfm = 0xD5E9FC;   // "watertracerskinedstatic.mvfm"
inline s32& g_E13070 = global<s32>(0xE13070);
inline s32& g_E13074 = global<s32>(0xE13074);
inline u8& g_108D4B8 = global<u8>(0x108D4B8);
inline s32& g_108D4C8 = global<s32>(0x108D4C8);
inline HardwareVertexLayoutTree& g_108D530 = global<HardwareVertexLayoutTree>(0x108D530);
inline String& g_108D5A8 = global<String>(0x108D5A8);
inline s32& g_108D5B0 = global<s32>(0x108D5B0);
inline String& g_108D5B4 = global<String>(0x108D5B4);
inline s32& g_108D5BC = global<s32>(0x108D5BC);
inline String& g_108D5C0 = global<String>(0x108D5C0);
inline s32& g_108D5C8 = global<s32>(0x108D5C8);
inline String& g_108D5CC = global<String>(0x108D5CC);
inline s32& g_108D5D4 = global<s32>(0x108D5D4);
inline String& g_108D5D8 = global<String>(0x108D5D8);
inline s32& g_108D5E0 = global<s32>(0x108D5E0);
inline String& g_108D5E4 = global<String>(0x108D5E4);
inline s32& g_108D5EC = global<s32>(0x108D5EC);
inline String& g_108D5F0 = global<String>(0x108D5F0);
inline s32& g_108D5F8 = global<s32>(0x108D5F8);
inline String& g_108D5FC = global<String>(0x108D5FC);
inline s32& g_108D604 = global<s32>(0x108D604);
inline String& g_108D608 = global<String>(0x108D608);
inline s32& g_108D610 = global<s32>(0x108D610);
inline String& g_108D614 = global<String>(0x108D614);
inline s32& g_108D61C = global<s32>(0x108D61C);
inline String& g_108D620 = global<String>(0x108D620);
inline s32& g_108D628 = global<s32>(0x108D628);
inline String& g_108D62C = global<String>(0x108D62C);
inline s32& g_108D634 = global<s32>(0x108D634);
inline String& g_108D638 = global<String>(0x108D638);
inline s32& g_108D640 = global<s32>(0x108D640);
inline String& g_108D644 = global<String>(0x108D644);
inline s32& g_108D64C = global<s32>(0x108D64C);
inline String& g_108D650 = global<String>(0x108D650);
inline s32& g_108D658 = global<s32>(0x108D658);
inline String& g_108D65C = global<String>(0x108D65C);
inline s32& g_108D664 = global<s32>(0x108D664);
inline String& g_108D668 = global<String>(0x108D668);
inline s32& g_108D670 = global<s32>(0x108D670);
inline String& g_108D678 = global<String>(0x108D678);
inline s32& g_108D680 = global<s32>(0x108D680);
inline String& g_108D684 = global<String>(0x108D684);
inline s32& g_108D68C = global<s32>(0x108D68C);
inline String& g_108D690 = global<String>(0x108D690);
inline s32& g_108D698 = global<s32>(0x108D698);
inline String& g_108D69C = global<String>(0x108D69C);
inline s32& g_108D6A4 = global<s32>(0x108D6A4);
inline String& g_108D6A8 = global<String>(0x108D6A8);
inline s32& g_108D6B0 = global<s32>(0x108D6B0);
inline String& g_108D6B4 = global<String>(0x108D6B4);
inline s32& g_108D6BC = global<s32>(0x108D6BC);
inline String& g_108D6C0 = global<String>(0x108D6C0);
inline s32& g_108D6C8 = global<s32>(0x108D6C8);
inline String& g_108D6CC = global<String>(0x108D6CC);
inline s32& g_108D6D4 = global<s32>(0x108D6D4);
inline u8& g_108D6D8 = global<u8>(0x108D6D8);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline s32& g_108FE88 = global<s32>(0x108FE88);
namespace exe {
inline Object_27* HardwareVertexLayoutTree_AdvanceIterator(Word self) { return call<Object_27*>(0xB20DC0, self); }
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return call<s32>(0xB228B0, self, {a1}); }
inline s32 RendererCapabilityRecords_Resize(Word self, Word a1) { return call<s32>(0xB23120, self, {a1}); }
inline s32 D3D9Renderer_CaptureDefaultSurfaces(Word self) { return callVia<s32>(k3_00B238D0, 0xB238D0, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return call<s32>(0xB24460, self, {a1, a2}); }
inline s32 D3D9Renderer_SetStreamFrequencyCached(Word self, Word a1, Word a2) { return call<s32>(0xB24A40, self, {a1, a2}); }
inline s32 RendererCapabilityRecords_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_00B25E60, 0xB25E60, self, {a1}); }
inline s32 HardwareLayoutPair_Copy(Word self, Word a1) { return callVia<s32>(k3_00B25EF0, 0xB25EF0, self, {a1}); }
inline s32 RendererCapabilityDwords_Resize(Word self, Word a1) { return call<s32>(0xB260B0, self, {a1}); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, 0xB26170, self); }
inline s32 HardwareLayoutTree_Find(Word self, Word a1, Word a2) { return call<s32>(0xB28220, self, {a1, a2}); }
inline s32 HardwareLayoutPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B282B0, 0xB282B0, self, {a1, a2}); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, 0xB29670, self); }
inline s32 RendererCapabilityHeaders_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B29D40, 0xB29D40, self, {a1}); }
inline s32 D3D9Renderer_ProcessDeviceReset(Word self) { return call<s32>(0xB2ABD0, self); }
inline s32 RendererCapabilityHeaders_Resize(Word self, Word a1) { return callVia<s32>(k3_00B2AE20, 0xB2AE20, self, {a1}); }
inline s32 D3D9Renderer_EndFrameAndPresent(Word self, Word a1) { return call<s32>(0xB2D8E0, self, {a1}); }
inline Object_27* HardwareVertexLayoutTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<Object_27*>(0xB2EF00, self, {a1, a2, a3}); }
inline s32 HardwareLayoutTree_InsertPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B2F540, 0xB2F540, self, {a1, a2}); }
inline s32 RendererCapabilities_Destroy(Word self, Word ebx_) { return callWith<s32>(0xB2F690, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline s32 VertexDeclaration_GetElementCount(Word self) { return call<s32>(0xB47900, self); }
inline s32 VertexDeclaration_AppendElement(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B48330, 0xB48330, self, {a1, a2, a3}); }
inline VertexDeclaration* NativeVertexDeclaration_AllocateRawSlot() { return call<VertexDeclaration*>(0xB488C0, 0); }
inline VertexDeclaration* VertexDeclaration_Construct(Word self) { return callVia<VertexDeclaration*>(k3_00B48AF0, 0xB48AF0, self); }
inline D3D9VertexBuffer* NativePhysicalIndexPool_AcquireSlot() { return call<D3D9VertexBuffer*>(0xB4B350, 0); }
inline D3D9VertexBuffer* NativePhysicalVertexPool_AcquireSlot() { return call<D3D9VertexBuffer*>(0xB4B360, 0); }
inline Object_12* D3D9IndexBuffer_Construct(Word self) { return call<Object_12*>(0xB4BB60, self); }
inline Object_11* D3D9VertexBuffer_Construct(Word self) { return call<Object_11*>(0xB4BBB0, self); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<GeneratedModel*>(0xB4C700, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xB51A20, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline D3D9VertexLayout* HardwareVertexLayout_AllocatePooledStorage() { return call<D3D9VertexLayout*>(0xB606F0, 0); }
inline D3D9VertexLayout* D3D9VertexLayout_ConstructFromStreams(Word self, Word a1) { return callVia<D3D9VertexLayout*>(k3_00B60CB0, 0xB60CB0, self, {a1}); }
inline Object_15* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_15*>(0xB73260, self, {a1}); }
inline Object_17* MeshObject_GetElement(Word self, Word a1) { return call<Object_17*>(0xB732C0, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_1252783(Word self, Word a1) { return call<s32>(0x1252783, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline Object_22* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<Object_22*>(0x469840, self, {a1, a2, a3}); }
}
}
