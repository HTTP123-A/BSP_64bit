// import_thunks.cpp - laneC6 17.12: the exe's import thunks (6 bytes: jmp dword ptr [import table slot]).
// The exe jumps with every register and the stack as the caller left them; plain::leaveTo does the same jump, so ecx/edx/eax/st0 and who pops
// the arguments stay the import's own business (the older typed texts in lanec_network/lanec_script/... passed ecx = 0 and popped a guessed count).
// Proof: one instruction each (tools: scratchpad lc6/gen_thunks.py checks the bytes FF 25 <slot> with capstone); the fault sim has no case for
// these because its exe side cannot run an import ("exe calls something without code").
#include "own/auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/exe/addresses.h"

namespace game::lanec_thunks {
namespace {
using x32::Cpu;
// A4C290: jmp dword ptr [CE2510] (was lanec_network/function_A4C290 in xnetworka47a20_01.cpp)
void thunk_A4C290(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::fmodex_getCPUUsage_System_FMOD_QAG_AW4FMOD_RESULT_PAM000_Z)); }
// A4C296: jmp dword ptr [CE2568] (was lanec_weapons/function_A4C296 in xweapons4887a0_01.cpp)
void thunk_A4C296(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::fmodex_getChannelsPlaying_System_FMOD_QAG_AW4FMOD_RESULT_PAH_Z)); }
// A4C29C: jmp dword ptr [CE2058] (was lanec_network/function_A4C29C in xnetworka47a20_01.cpp)
void thunk_A4C29C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::dsound_ordinal_1)); }
// A4C2A2: jmp dword ptr [CE205C] (was lanec_network/function_A4C2A2 in xnetworka47a20_01.cpp)
void thunk_A4C2A2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::dsound_ordinal_2)); }
// A4C2AE: jmp dword ptr [CE23E4] (was lanec_script/function_A4C2AE in xscript42d7e0_01.cpp)
void thunk_A4C2AE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::d3dx9_40_D3DXFloat16To32Array)); }
// A4D356: jmp dword ptr [CE23D0] (was lanec_scene/function_A4D356 in xscene41c1f0_01.cpp)
void thunk_A4D356(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::binkw32_BinkSetSoundSystem_8)); }
// A4D3F2: jmp dword ptr [CE2698] (was lanec_weapons/function_A4D3F2 in xweapons4887a0_01.cpp)
void thunk_A4D3F2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5277)); }
// A4D3F8: jmp dword ptr [CE2694] (was lanec_camera_and_input/function_A4D3F8 in xcamera_and_input41c0f0_01.cpp)
void thunk_A4D3F8(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5256)); }
// A4D3FE: jmp dword ptr [CE2690] (was lanec_network/function_A4D3FE in xnetworka47a20_01.cpp)
void thunk_A4D3FE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5312)); }
// A4D404: jmp dword ptr [CE268C] (was lanec_network/function_A4D404 in xnetworka47a20_01.cpp)
void thunk_A4D404(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5281)); }
// A4D40A: jmp dword ptr [CE2688] (was lanec_network/function_A4D40A in xnetworka47a20_01.cpp)
void thunk_A4D40A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5286)); }
// A4D410: jmp dword ptr [CE2684] (was lanec_network/function_A4D410 in xnetworka47a20_01.cpp)
void thunk_A4D410(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5284)); }
// A4D416: jmp dword ptr [CE2680] (was lanec_network/function_A4D416 in xnetwork6e8320_01.cpp)
void thunk_A4D416(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5254)); }
// A4D41C: jmp dword ptr [CE267C] (was lanec_mission/function_A4D41C in xmission4293f0_01.cpp)
void thunk_A4D41C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5292)); }
// A4D422: jmp dword ptr [CE2678] (was lanec_script/function_A4D422 in xscript40ee00_01.cpp)
void thunk_A4D422(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_1082)); }
// A4D428: jmp dword ptr [CE2674] (was lanec_network/function_A4D428 in xnetworka47a20_01.cpp)
void thunk_A4D428(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5317)); }
// A4D42E: jmp dword ptr [CE2670] (was lanec_scene/function_A4D42E in xscene41c7b0_01.cpp)
void thunk_A4D42E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_1083)); }
// A4D434: jmp dword ptr [CE266C] (was lanec_weapons/function_A4D434 in xweapons4887a0_01.cpp)
void thunk_A4D434(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_82)); }
// A4D43A: jmp dword ptr [CE2668] (was lanec_network/function_A4D43A in xnetworka47a20_01.cpp)
void thunk_A4D43A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5216)); }
// A4D440: jmp dword ptr [CE2664] (was lanec_network/function_A4D440 in xnetworka47a20_01.cpp)
void thunk_A4D440(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5252)); }
// A4D446: jmp dword ptr [CE2660] (was lanec_sound/function_A4D446 in xsound472ff0_01.cpp)
void thunk_A4D446(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5365)); }
// A4D44C: jmp dword ptr [CE265C] (was lanec_sound/function_A4D44C in xsound472ff0_01.cpp)
void thunk_A4D44C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5215)); }
// A4D452: jmp dword ptr [CE2658] (was lanec_network/function_A4D452 in xnetwork42dfd0_01.cpp)
void thunk_A4D452(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_78)); }
// A4D458: jmp dword ptr [CE2654] (was lanec_network/function_A4D458 in xnetwork42dfd0_01.cpp)
void thunk_A4D458(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_71)); }
// A4D45E: jmp dword ptr [CE2650] (was lanec_scene/function_A4D45E in xscene4c2ce0_01.cpp)
void thunk_A4D45E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_72)); }
// A4D464: jmp dword ptr [CE264C] (was lanec_menu/function_A4D464 in xmenua4d464_01.cpp)
void thunk_A4D464(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5303)); }
// A4D46A: jmp dword ptr [CE2648] (was lanec_script/function_A4D46A in xscript5b7f60_01.cpp)
void thunk_A4D46A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5007)); }
// A4D470: jmp dword ptr [CE2644] (was lanec_menu/function_A4D470 in xmenua4d464_01.cpp)
void thunk_A4D470(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5214)); }
// A4D476: jmp dword ptr [CE2640] (was lanec_ai/function_A4D476 in xai419960_01.cpp)
void thunk_A4D476(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5003)); }
// A4D47C: jmp dword ptr [CE263C] (was lanec_menu/function_A4D47C in xmenua4d464_01.cpp)
void thunk_A4D47C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5264)); }
// A4D482: jmp dword ptr [CE2638] (was lanec_menu/function_A4D482 in xmenu44e9b0_01.cpp)
void thunk_A4D482(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5265)); }
// A4D488: jmp dword ptr [CE2634] (was lanec_ai/function_A4D488 in xai419960_01.cpp)
void thunk_A4D488(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_56)); }
// A4D48E: jmp dword ptr [CE2630] (was lanec_menu/function_A4D48E in xmenua4d464_01.cpp)
void thunk_A4D48E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_57)); }
// A4D494: jmp dword ptr [CE262C] (was lanec_network/function_A4D494 in xnetwork468cd0_01.cpp)
void thunk_A4D494(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_38)); }
// A4D49A: jmp dword ptr [CE2628] (was lanec_menu/function_A4D49A in xmenua4d464_01.cpp)
void thunk_A4D49A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_60)); }
// A4D4A0: jmp dword ptr [CE2624] (was lanec_menu/XUserReadProfileSettings in xmenu44e9b0_01.cpp)
void thunk_A4D4A0(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5331)); }
// A4D4A6: jmp dword ptr [CE2620] (was lanec_camera_and_input/function_A4D4A6 in xcamera_and_input41c0f0_01.cpp)
void thunk_A4D4A6(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5251)); }
// A4D4AC: jmp dword ptr [CE261C] (was lanec_camera_and_input/function_A4D4AC in xcamera_and_input41c0f0_01.cpp)
void thunk_A4D4AC(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5360)); }
// A4D4B2: jmp dword ptr [CE2618] (was lanec_scene/function_A4D4B2 in xscene8fa2a0_01.cpp)
void thunk_A4D4B2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5356)); }
// A4D4B8: jmp dword ptr [CE26B4] (was lanec_menu/function_A4D4B8 in xmenua4d464_01.cpp)
void thunk_A4D4B8(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5355)); }
// A4D4BE: jmp dword ptr [CE2610] (was lanec_menu/function_A4D4BE in xmenua4d464_01.cpp)
void thunk_A4D4BE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5354)); }
// A4D4CA: jmp dword ptr [CE2608] (was lanec_menu/function_A4D4CA in xmenu443090_01.cpp)
void thunk_A4D4CA(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_75)); }
// A4D4D0: jmp dword ptr [CE2604] (was lanec_menu/function_A4D4D0 in xmenua4d464_01.cpp)
void thunk_A4D4D0(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_73)); }
// A4D4D6: jmp dword ptr [CE2600] (was lanec_menu/function_A4D4D6 in xmenua4d464_01.cpp)
void thunk_A4D4D6(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_7)); }
// A4D4DC: jmp dword ptr [CE25FC] (was lanec_menu/function_A4D4DC in xmenua4d464_01.cpp)
void thunk_A4D4DC(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_6)); }
// A4D4E2: jmp dword ptr [CE25F8] (was lanec_menu/function_A4D4E2 in xmenua4d464_01.cpp)
void thunk_A4D4E2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_11)); }
// A4D4E8: jmp dword ptr [CE25F4] (was lanec_scene/XSocketWSAGetLastError in xscene8fa2a0_01.cpp)
void thunk_A4D4E8(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_27)); }
// A4D4EE: jmp dword ptr [CE25F0] (was lanec_menu/XSocketCreate in xmenua4d464_01.cpp)
void thunk_A4D4EE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_3)); }
// A4D4F4: jmp dword ptr [CE25EC] (was lanec_menu/XNetRegisterKey in xmenua4d464_01.cpp)
void thunk_A4D4F4(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_55)); }
// A4D4FA: jmp dword ptr [CE25E8] (was lanec_menu/XNetCreateKey in xmenua4d464_01.cpp)
void thunk_A4D4FA(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_54)); }
// A4D500: jmp dword ptr [CE25E4] (was lanec_menu/XSocketClose in xmenua4d464_01.cpp)
void thunk_A4D500(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_4)); }
// A4D506: jmp dword ptr [CE25E0] (was lanec_menu/XSessionArbitrationRegister in xmenua4d464_01.cpp)
void thunk_A4D506(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5333)); }
// A4D50C: jmp dword ptr [CE258C] (was lanec_menu/XSessionStart in xmenua4d464_01.cpp)
void thunk_A4D50C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5318)); }
// A4D512: jmp dword ptr [CE2588] (was lanec_menu/XSessionEnd in xmenua4d464_01.cpp)
void thunk_A4D512(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5332)); }
// A4D518: jmp dword ptr [CE26B8] (was lanec_menu/XSessionJoinRemote in xmenua4d464_01.cpp)
void thunk_A4D518(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5326)); }
// A4D51E: jmp dword ptr [CE26B0] (was lanec_menu/XSessionDelete in xmenua4d464_01.cpp)
void thunk_A4D51E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5330)); }
// A4D524: jmp dword ptr [CE26AC] (was lanec_menu/XSessionCreate in xmenua4d464_01.cpp)
void thunk_A4D524(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5300)); }
// A4D52A: jmp dword ptr [CE26A8] (was lanec_menu/XSessionJoinLocal in xmenua4d464_01.cpp)
void thunk_A4D52A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5327)); }
// A4D530: jmp dword ptr [CE2614] (was lanec_menu/XSessionLeaveLocal in xmenua4d464_01.cpp)
void thunk_A4D530(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5325)); }
// A4D536: jmp dword ptr [CE2590] (was lanec_menu/XSessionLeaveRemote in xmenua4d464_01.cpp)
void thunk_A4D536(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5336)); }
// A4D53C: jmp dword ptr [CE2594] (was lanec_menu/XNetRandom in xmenua4d464_01.cpp)
void thunk_A4D53C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_53)); }
// A4D542: jmp dword ptr [CE2598] (was lanec_scene/XSocketHTONS in xscene8fa2a0_01.cpp)
void thunk_A4D542(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_40)); }
// A4D54E: jmp dword ptr [CE269C] (was lanec_scene/XSocketRecvFrom in xscene8fa2a0_01.cpp)
void thunk_A4D54E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_20)); }
// A4D554: jmp dword ptr [CE26A0] (was lanec_network/XSocketSend in xnetworka4d554_01.cpp)
void thunk_A4D554(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_22)); }
// A4D55A: jmp dword ptr [CE26A4] (was lanec_scene/XSocketSendTo in xscene8fa2a0_01.cpp)
void thunk_A4D55A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_24)); }
// A4D560: jmp dword ptr [CE26BC] (was lanec_script/XUserGetSigninInfo in xscript40ee00_01.cpp)
void thunk_A4D560(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5267)); }
// A4D566: jmp dword ptr [CE26C0] (was lanec_scene/function_A4D566 in xscene41c1f0_01.cpp)
void thunk_A4D566(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5263)); }
// A4D56C: jmp dword ptr [CE26C4] (was lanec_scene/function_A4D56C in xscene41c1f0_01.cpp)
void thunk_A4D56C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5261)); }
// A4D572: jmp dword ptr [CE26C8] (was lanec_menu/function_A4D572 in xmenu46a400_01.cpp)
void thunk_A4D572(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5262)); }
// A4D578: jmp dword ptr [CE26CC] (was lanec_network/XStorageBuildServerPath in xnetworka4d554_01.cpp)
void thunk_A4D578(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5344)); }
// A4D57E: jmp dword ptr [CE26D0] (was lanec_network/XStorageDownloadToMemoryGetProgress in xnetworka4d554_01.cpp)
void thunk_A4D57E(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5307)); }
// A4D584: jmp dword ptr [CE26D4] (was lanec_network/XStorageDownloadToMemory in xnetworka4d554_01.cpp)
void thunk_A4D584(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5345)); }
// A4D58A: jmp dword ptr [CE26D8] (was lanec_network/XStorageUploadFromMemoryGetProgress in xnetworka4d554_01.cpp)
void thunk_A4D58A(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5304)); }
// A4D590: jmp dword ptr [CE26DC] (was lanec_network/XStorageUploadFromMemory in xnetworka4d554_01.cpp)
void thunk_A4D590(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5305)); }
// A4D596: jmp dword ptr [CE26E0] (was lanec_script/XUserWriteAchievements in xscript40ee00_01.cpp)
void thunk_A4D596(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5278)); }
// A4D59C: jmp dword ptr [CE26E4] (was lanec_network/XLiveGetUpdateInformation in xnetworka4d554_01.cpp)
void thunk_A4D59C(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5022)); }
// A4D5A2: jmp dword ptr [CE26E8] (was lanec_script/XLiveUpdateSystem in xscript40ee00_01.cpp)
void thunk_A4D5A2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5024)); }
// A4D5A8: jmp dword ptr [CE26EC] (was lanec_script/XInviteGetAcceptedInfo in xscript40ee00_01.cpp)
void thunk_A4D5A8(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5315)); }
// A4D5AE: jmp dword ptr [CE26F0] (was lanec_script/XNotifyGetNext in xscript40ee00_01.cpp)
void thunk_A4D5AE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_651)); }
// A4D5B4: jmp dword ptr [CE26F4] (was lanec_script/XNotifyCreateListener in xscript40ee00_01.cpp)
void thunk_A4D5B4(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5270)); }
// A4D5BA: jmp dword ptr [CE26F8] (was lanec_script/XShowSigninUI in xscript40ee00_01.cpp)
void thunk_A4D5BA(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5260)); }
// A4D5C0: jmp dword ptr [CE26FC] (was lanec_script/XShowMessageBoxUI in xscript40ee00_01.cpp)
void thunk_A4D5C0(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5266)); }
// A4D5C6: jmp dword ptr [CE2700] (was lanec_network/XNetSetSystemLinkPort in xnetwork468cd0_01.cpp)
void thunk_A4D5C6(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_84)); }
// A4D5CC: jmp dword ptr [CE2704] (was lanec_network/XWSACleanup in xnetwork468cd0_01.cpp)
void thunk_A4D5CC(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_2)); }
// A4D5D2: jmp dword ptr [CE2708] (was lanec_network/XWSAStartup in xnetwork468cd0_01.cpp)
void thunk_A4D5D2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_1)); }
// A4D5D8: jmp dword ptr [CE270C] (was lanec_network/XOnlineStartup in xnetwork468cd0_01.cpp)
void thunk_A4D5D8(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5310)); }
// A4D5DE: jmp dword ptr [CE2710] (was lanec_network/XLiveInitializeEx in xnetwork468cd0_01.cpp)
void thunk_A4D5DE(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5297)); }
// A4D5E4: jmp dword ptr [CE2714] (was lanec_network/XUserMuteListQuery in xnetworka4d554_01.cpp)
void thunk_A4D5E4(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5314)); }
// A4D5EA: jmp dword ptr [CE2718] (was lanec_ai/XOnlineCleanup in xai419960_01.cpp)
void thunk_A4D5EA(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5311)); }
// A4D5F0: jmp dword ptr [CE271C] (was lanec_network/XHVCreateEngine in xnetworka4d554_01.cpp)
void thunk_A4D5F0(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5008)); }
// A4D5F6: jmp dword ptr [CE2720] (was lanec_ai/XNetQosListen in xai419960_01.cpp)
void thunk_A4D5F6(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_69)); }
// A4D5FC: jmp dword ptr [CE2724] (was lanec_network/XNetQosLookup in xnetworka4d554_01.cpp)
void thunk_A4D5FC(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_70)); }
// A4D602: jmp dword ptr [CE2728] (was lanec_network/XUserSetProperty in xnetworka4d554_01.cpp)
void thunk_A4D602(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5276)); }
// A4D608: jmp dword ptr [CE272C] (was lanec_network/XSessionSearchEx in xnetworka4d554_01.cpp)
void thunk_A4D608(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::xlive_ordinal_5319)); }
// A607D0: jmp dword ptr [CE21E4] (was lanec_network/function_A607D0 in xnetworka4d554_01.cpp)
void thunk_A607D0(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::kernel32_Process32NextW)); }
// A607D6: jmp dword ptr [CE21E0] (was lanec_network/function_A607D6 in xnetworka4d554_01.cpp)
void thunk_A607D6(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::kernel32_Process32FirstW)); }
// A607E2: jmp dword ptr [CE21D8] (was lanec_network/function_A607E2 in xnetworka4d554_01.cpp)
void thunk_A607E2(Cpu& c) { plain::leaveTo(c, c.esp, plain::memory<u32>(game::exe::var::import::kernel32_CreateToolhelp32Snapshot)); }

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_A4C290), "lanec_thunks", "thunk_A4C290", thunk_A4C290},
    {EXE_ROW(fn::sound::fn_A4C296), "lanec_thunks", "thunk_A4C296", thunk_A4C296},
    {EXE_ROW(fn::network::function_A4C29C), "lanec_thunks", "thunk_A4C29C", thunk_A4C29C},
    {EXE_ROW(fn::menu::fn_A4C2A2), "lanec_thunks", "thunk_A4C2A2", thunk_A4C2A2},
    {EXE_ROW(fn::script::function_A4C2AE), "lanec_thunks", "thunk_A4C2AE", thunk_A4C2AE},
    {EXE_ROW(fn::menu::fn_A4D356), "lanec_thunks", "thunk_A4D356", thunk_A4D356},
    {EXE_ROW(fn::network::fn_A4D3F2), "lanec_thunks", "thunk_A4D3F2", thunk_A4D3F2},
    {EXE_ROW(fn::mission::fn_A4D3F8), "lanec_thunks", "thunk_A4D3F8", thunk_A4D3F8},
    {EXE_ROW(fn::mission::fn_A4D3FE), "lanec_thunks", "thunk_A4D3FE", thunk_A4D3FE},
    {EXE_ROW(fn::network::fn_A4D404), "lanec_thunks", "thunk_A4D404", thunk_A4D404},
    {EXE_ROW(fn::network::fn_A4D40A), "lanec_thunks", "thunk_A4D40A", thunk_A4D40A},
    {EXE_ROW(fn::network::fn_A4D410), "lanec_thunks", "thunk_A4D410", thunk_A4D410},
    {EXE_ROW(fn::network::fn_A4D416), "lanec_thunks", "thunk_A4D416", thunk_A4D416},
    {EXE_ROW(fn::mission::function_A4D41C), "lanec_thunks", "thunk_A4D41C", thunk_A4D41C},
    {EXE_ROW(fn::network::fn_A4D422), "lanec_thunks", "thunk_A4D422", thunk_A4D422},
    {EXE_ROW(fn::network::fn_A4D428), "lanec_thunks", "thunk_A4D428", thunk_A4D428},
    {EXE_ROW(fn::network::fn_A4D42E), "lanec_thunks", "thunk_A4D42E", thunk_A4D42E},
    {EXE_ROW(fn::network::fn_A4D434), "lanec_thunks", "thunk_A4D434", thunk_A4D434},
    {EXE_ROW(fn::menu::fn_A4D43A), "lanec_thunks", "thunk_A4D43A", thunk_A4D43A},
    {EXE_ROW(fn::network::showGamerCard), "lanec_thunks", "thunk_A4D440", thunk_A4D440},
    {EXE_ROW(fn::menu::fn_A4D446), "lanec_thunks", "thunk_A4D446", thunk_A4D446},
    {EXE_ROW(fn::menu::fn_A4D44C), "lanec_thunks", "thunk_A4D44C", thunk_A4D44C},
    {EXE_ROW(fn::network::fn_A4D452), "lanec_thunks", "thunk_A4D452", thunk_A4D452},
    {EXE_ROW(fn::network::fn_A4D458), "lanec_thunks", "thunk_A4D458", thunk_A4D458},
    {EXE_ROW(fn::network::fn_A4D45E), "lanec_thunks", "thunk_A4D45E", thunk_A4D45E},
    {EXE_ROW(fn::menu::fn_A4D464), "lanec_thunks", "thunk_A4D464", thunk_A4D464},
    {EXE_ROW(fn::menu::revertVideoCall), "lanec_thunks", "thunk_A4D46A", thunk_A4D46A},
    {EXE_ROW(fn::menu::showFriendRequest), "lanec_thunks", "thunk_A4D470", thunk_A4D470},
    {EXE_ROW(fn::shared::fn_A4D476), "lanec_thunks", "thunk_A4D476", thunk_A4D476},
    {EXE_ROW(fn::network::fn_A4D47C), "lanec_thunks", "thunk_A4D47C", thunk_A4D47C},
    {EXE_ROW(fn::network::fn_A4D482), "lanec_thunks", "thunk_A4D482", thunk_A4D482},
    {EXE_ROW(fn::network::fn_A4D488), "lanec_thunks", "thunk_A4D488", thunk_A4D488},
    {EXE_ROW(fn::network::fn_A4D48E), "lanec_thunks", "thunk_A4D48E", thunk_A4D48E},
    {EXE_ROW(fn::network::fn_A4D494), "lanec_thunks", "thunk_A4D494", thunk_A4D494},
    {EXE_ROW(fn::network::fn_A4D49A), "lanec_thunks", "thunk_A4D49A", thunk_A4D49A},
    {EXE_ROW(fn::other::XUserReadProfileSettings), "lanec_thunks", "thunk_A4D4A0", thunk_A4D4A0},
    {EXE_ROW(fn::network::fn_A4D4A6), "lanec_thunks", "thunk_A4D4A6", thunk_A4D4A6},
    {EXE_ROW(fn::save::fn_A4D4AC), "lanec_thunks", "thunk_A4D4AC", thunk_A4D4AC},
    {EXE_ROW(fn::shared::fn_A4D4B2), "lanec_thunks", "thunk_A4D4B2", thunk_A4D4B2},
    {EXE_ROW(fn::shared::fn_A4D4B8), "lanec_thunks", "thunk_A4D4B8", thunk_A4D4B8},
    {EXE_ROW(fn::shared::fn_A4D4BE), "lanec_thunks", "thunk_A4D4BE", thunk_A4D4BE},
    {EXE_ROW(fn::network::fn_A4D4CA), "lanec_thunks", "thunk_A4D4CA", thunk_A4D4CA},
    {EXE_ROW(fn::network::fn_A4D4D0), "lanec_thunks", "thunk_A4D4D0", thunk_A4D4D0},
    {EXE_ROW(fn::network::fn_A4D4D6), "lanec_thunks", "thunk_A4D4D6", thunk_A4D4D6},
    {EXE_ROW(fn::network::fn_A4D4DC), "lanec_thunks", "thunk_A4D4DC", thunk_A4D4DC},
    {EXE_ROW(fn::network::fn_A4D4E2), "lanec_thunks", "thunk_A4D4E2", thunk_A4D4E2},
    {EXE_ROW(fn::other::XSocketWSAGetLastError), "lanec_thunks", "thunk_A4D4E8", thunk_A4D4E8},
    {EXE_ROW(fn::other::XSocketCreate), "lanec_thunks", "thunk_A4D4EE", thunk_A4D4EE},
    {EXE_ROW(fn::other::XNetRegisterKey), "lanec_thunks", "thunk_A4D4F4", thunk_A4D4F4},
    {EXE_ROW(fn::other::XNetCreateKey), "lanec_thunks", "thunk_A4D4FA", thunk_A4D4FA},
    {EXE_ROW(fn::net::close_socketsCall), "lanec_thunks", "thunk_A4D500", thunk_A4D500},
    {EXE_ROW(fn::network::XSessionArbitrationRegister), "lanec_thunks", "thunk_A4D506", thunk_A4D506},
    {EXE_ROW(fn::network::XSessionStart), "lanec_thunks", "thunk_A4D50C", thunk_A4D50C},
    {EXE_ROW(fn::network::XSessionEnd), "lanec_thunks", "thunk_A4D512", thunk_A4D512},
    {EXE_ROW(fn::network::XSessionJoinRemote), "lanec_thunks", "thunk_A4D518", thunk_A4D518},
    {EXE_ROW(fn::network::XSessionDelete), "lanec_thunks", "thunk_A4D51E", thunk_A4D51E},
    {EXE_ROW(fn::network::XSessionCreate), "lanec_thunks", "thunk_A4D524", thunk_A4D524},
    {EXE_ROW(fn::network::XSessionJoinLocal), "lanec_thunks", "thunk_A4D52A", thunk_A4D52A},
    {EXE_ROW(fn::network::XSessionLeaveLocal), "lanec_thunks", "thunk_A4D530", thunk_A4D530},
    {EXE_ROW(fn::network::XSessionLeaveRemote), "lanec_thunks", "thunk_A4D536", thunk_A4D536},
    {EXE_ROW(fn::other::XNetRandom), "lanec_thunks", "thunk_A4D53C", thunk_A4D53C},
    {EXE_ROW(fn::other::XSocketHTONS), "lanec_thunks", "thunk_A4D542", thunk_A4D542},
    {EXE_ROW(fn::other::XSocketRecvFrom), "lanec_thunks", "thunk_A4D54E", thunk_A4D54E},
    {EXE_ROW(fn::network::XSocketSend), "lanec_thunks", "thunk_A4D554", thunk_A4D554},
    {EXE_ROW(fn::other::XSocketSendTo), "lanec_thunks", "thunk_A4D55A", thunk_A4D55A},
    {EXE_ROW(fn::other::XUserGetSigninInfo), "lanec_thunks", "thunk_A4D560", thunk_A4D560},
    {EXE_ROW(fn::network::fn_A4D566), "lanec_thunks", "thunk_A4D566", thunk_A4D566},
    {EXE_ROW(fn::network::fn_A4D56C), "lanec_thunks", "thunk_A4D56C", thunk_A4D56C},
    {EXE_ROW(fn::network::fn_A4D572), "lanec_thunks", "thunk_A4D572", thunk_A4D572},
    {EXE_ROW(fn::other::XStorageBuildServerPath), "lanec_thunks", "thunk_A4D578", thunk_A4D578},
    {EXE_ROW(fn::other::XStorageDownloadToMemoryGetProgress), "lanec_thunks", "thunk_A4D57E", thunk_A4D57E},
    {EXE_ROW(fn::other::XStorageDownloadToMemory), "lanec_thunks", "thunk_A4D584", thunk_A4D584},
    {EXE_ROW(fn::other::XStorageUploadFromMemoryGetProgress), "lanec_thunks", "thunk_A4D58A", thunk_A4D58A},
    {EXE_ROW(fn::other::XStorageUploadFromMemory), "lanec_thunks", "thunk_A4D590", thunk_A4D590},
    {EXE_ROW(fn::other::XUserWriteAchievements), "lanec_thunks", "thunk_A4D596", thunk_A4D596},
    {EXE_ROW(fn::ai::XLiveGetUpdateInformation), "lanec_thunks", "thunk_A4D59C", thunk_A4D59C},
    {EXE_ROW(fn::network::XLiveUpdateSystem), "lanec_thunks", "thunk_A4D5A2", thunk_A4D5A2},
    {EXE_ROW(fn::other::XInviteGetAcceptedInfo), "lanec_thunks", "thunk_A4D5A8", thunk_A4D5A8},
    {EXE_ROW(fn::other::XNotifyGetNext), "lanec_thunks", "thunk_A4D5AE", thunk_A4D5AE},
    {EXE_ROW(fn::other::XNotifyCreateListener), "lanec_thunks", "thunk_A4D5B4", thunk_A4D5B4},
    {EXE_ROW(fn::other::XShowSigninUI), "lanec_thunks", "thunk_A4D5BA", thunk_A4D5BA},
    {EXE_ROW(fn::other::XShowMessageBoxUI), "lanec_thunks", "thunk_A4D5C0", thunk_A4D5C0},
    {EXE_ROW(fn::network::XNetSetSystemLinkPort), "lanec_thunks", "thunk_A4D5C6", thunk_A4D5C6},
    {EXE_ROW(fn::network::XWSACleanup), "lanec_thunks", "thunk_A4D5CC", thunk_A4D5CC},
    {EXE_ROW(fn::network::XWSAStartup), "lanec_thunks", "thunk_A4D5D2", thunk_A4D5D2},
    {EXE_ROW(fn::network::XOnlineStartup), "lanec_thunks", "thunk_A4D5D8", thunk_A4D5D8},
    {EXE_ROW(fn::network::XLiveInitializeEx), "lanec_thunks", "thunk_A4D5DE", thunk_A4D5DE},
    {EXE_ROW(fn::other::XUserMuteListQuery), "lanec_thunks", "thunk_A4D5E4", thunk_A4D5E4},
    {EXE_ROW(fn::other::XOnlineCleanup), "lanec_thunks", "thunk_A4D5EA", thunk_A4D5EA},
    {EXE_ROW(fn::planes::XHVCreateEngine), "lanec_thunks", "thunk_A4D5F0", thunk_A4D5F0},
    {EXE_ROW(fn::other::XNetQosListen), "lanec_thunks", "thunk_A4D5F6", thunk_A4D5F6},
    {EXE_ROW(fn::other::XNetQosLookup), "lanec_thunks", "thunk_A4D5FC", thunk_A4D5FC},
    {EXE_ROW(fn::other::XUserSetProperty), "lanec_thunks", "thunk_A4D602", thunk_A4D602},
    {EXE_ROW(fn::network::XSessionSearchEx), "lanec_thunks", "thunk_A4D608", thunk_A4D608},
    {EXE_ROW(fn::network::function_A607D0), "lanec_thunks", "thunk_A607D0", thunk_A607D0},
    {EXE_ROW(fn::network::function_A607D6), "lanec_thunks", "thunk_A607D6", thunk_A607D6},
    {EXE_ROW(fn::network::function_A607E2), "lanec_thunks", "thunk_A607E2", thunk_A607E2},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanec_thunks
