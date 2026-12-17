// xrenderb29d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb29d40e_types.h"

namespace game::xrenderb29d40e {
constexpr u32 kFunction_NativeVertexFormat_DestroyTypeTokens = game::exe::fn::render::BSP_NativeVertexFormat_DestroyTypeTokens;
constexpr u32 kFunction_NativeVertexFormat_DestroyUsageTokens = game::exe::fn::render::BSP_NativeVertexFormat_DestroyUsageTokens;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetCurrentThreadId = game::exe::var::import::kernel32_GetCurrentThreadId;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_timeBeginPeriod = game::exe::var::import::winmm_timeBeginPeriod;   // import
constexpr u32 kText_DebugLines = game::exe::var::text::DebugLines;   // "DebugLines"
constexpr u32 kText_FoliageNoInst_mvfm = game::exe::var::text::FoliageNoInst_mvfm;   // "FoliageNoInst.mvfm"
constexpr u32 kText_FullscreenQuad_mvfm = game::exe::var::text::FullscreenQuad_mvfm;   // "FullscreenQuad.mvfm"
constexpr u32 kText_airfield_mvfm = game::exe::var::text::airfield_mvfm;   // "airfield.mvfm"
constexpr u32 kText_airplane_mvfm = game::exe::var::text::airplane_mvfm;   // "airplane.mvfm"
constexpr u32 kText_airplaneindexed_mvfm = game::exe::var::text::airplaneindexed_mvfm;   // "airplaneindexed.mvfm"
constexpr u32 kText_beam_mvfm = game::exe::var::text::beam_mvfm;   // "beam.mvfm"
constexpr u32 kText_bterrain2_mvfm = game::exe::var::text::bterrain2_mvfm;   // "bterrain2.mvfm"
constexpr u32 kText_bterrain3_mvfm = game::exe::var::text::bterrain3_mvfm;   // "bterrain3.mvfm"
constexpr u32 kText_bterrain4_mvfm = game::exe::var::text::bterrain4_mvfm;   // "bterrain4.mvfm"
constexpr u32 kText_cc_mvfm = game::exe::var::text::cc_mvfm;   // "cc.mvfm"
constexpr u32 kText_choppy_mvfm = game::exe::var::text::choppy_mvfm;   // "choppy.mvfm"
constexpr u32 kText_cloud_mvfm = game::exe::var::text::cloud_mvfm;   // "cloud.mvfm"
constexpr u32 kText_coast_mvfm = game::exe::var::text::coast_mvfm;   // "coast.mvfm"
constexpr u32 kText_color_mvfm = game::exe::var::text::color_mvfm;   // "color.mvfm"
constexpr u32 kText_debugshader_mshd = game::exe::var::text::debugshader_mshd;   // "debugshader.mshd"
constexpr u32 kText_decal_mvfm = game::exe::var::text::decal_mvfm;   // "decal.mvfm"
constexpr u32 kText_f22 = game::exe::var::rdata::rdata_D5E824;   // "f22"
constexpr u32 kText_f24 = game::exe::var::rdata::rdata_D5E820;   // "f24"
constexpr u32 kText_f41 = game::exe::var::rdata::rdata_D5E874;   // "f41"
constexpr u32 kText_f42 = game::exe::var::rdata::rdata_D5E870;   // "f42"
constexpr u32 kText_f43 = game::exe::var::rdata::rdata_D5E86C;   // "f43"
constexpr u32 kText_f44 = game::exe::var::rdata::rdata_D5E868;   // "f44"
constexpr u32 kText_foliagesprite_mvfm = game::exe::var::text::foliagesprite_mvfm;   // "foliagesprite.mvfm"
constexpr u32 kText_foliagevc_mvfm = game::exe::var::text::foliagevc_mvfm;   // "foliagevc.mvfm"
constexpr u32 kText_gun_mvfm = game::exe::var::text::gun_mvfm;   // "gun.mvfm"
constexpr u32 kText_gunvc_mvfm = game::exe::var::text::gunvc_mvfm;   // "gunvc.mvfm"
constexpr u32 kText_gunvcindexed_mvfm = game::exe::var::text::gunvcindexed_mvfm;   // "gunvcindexed.mvfm"
constexpr u32 kText_impostor_mvfm = game::exe::var::text::impostor_mvfm;   // "impostor.mvfm"
constexpr u32 kText_lightning_mvfm = game::exe::var::text::lightning_mvfm;   // "lightning.mvfm"
constexpr u32 kText_mvfm = game::exe::var::text::mvfm;   // ".mvfm"
constexpr u32 kText_nf24_mvfm = game::exe::var::text::nf24_mvfm;   // "nf24.mvfm"
constexpr u32 kText_ocean_mvfm = game::exe::var::text::ocean_mvfm;   // "ocean.mvfm"
constexpr u32 kText_oceanheightmap_mvfm = game::exe::var::text::oceanheightmap_mvfm;   // "oceanheightmap.mvfm"
constexpr u32 kText_oceanheightmapgen_mvfm = game::exe::var::text::oceanheightmapgen_mvfm;   // "oceanheightmapgen.mvfm"
constexpr u32 kText_oceannormalmapgen_mvfm = game::exe::var::text::oceannormalmapgen_mvfm;   // "oceannormalmapgen.mvfm"
constexpr u32 kText_particleaxial_mvfm = game::exe::var::text::particleaxial_mvfm;   // "particleaxial.mvfm"
constexpr u32 kText_particleaxialsprite_mvfm = game::exe::var::text::particleaxialsprite_mvfm;   // "particleaxialsprite.mvfm"
constexpr u32 kText_particlefloating_mvfm = game::exe::var::text::particlefloating_mvfm;   // "particlefloating.mvfm"
constexpr u32 kText_particlesprite_mvfm = game::exe::var::text::particlesprite_mvfm;   // "particlesprite.mvfm"
constexpr u32 kText_pcpc_mvfm = game::exe::var::text::pcpc_mvfm;   // "pcpc.mvfm"
constexpr u32 kText_pf42_mvfm = game::exe::var::text::pf42_mvfm;   // "pf42.mvfm"
constexpr u32 kText_pf42nc_mvfm = game::exe::var::text::pf42nc_mvfm;   // "pf42nc.mvfm"
constexpr u32 kText_pf43_mvfm = game::exe::var::text::pf43_mvfm;   // "pf43.mvfm"
constexpr u32 kText_pf43cc_mvfm = game::exe::var::text::pf43cc_mvfm;   // "pf43cc.mvfm"
constexpr u32 kText_pf43ccuf41uf41uf42uf42_mvfm = game::exe::var::text::pf43ccuf41uf41uf42uf42_mvfm;   // "pf43ccuf41uf41uf42uf42.mvfm"
constexpr u32 kText_pf43ccuf42_mvfm = game::exe::var::text::pf43ccuf42_mvfm;   // "pf43ccuf42.mvfm"
constexpr u32 kText_pf43ccuf42uf42_mvfm = game::exe::var::text::pf43ccuf42uf42_mvfm;   // "pf43ccuf42uf42.mvfm"
constexpr u32 kText_pf43ccuf43uf42uf42_mvfm = game::exe::var::text::pf43ccuf43uf42uf42_mvfm;   // "pf43ccuf43uf42uf42.mvfm"
constexpr u32 kText_pf43nf43cc_mvfm = game::exe::var::text::pf43nf43cc_mvfm;   // "pf43nf43cc.mvfm"
constexpr u32 kText_pf43nf43tf43bf43uf42cc_mvfm = game::exe::var::text::pf43nf43tf43bf43uf42cc_mvfm;   // "pf43nf43tf43bf43uf42cc.mvfm"
constexpr u32 kText_pf43nf43tf43bf43uf42wf44if44_mvfm = game::exe::var::text::pf43nf43tf43bf43uf42wf44if44_mvfm;   // "pf43nf43tf43bf43uf42wf44if44.mvfm"
constexpr u32 kText_pf43nf43uf42_mvfm = game::exe::var::text::pf43nf43uf42_mvfm;   // "pf43nf43uf42.mvfm"
constexpr u32 kText_pf43nf43uf42cc_mvfm = game::exe::var::text::pf43nf43uf42cc_mvfm;   // "pf43nf43uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42ccif41_mvfm = game::exe::var::text::pf43nf43uf42ccif41_mvfm;   // "pf43nf43uf42ccif41.mvfm"
constexpr u32 kText_pf43nf43uf42if41_mvfm = game::exe::var::text::pf43nf43uf42if41_mvfm;   // "pf43nf43uf42if41.mvfm"
constexpr u32 kText_pf43nf43uf42tf43bf43_mvfm = game::exe::var::text::pf43nf43uf42tf43bf43_mvfm;   // "pf43nf43uf42tf43bf43.mvfm"
constexpr u32 kText_pf43nf43uf42tf43bf43if41_mvfm = game::exe::var::text::pf43nf43uf42tf43bf43if41_mvfm;   // "pf43nf43uf42tf43bf43if41.mvfm"
constexpr u32 kText_pf43nf43uf42uf41_mvfm = game::exe::var::text::pf43nf43uf42uf41_mvfm;   // "pf43nf43uf42uf41.mvfm"
constexpr u32 kText_pf43nf43uf42uf41cf43_mvfm = game::exe::var::text::pf43nf43uf42uf41cf43_mvfm;   // "pf43nf43uf42uf41cf43.mvfm"
constexpr u32 kText_pf43nf43uf42uf42_mvfm = game::exe::var::text::pf43nf43uf42uf42_mvfm;   // "pf43nf43uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42tf43bf43_mvfm = game::exe::var::text::pf43nf43uf42uf42tf43bf43_mvfm;   // "pf43nf43uf42uf42tf43bf43.mvfm"
constexpr u32 kText_pf43nf43uf42uf42tf43bf43cc_mvfm = game::exe::var::text::pf43nf43uf42uf42tf43bf43cc_mvfm;   // "pf43nf43uf42uf42tf43bf43cc.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42_mvfm = game::exe::var::text::pf43nf43uf42uf42uf42_mvfm;   // "pf43nf43uf42uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42cc_mvfm = game::exe::var::text::pf43nf43uf42uf42uf42cc_mvfm;   // "pf43nf43uf42uf42uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42uf42_mvfm = game::exe::var::text::pf43nf43uf42uf42uf42uf42_mvfm;   // "pf43nf43uf42uf42uf42uf42.mvfm"
constexpr u32 kText_pf43nf43uf42uf42uf42uf42cc_mvfm = game::exe::var::text::pf43nf43uf42uf42uf42uf42cc_mvfm;   // "pf43nf43uf42uf42uf42uf42cc.mvfm"
constexpr u32 kText_pf43nf43uf42wf44if44_mvfm = game::exe::var::text::pf43nf43uf42wf44if44_mvfm;   // "pf43nf43uf42wf44if44.mvfm"
constexpr u32 kText_pf43nf43uf43_mvfm = game::exe::var::text::pf43nf43uf43_mvfm;   // "pf43nf43uf43.mvfm"
constexpr u32 kText_pf43nf43uf44uf42_mvfm = game::exe::var::text::pf43nf43uf44uf42_mvfm;   // "pf43nf43uf44uf42.mvfm"
constexpr u32 kText_pf43uf41uf42_mvfm = game::exe::var::text::pf43uf41uf42_mvfm;   // "pf43uf41uf42.mvfm"
constexpr u32 kText_pf43uf42_mvfm = game::exe::var::text::pf43uf42_mvfm;   // "pf43uf42.mvfm"
constexpr u32 kText_pf43uf42cc_mvfm = game::exe::var::text::pf43uf42cc_mvfm;   // "pf43uf42cc.mvfm"
constexpr u32 kText_pf43uf42ccuf43_mvfm = game::exe::var::text::pf43uf42ccuf43_mvfm;   // "pf43uf42ccuf43.mvfm"
constexpr u32 kText_pf43uf42uf44uf43_mvfm = game::exe::var::text::pf43uf42uf44uf43_mvfm;   // "pf43uf42uf44uf43.mvfm"
constexpr u32 kText_pf43uf43cc_mvfm = game::exe::var::text::pf43uf43cc_mvfm;   // "pf43uf43cc.mvfm"
constexpr u32 kText_pf43uf43ccuf44uf41_mvfm = game::exe::var::text::pf43uf43ccuf44uf41_mvfm;   // "pf43uf43ccuf44uf41.mvfm"
constexpr u32 kText_pf44ccccuf42uf42_mvfm = game::exe::var::text::pf44ccccuf42uf42_mvfm;   // "pf44ccccuf42uf42.mvfm"
constexpr u32 kText_pf44ccuf24uf42_mvfm = game::exe::var::text::pf44ccuf24uf42_mvfm;   // "pf44ccuf24uf42.mvfm"
constexpr u32 kText_pf44ccuf44uf24uf42uf22_mvfm = game::exe::var::text::pf44ccuf44uf24uf42uf22_mvfm;   // "pf44ccuf44uf24uf42uf22.mvfm"
constexpr u32 kText_pf44if43wf43uf44uf42_mvfm = game::exe::var::text::pf44if43wf43uf44uf42_mvfm;   // "pf44if43wf43uf44uf42.mvfm"
constexpr u32 kText_pf44uf42_mvfm = game::exe::var::text::pf44uf42_mvfm;   // "pf44uf42.mvfm"
constexpr u32 kText_pf44uf42uf42_mvfm = game::exe::var::text::pf44uf42uf42_mvfm;   // "pf44uf42uf42.mvfm"
constexpr u32 kText_pf44uf42uf42uf42uf42_mvfm = game::exe::var::text::pf44uf42uf42uf42uf42_mvfm;   // "pf44uf42uf42uf42uf42.mvfm"
constexpr u32 kText_pf44uf42uf42uf42uf42uf42_mvfm = game::exe::var::text::pf44uf42uf42uf42uf42uf42_mvfm;   // "pf44uf42uf42uf42uf42uf42.mvfm"
constexpr u32 kText_position_mvfm = game::exe::var::text::position_mvfm;   // "position.mvfm"
constexpr u32 kText_projocean_mvfm = game::exe::var::text::projocean_mvfm;   // "projocean.mvfm"
constexpr u32 kText_projoceanfull_mvfm = game::exe::var::text::projoceanfull_mvfm;   // "projoceanfull.mvfm"
constexpr u32 kText_river_mvfm = game::exe::var::text::river_mvfm;   // "river.mvfm"
constexpr u32 kText_rope_mvfm = game::exe::var::text::rope_mvfm;   // "rope.mvfm"
constexpr u32 kText_sdn3 = game::exe::var::text::sdn3;   // "sdn3"
constexpr u32 kText_shadowmap_mvfm = game::exe::var::text::shadowmap_mvfm;   // "shadowmap.mvfm"
constexpr u32 kText_ship_mvfm = game::exe::var::text::ship_mvfm;   // "ship.mvfm"
constexpr u32 kText_shipvc_mvfm = game::exe::var::text::shipvc_mvfm;   // "shipvc.mvfm"
constexpr u32 kText_shore_mvfm = game::exe::var::text::shore_mvfm;   // "shore.mvfm"
constexpr u32 kText_simple_mvfm = game::exe::var::text::simple_mvfm;   // "simple.mvfm"
constexpr u32 kText_simplecolor2_mvfm = game::exe::var::text::simplecolor2_mvfm;   // "simplecolor2.mvfm"
constexpr u32 kText_simplecolor_mvfm = game::exe::var::text::simplecolor_mvfm;   // "simplecolor.mvfm"
constexpr u32 kText_simpleindexed_mvfm = game::exe::var::text::simpleindexed_mvfm;   // "simpleindexed.mvfm"
constexpr u32 kText_skinedUW_mvfm = game::exe::var::text::skinedUW_mvfm;   // "skinedUW.mvfm"
constexpr u32 kText_skined_mvfm = game::exe::var::text::skined_mvfm;   // "skined.mvfm"
constexpr u32 kText_ss2 = game::exe::var::text::ss2;   // "ss2"
constexpr u32 kText_ss4 = game::exe::var::text::ss4;   // "ss4"
constexpr u32 kText_ssn2 = game::exe::var::text::ssn2;   // "ssn2"
constexpr u32 kText_ssn4 = game::exe::var::text::ssn4;   // "ssn4"
constexpr u32 kText_terraindx9ati_mvfm = game::exe::var::text::terraindx9ati_mvfm;   // "terraindx9ati.mvfm"
constexpr u32 kText_traceline_mvfm = game::exe::var::text::traceline_mvfm;   // "traceline.mvfm"
constexpr u32 kText_transformpps_mvfm = game::exe::var::text::transformpps_mvfm;   // "transformpps.mvfm"
constexpr u32 kText_ub4 = game::exe::var::text::ub4;   // "ub4"
constexpr u32 kText_ubn4 = game::exe::var::text::ubn4;   // "ubn4"
constexpr u32 kText_ud3 = game::exe::var::text::ud3;   // "ud3"
constexpr u32 kText_usn2 = game::exe::var::text::usn2;   // "usn2"
constexpr u32 kText_usn4 = game::exe::var::text::usn4;   // "usn4"
constexpr u32 kText_uterrain3_mvfm = game::exe::var::text::uterrain3_mvfm;   // "uterrain3.mvfm"
constexpr u32 kText_uterrain4_mvfm = game::exe::var::text::uterrain4_mvfm;   // "uterrain4.mvfm"
constexpr u32 kText_waterparticle_mvfm = game::exe::var::text::waterparticle_mvfm;   // "waterparticle.mvfm"
constexpr u32 kText_waterspray_mvfm = game::exe::var::text::waterspray_mvfm;   // "waterspray.mvfm"
constexpr u32 kText_watertracer_mvfm = game::exe::var::text::watertracer_mvfm;   // "watertracer.mvfm"
constexpr u32 kText_watertracerskined_mvfm = game::exe::var::text::watertracerskined_mvfm;   // "watertracerskined.mvfm"
constexpr u32 kText_watertracerskinedstatic_mvfm = game::exe::var::text::watertracerskinedstatic_mvfm;   // "watertracerskinedstatic.mvfm"
inline s32& g_E13070 = global<s32>(game::exe::var::data::data_E13070);
inline s32& g_E13074 = global<s32>(game::exe::var::data::data_E13074);
inline u8& g_108D4B8 = global<u8>(game::exe::var::data::data_108D4B8);
inline s32& g_108D4C8 = global<s32>(game::exe::var::data::data_108D4C8);
inline HardwareVertexLayoutTree& g_108D530 = global<HardwareVertexLayoutTree>(game::exe::var::render::vertexLayouts);
inline String& g_108D5A8 = global<String>(game::exe::var::data::data_108D5A8);
inline s32& g_108D5B0 = global<s32>(game::exe::var::data::data_108D5B0);
inline String& g_108D5B4 = global<String>(game::exe::var::data::data_108D5B4);
inline s32& g_108D5BC = global<s32>(game::exe::var::data::data_108D5BC);
inline String& g_108D5C0 = global<String>(game::exe::var::data::data_108D5C0);
inline s32& g_108D5C8 = global<s32>(game::exe::var::data::data_108D5C8);
inline String& g_108D5CC = global<String>(game::exe::var::data::data_108D5CC);
inline s32& g_108D5D4 = global<s32>(game::exe::var::data::data_108D5D4);
inline String& g_108D5D8 = global<String>(game::exe::var::data::data_108D5D8);
inline s32& g_108D5E0 = global<s32>(game::exe::var::data::data_108D5E0);
inline String& g_108D5E4 = global<String>(game::exe::var::data::data_108D5E4);
inline s32& g_108D5EC = global<s32>(game::exe::var::data::data_108D5EC);
inline String& g_108D5F0 = global<String>(game::exe::var::data::data_108D5F0);
inline s32& g_108D5F8 = global<s32>(game::exe::var::data::data_108D5F8);
inline String& g_108D5FC = global<String>(game::exe::var::data::data_108D5FC);
inline s32& g_108D604 = global<s32>(game::exe::var::data::data_108D604);
inline String& g_108D608 = global<String>(game::exe::var::data::data_108D608);
inline s32& g_108D610 = global<s32>(game::exe::var::data::data_108D610);
inline String& g_108D614 = global<String>(game::exe::var::data::data_108D614);
inline s32& g_108D61C = global<s32>(game::exe::var::data::data_108D61C);
inline String& g_108D620 = global<String>(game::exe::var::data::data_108D620);
inline s32& g_108D628 = global<s32>(game::exe::var::data::data_108D628);
inline String& g_108D62C = global<String>(game::exe::var::data::data_108D62C);
inline s32& g_108D634 = global<s32>(game::exe::var::data::data_108D634);
inline String& g_108D638 = global<String>(game::exe::var::data::data_108D638);
inline s32& g_108D640 = global<s32>(game::exe::var::data::data_108D640);
inline String& g_108D644 = global<String>(game::exe::var::data::data_108D644);
inline s32& g_108D64C = global<s32>(game::exe::var::data::data_108D64C);
inline String& g_108D650 = global<String>(game::exe::var::data::data_108D650);
inline s32& g_108D658 = global<s32>(game::exe::var::data::data_108D658);
inline String& g_108D65C = global<String>(game::exe::var::data::data_108D65C);
inline s32& g_108D664 = global<s32>(game::exe::var::data::data_108D664);
inline String& g_108D668 = global<String>(game::exe::var::data::data_108D668);
inline s32& g_108D670 = global<s32>(game::exe::var::data::data_108D670);
inline String& g_108D678 = global<String>(game::exe::var::data::data_108D678);
inline s32& g_108D680 = global<s32>(game::exe::var::data::data_108D680);
inline String& g_108D684 = global<String>(game::exe::var::data::data_108D684);
inline s32& g_108D68C = global<s32>(game::exe::var::data::data_108D68C);
inline String& g_108D690 = global<String>(game::exe::var::data::data_108D690);
inline s32& g_108D698 = global<s32>(game::exe::var::data::data_108D698);
inline String& g_108D69C = global<String>(game::exe::var::data::data_108D69C);
inline s32& g_108D6A4 = global<s32>(game::exe::var::data::data_108D6A4);
inline String& g_108D6A8 = global<String>(game::exe::var::data::data_108D6A8);
inline s32& g_108D6B0 = global<s32>(game::exe::var::data::data_108D6B0);
inline String& g_108D6B4 = global<String>(game::exe::var::data::data_108D6B4);
inline s32& g_108D6BC = global<s32>(game::exe::var::data::data_108D6BC);
inline String& g_108D6C0 = global<String>(game::exe::var::data::data_108D6C0);
inline s32& g_108D6C8 = global<s32>(game::exe::var::data::data_108D6C8);
inline String& g_108D6CC = global<String>(game::exe::var::data::data_108D6CC);
inline s32& g_108D6D4 = global<s32>(game::exe::var::data::data_108D6D4);
inline u8& g_108D6D8 = global<u8>(game::exe::var::data::data_108D6D8);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline s32& g_108FE88 = global<s32>(game::exe::var::render::entries);
namespace exe {
inline Object_27* HardwareVertexLayoutTree_AdvanceIterator(Word self) { return callVia<Object_27*>(k3_00B20DC0, game::exe::fn::render::BSP_HardwareVertexLayoutTree_AdvanceIterator, self); }
inline s32 RendererRecords16_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B228B0, game::exe::fn::render::BSP_RendererRecords16_Reserve, self, {a1}); }
inline s32 RendererCapabilityRecords_Resize(Word self, Word a1) { return callVia<s32>(k3_00B23120, game::exe::fn::render::BSP_RendererCapabilityRecords_Resize, self, {a1}); }
inline s32 D3D9Renderer_CaptureDefaultSurfaces(Word self) { return callVia<s32>(k3_00B238D0, game::exe::fn::render::BSP_D3D9Renderer_CaptureDefaultSurfaces, self); }
inline s32 D3D9Renderer_SetRenderStateCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24460, game::exe::fn::d3D9Renderer::setRenderStateCached, self, {a1, a2}); }
inline s32 D3D9Renderer_SetStreamFrequencyCached(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B24A40, game::exe::fn::render::BSP_D3D9Renderer_SetStreamFrequencyCached, self, {a1, a2}); }
inline s32 RendererCapabilityRecords_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_00B25E60, game::exe::fn::render::BSP_RendererCapabilityRecords_CopyAssign, self, {a1}); }
inline s32 HardwareLayoutPair_Copy(Word self, Word a1) { return callVia<s32>(k3_00B25EF0, game::exe::fn::other::BSP_HardwareLayoutPair_Copy, self, {a1}); }
inline s32 RendererCapabilityDwords_Resize(Word self, Word a1) { return callVia<s32>(k3_00B260B0, game::exe::fn::render::BSP_RendererCapabilityDwords_Resize, self, {a1}); }
inline s32 D3D9Renderer_InitializeDefaultStates(Word self) { return callVia<s32>(k3_00B26170, game::exe::fn::render::BSP_D3D9Renderer_InitializeDefaultStates, self); }
inline s32 HardwareLayoutTree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B28220, game::exe::fn::other::BSP_HardwareLayoutTree_Find, self, {a1, a2}); }
inline s32 HardwareLayoutPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B282B0, game::exe::fn::other::BSP_HardwareLayoutPair_Construct, self, {a1, a2}); }
inline s32 D3D9Renderer_RecreateDevice(Word self) { return callVia<s32>(k3_00B29670, game::exe::fn::render::recreate, self); }
inline s32 RendererCapabilityHeaders_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B29D40, game::exe::fn::render::BSP_RendererCapabilityHeaders_Reserve, self, {a1}); }
inline s32 D3D9Renderer_ProcessDeviceReset(Word self) { return callVia<s32>(k3_00B2ABD0, game::exe::fn::render::checkCard, self); }
inline s32 RendererCapabilityHeaders_Resize(Word self, Word a1) { return callVia<s32>(k3_00B2AE20, game::exe::fn::render::BSP_RendererCapabilityHeaders_Resize, self, {a1}); }
inline s32 D3D9Renderer_EndFrameAndPresent(Word self, Word a1) { return callVia<s32>(k3_00B2D8E0, game::exe::fn::render::BSP_D3D9Renderer_EndFrameAndPresent, self, {a1}); }
inline Object_27* HardwareVertexLayoutTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<Object_27*>(k3_00B2EF00, game::exe::fn::render::BSP_HardwareVertexLayoutTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 HardwareLayoutTree_InsertPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B2F540, game::exe::fn::other::BSP_HardwareLayoutTree_InsertPair, self, {a1, a2}); }
inline s32 RendererCapabilities_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_RendererCapabilities_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B46A70, game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, self, edx_); }
inline s32 VertexDeclaration_GetElementCount(Word self) { return callVia<s32>(k3_00B47900, game::exe::fn::scene::elements, self); }
inline s32 VertexDeclaration_AppendElement(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B48330, game::exe::fn::render::BSP_VertexDeclaration_AppendElement, self, {a1, a2, a3}); }
inline VertexDeclaration* NativeVertexDeclaration_AllocateRawSlot() { return callVia<VertexDeclaration*>(k3_00B488C0, game::exe::fn::render::BSP_NativeVertexDeclaration_AllocateRawSlot, 0); }
inline VertexDeclaration* VertexDeclaration_Construct(Word self) { return callVia<VertexDeclaration*>(k3_00B48AF0, game::exe::fn::render::BSP_VertexDeclaration_Construct, self); }
inline D3D9VertexBuffer* NativePhysicalIndexPool_AcquireSlot() { return callVia<D3D9VertexBuffer*>(k3_00B4B350, game::exe::fn::other::BSP_NativePhysicalIndexPool_AcquireSlot, 0); }
inline D3D9VertexBuffer* NativePhysicalVertexPool_AcquireSlot() { return callVia<D3D9VertexBuffer*>(k3_00B4B360, game::exe::fn::render::BSP_NativePhysicalVertexPool_AcquireSlot, 0); }
inline Object_12* D3D9IndexBuffer_Construct(Word self) { return callVia<Object_12*>(k3_00B4BB60, game::exe::fn::render::BSP_D3D9IndexBuffer_Construct, self); }
inline Object_11* D3D9VertexBuffer_Construct(Word self) { return callVia<Object_11*>(k3_00B4BBB0, game::exe::fn::render::BSP_D3D9VertexBuffer_Construct, self); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<GeneratedModel*>(k3_00B4C700, game::exe::fn::render::BSP_D3D9Renderer_CreateGeneratedModel, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00B51A20, game::exe::fn::render::BSP_RenderEntry_Initialize, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline D3D9VertexLayout* HardwareVertexLayout_AllocatePooledStorage() { return callVia<D3D9VertexLayout*>(k3_00B606F0, game::exe::fn::render::BSP_HardwareVertexLayout_AllocatePooledStorage, 0); }
inline D3D9VertexLayout* D3D9VertexLayout_ConstructFromStreams(Word self, Word a1) { return callVia<D3D9VertexLayout*>(k3_00B60CB0, game::exe::fn::render::BSP_D3D9VertexLayout_ConstructFromStreams, self, {a1}); }
inline Object_15* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_15*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline Object_17* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_17*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_1252783(Word self, Word a1) { return call<s32>(0x1252783, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_22* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<Object_22*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