extern "C" const x32::Fn k3a_00A4C290 = &::game::lanec_thunks::thunk_A4C290; extern "C" void k3_00A4C290(x32::Cpu& c) { k3a_00A4C290(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4C296 = &::game::lanec_thunks::thunk_A4C296; extern "C" void k3_00A4C296(x32::Cpu& c) { k3a_00A4C296(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4C2A2 = &::game::lanec_thunks::thunk_A4C2A2; extern "C" void k3_00A4C2A2(x32::Cpu& c) { k3a_00A4C2A2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D356 = &::game::lanec_thunks::thunk_A4D356; extern "C" void k3_00A4D356(x32::Cpu& c) { k3a_00A4D356(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D3F2 = &::game::lanec_thunks::thunk_A4D3F2; extern "C" void k3_00A4D3F2(x32::Cpu& c) { k3a_00A4D3F2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D3F8 = &::game::lanec_thunks::thunk_A4D3F8; extern "C" void k3_00A4D3F8(x32::Cpu& c) { k3a_00A4D3F8(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D3FE = &::game::lanec_thunks::thunk_A4D3FE; extern "C" void k3_00A4D3FE(x32::Cpu& c) { k3a_00A4D3FE(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D404 = &::game::lanec_thunks::thunk_A4D404; extern "C" void k3_00A4D404(x32::Cpu& c) { k3a_00A4D404(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D40A = &::game::lanec_thunks::thunk_A4D40A; extern "C" void k3_00A4D40A(x32::Cpu& c) { k3a_00A4D40A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D410 = &::game::lanec_thunks::thunk_A4D410; extern "C" void k3_00A4D410(x32::Cpu& c) { k3a_00A4D410(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D416 = &::game::lanec_thunks::thunk_A4D416; extern "C" void k3_00A4D416(x32::Cpu& c) { k3a_00A4D416(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D422 = &::game::lanec_thunks::thunk_A4D422; extern "C" void k3_00A4D422(x32::Cpu& c) { k3a_00A4D422(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D428 = &::game::lanec_thunks::thunk_A4D428; extern "C" void k3_00A4D428(x32::Cpu& c) { k3a_00A4D428(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D42E = &::game::lanec_thunks::thunk_A4D42E; extern "C" void k3_00A4D42E(x32::Cpu& c) { k3a_00A4D42E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D434 = &::game::lanec_thunks::thunk_A4D434; extern "C" void k3_00A4D434(x32::Cpu& c) { k3a_00A4D434(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D43A = &::game::lanec_thunks::thunk_A4D43A; extern "C" void k3_00A4D43A(x32::Cpu& c) { k3a_00A4D43A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D440 = &::game::lanec_thunks::thunk_A4D440; extern "C" void k3_00A4D440(x32::Cpu& c) { k3a_00A4D440(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D446 = &::game::lanec_thunks::thunk_A4D446; extern "C" void k3_00A4D446(x32::Cpu& c) { k3a_00A4D446(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D44C = &::game::lanec_thunks::thunk_A4D44C; extern "C" void k3_00A4D44C(x32::Cpu& c) { k3a_00A4D44C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D452 = &::game::lanec_thunks::thunk_A4D452; extern "C" void k3_00A4D452(x32::Cpu& c) { k3a_00A4D452(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D458 = &::game::lanec_thunks::thunk_A4D458; extern "C" void k3_00A4D458(x32::Cpu& c) { k3a_00A4D458(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D45E = &::game::lanec_thunks::thunk_A4D45E; extern "C" void k3_00A4D45E(x32::Cpu& c) { k3a_00A4D45E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D464 = &::game::lanec_thunks::thunk_A4D464; extern "C" void k3_00A4D464(x32::Cpu& c) { k3a_00A4D464(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D46A = &::game::lanec_thunks::thunk_A4D46A; extern "C" void k3_00A4D46A(x32::Cpu& c) { k3a_00A4D46A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D470 = &::game::lanec_thunks::thunk_A4D470; extern "C" void k3_00A4D470(x32::Cpu& c) { k3a_00A4D470(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D476 = &::game::lanec_thunks::thunk_A4D476; extern "C" void k3_00A4D476(x32::Cpu& c) { k3a_00A4D476(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D47C = &::game::lanec_thunks::thunk_A4D47C; extern "C" void k3_00A4D47C(x32::Cpu& c) { k3a_00A4D47C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D482 = &::game::lanec_thunks::thunk_A4D482; extern "C" void k3_00A4D482(x32::Cpu& c) { k3a_00A4D482(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D488 = &::game::lanec_thunks::thunk_A4D488; extern "C" void k3_00A4D488(x32::Cpu& c) { k3a_00A4D488(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D48E = &::game::lanec_thunks::thunk_A4D48E; extern "C" void k3_00A4D48E(x32::Cpu& c) { k3a_00A4D48E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D494 = &::game::lanec_thunks::thunk_A4D494; extern "C" void k3_00A4D494(x32::Cpu& c) { k3a_00A4D494(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D49A = &::game::lanec_thunks::thunk_A4D49A; extern "C" void k3_00A4D49A(x32::Cpu& c) { k3a_00A4D49A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4A0 = &::game::lanec_thunks::thunk_A4D4A0; extern "C" void k3_00A4D4A0(x32::Cpu& c) { k3a_00A4D4A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4A6 = &::game::lanec_thunks::thunk_A4D4A6; extern "C" void k3_00A4D4A6(x32::Cpu& c) { k3a_00A4D4A6(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4AC = &::game::lanec_thunks::thunk_A4D4AC; extern "C" void k3_00A4D4AC(x32::Cpu& c) { k3a_00A4D4AC(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4B2 = &::game::lanec_thunks::thunk_A4D4B2; extern "C" void k3_00A4D4B2(x32::Cpu& c) { k3a_00A4D4B2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4B8 = &::game::lanec_thunks::thunk_A4D4B8; extern "C" void k3_00A4D4B8(x32::Cpu& c) { k3a_00A4D4B8(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4BE = &::game::lanec_thunks::thunk_A4D4BE; extern "C" void k3_00A4D4BE(x32::Cpu& c) { k3a_00A4D4BE(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4CA = &::game::lanec_thunks::thunk_A4D4CA; extern "C" void k3_00A4D4CA(x32::Cpu& c) { k3a_00A4D4CA(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4D0 = &::game::lanec_thunks::thunk_A4D4D0; extern "C" void k3_00A4D4D0(x32::Cpu& c) { k3a_00A4D4D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4D6 = &::game::lanec_thunks::thunk_A4D4D6; extern "C" void k3_00A4D4D6(x32::Cpu& c) { k3a_00A4D4D6(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4DC = &::game::lanec_thunks::thunk_A4D4DC; extern "C" void k3_00A4D4DC(x32::Cpu& c) { k3a_00A4D4DC(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4E2 = &::game::lanec_thunks::thunk_A4D4E2; extern "C" void k3_00A4D4E2(x32::Cpu& c) { k3a_00A4D4E2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4E8 = &::game::lanec_thunks::thunk_A4D4E8; extern "C" void k3_00A4D4E8(x32::Cpu& c) { k3a_00A4D4E8(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4EE = &::game::lanec_thunks::thunk_A4D4EE; extern "C" void k3_00A4D4EE(x32::Cpu& c) { k3a_00A4D4EE(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4F4 = &::game::lanec_thunks::thunk_A4D4F4; extern "C" void k3_00A4D4F4(x32::Cpu& c) { k3a_00A4D4F4(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D4FA = &::game::lanec_thunks::thunk_A4D4FA; extern "C" void k3_00A4D4FA(x32::Cpu& c) { k3a_00A4D4FA(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D506 = &::game::lanec_thunks::thunk_A4D506; extern "C" void k3_00A4D506(x32::Cpu& c) { k3a_00A4D506(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D50C = &::game::lanec_thunks::thunk_A4D50C; extern "C" void k3_00A4D50C(x32::Cpu& c) { k3a_00A4D50C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D512 = &::game::lanec_thunks::thunk_A4D512; extern "C" void k3_00A4D512(x32::Cpu& c) { k3a_00A4D512(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D518 = &::game::lanec_thunks::thunk_A4D518; extern "C" void k3_00A4D518(x32::Cpu& c) { k3a_00A4D518(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D51E = &::game::lanec_thunks::thunk_A4D51E; extern "C" void k3_00A4D51E(x32::Cpu& c) { k3a_00A4D51E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D524 = &::game::lanec_thunks::thunk_A4D524; extern "C" void k3_00A4D524(x32::Cpu& c) { k3a_00A4D524(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D52A = &::game::lanec_thunks::thunk_A4D52A; extern "C" void k3_00A4D52A(x32::Cpu& c) { k3a_00A4D52A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D530 = &::game::lanec_thunks::thunk_A4D530; extern "C" void k3_00A4D530(x32::Cpu& c) { k3a_00A4D530(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D536 = &::game::lanec_thunks::thunk_A4D536; extern "C" void k3_00A4D536(x32::Cpu& c) { k3a_00A4D536(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D53C = &::game::lanec_thunks::thunk_A4D53C; extern "C" void k3_00A4D53C(x32::Cpu& c) { k3a_00A4D53C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D542 = &::game::lanec_thunks::thunk_A4D542; extern "C" void k3_00A4D542(x32::Cpu& c) { k3a_00A4D542(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D54E = &::game::lanec_thunks::thunk_A4D54E; extern "C" void k3_00A4D54E(x32::Cpu& c) { k3a_00A4D54E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D55A = &::game::lanec_thunks::thunk_A4D55A; extern "C" void k3_00A4D55A(x32::Cpu& c) { k3a_00A4D55A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D560 = &::game::lanec_thunks::thunk_A4D560; extern "C" void k3_00A4D560(x32::Cpu& c) { k3a_00A4D560(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D566 = &::game::lanec_thunks::thunk_A4D566; extern "C" void k3_00A4D566(x32::Cpu& c) { k3a_00A4D566(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D56C = &::game::lanec_thunks::thunk_A4D56C; extern "C" void k3_00A4D56C(x32::Cpu& c) { k3a_00A4D56C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D572 = &::game::lanec_thunks::thunk_A4D572; extern "C" void k3_00A4D572(x32::Cpu& c) { k3a_00A4D572(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D578 = &::game::lanec_thunks::thunk_A4D578; extern "C" void k3_00A4D578(x32::Cpu& c) { k3a_00A4D578(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D57E = &::game::lanec_thunks::thunk_A4D57E; extern "C" void k3_00A4D57E(x32::Cpu& c) { k3a_00A4D57E(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D584 = &::game::lanec_thunks::thunk_A4D584; extern "C" void k3_00A4D584(x32::Cpu& c) { k3a_00A4D584(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D58A = &::game::lanec_thunks::thunk_A4D58A; extern "C" void k3_00A4D58A(x32::Cpu& c) { k3a_00A4D58A(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D590 = &::game::lanec_thunks::thunk_A4D590; extern "C" void k3_00A4D590(x32::Cpu& c) { k3a_00A4D590(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D596 = &::game::lanec_thunks::thunk_A4D596; extern "C" void k3_00A4D596(x32::Cpu& c) { k3a_00A4D596(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D59C = &::game::lanec_thunks::thunk_A4D59C; extern "C" void k3_00A4D59C(x32::Cpu& c) { k3a_00A4D59C(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5A2 = &::game::lanec_thunks::thunk_A4D5A2; extern "C" void k3_00A4D5A2(x32::Cpu& c) { k3a_00A4D5A2(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5A8 = &::game::lanec_thunks::thunk_A4D5A8; extern "C" void k3_00A4D5A8(x32::Cpu& c) { k3a_00A4D5A8(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5AE = &::game::lanec_thunks::thunk_A4D5AE; extern "C" void k3_00A4D5AE(x32::Cpu& c) { k3a_00A4D5AE(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5B4 = &::game::lanec_thunks::thunk_A4D5B4; extern "C" void k3_00A4D5B4(x32::Cpu& c) { k3a_00A4D5B4(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5BA = &::game::lanec_thunks::thunk_A4D5BA; extern "C" void k3_00A4D5BA(x32::Cpu& c) { k3a_00A4D5BA(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5C0 = &::game::lanec_thunks::thunk_A4D5C0; extern "C" void k3_00A4D5C0(x32::Cpu& c) { k3a_00A4D5C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5E4 = &::game::lanec_thunks::thunk_A4D5E4; extern "C" void k3_00A4D5E4(x32::Cpu& c) { k3a_00A4D5E4(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5EA = &::game::lanec_thunks::thunk_A4D5EA; extern "C" void k3_00A4D5EA(x32::Cpu& c) { k3a_00A4D5EA(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5F0 = &::game::lanec_thunks::thunk_A4D5F0; extern "C" void k3_00A4D5F0(x32::Cpu& c) { k3a_00A4D5F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5F6 = &::game::lanec_thunks::thunk_A4D5F6; extern "C" void k3_00A4D5F6(x32::Cpu& c) { k3a_00A4D5F6(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D5FC = &::game::lanec_thunks::thunk_A4D5FC; extern "C" void k3_00A4D5FC(x32::Cpu& c) { k3a_00A4D5FC(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D602 = &::game::lanec_thunks::thunk_A4D602; extern "C" void k3_00A4D602(x32::Cpu& c) { k3a_00A4D602(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A4D608 = &::game::lanec_thunks::thunk_A4D608; extern "C" void k3_00A4D608(x32::Cpu& c) { k3a_00A4D608(c); }   // K3 direct target (batch 6: adapter of this module)
